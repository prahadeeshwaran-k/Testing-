/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */
#include <stdint.h>
#include <stdbool.h>

#include "../h/ccPortApi.h"
#include "../h/ccSwitchTime.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h_stock/ccSwitchTimeCommon.h"
#include "../h_stock/ccDebug.h"

static int32_t CCTimeSetTuningNonBlocking(
    ccID_t ccId,
    uint32_t errorWindow,
    uint32_t errorCount,
    CC_timer_t timer,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCTimeGetStateNonBlocking(
    ccID_t ccId,
    CC_timer_t timer,
    bool* state_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCTimeTuneNonBlocking(
    ccID_t ccId,
    const CC_timeSpec_t* localTime_p,
    const CC_timeSpec_t* referenceTime_p,
    CC_timer_t timer,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCTimeEnableDiagPulseNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCTimeDisableDiagPulseNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// Functions ******************************************************************

/**
 *
 */
int32_t CCTimeSetTuning(uint32_t errorWindow,
                          uint32_t errorCount,
                          CC_timer_t timer)
{
  return CCMxTimeSetTuning(DEFAULT_CC_DEVICE_ID, errorWindow, errorCount, timer);
}

/**
 *
 */
int32_t CCTimeGetState(CC_timer_t timer, bool* state_p)
{
  return CCMxTimeGetState(DEFAULT_CC_DEVICE_ID, timer, state_p);
}

/**
 *
 */
int32_t CCTimeTune(const CC_timeSpec_t* localTime_p,
                     const CC_timeSpec_t* referenceTime_p,
                     CC_timer_t timer)
{
  return CCMxTimeTune(DEFAULT_CC_DEVICE_ID, localTime_p, referenceTime_p, timer);
}

/**
 *
 */
int32_t CCTimeEnableDiagPulse(void)
{
  return CCMxTimeEnableDiagPulse(DEFAULT_CC_DEVICE_ID);
}

/**
 *
 */
int32_t CCTimeDisableDiagPulse(void)
{
  return CCMxTimeDisableDiagPulse(DEFAULT_CC_DEVICE_ID);
}

int32_t CCSetPortTimer(CC_portTimer_t portTimer,
                         CC_timer_t timer,
                         uint32_t nsec,
                         uint32_t sec)
{
  return CCMxSetPortTimer(DEFAULT_CC_DEVICE_ID, portTimer, timer, nsec, sec);
}

int32_t CCSet1588Timer(CC_timer_t timer,
                         uint32_t nsec,
                         uint32_t sec,
                         bool updateOnlyPortTimers)
{
  return CCMxSet1588Timer(DEFAULT_CC_DEVICE_ID, timer, nsec, sec, updateOnlyPortTimers);
}

/**
 *
 */
int32_t CCMxTimeSetTuning(ccID_t ccId,
                             uint32_t errorWindow,
                             uint32_t errorCount,
                             CC_timer_t timer)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTimeSetTuningNonBlocking(ccId,
                                      errorWindow,
                                      errorCount,
                                      timer,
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

/**
 *
 */
int32_t CCMxTimeGetState(ccID_t ccId, CC_timer_t timer, bool* state_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTimeGetStateNonBlocking(ccId,
                                     timer,
                                     state_p,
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

/**
 *
 */
int32_t CCMxTimeTune(ccID_t ccId,
                        const CC_timeSpec_t* localTime_p,
                        const CC_timeSpec_t* referenceTime_p,
                        CC_timer_t timer)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTimeTuneNonBlocking(ccId,
                                 localTime_p,
                                 referenceTime_p,
                                 timer,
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

/**
 *
 */
int32_t CCMxTimeEnableDiagPulse(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTimeEnableDiagPulseNonBlocking(ccId,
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

/**
 *
 */
int32_t CCMxTimeDisableDiagPulse(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTimeDisableDiagPulseNonBlocking(ccId,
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

/**
 *
 */
static int32_t CCTimeSetTuningNonBlocking(ccID_t ccId,
                                              uint32_t errorWindow,
                                              uint32_t errorCount,
                                              CC_timer_t timer,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_SwitchTime_WhatDataArray[CC_TimeSetTuning_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(errorWindow, &reqBuf_p, &rpcMsgSize);
  Put32(errorCount, &reqBuf_p, &rpcMsgSize);
  Put32(timer, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchTimeServiceCode,
                       CC_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCTimeGetStateNonBlocking(ccID_t ccId,
                                             CC_timer_t timer,
                                             bool* state_p,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_SwitchTime_WhatDataArray[CCTimeGetState_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = state_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(timer, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchTimeServiceCode,
                       CC_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCTimeTuneNonBlocking(ccID_t ccId,
                                         const CC_timeSpec_t* localTime_p,
                                         const CC_timeSpec_t* referenceTime_p,
                                         CC_timer_t timer,
                                         RPC_cbFunc_tp callback_fp,
                                         RPC_sem_t semaphore,
                                         int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_SwitchTime_WhatDataArray[CCTimeTune_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(sizeof(CC_timeSpec_t), &reqBuf_p, &rpcMsgSize);
  Put32(localTime_p->tv_sec, &reqBuf_p, &rpcMsgSize);   /* Seconds */
  Put32(localTime_p->tv_nsec, &reqBuf_p, &rpcMsgSize);  /* Nanoseconds */
  Put32(sizeof(CC_timeSpec_t), &reqBuf_p, &rpcMsgSize);
  Put32(referenceTime_p->tv_sec, &reqBuf_p, &rpcMsgSize);   /* Seconds */
  Put32(referenceTime_p->tv_nsec, &reqBuf_p, &rpcMsgSize);  /* Nanoseconds */
  Put32(timer, &reqBuf_p, &rpcMsgSize);
  
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchTimeServiceCode,
                       CC_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCTimeEnableDiagPulseNonBlocking(ccID_t ccId,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_SwitchTime_WhatDataArray[CCTimeEnableDiagPulse_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchTimeServiceCode,
                       CC_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCTimeDisableDiagPulseNonBlocking(ccID_t ccId,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_SwitchTime_WhatDataArray[CCTimeDisableDiagPulse_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchTimeServiceCode,
                       CC_SwitchTime_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
