/*
 * Copyright (c) 2022 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "SES_ROUTE_library.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_event.h"
#include "SES_event_common.h"
#include "SES_port_api.h"

RPC_sem_t SES_eventProtectionSem_g = NULL;

SES_subscription_t SES_registeredEvents_g[SES_MAX_DEVICES][SES_maxEvents];
static int32_t SES_numbRegisteredEvents_g[SES_MAX_DEVICES] = {0};

// Static Function Prototypes *************************************************
static int32_t SES_SubscribeEvent_non_blocking(sesID_t sesId,
                                               SES_eventId_t eventId,
                                               SES_eventCallback_tp cb_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p);

static int32_t GetEventCallbackIndex(sesID_t sesID, SES_eventId_t eventId);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_SubscribeEvent(SES_eventId_t eventId, SES_eventCallback_tp cb_p)
{
  return SES_MX_SubscribeEvent(DEFAULT_SES_DEVICE_ID, eventId, cb_p);
}

int32_t SES_MX_SubscribeEvent(sesID_t sesId,
                              SES_eventId_t eventId,
                              SES_eventCallback_tp cb_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SubscribeEvent_non_blocking(sesId,
                                       eventId,
                                       cb_p,
                                       NULL,
                                       sem,
                                       &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;

}


static int32_t SES_SubscribeEvent_non_blocking(sesID_t sesId,
                                               SES_eventId_t eventId,
                                               SES_eventCallback_tp cb_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Event_WhatDataArray[SES_SubscribeEvent_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t tblIdx;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (eventId >= SES_maxEvents) {
    return SES_PARAM_ERROR;
  }

  tblIdx = GetEventCallbackIndex(sesId, eventId);
  if (tblIdx < SES_maxEvents) {
    /* A callback was previously registered for the device and event,
     * update local state with new callback, no RPC required */
    SES_PORT_WaitSemaphore(SES_eventProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
    SES_registeredEvents_g[sesId][tblIdx].subscriptions_p = cb_p;
    SES_PORT_SignalSemaphore(SES_eventProtectionSem_g);
    return SES_OK;
  } else {
    SES_PORT_WaitSemaphore(SES_eventProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
    tblIdx = SES_numbRegisteredEvents_g[sesId];
    SES_registeredEvents_g[sesId][tblIdx].eventId = eventId;
    SES_registeredEvents_g[sesId][tblIdx].subscriptions_p = cb_p;
    SES_numbRegisteredEvents_g[sesId]++;
    SES_PORT_SignalSemaphore(SES_eventProtectionSem_g);
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);
  // put args into message
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)eventId, &reqBuf_p, &rpcMsgSize);
  Put32((uintptr_t)SES_EVENT_REMOTE_CB, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_eventServiceCode,
                       SES_Event_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t GetEventCallbackIndex(sesID_t sesId, SES_eventId_t eventId)
{
  int32_t tblIdx;

  SES_PORT_WaitSemaphore(SES_eventProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
  for (tblIdx = 0; tblIdx < SES_numbRegisteredEvents_g[sesId]; tblIdx++) {
    if (SES_registeredEvents_g[sesId][tblIdx].eventId == eventId) {\
      SES_PORT_SignalSemaphore(SES_eventProtectionSem_g);
      return tblIdx;
    }
  }
  SES_PORT_SignalSemaphore(SES_eventProtectionSem_g);
  return SES_maxEvents;
}

int SES_EventCallback(
  sesID_t sesId,
  uint8_t function,
  uint16_t size,
  void *data_p)
{
  int32_t rv = RPC_ERROR;
  int32_t* i_p = (int32_t*)data_p;
  int32_t eventId = (int32_t)le32toh((uint32_t)*i_p++);
  int32_t tblIdx = GetEventCallbackIndex(sesId, (SES_eventId_t)eventId);
  void *eventData_p = (void *)i_p;
  /* eliminate warnings for unused parameters */
  (void)function;
  (void)size;

  if (tblIdx == SES_maxEvents)
    return SES_OK;

  /* Endianness conversion for event parameters */
  if (eventData_p != NULL) {
    switch (eventId) {
      case SES_inputCaptureEvent: {
        SES_inputCaptureEventParam_t *param = (SES_inputCaptureEventParam_t *)eventData_p;
        param->interfaceIdx   = (int32_t)le32toh((uint32_t)param->interfaceIdx);
        param->capture        = le32toh(param->capture);
        param->freeTimestamp  = le64toh(param->freeTimestamp);
        param->synt0Timestamp = le64toh(param->synt0Timestamp);
        param->synt1Timestamp = le64toh(param->synt1Timestamp);
        break;
      }
      case SES_linkUpEvent:
      case SES_linkDownEvent: {
        SES_linkEventParam_t *param = (SES_linkEventParam_t *)eventData_p;
        param->interfaceIdx = (int32_t)le32toh((uint32_t)param->interfaceIdx);
        param->port         = (SES_mac_t)le32toh((uint32_t)param->port);
        param->speed        = (SES_phySpeed_t)le32toh((uint32_t)param->speed);
        param->duplex       = (SES_phyDuplexMode_t)le32toh((uint32_t)param->duplex);
        break;
      }
      case SES_networkSyncEvent: {
        SES_syncEventInfo_t *param = (SES_syncEventInfo_t *)eventData_p;
        param->timer = (SES_timer_t)le32toh((uint32_t)param->timer);
        break;
      }
      case SES_txBufferUtilizationAlertEvent: {
        SES_txBufferUtilizationAlertEventParam_t *param = (SES_txBufferUtilizationAlertEventParam_t *)eventData_p;
        param->port                             = le32toh(param->port);
        param->utilizationAlertSetPercent       = le32toh(param->utilizationAlertSetPercent);
        param->utilizationAlertSetBuffers       = le32toh(param->utilizationAlertSetBuffers);
        param->utilizationAlertTriggeredPercent = le32toh(param->utilizationAlertTriggeredPercent);
        param->utilizationAlertTriggeredBuffers = le32toh(param->utilizationAlertTriggeredBuffers);
        break;
      }
      default:
        break;
    }
  }

  SES_PORT_WaitSemaphore(SES_eventProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
  if (SES_registeredEvents_g[sesId][tblIdx].subscriptions_p != NULL) {
    rv = SES_registeredEvents_g[sesId][tblIdx].subscriptions_p(sesId, eventId, eventData_p);
  }
  SES_PORT_SignalSemaphore(SES_eventProtectionSem_g);

  return rv;
}
