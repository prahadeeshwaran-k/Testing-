/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"

#include "../h_stock/ccRpcMacros.h"

#include "../h/ccFrer.h"
#include "../h_stock/ccFrerCommon.h"
#include "../h_stock/ccDebug.h"

#include "../h_stock/ccRouteLibrary.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Configuration carries a 32-bit interface index and three length-prefixed blobs. */
_Static_assert(4 * sizeof(uint32_t) + sizeof(TSN_ieee802Dot1cbFrer_t) +
               sizeof(TSN_ieee802Dot1cbStream_t) + sizeof(TSN_ieee802Dot1cbMaskAndMatch_t)
               <= RPC_MAX_REQUEST_PARAMETER_SIZE,
               "FRER configuration exceeds RPC request buffer capacity");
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

static int32_t CCTxPortSetTxXformEntryNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int entry,
    int timeSize,
    int timeOffset,
    int timeSourceFree,
    int peerDelaySelect,
    CC_timestampOperation_t timeOperation,
    int srfIndex,
    int srfEnable,
    CC_tagOperation_t tagOperation,
    uint64_t destAddress,
    int destAddrSwapEn,
    int vlanPcp,
    int vlanDei,
    uint16_t vlanId,
    CC_dynTblVlanTagOp_t vlanOperation,
    int srcAddrReplace,
    int portIdReplace,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCTxPortGetTxXformEntryNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int entry,
    int *timeSize_p,
    int *timeOffset_p,
    int *timeSourceFree_p,
    int *peerDelaySelect_p,
    CC_timestampOperation_t *timeOperation_p,
    int *srfIndex_p,
    int *srfEnable_p,
    CC_tagOperation_t *tagOperation_p,
    uint64_t *destAddress_p,
    int *destAddrSwapEn_p,
    int *vlanPCP_p,
    int *vlanDEI_p,
    uint16_t *vlanID_p,
    CC_dynTblVlanTagOp_t *vlanOperation_p,
    int *srcAddrReplace_p,
    int *portIdReplace_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetTxTransformIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCReturnTxTransformIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetSeqGenAlgIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCReturnSeqGenAlgIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCFrerConfigureTalkerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t*maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFrerRemoveTalkerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFrerConfigureListenerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFrerRemoveListenerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFrerConfigureRelaySystemForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFrerRemoveRelaySystemForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFrerGetSequenceRecoveryStatisticsNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static void CopyFrerAndStreamStructsIntoMessage(
    bool isConfiguration,
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    uint8_t *buffer_p,
    int32_t *size_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCTxPortSetTxXformEntry(CC_mac_t mac,
  int entry,
  int timeSize,
  int timeOffset,
  int timeSourceFree,
  int peerDelaySelect,
  CC_timestampOperation_t timeOperation,
  int srfIndex,
  int srfEnable,
  CC_tagOperation_t tagOperation,
  uint64_t destAddress,
  int destAddrSwapEn,
  int vlanPcp,
  int vlanDei,
  uint16_t vlanId,
  CC_dynTblVlanTagOp_t vlanOperation,
  int srcAddrReplace,
  int portIdReplace)
{
  return CCMxTxPortSetTxXformEntry(DEFAULT_CC_DEVICE_ID,
    mac,
    entry,
    timeSize,
    timeOffset,
    timeSourceFree,
    peerDelaySelect,
    timeOperation,
    srfIndex,
    srfEnable,
    tagOperation,
    destAddress,
    destAddrSwapEn,
    vlanPcp,
    vlanDei,
    vlanId,
    vlanOperation,
    srcAddrReplace,
    portIdReplace);
}

int32_t CCTxPortGetTxXformEntry(CC_mac_t mac,
                                  int entry,
                                  int *timeSize_p,
                                  int *timeOffset_p,
                                  int *timeSourceFree_p,
                                  int *peerDelaySelect_p,
                                  CC_timestampOperation_t *timeOperation_p,
                                  int *srfIndex_p,
                                  int *srfEnable_p,
                                  CC_tagOperation_t *tagOperation_p,
                                  uint64_t *destAddress_p,
                                  int *destAddrSwapEn_p,
                                  int *vlanPCP_p,
                                  int *vlanDEI_p,
                                  uint16_t *vlanID_p,
                                  CC_dynTblVlanTagOp_t *vlanOperation_p,
                                  int *srcAddrReplace_p,
                                  int *portIdReplace_p)
{
    return CCMxTxPortGetTxXformEntry(DEFAULT_CC_DEVICE_ID,
                                        mac,
                                        entry,
                                        timeSize_p,
                                        timeOffset_p,
                                        timeSourceFree_p,
                                        peerDelaySelect_p,
                                        timeOperation_p,
                                        srfIndex_p,
                                        srfEnable_p,
                                        tagOperation_p,
                                        destAddress_p,
                                        destAddrSwapEn_p,
                                        vlanPCP_p,
                                        vlanDEI_p,
                                        vlanID_p,
                                        vlanOperation_p,
                                        srcAddrReplace_p,
                                        portIdReplace_p);
}

int32_t CCGetTxTransformIndex(uint8_t portMap)
{
  return CCMxGetTxTransformIndex(DEFAULT_CC_DEVICE_ID,
    portMap);
}


int32_t CCReturnTxTransformIndex(uint8_t idx, uint8_t portMap)
{
  return CCMxReturnTxTransformIndex(DEFAULT_CC_DEVICE_ID,
    idx,
    portMap);
}

int32_t CCGetSeqGenAlgIndex(uint8_t portMap)
{
  return CCMxGetSeqGenAlgIndex(DEFAULT_CC_DEVICE_ID, portMap);
}

int32_t CCReturnSeqGenAlgIndex(uint8_t idx, uint8_t portMap)
{
  return CCMxReturnSeqGenAlgIndex(DEFAULT_CC_DEVICE_ID, idx, portMap);
}

int32_t CCMxTxPortSetTxXformEntry(ccID_t ccId,
  CC_mac_t mac,
  int entry,
  int timeSize,
  int timeOffset,
  int timeSourceFree,
  int peerDelaySelect,
  CC_timestampOperation_t timeOperation,
  int srfIndex,
  int srfEnable,
  CC_tagOperation_t tagOperation,
  uint64_t destAddress,
  int destAddrSwapEn,
  int vlanPcp,
  int vlanDei,
  uint16_t vlanId,
  CC_dynTblVlanTagOp_t vlanOperation,
  int srcAddrReplace,
  int portIdReplace)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTxPortSetTxXformEntryNonBlocking(ccId,
    mac,
    entry,
    timeSize,
    timeOffset,
    timeSourceFree,
    peerDelaySelect,
    timeOperation,
    srfIndex,
    srfEnable,
    tagOperation,
    destAddress,
    destAddrSwapEn,
    vlanPcp,
    vlanDei,
    vlanId,
    vlanOperation,
    srcAddrReplace,
    portIdReplace,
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

int32_t CCMxTxPortGetTxXformEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     int entry,
                                     int *timeSize_p,
                                     int *timeOffset_p,
                                     int *timeSourceFree_p,
                                     int *peerDelaySelect_p,
                                     CC_timestampOperation_t *timeOperation_p,
                                     int *srfIndex_p,
                                     int *srfEnable_p,
                                     CC_tagOperation_t *tagOperation_p,
                                     uint64_t *destAddress_p,
                                     int *destAddrSwapEn_p,
                                     int *vlanPCP_p,
                                     int *vlanDEI_p,
                                     uint16_t *vlanID_p,
                                     CC_dynTblVlanTagOp_t *vlanOperation_p,
                                     int *srcAddrReplace_p,
                                     int *portIdReplace_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTxPortGetTxXformEntryNonBlocking(ccId,
                                              mac,
                                              entry,
                                              timeSize_p,
                                              timeOffset_p,
                                              timeSourceFree_p,
                                              peerDelaySelect_p,
                                              timeOperation_p,
                                              srfIndex_p,
                                              srfEnable_p,
                                              tagOperation_p,
                                              destAddress_p,
                                              destAddrSwapEn_p,
                                              vlanPCP_p,
                                              vlanDEI_p,
                                              vlanID_p,
                                              vlanOperation_p,
                                              srcAddrReplace_p,
                                              portIdReplace_p,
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


int32_t CCMxGetTxTransformIndex(ccID_t ccId,
  uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetTxTransformIndexNonBlocking(ccId,
    portMap,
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

int32_t CCMxReturnTxTransformIndex(ccID_t ccId, uint8_t idx, uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReturnTxTransformIndexNonBlocking(ccId,
    idx,
    portMap,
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

int32_t CCMxGetSeqGenAlgIndex(ccID_t ccId, uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetSeqGenAlgIndexNonBlocking(ccId,
                                          portMap,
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

int32_t CCMxReturnSeqGenAlgIndex(ccID_t ccId, uint8_t idx, uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReturnSeqGenAlgIndexNonBlocking(ccId,
                                             idx,
                                             portMap,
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
// Static Functions ***********************************************************

static int32_t CCTxPortSetTxXformEntryNonBlocking(ccID_t ccId,
  CC_mac_t mac,
  int entry,
  int timeSize,
  int timeOffset,
  int timeSourceFree,
  int peerDelaySelect,
  CC_timestampOperation_t timeOperation,
  int srfIndex,
  int srfEnable,
  CC_tagOperation_t tagOperation,
  uint64_t destAddress,
  int destAddrSwapEn,
  int vlanPcp,
  int vlanDei,
  uint16_t vlanId,
  CC_dynTblVlanTagOp_t vlanOperation,
  int srcAddrReplace,
  int portIdReplace,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_TxPortSetTxXformEntry_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
    &reqBuf_p,
    &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(entry, &reqBuf_p, &rpcMsgSize);
  Put32(timeSize, &reqBuf_p, &rpcMsgSize);
  Put32(timeOffset, &reqBuf_p, &rpcMsgSize);
  Put32(timeSourceFree, &reqBuf_p, &rpcMsgSize);
  Put32(peerDelaySelect, &reqBuf_p, &rpcMsgSize);
  Put32(timeOperation, &reqBuf_p, &rpcMsgSize);
  Put32(srfIndex, &reqBuf_p, &rpcMsgSize);
  Put32(srfEnable, &reqBuf_p, &rpcMsgSize);
  Put32(tagOperation, &reqBuf_p, &rpcMsgSize);
  Put64(destAddress, &reqBuf_p, &rpcMsgSize);
  Put32(destAddrSwapEn, &reqBuf_p, &rpcMsgSize);
  Put32(vlanPcp, &reqBuf_p, &rpcMsgSize);
  Put32(vlanDei, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put32(vlanOperation, &reqBuf_p, &rpcMsgSize);
  Put32(srcAddrReplace, &reqBuf_p, &rpcMsgSize);
  Put32(portIdReplace, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_frerServiceCode,
    CC_Frer_TargetID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

static int32_t CCTxPortGetTxXformEntryNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int entry,
    int *timeSize_p,
    int *timeOffset_p,
    int *timeSourceFree_p,
    int *peerDelaySelect_p,
    CC_timestampOperation_t *timeOperation_p,
    int *srfIndex_p,
    int *srfEnable_p,
    CC_tagOperation_t *tagOperation_p,
    uint64_t *destAddress_p,
    int *destAddrSwapEn_p,
    int *vlanPCP_p,
    int *vlanDEI_p,
    uint16_t *vlanID_p,
    CC_dynTblVlanTagOp_t *vlanOperation_p,
    int *srcAddrReplace_p,
    int *portIdReplace_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
      &CC_Frer_WhatDataArray[CC_TxPortGetTxXformEntry_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    // save each pointer arg:
    dataStore_p->argStore_p[0] = (void *)timeSize_p;
    dataStore_p->argStore_p[1] = (void *)timeOffset_p;
    dataStore_p->argStore_p[2] = (void *)timeSourceFree_p;
    dataStore_p->argStore_p[3] = (void *)peerDelaySelect_p;
    dataStore_p->argStore_p[4] = (void *)timeOperation_p;
    dataStore_p->argStore_p[5] = (void *)srfIndex_p;
    dataStore_p->argStore_p[6] = (void *)srfEnable_p;
    dataStore_p->argStore_p[7] = (void *)tagOperation_p;
    dataStore_p->argStore_p[8] = (void *)destAddress_p;
    dataStore_p->argStore_p[9] = (void *)destAddrSwapEn_p;
    dataStore_p->argStore_p[10] = (void *)vlanPCP_p;
    dataStore_p->argStore_p[11] = (void *)vlanDEI_p;
    dataStore_p->argStore_p[12] = (void *)vlanID_p;
    dataStore_p->argStore_p[13] = (void *)vlanOperation_p;
    dataStore_p->argStore_p[14] = (void *)srcAddrReplace_p;
    dataStore_p->argStore_p[15] = (void *)portIdReplace_p;
    dataStore_p->numArgs = 16;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(entry, &reqBuf_p, &rpcMsgSize);

  // send request message
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetTxTransformIndexNonBlocking(ccID_t ccId,
  uint8_t portMap,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_GetTxTransformIndex_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
    &reqBuf_p,
    &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_frerServiceCode,
    CC_Frer_TargetID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

static int32_t CCReturnTxTransformIndexNonBlocking(ccID_t ccId,
  uint8_t idx,
  uint8_t portMap,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_ReturnTxTransformIndex_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
    &reqBuf_p,
    &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_frerServiceCode,
    CC_Frer_TargetID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

static int32_t CCGetSeqGenAlgIndexNonBlocking(ccID_t ccId,
                                                  uint8_t portMap,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_GetSeqGenAlgIndex_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCReturnSeqGenAlgIndexNonBlocking(ccID_t ccId,
                                                     uint8_t idx,
                                                     uint8_t portMap,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_ReturnSeqGenAlgIndex_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
* Configure a proxy for an FRER unaware talker for a stream
*/
int32_t CCFrerConfigureTalkerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t*maskAndMatchParameters_p) {
  return CCMxFrerConfigureTalkerProxyForStream(DEFAULT_CC_DEVICE_ID,
                                                  frerParameters_p,
                                                  streamParameters_p,
                                                  maskAndMatchParameters_p);
}

/**
* Remove a proxy for an FRER unaware talker for a stream
*/
int32_t CCFrerRemoveTalkerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p) {
  return CCMxFrerRemoveTalkerProxyForStream(DEFAULT_CC_DEVICE_ID,
                                               frerParameters_p,
                                               streamParameters_p);
}

/**
* Configure a proxy for an FRER unaware listener for a stream
*/
int32_t CCFrerConfigureListenerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p) {
  return CCMxFrerConfigureListenerProxyForStream(DEFAULT_CC_DEVICE_ID,
                                                    frerParameters_p,
                                                    streamParameters_p,
                                                    maskAndMatchParameters_p);
}

/**
* Remove a proxy for an FRER unaware listener for a stream
*/
int32_t CCFrerRemoveListenerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p) {
  return CCMxFrerRemoveListenerProxyForStream(DEFAULT_CC_DEVICE_ID,
                                                 frerParameters_p,
                                                 streamParameters_p);
}

/**
* Configure a relay system for a stream
*/
int32_t CCFrerConfigureRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p) {
  return CCMxFrerConfigureRelaySystemForStream(DEFAULT_CC_DEVICE_ID,
                                                  frerParameters_p,
                                                  streamParameters_p,
                                                  maskAndMatchParameters_p);
}

/**
* Remove a relay system for a stream
*/
int32_t CCFrerRemoveRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p) {
  return CCMxFrerRemoveRelaySystemForStream(DEFAULT_CC_DEVICE_ID,
                                               frerParameters_p,
                                               streamParameters_p);
}

/**
* Get FRER sequence recovery statistics for a port per stream
*/
int32_t CCFrerGetSequenceRecoveryStatistics(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p) {
  return CCMxFrerGetSequenceRecoveryStatistics(DEFAULT_CC_DEVICE_ID,
                                                  frerParameters_p);
}

// Multi-SES function versions

/**
* Configure a proxy for an FRER unaware talker for a stream
*/
int32_t CCMxFrerConfigureTalkerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t*maskAndMatchParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerConfigureTalkerProxyForStreamNonBlocking(ccId,
                                                          frerParameters_p,
                                                          streamParameters_p,
                                                          maskAndMatchParameters_p,
                                                          NULL,
                                                          sem,
                                                          &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv != CC_PORT_OK) {
      CCRpcCancelPendingResponse(sem);
      retVal = rv;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
* Remove a proxy for an FRER unaware talker for a stream
*/
int32_t CCMxFrerRemoveTalkerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerRemoveTalkerProxyForStreamNonBlocking(ccId,
                                                       frerParameters_p,
                                                       streamParameters_p,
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
* Configure a proxy for an FRER unaware listener for a stream
*/
int32_t CCMxFrerConfigureListenerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerConfigureListenerProxyForStreamNonBlocking(ccId,
                                                            frerParameters_p,
                                                            streamParameters_p,
                                                            maskAndMatchParameters_p,
                                                            NULL,
                                                            sem,
                                                            &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv != CC_PORT_OK) {
      CCRpcCancelPendingResponse(sem);
      retVal = rv;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
* Remove a proxy for an FRER unaware listener for a stream
*/
int32_t CCMxFrerRemoveListenerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerRemoveListenerProxyForStreamNonBlocking(ccId,
                                                         frerParameters_p,
                                                         streamParameters_p,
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
* Configure a relay system for a stream
*/
int32_t CCMxFrerConfigureRelaySystemForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerConfigureRelaySystemForStreamNonBlocking(ccId,
                                                          frerParameters_p,
                                                          streamParameters_p,
                                                          maskAndMatchParameters_p,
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
* Remove a relay system for a stream
*/
int32_t CCMxFrerRemoveRelaySystemForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerRemoveRelaySystemForStreamNonBlocking(ccId,
                                                       frerParameters_p,
                                                       streamParameters_p,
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
* Get FRER sequence recovery statistics for a port per stream
*/
int32_t CCMxFrerGetSequenceRecoveryStatistics(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  if (frerParameters_p == NULL)
    return CC_PORT_INVALID_PARAM;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFrerGetSequenceRecoveryStatisticsNonBlocking(ccId,
                                                          frerParameters_p,
                                                          NULL,
                                                          sem,
                                                          &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv != CC_PORT_OK) {
      CCRpcCancelPendingResponse(sem);
      retVal = rv;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  /* v5 returns the request structure with two counter groups populated.
   * The port and hardware table indexes are single bytes. */
  if (retVal == CC_PORT_OK) {
    frerParameters_p->TSN_perPortCounters.rxPassedPkts =
        _SWAP64(frerParameters_p->TSN_perPortCounters.rxPassedPkts);
    frerParameters_p->TSN_perPortCounters.rxDiscardedPkts =
        _SWAP64(frerParameters_p->TSN_perPortCounters.rxDiscardedPkts);
    frerParameters_p->TSN_perPortCounters.encodeErroredPkts =
        _SWAP64(frerParameters_p->TSN_perPortCounters.encodeErroredPkts);
    frerParameters_p->TSN_perPortPerStreamCounters.handle =
        _SWAP32(frerParameters_p->TSN_perPortPerStreamCounters.handle);
    frerParameters_p->TSN_perPortPerStreamCounters.generationReset =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.generationReset);
    frerParameters_p->TSN_perPortPerStreamCounters.rxOutOfOrderPkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxOutOfOrderPkts);
    frerParameters_p->TSN_perPortPerStreamCounters.rxRoguePkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxRoguePkts);
    frerParameters_p->TSN_perPortPerStreamCounters.rxPassedPkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxPassedPkts);
    frerParameters_p->TSN_perPortPerStreamCounters.rxDiscardedPkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxDiscardedPkts);
    frerParameters_p->TSN_perPortPerStreamCounters.rxLostPkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxLostPkts);
    frerParameters_p->TSN_perPortPerStreamCounters.rxTaglessPkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxTaglessPkts);
    frerParameters_p->TSN_perPortPerStreamCounters.rxResets =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxResets);
    frerParameters_p->TSN_perPortPerStreamCounters.rxLatentErrorResets =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.rxLatentErrorResets);
    frerParameters_p->TSN_perPortPerStreamCounters.encodeErroredPkts =
        _SWAP64(frerParameters_p->TSN_perPortPerStreamCounters.encodeErroredPkts);
  }
  return retVal;
}

// Static Functions ***********************************************************

static int32_t CCFrerConfigureTalkerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_ConfigureTalkerProxyForStream_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->argStore_p[1] = streamParameters_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  CopyFrerAndStreamStructsIntoMessage(true,
                                      ccId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      maskAndMatchParameters_p,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCFrerRemoveTalkerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_RemoveTalkerProxyForStream_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->argStore_p[1] = streamParameters_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  CopyFrerAndStreamStructsIntoMessage(false,
                                      ccId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      NULL,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCFrerConfigureListenerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_ConfigureListenerProxyForStream_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->argStore_p[1] = streamParameters_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  CopyFrerAndStreamStructsIntoMessage(true,
                                      ccId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      maskAndMatchParameters_p,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCFrerRemoveListenerProxyForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_RemoveListenerProxyForStream_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->argStore_p[1] = streamParameters_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  CopyFrerAndStreamStructsIntoMessage(false,
                                      ccId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      NULL,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCFrerConfigureRelaySystemForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_ConfigureRelaySystemForStream_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->argStore_p[1] = streamParameters_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  CopyFrerAndStreamStructsIntoMessage(true,
                                      ccId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      maskAndMatchParameters_p,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCFrerRemoveRelaySystemForStreamNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_RemoveRelaySystemForStream_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->argStore_p[1] = streamParameters_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  CopyFrerAndStreamStructsIntoMessage(false,
                                      ccId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      NULL,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCFrerGetSequenceRecoveryStatisticsNonBlocking(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Frer_WhatDataArray[CC_GetSequenceRecoveryStatistics_TargetOP];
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
    dataStore_p->argStore_p[0] = frerParameters_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
                                                 &reqBuf_p,
                                                 &rpcMsgSize);
  PutBv((void *)frerParameters_p, sizeof(TSN_ieee802Dot1cbFrer_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_frerServiceCode,
                       CC_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static void CopyFrerAndStreamStructsIntoMessage(
    bool isConfiguration,
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    uint8_t *buffer_p,
    int32_t *size_p)
{
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &buffer_p,
        size_p);
  PutBv((void *)frerParameters_p, sizeof(TSN_ieee802Dot1cbFrer_t), &buffer_p, size_p);
  PutBv((void *)streamParameters_p, sizeof(TSN_ieee802Dot1cbStream_t), &buffer_p, size_p);
  if (isConfiguration) {
    PutBv((void *)maskAndMatchParameters_p, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t), &buffer_p, size_p);
  }
}
