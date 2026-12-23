/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
 */

// Includes *******************************************************************
#include <stdlib.h>

#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccIgmp.h"
#include "../h_stock/ccIgmpCommon.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
/* Uses CC_PORT_BLOCK_TIMEOUT from port library */
// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */
// ----------------------------------------------------------------------------
/* Globals go here */

// ----------------------------------------------------------------------------
/* Static globals go here */
// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int32_t CCIgmpEnableNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCIgmpDisableNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCIgmpSetGroupTimeoutNonBlocking(
    ccID_t ccId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCIgmpSetRouterTimeoutNonBlocking(
    ccID_t ccId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCIgmpGetStatusNonBlocking(
    ccID_t ccId,
    CC_igmpStatus_t *status_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t CCIgmpEnable(void)
{
  return CCMxIgmpEnable(DEFAULT_CC_DEVICE_ID);
}

int32_t CCIgmpDisable(void)
{
  return CCMxIgmpDisable(DEFAULT_CC_DEVICE_ID);
}

int32_t CCIgmpSetGroupTimeout(uint32_t seconds)
{
  return CCMxIgmpSetGroupTimeout(DEFAULT_CC_DEVICE_ID, seconds);
}

int32_t CCIgmpSetRouterTimeout(uint32_t seconds)
{
  return CCMxIgmpSetRouterTimeout(DEFAULT_CC_DEVICE_ID, seconds);
}

int32_t CCIgmpGetStatus(CC_igmpStatus_t *status_p)
{
  return CCMxIgmpGetStatus(DEFAULT_CC_DEVICE_ID, status_p);
}

int32_t CCMxIgmpEnable(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCIgmpEnableNonBlocking(
     ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxIgmpDisable(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCIgmpDisableNonBlocking(
     ccId,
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
  } else {
    retVal = rv;
  }
  
  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxIgmpSetGroupTimeout(ccID_t ccId, uint32_t seconds)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCIgmpSetGroupTimeoutNonBlocking(
     ccId,
     seconds,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxIgmpSetRouterTimeout(ccID_t ccId, uint32_t seconds)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCIgmpSetRouterTimeoutNonBlocking(
     ccId,
     seconds,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxIgmpGetStatus(ccID_t ccId, CC_igmpStatus_t *status_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCIgmpGetStatusNonBlocking(
     ccId,
     status_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

static int32_t CCIgmpEnableNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCIgmpWhatDataArray[CC_Enable_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_IGMP_SERVICE_CODE,
                       CC_IGMP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCIgmpDisableNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCIgmpWhatDataArray[CC_Disable_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_IGMP_SERVICE_CODE,
                       CC_IGMP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCIgmpSetGroupTimeoutNonBlocking(
    ccID_t ccId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCIgmpWhatDataArray[CC_GroupTimeout_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(seconds, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_IGMP_SERVICE_CODE,
                       CC_IGMP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCIgmpSetRouterTimeoutNonBlocking(
    ccID_t ccId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCIgmpWhatDataArray[CC_RouterTimeout_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(seconds, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_IGMP_SERVICE_CODE,
                       CC_IGMP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCIgmpGetStatusNonBlocking(
    ccID_t ccId,
    CC_igmpStatus_t *status_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCIgmpWhatDataArray[CC_GetStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    
    // save pointer arg
    dataStore_p->argStore_p[0] = status_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(sizeof(CC_igmpStatus_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_IGMP_SERVICE_CODE,
                       CC_IGMP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
