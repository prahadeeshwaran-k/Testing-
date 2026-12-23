/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h/ccPortApi.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRouteLibrary.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h/ccEvent.h"
#include "../h_stock/ccEventCommon.h"

#define CC_POSSIBLE_SUBSCRIPTIONS   (1)

RPC_sem_t g_ccEventProtectionSem = NULL;

CC_subscription_t g_ccRegisteredEvents[CC_maxEvents];
static int32_t g_ccNumbRegisteredEvents = 0;

// Static Function Prototypes *************************************************
static int32_t CCSubscribeEventNonBlocking(ccID_t ccId,
                                               CC_eventId_t eventId,
                                               CC_eventCallback_tp cb_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p);

static int32_t GetEventCallbackIndex(CC_eventId_t eventId);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCSubscribeEvent(CC_eventId_t eventId, CC_eventCallback_tp cb_p)
{
  return CCMxSubscribeEvent(DEFAULT_CC_DEVICE_ID, eventId, cb_p);
}

int32_t CCMxSubscribeEvent(ccID_t ccId,
                              CC_eventId_t eventId,
                              CC_eventCallback_tp cb_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSubscribeEventNonBlocking(ccId,
                                       eventId,
                                       cb_p,
                                       NULL,
                                       sem,
                                       &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}


static int32_t CCSubscribeEventNonBlocking(ccID_t ccId,
                                               CC_eventId_t eventId,
                                               CC_eventCallback_tp cb_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Event_WhatDataArray[CC_SubscribeEvent_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t tblIdx;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (eventId >= CC_maxEvents) {
    return CC_PARAM_ERROR;
  }

  tblIdx = GetEventCallbackIndex(eventId);
  if (tblIdx == CC_maxEvents) {
    CCPortWaitSemaphore(g_ccEventProtectionSem, CC_PORT_INFINITE_TIMEOUT);
    tblIdx = g_ccNumbRegisteredEvents;
    g_ccRegisteredEvents[tblIdx].eventId = eventId;
    g_ccRegisteredEvents[tblIdx].subscriptions_p = cb_p;
    g_ccNumbRegisteredEvents++;
    CCPortSignalSemaphore(g_ccEventProtectionSem);
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    dataStore_p->numArgs = 0;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(eventId, &reqBuf_p, &rpcMsgSize);
  Put32((uintptr_t)CC_EVENT_REMOTE_CB, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_eventServiceCode,
                       CC_Event_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t GetEventCallbackIndex(CC_eventId_t eventId)
{
  int32_t tblIdx;

  CCPortWaitSemaphore(g_ccEventProtectionSem, CC_PORT_INFINITE_TIMEOUT);
  for (tblIdx = 0; tblIdx < g_ccNumbRegisteredEvents; tblIdx++) {
    if (g_ccRegisteredEvents[tblIdx].eventId == eventId) {\
      CCPortSignalSemaphore(g_ccEventProtectionSem);
      return tblIdx;
    }
  }
  CCPortSignalSemaphore(g_ccEventProtectionSem);
  return CC_maxEvents;
}

int CCEventCallback(
  ccID_t ccId,
  uint8_t function,
  uint16_t size,
  void *data_p)
{
  int32_t rv = RPC_ERROR;
  CC_inputCaptureEventParam_t capture;
  /* eliminate warnings for unused parameters */
  (void)function;

  if (data_p == NULL || size < sizeof(uint32_t))
    return CC_PARAM_ERROR;

  uint8_t *payload = data_p;
  const int32_t eventId = (int32_t)Pull32(&payload);
  const int32_t tblIdx = GetEventCallbackIndex((CC_eventId_t)eventId);
  if (tblIdx == CC_maxEvents)
    return CC_OK;

  void *eventData_p = payload;
  if (eventId == CC_inputCaptureEvent) {
    const size_t wireSize = 3 * sizeof(uint32_t) + 3 * sizeof(uint64_t);
    if (size < wireSize)
      return CC_PARAM_ERROR;

    capture.interfaceIdx = (int32_t)Pull32(&payload);
    capture.capture = Pull32(&payload);
    capture.freeTimestamp = Pull64(&payload);
    capture.synt0Timestamp = Pull64(&payload);
    capture.synt1Timestamp = Pull64(&payload);
    eventData_p = &capture;
  }

  CCPortWaitSemaphore(g_ccEventProtectionSem, CC_PORT_INFINITE_TIMEOUT);
  if (g_ccRegisteredEvents[tblIdx].subscriptions_p != NULL) {
    rv = g_ccRegisteredEvents[tblIdx].subscriptions_p(ccId, eventId, eventData_p);
  }
  CCPortSignalSemaphore(g_ccEventProtectionSem);

  return rv;
}
