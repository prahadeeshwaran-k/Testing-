/*
 * Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */
#include <stdint.h>
#include <stdbool.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_switch_time.h"
#include "SES_switch_time_common.h"
#include "SES_debug.h"

static int32_t SES_TimeSetTuning_non_blocking(
    sesID_t sesId,
    uint32_t errorWindow,
    uint32_t errorCount,
    SES_timer_t timer,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_TimeGetState_non_blocking(
    sesID_t sesId,
    SES_timer_t timer,
    bool* state_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_TimeTune_non_blocking(
    sesID_t sesId,
    const SES_timeSpec_t* localTime_p,
    const SES_timeSpec_t* referenceTime_p,
    SES_timer_t timer,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_TimeEnableDiagPulse_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_TimeDisableDiagPulse_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// Functions ******************************************************************

/**
 *
 */
int32_t SES_TimeSetTuning(uint32_t errorWindow,
                          uint32_t errorCount,
                          SES_timer_t timer)
{
  return SES_MX_TimeSetTuning(DEFAULT_SES_DEVICE_ID, errorWindow, errorCount, timer);
}

/**
 *
 */
int32_t SES_TimeGetState(SES_timer_t timer, bool* state_p)
{
  return SES_MX_TimeGetState(DEFAULT_SES_DEVICE_ID, timer, state_p);
}

/**
 *
 */
int32_t SES_TimeTune(const SES_timeSpec_t* localTime_p,
                     const SES_timeSpec_t* referenceTime_p,
                     SES_timer_t timer)
{
  return SES_MX_TimeTune(DEFAULT_SES_DEVICE_ID, localTime_p, referenceTime_p, timer);
}

/**
 *
 */
int32_t SES_TimeEnableDiagPulse(void)
{
  return SES_MX_TimeEnableDiagPulse(DEFAULT_SES_DEVICE_ID);
}

/**
 *
 */
int32_t SES_TimeDisableDiagPulse(void)
{
  return SES_MX_TimeDisableDiagPulse(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_SetPortTimer(SES_portTimer_t portTimer,
                         SES_timer_t timer,
                         uint32_t nsec,
                         uint32_t sec)
{
  return SES_MX_SetPortTimer(DEFAULT_SES_DEVICE_ID, portTimer, timer, nsec, sec);
}

int32_t SES_Set1588Timer(SES_timer_t timer,
                         uint32_t nsec,
                         uint32_t sec,
                         bool updateOnlyPortTimers)
{
  return SES_MX_Set1588Timer(DEFAULT_SES_DEVICE_ID, timer, nsec, sec, updateOnlyPortTimers);
}

/**
 *
 */
int32_t SES_MX_TimeSetTuning(sesID_t sesId,
                             uint32_t errorWindow,
                             uint32_t errorCount,
                             SES_timer_t timer)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TimeSetTuning_non_blocking(sesId,
                                      errorWindow,
                                      errorCount,
                                      timer,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_TimeGetState(sesID_t sesId, SES_timer_t timer, bool* state_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TimeGetState_non_blocking(sesId,
                                     timer,
                                     state_p,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_TimeTune(sesID_t sesId,
                        const SES_timeSpec_t* localTime_p,
                        const SES_timeSpec_t* referenceTime_p,
                        SES_timer_t timer)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TimeTune_non_blocking(sesId,
                                 localTime_p,
                                 referenceTime_p,
                                 timer,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_TimeEnableDiagPulse(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TimeEnableDiagPulse_non_blocking(sesId,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_TimeDisableDiagPulse(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TimeDisableDiagPulse_non_blocking(sesId,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
static int32_t SES_TimeSetTuning_non_blocking(sesID_t sesId,
                                              uint32_t errorWindow,
                                              uint32_t errorCount,
                                              SES_timer_t timer,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SwitchTime_WhatDataArray[SES_TimeSetTuning_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(errorWindow, &reqBuf_p, &rpcMsgSize);
  Put32(errorCount, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)timer, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchTimeServiceCode,
                       SES_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_TimeGetState_non_blocking(sesID_t sesId,
                                             SES_timer_t timer,
                                             bool* state_p,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SwitchTime_WhatDataArray[SES_TimeGetState_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = state_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)timer, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchTimeServiceCode,
                       SES_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_TimeTune_non_blocking(sesID_t sesId,
                                         const SES_timeSpec_t* localTime_p,
                                         const SES_timeSpec_t* referenceTime_p,
                                         SES_timer_t timer,
                                         RPC_cbFunc_tp callback_fp,
                                         RPC_sem_t semaphore,
                                         int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SwitchTime_WhatDataArray[SES_TimeTune_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(SES_timeSpec_t), &reqBuf_p, &rpcMsgSize);
  Put32(localTime_p->tv_sec, &reqBuf_p, &rpcMsgSize);   /* Seconds */
  Put32(localTime_p->tv_nsec, &reqBuf_p, &rpcMsgSize);  /* Nanoseconds */
  Put32(sizeof(SES_timeSpec_t), &reqBuf_p, &rpcMsgSize);
  Put32(referenceTime_p->tv_sec, &reqBuf_p, &rpcMsgSize);   /* Seconds */
  Put32(referenceTime_p->tv_nsec, &reqBuf_p, &rpcMsgSize);  /* Nanoseconds */
  Put32((uint32_t)timer, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchTimeServiceCode,
                       SES_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_TimeEnableDiagPulse_non_blocking(sesID_t sesId,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SwitchTime_WhatDataArray[SES_TimeEnableDiagPulse_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchTimeServiceCode,
                       SES_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_TimeDisableDiagPulse_non_blocking(sesID_t sesId,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SwitchTime_WhatDataArray[SES_TimeDisableDiagPulse_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchTimeServiceCode,
                       SES_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
