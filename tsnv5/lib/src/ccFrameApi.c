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

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccSmpEthFork.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccFrameApi.h"
#include "../h_stock/ccFrameApiCommon.h"
#include "../h_stock/ccDebug.h"

#include "../h_stock/ccRouteLibrary.h"


#define CC_NUMB_PORTS (6)
#define CC_NUMB_TIMESTAMP_REGS (3)
#define CC_TRANSMIT_FRAME_DATA_SIZE (32)

typedef struct {
  CC_txCallback_tp cb_fp;
  void *cbParam_p;
}CC_txCallbackStore_t;

RPC_sem_t CC_txProtectionSem_g = NULL;

static CC_txCallbackStore_t CC_txTimestampCb_g[CC_NUMB_PORTS][CC_NUMB_TIMESTAMP_REGS] = {0};

// Static Function Prototypes *************************************************
static int32_t CCXmitFrame_non_blocking(ccID_t ccId,
                                          CC_transmitFrameData_t *txData_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p);

static void CCTxResponseCheck(int retVal,
                                int reservedWord,
                                void *responseData_p);

static int32_t CCRxSesFramesByMac_non_blocking(ccID_t ccId,
                                                 uint8_t* mac_p,
                                                 uint32_t attributeRequest,
                                                 CC_rxCallback_tp callback_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p);

static int32_t CCRxSesFramesByEtype_non_blocking(ccID_t ccId,
                                                   uint16_t ethertype,
                                                   uint16_t ethertypeMask,
                                                   uint8_t matchCount,
                                                   const CC_matchData_t *matchData_p,
                                                   uint32_t attributeRequest,
                                                   CC_rxCallback_tp callback_p,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p);

