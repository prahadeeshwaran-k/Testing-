/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom and
* its licensors.
*/

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>

#include "../h/ccPortApi.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"

#include "../h/ccEvent.h"
#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccSmpEthFork.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"	
#include "../h_stock/ccRouteLibrary.h"
#include "../h_stock/ccDebug.h"
#include "../h/ccSendList.h"
#include "../h_stock/ccSendListCommon.h"

#define CC_MAC_SIZE       (6)

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

// ----------------------------------------------------------------------------
/* Enumerations go here*/

// ----------------------------------------------------------------------------

// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here*/
// ----------------------------------------------------------------------------
/* Globals go here*/
// ----------------------------------------------------------------------------
/* Static globals go here*/
// End Global Variables *******************************************************

// Static Function Prototypes *************************************************
static int32_t CCSendListCreateNonBlocking(
    ccID_t ccId,
    int32_t sublistCount,
    uint32_t repeatPeriod_ns,
    int32_t lpbkPort,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSublistCreateNonBlocking(
    ccID_t ccId,
    int32_t sublistIdx,
    int32_t listLength,
    uint32_t startOffset_ns,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCRegisterFrameNonBlocking(
    ccID_t ccId,
    int32_t* frameID_p,
    int32_t frameSize,
    int32_t generateFCS,
    int32_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCAddFrameToSublistNonBlocking(
    ccID_t ccId,
    int32_t frameID,
    int32_t sublist,
    int32_t sublistIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSendListStartNonBlocking(
    ccID_t ccId,
    uint32_t startTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCUpdateRegisteredFrameNonBlocking(
    ccID_t ccId,
    int32_t frameID,
    int32_t frameEnable,
    int32_t frameSize,
    uint8_t *frameData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCStopRegisteredFrameNonBlocking(
    ccID_t ccId,
    int32_t frameID,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCSendListCreate(int32_t sublistCount,
                           uint32_t repeatPeriod_ns,
                           int32_t lpbkPort)
{
  return CCMxSendListCreate(DEFAULT_CC_DEVICE_ID,
                               sublistCount,
                               repeatPeriod_ns,
                               lpbkPort);
}

int32_t CCSublistCreate(int32_t sublistIdx,
                          int32_t listLength,
                          uint32_t startOffset_ns)
{
  return CCMxSublistCreate(DEFAULT_CC_DEVICE_ID,
                              sublistIdx,
                              listLength,
                              startOffset_ns);
}

int32_t CCRegisterFrame(int32_t* frameID_p,
                          int32_t frameSize,
                          int32_t generateFCS,
                          int32_t xmitPriority)
{
  return CCMxRegisterFrame(DEFAULT_CC_DEVICE_ID,
                              frameID_p,
                              frameSize,
                              generateFCS,
                              xmitPriority);
}

int32_t CCAddFrameToSublist(int32_t frameID,
                              int32_t sublist,
                              int32_t sublistIndex)
{
  return CCMxAddFrameToSublist(DEFAULT_CC_DEVICE_ID,
                                  frameID,
                                  sublist,
                                  sublistIndex);
}

int32_t CCSendListStart(uint32_t startTime)
{
  return CCMxSendListStart(DEFAULT_CC_DEVICE_ID, startTime);
}

int32_t CCUpdateRegisteredFrame(int32_t frameID,
                                  int32_t frameEnable,
                                  int32_t frameSize,
                                  uint8_t *frameData_p)
{
  return CCMxUpdateRegisteredFrame(DEFAULT_CC_DEVICE_ID,
                                      frameID,
                                      frameEnable,
                                      frameSize,
                                      frameData_p);
}

int32_t CCStopRegisteredFrame(int32_t frameID)
{
  return CCMxStopRegisteredFrame(DEFAULT_CC_DEVICE_ID, frameID);
}

int32_t CCMxSendListCreate(ccID_t ccId,
                              int32_t sublistCount,
                              uint32_t repeatPeriod_ns,
                              int32_t lpbkPort)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSendListCreateNonBlocking(ccId,
                                       sublistCount,
                                       repeatPeriod_ns,
                                       lpbkPort,
                                       NULL,
                                       sem,
                                       &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxSublistCreate(ccID_t ccId,
                             int32_t sublistIdx,
                             int32_t listLength,
                             uint32_t startOffset_ns)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSublistCreateNonBlocking(ccId,
                                      sublistIdx,
                                      listLength,
                                      startOffset_ns,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxRegisterFrame(ccID_t ccId,
                             int32_t* frameID_p,
                             int32_t frameSize,
                             int32_t generateFCS,
                             int32_t xmitPriority)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRegisterFrameNonBlocking(ccId,
                                      frameID_p,
                                      frameSize,
                                      generateFCS,
                                      xmitPriority,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxAddFrameToSublist(ccID_t ccId,
                                 int32_t frameID,
                                 int32_t sublist,
                                 int32_t sublistIndex)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddFrameToSublistNonBlocking(ccId,
                                          frameID,
                                          sublist,
                                          sublistIndex,
                                          NULL,
                                          sem,
                                          &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxSendListStart(ccID_t ccId, uint32_t startTime)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSendListStartNonBlocking(ccId,
                                      startTime,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxUpdateRegisteredFrame(ccID_t ccId,
                                     int32_t frameID,
                                     int32_t frameEnable,
                                     int32_t frameSize,
                                     uint8_t *frameData_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCUpdateRegisteredFrameNonBlocking(ccId,
                                              frameID,
                                              frameEnable,
                                              frameSize,
                                              frameData_p,
                                              NULL,
                                              sem,
                                              &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxStopRegisteredFrame(ccID_t ccId, int32_t frameID)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCStopRegisteredFrameNonBlocking(ccId,
                                            frameID,
                                            NULL,
                                            sem,
                                            &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

// End Functions **************************************************************

// Static Functions ***********************************************************

/**
*
*/
static int32_t CCSendListCreateNonBlocking(
    ccID_t ccId,
    int32_t sublistCount,
    uint32_t repeatPeriod_ns,
    int32_t lpbkPort,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_SendListCreate_TargetOP];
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

    // save each pointer arg:
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(sublistCount, &reqBuf_p, &rpcMsgSize);
  Put32(repeatPeriod_ns, &reqBuf_p, &rpcMsgSize);
  Put32(lpbkPort, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSublistCreateNonBlocking(
    ccID_t ccId,
    int32_t sublistIdx,
    int32_t listLength,
    uint32_t startOffset_ns,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_SublistCreate_TargetOP];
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

    // save each pointer arg:
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(sublistIdx, &reqBuf_p, &rpcMsgSize);
  Put32(listLength, &reqBuf_p, &rpcMsgSize);
  Put32(startOffset_ns, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCRegisterFrameNonBlocking(
    ccID_t ccId,
    int32_t* frameID_p,
    int32_t frameSize,
    int32_t generateFCS,
    int32_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_RegisterFrame_TargetOP];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = (void*)frameID_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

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
  Put32(frameSize, &reqBuf_p, &rpcMsgSize);
  Put32(generateFCS, &reqBuf_p, &rpcMsgSize);
  Put32(xmitPriority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCAddFrameToSublistNonBlocking(
    ccID_t ccId,
    int32_t frameID,
    int32_t sublist,
    int32_t sublistIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_AddFrameToSublist_TargetOP];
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

    // save each pointer arg:
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(frameID, &reqBuf_p, &rpcMsgSize);
  Put32(sublist, &reqBuf_p, &rpcMsgSize);
  Put32(sublistIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSendListStartNonBlocking(
    ccID_t ccId,
    uint32_t startTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_SendListStart_TargetOP];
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

    // save each pointer arg:
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(startTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCUpdateRegisteredFrameNonBlocking(
    ccID_t ccId,
    int32_t frameID,
    int32_t frameEnable,
    int32_t frameSize,
    uint8_t *frameData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_UpdateRegisteredFrame_TargetOP];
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

    // save each pointer arg:
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(frameID, &reqBuf_p, &rpcMsgSize);
  Put32(frameEnable, &reqBuf_p, &rpcMsgSize);
  Put32(frameSize, &reqBuf_p, &rpcMsgSize);
  PutBv(frameData_p, frameSize, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

static int32_t CCStopRegisteredFrameNonBlocking(
    ccID_t ccId,
    int32_t frameID,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCSendListWhatDataArray[CC_StopRegisteredFrame_TargetOP];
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

    // save each pointer arg:
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(frameID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SEND_LIST_SERVICE_CODE,
    CC_SEND_LIST_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