static int32_t CCRxSesFramesByEtypeOnly_non_blocking(ccID_t ccId,
                                                       uint16_t ethertype,
                                                       uint32_t attributeRequest,
                                                       CC_rxCallback_tp callback_p,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCXmitFrame(CC_transmitFrameData_t* txData_p)
{
  return CCMxXmitFrame(DEFAULT_CC_DEVICE_ID, txData_p);
}

int32_t CCRxSesFramesByMac(uint8_t* mac_p,
                             uint32_t attributeRequest,
                             CC_rxCallback_tp callback_p)
{
  return CCMxRxSesFramesByMac(DEFAULT_CC_DEVICE_ID,
                                 mac_p,
                                 attributeRequest,
                                 callback_p);
}

int32_t CCRxSesFramesByEtype(uint16_t ethertype,
                               uint16_t ethertypeMask,
                               uint8_t matchCount,
                               const CC_matchData_t *matchData_p,
                               uint32_t attributeRequest,
                               CC_rxCallback_tp callback_p)
{
  return CCMxRxSesFramesByEtype(DEFAULT_CC_DEVICE_ID,
                                   ethertype,
                                   ethertypeMask,
                                   matchCount,
                                   matchData_p,
                                   attributeRequest,
                                   callback_p);
}

int32_t CCRxSesFramesByEtypeOnly(uint16_t ethertype,
                                   uint32_t attributeRequest,
                                   CC_rxCallback_tp callback_p)
{
  return CCMxRxSesFramesByEtypeOnly(DEFAULT_CC_DEVICE_ID,
                                       ethertype,
                                       attributeRequest,
                                       callback_p);
}

int32_t CCMxXmitFrame(ccID_t ccId,
                         CC_transmitFrameData_t *txData_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;
  CC_txCallback_tp holdCallback_p = NULL;
  CC_frameAttributes_t frameAttributes = {0};

  if (((txData_p->frameType == CC_standardFrame) ||
    (txData_p->frameType == CC_lldpFrame)) &&
    (txData_p->cb_p != NULL)) {
    holdCallback_p = txData_p->cb_p;
    txData_p->cb_p = NULL;
  }

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCXmitFrame_non_blocking(ccId,
                                  txData_p,
                                  CCTxResponseCheck,
                                  sem,
                                  &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
    if (holdCallback_p != NULL)
      holdCallback_p(txData_p->cbParam_p, &frameAttributes);
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCRxStackProcessorFramesByMac(uint8_t* mac_p, CC_rxCallback_tp callback_p)
{
  int32_t rv;

  if ((mac_p == NULL) || (callback_p == NULL))
    return CC_PARAM_ERROR;

  rv = CCRouteUpdateFilterAllInterfaces(mac_p,
                                           0, // ethertype
                                           CC_PORT_filterOperationAddDstMac);
  if (rv < 0)
    return rv;

  rv = CCSmpForkRegisterMac(mac_p, 0, callback_p);
  if ((rv == SMP_FORK_ALREADY_INITIALIZED) || (rv == SMP_FORK_OK)) {
    return CC_OK;
  }
  return CC_ERROR;
}

int32_t CCRxStackProcessorFramesByEtype(uint16_t ethertype,
                                          CC_rxCallback_tp callback_p)
{
  int32_t rv;

  if (callback_p == NULL)
    return CC_PARAM_ERROR;

  rv = CCRouteUpdateFilterAllInterfaces(NULL, // mac_p
                                           ethertype,
                                           CC_PORT_filterOperationAddEtype);
  if (rv < 0)
    return rv;

  rv = CCSmpForkRegisterEthertypeOnly(ethertype, 0, callback_p);
  if ((rv == SMP_FORK_ALREADY_INITIALIZED) || (rv == SMP_FORK_OK)) {
    return CC_OK;
  }
  return CC_ERROR;
}

int32_t CCMxRxSesFramesByMac(ccID_t ccId,
                                uint8_t* mac_p,
                                uint32_t attributeRequest,
                                CC_rxCallback_tp callback_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRxSesFramesByMac_non_blocking(ccId,
                                         mac_p,
                                         attributeRequest,
                                         callback_p,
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

int32_t CCMxRxSesFramesByEtype(ccID_t ccId,
                                  uint16_t ethertype,
                                  uint16_t ethertypeMask,
                                  uint8_t matchCount,
                                  const CC_matchData_t *matchData_p,
                                  uint32_t attributeRequest,
                                  CC_rxCallback_tp callback_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRxSesFramesByEtype_non_blocking(ccId,
                                           ethertype,
                                           ethertypeMask,
                                           matchCount,
                                           matchData_p,
                                           attributeRequest,
                                           callback_p,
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

int32_t CCMxRxSesFramesByEtypeOnly(ccID_t ccId,
                                      uint16_t ethertype,
                                      uint32_t attributeRequest,
                                      CC_rxCallback_tp callback_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRxSesFramesByEtypeOnly_non_blocking(ccId,
                                               ethertype,
                                               attributeRequest,
                                               callback_p,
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

static int32_t CCXmitFrame_non_blocking(ccID_t ccId,
                                          CC_transmitFrameData_t *txData_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_FrameApi_WhatDataArray[CC_XmitFrame_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = NULL;
  uint8_t *txBuf_p = NULL;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  CC_txCallbackStore_t *addEntry_p;
  int32_t portIdx = 0;
  int32_t tsIdx = 0;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (txData_p->data_p == NULL)
    return RPC_ERROR;

  if (txData_p->byteCount > CC_L2_MAX_FRAME_LENGTH)
    return CC_PARAM_ERROR;

  reqBuf_p = CCRpcGetReqBuf();
  txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  tsIdx = txData_p->frameType - CC_timestampFrameSync;
  if ((tsIdx >= 0) && (tsIdx < CC_NUMB_TIMESTAMP_REGS)) {
    if ((txData_p->cb_p == NULL) ||
      ((uintptr_t)txData_p->cb_p == CC_REMOTE_CALLBACK)) {
      CCRpcReturnReqBuf(reqBuf_p);
      return RPC_ERROR;
    }
    else {
      for (portIdx = 0; portIdx < CC_NUMB_PORTS; portIdx++) {
        if (txData_p->ses.egressPortMap&(0x01 << portIdx)) {
          break;
        }
      }
      if (portIdx >= CC_NUMB_PORTS) {
        CCRpcReturnReqBuf(reqBuf_p);
        return RPC_ERROR;
      }

      CCPortWaitSemaphore(CC_txProtectionSem_g, CC_PORT_INFINITE_TIMEOUT);
      addEntry_p = &(CC_txTimestampCb_g[portIdx][tsIdx]);
      if (addEntry_p->cb_fp != NULL) {
        CCRpcReturnReqBuf(reqBuf_p);
        CCPortSignalSemaphore(CC_txProtectionSem_g);
        return RPC_ERROR;
      }
      addEntry_p->cb_fp = txData_p->cb_p;
      addEntry_p->cbParam_p = txData_p->cbParam_p;
      txData_p->cb_p = (CC_txCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK;
      CCPortSignalSemaphore(CC_txProtectionSem_g);
    }
  } /* frameType check */

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore

    if (txData_p->cb_p == (CC_txCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK) {
      /* using argStore_p array to hold indexes into global data array
       * for case where transmit request is rejected by the firmware
       */
      dataStore_p->argStore_p[0] = (void *)(uintptr_t)CC_REMOTE_CALLBACK;
      dataStore_p->argStore_p[1] = (void *)(intptr_t)portIdx;
      dataStore_p->argStore_p[2] = (void *)(intptr_t)tsIdx;
    }

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    if (txData_p->cb_p == (CC_txCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK) {
      CCPortWaitSemaphore(CC_txProtectionSem_g, CC_PORT_INFINITE_TIMEOUT);
      addEntry_p = &(CC_txTimestampCb_g[portIdx][tsIdx]);
      addEntry_p->cb_fp = NULL;
      addEntry_p->cbParam_p = NULL;
      CCPortSignalSemaphore(CC_txProtectionSem_g);
    }
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);

  /* CC_transmitFrameData_t */
  //fixed the size of structure due to difference in 32 and 64 bit builds.
  Put32(CC_TRANSMIT_FRAME_DATA_SIZE, &reqBuf_p, &rpcMsgSize);
  Put32(txData_p->frameType, &reqBuf_p, &rpcMsgSize);
  Put32(txData_p->pad, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(uintptr_t)txData_p->data_p, &reqBuf_p, &rpcMsgSize);
  Put32(txData_p->byteCount, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(uintptr_t)txData_p->cb_p, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(uintptr_t)txData_p->cbParam_p, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.generateFcs, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.xmitPriority, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.egressPortMap, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.transformId, &reqBuf_p, &rpcMsgSize);
  Put32(txData_p->ses.attributeRequest, &reqBuf_p, &rpcMsgSize);
  PutBv(txData_p->data_p, txData_p->byteCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frameApiServiceCode,
                       CC_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  if ((rv < 0) && (txData_p->cb_p == (CC_txCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK)) {
    CCPortWaitSemaphore(CC_txProtectionSem_g, CC_PORT_INFINITE_TIMEOUT);
    addEntry_p = &(CC_txTimestampCb_g[portIdx][tsIdx]);
    addEntry_p->cb_fp = NULL;
    addEntry_p->cbParam_p = NULL;
    CCPortSignalSemaphore(CC_txProtectionSem_g);
  }
  return rv;
}

int CCTxTimestampCallback(
    uint8_t function,
    uint16_t size,
    void *data_p)
{
  CC_txCallbackStore_t *popEntry_p;
  int32_t* i_p = (int32_t*)data_p;
  int32_t portIdx = *i_p++;
  int32_t tsIdx = *i_p++;
  CC_frameAttributes_t *attributeData_p = (CC_frameAttributes_t *)i_p;
  /* eliminate warnings for unused parameters */
  (void)size;
  (void)function;

  CCPortWaitSemaphore(CC_txProtectionSem_g, CC_PORT_INFINITE_TIMEOUT);
  popEntry_p = &(CC_txTimestampCb_g[portIdx][tsIdx]);
  if (popEntry_p->cb_fp != NULL) {
    popEntry_p->cb_fp(popEntry_p->cbParam_p, attributeData_p);
    popEntry_p->cb_fp = NULL;
    popEntry_p->cbParam_p = NULL;
  }
  CCPortSignalSemaphore(CC_txProtectionSem_g);
  return CC_OK;
}

static void CCTxResponseCheck(int retVal,
                                int reservedWord,
                                void *responseData_p)
{
  static uint32_t indexErrorCnt_g = 0;
  int32_t portIdx;
  int32_t tsIdx;
  CC_txCallbackStore_t *popEntry_p;
  RPC_responseDataDescriptor_t* dataStore_p = responseData_p;
  /* eliminate warnings for unused parameters */
  (void)reservedWord;

  if ((retVal != CC_OK) &&
    (dataStore_p->argStore_p[0] == (void *)(uintptr_t)CC_REMOTE_CALLBACK)) {
    /* transmit request failed clean out timestamp  */
    portIdx = (int32_t)(intptr_t)(dataStore_p->argStore_p[1]);
    if ((portIdx < 0) || (portIdx >= CC_NUMB_PORTS)) {
      indexErrorCnt_g++;
      return;
    }
    tsIdx = (int32_t)(intptr_t)(dataStore_p->argStore_p[2]);
    if ((tsIdx < 0) || (tsIdx >= CC_NUMB_TIMESTAMP_REGS)) {
      indexErrorCnt_g++;
      return;
    }
    CCPortWaitSemaphore(CC_txProtectionSem_g, CC_PORT_INFINITE_TIMEOUT);
    popEntry_p = &(CC_txTimestampCb_g[portIdx][tsIdx]);
    popEntry_p->cb_fp = NULL;
    popEntry_p->cbParam_p = NULL;
    CCPortSignalSemaphore(CC_txProtectionSem_g);
  }

  return;
}

static int32_t CCRxSesFramesByMac_non_blocking(ccID_t ccId,
                                                 uint8_t* mac_p,
                                                 uint32_t attributeRequest,
                                                 CC_rxCallback_tp callback_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_FrameApi_WhatDataArray[CC_RxSesFramesByMac_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (callback_p != (CC_rxCallback_tp)(uintptr_t)CC_REMOTE_FORWARD) {
    rv = CCSmpForkRegisterMac(mac_p, attributeRequest, callback_p);
    if ((rv == SMP_FORK_ALREADY_INITIALIZED) || (rv == SMP_FORK_OK)) {
      rv = CC_OK;
    }
    if (rv < 0) {
      return CC_ERROR;
    }
    callback_p = (CC_rxCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore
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
  PutMac(mac_p, &reqBuf_p, &rpcMsgSize);
  Put32(attributeRequest, &reqBuf_p, &rpcMsgSize);
  Put32((int)(intptr_t)callback_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frameApiServiceCode,
                       CC_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCRxSesFramesByEtype_non_blocking(ccID_t ccId,
                                                   uint16_t ethertype,
                                                   uint16_t ethertypeMask,
                                                   uint8_t matchCount,
                                                   const CC_matchData_t *matchData_p,
                                                   uint32_t attributeRequest,
                                                   CC_rxCallback_tp callback_p,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int i, j;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_FrameApi_WhatDataArray[CC_RxSesFramesByEtype_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint16_t totalSize = 0;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((matchCount > CC_MATCH_COUNT) && (callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (callback_p != (CC_rxCallback_tp)(uintptr_t)CC_REMOTE_FORWARD) {
    rv = CCSmpForkRegisterEthertype(ethertype,
                                   ethertypeMask,
                                   matchCount,
                                   matchData_p,
                                   attributeRequest,
                                   callback_p);
    if ((rv == SMP_FORK_ALREADY_INITIALIZED) || (rv == SMP_FORK_OK)) {
      rv = CC_OK;
    }
    if (rv < 0) {
      return CC_ERROR;
    }
    callback_p = (CC_rxCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore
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
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  Put16(ethertypeMask, &reqBuf_p, &rpcMsgSize);
  Put8(matchCount, &reqBuf_p, &rpcMsgSize);

  for (i = 0; i < matchCount; i++)
    totalSize += 16 + (2 * matchData_p[i].length); // pads included

  Put32(totalSize, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < matchCount; i++) {
    Put8(matchData_p[i].length, &reqBuf_p, &rpcMsgSize);

    Put8(0, &reqBuf_p, &rpcMsgSize);   // pad
    Put8(0, &reqBuf_p, &rpcMsgSize);   // pad
    Put8(0, &reqBuf_p, &rpcMsgSize);   // pad

    Put32(0, &reqBuf_p, &rpcMsgSize);  // placeholder for data_p pointer
    Put32(0, &reqBuf_p, &rpcMsgSize);  // placeholder for mask_p pointer

    Put16(matchData_p[i].offset, &reqBuf_p, &rpcMsgSize);

    Put8(0, &reqBuf_p, &rpcMsgSize);   // pad
    Put8(0, &reqBuf_p, &rpcMsgSize);   // pad
  }

  for (i = 0; i < matchCount; i++) {
    for (j = 0; j < matchData_p[i].length; j++)
      Put8(matchData_p[i].data_p[j], &reqBuf_p, &rpcMsgSize);
    for (j = 0; j < matchData_p[i].length; j++)
      Put8(matchData_p[i].mask_p[j], &reqBuf_p, &rpcMsgSize);
  }

  Put32(attributeRequest, &reqBuf_p, &rpcMsgSize);
  Put32((int)(intptr_t)callback_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frameApiServiceCode,
                       CC_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCRxSesFramesByEtypeOnly_non_blocking(ccID_t ccId,
                                                      uint16_t ethertype,
                                                      uint32_t attributeRequest,
                                                      CC_rxCallback_tp callback_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_FrameApi_WhatDataArray[CC_RxSesFramesByEtypeOnly_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (callback_p != (CC_rxCallback_tp)(uintptr_t)CC_REMOTE_FORWARD) {
    rv = CCSmpForkRegisterEthertypeOnly(ethertype,
                                       attributeRequest,
                                       callback_p);
    if (rv < 0) {
      return rv;
    }
    callback_p = (CC_rxCallback_tp)(uintptr_t)CC_REMOTE_CALLBACK;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore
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
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  Put32(attributeRequest, &reqBuf_p, &rpcMsgSize);
  Put32((int)(intptr_t)callback_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frameApiServiceCode,
                       CC_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


int CCRxTimestampCallback(uint8_t function, uint16_t size, void *data_p)
{
  int32_t rv;
  int32_t byteCnt = 0;
  CC_frameAttributes_t attributeData;
  uint8_t *u8_p;
  void *frameData_p;
  /* eliminate warnings for unused parameters */
  (void)size;
  (void)function;

  u8_p = (uint8_t *)data_p;
  memcpy(&byteCnt, u8_p, sizeof(int32_t));

  u8_p += sizeof(int32_t);
  memcpy(&attributeData, u8_p, sizeof(attributeData));

  u8_p += sizeof(CC_frameAttributes_t);
  frameData_p = (void *)u8_p;

  rv = CCSmpForkReceiveMessage(-1,
                              CC_PORT_ethInterface,
                              byteCnt,
                              frameData_p,
                              attributeData.port,
                              0,
                              &(attributeData.timestamp));
  return rv;
}
