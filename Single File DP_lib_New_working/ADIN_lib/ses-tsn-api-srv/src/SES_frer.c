/*
* Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc.
* and its licensors.
*/

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"

#include "RPC_macros.h"

#include "SES_frer.h"
#include "SES_frer_common.h"
#include "SES_debug.h"

#include "SES_ROUTE_library.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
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

static int32_t SES_TxPortSetTxXformEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t entry,
    uint32_t timeSize,
    uint32_t timeOffset,
    uint32_t timeSourceFree,
    uint32_t peerDelaySelect,
    SES_timestampOperation_t timeOperation,
    uint32_t srfIndex,
    uint32_t srfEnable,
    SES_tagOperation_t tagOperation,
    uint64_t macAddress,
    uint32_t macAddrSwapEn,
    int vlanPcp,
    int vlanDei,
    uint16_t vlanId,
    SES_dynTblVlanTagOp_t vlanOperation,
    uint32_t srcAddrReplace,
    int portIdReplace,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_TxPortGetTxXformEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int entry,
    uint32_t *timeSize_p,
    uint32_t *timeOffset_p,
    uint32_t *timeSourceFree_p,
    uint32_t *peerDelaySelect_p,
    SES_timestampOperation_t *timeOperation_p,
    uint32_t *srfIndex_p,
    uint32_t *srfEnable_p,
    SES_tagOperation_t *tagOperation_p,
    uint64_t *macAddress_p,
    uint32_t *macAddrSwapEn_p,
    int *vlanPCP_p,
    int *vlanDEI_p,
    uint16_t *vlanID_p,
    SES_dynTblVlanTagOp_t *vlanOperation_p,
    uint32_t *srcAddrReplace_p,
    int *portIdReplace_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetTxTransformIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_ReturnTxTransformIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetSeqGenAlgIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_ReturnSeqGenAlgIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_FrerConfigureTalkerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t*maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FrerRemoveTalkerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FrerConfigureListenerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FrerRemoveListenerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FrerConfigureRelaySystemForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FrerRemoveRelaySystemForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FrerGetSequenceRecoveryStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t port,
    uint16_t requestNumIndexes,
    uint8_t *requestSrfIndexes_p,
    void *statisticsResponse_p,
    bool extendedStatistics,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static void CopyFrerAndStreamStructsIntoMessage(
    bool isConfiguration,
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    uint8_t *buffer_p,
    int32_t *size_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_TxPortSetTxXformEntry(SES_mac_t mac,
  uint32_t entry,
  uint32_t timeSize,
  uint32_t timeOffset,
  uint32_t timeSourceFree,
  uint32_t peerDelaySelect,
  SES_timestampOperation_t timeOperation,
  uint32_t srfIndex,
  uint32_t srfEnable,
  SES_tagOperation_t tagOperation,
  uint64_t macAddress,
  uint32_t macAddrSwapEn,
  int vlanPcp,
  int vlanDei,
  uint16_t vlanId,
  SES_dynTblVlanTagOp_t vlanOperation,
  uint32_t srcAddrReplace,
  int portIdReplace)
{
  return SES_MX_TxPortSetTxXformEntry(DEFAULT_SES_DEVICE_ID,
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
    macAddress,
    macAddrSwapEn,
    vlanPcp,
    vlanDei,
    vlanId,
    vlanOperation,
    srcAddrReplace,
    portIdReplace);
}

int32_t SES_TxPortGetTxXformEntry(SES_mac_t mac,
                                  int entry,
                                  uint32_t *timeSize_p,
                                  uint32_t *timeOffset_p,
                                  uint32_t *timeSourceFree_p,
                                  uint32_t *peerDelaySelect_p,
                                  SES_timestampOperation_t *timeOperation_p,
                                  uint32_t *srfIndex_p,
                                  uint32_t *srfEnable_p,
                                  SES_tagOperation_t *tagOperation_p,
                                  uint64_t *macAddress_p,
                                  uint32_t *macAddrSwapEn_p,
                                  int *vlanPCP_p,
                                  int *vlanDEI_p,
                                  uint16_t *vlanID_p,
                                  SES_dynTblVlanTagOp_t *vlanOperation_p,
                                  uint32_t *srcAddrReplace_p,
                                  int *portIdReplace_p)
{
    return SES_MX_TxPortGetTxXformEntry(DEFAULT_SES_DEVICE_ID,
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
                                        macAddress_p,
                                        macAddrSwapEn_p,
                                        vlanPCP_p,
                                        vlanDEI_p,
                                        vlanID_p,
                                        vlanOperation_p,
                                        srcAddrReplace_p,
                                        portIdReplace_p);
}

int32_t SES_GetTxTransformIndex(uint8_t portMap)
{
  return SES_MX_GetTxTransformIndex(DEFAULT_SES_DEVICE_ID,
    portMap);
}


int32_t SES_ReturnTxTransformIndex(uint8_t idx, uint8_t portMap)
{
  return SES_MX_ReturnTxTransformIndex(DEFAULT_SES_DEVICE_ID,
    idx,
    portMap);
}

int32_t SES_GetSeqGenAlgIndex(uint8_t portMap)
{
  return SES_MX_GetSeqGenAlgIndex(DEFAULT_SES_DEVICE_ID, portMap);
}

int32_t SES_ReturnSeqGenAlgIndex(uint8_t idx, uint8_t portMap)
{
  return SES_MX_ReturnSeqGenAlgIndex(DEFAULT_SES_DEVICE_ID, idx, portMap);
}

int32_t SES_MX_TxPortSetTxXformEntry(sesID_t sesId,
  SES_mac_t mac,
  uint32_t entry,
  uint32_t timeSize,
  uint32_t timeOffset,
  uint32_t timeSourceFree,
  uint32_t peerDelaySelect,
  SES_timestampOperation_t timeOperation,
  uint32_t srfIndex,
  uint32_t srfEnable,
  SES_tagOperation_t tagOperation,
  uint64_t macAddress,
  uint32_t macAddrSwapEn,
  int vlanPcp,
  int vlanDei,
  uint16_t vlanId,
  SES_dynTblVlanTagOp_t vlanOperation,
  uint32_t srcAddrReplace,
  int portIdReplace)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TxPortSetTxXformEntry_non_blocking(sesId,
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
    macAddress,
    macAddrSwapEn,
    vlanPcp,
    vlanDei,
    vlanId,
    vlanOperation,
    srcAddrReplace,
    portIdReplace,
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

int32_t SES_MX_TxPortGetTxXformEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     int entry,
                                     uint32_t *timeSize_p,
                                     uint32_t *timeOffset_p,
                                     uint32_t *timeSourceFree_p,
                                     uint32_t *peerDelaySelect_p,
                                     SES_timestampOperation_t *timeOperation_p,
                                     uint32_t *srfIndex_p,
                                     uint32_t *srfEnable_p,
                                     SES_tagOperation_t *tagOperation_p,
                                     uint64_t *macAddress_p,
                                     uint32_t *macAddrSwapEn_p,
                                     int *vlanPCP_p,
                                     int *vlanDEI_p,
                                     uint16_t *vlanID_p,
                                     SES_dynTblVlanTagOp_t *vlanOperation_p,
                                     uint32_t *srcAddrReplace_p,
                                     int *portIdReplace_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TxPortGetTxXformEntry_non_blocking(sesId,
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
                                              macAddress_p,
                                              macAddrSwapEn_p,
                                              vlanPCP_p,
                                              vlanDEI_p,
                                              vlanID_p,
                                              vlanOperation_p,
                                              srcAddrReplace_p,
                                              portIdReplace_p,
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


int32_t SES_MX_GetTxTransformIndex(sesID_t sesId,
  uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetTxTransformIndex_non_blocking(sesId,
    portMap,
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

int32_t SES_MX_ReturnTxTransformIndex(sesID_t sesId, uint8_t idx, uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReturnTxTransformIndex_non_blocking(sesId,
    idx,
    portMap,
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

int32_t SES_MX_GetSeqGenAlgIndex(sesID_t sesId, uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetSeqGenAlgIndex_non_blocking(sesId,
                                          portMap,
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

int32_t SES_MX_ReturnSeqGenAlgIndex(sesID_t sesId, uint8_t idx, uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReturnSeqGenAlgIndex_non_blocking(sesId,
                                             idx,
                                             portMap,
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
// Static Functions ***********************************************************

static int32_t SES_TxPortSetTxXformEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t entry,
    uint32_t timeSize,
    uint32_t timeOffset,
    uint32_t timeSourceFree,
    uint32_t peerDelaySelect,
    SES_timestampOperation_t timeOperation,
    uint32_t srfIndex,
    uint32_t srfEnable,
    SES_tagOperation_t tagOperation,
    uint64_t macAddress,
    uint32_t macAddrSwapEn,
    int vlanPcp,
    int vlanDei,
    uint16_t vlanId,
    SES_dynTblVlanTagOp_t vlanOperation,
    uint32_t srcAddrReplace,
    int portIdReplace,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_TxPortSetTxXformEntry_TargetOP_1];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(entry, &reqBuf_p, &rpcMsgSize);
  Put32(timeSize, &reqBuf_p, &rpcMsgSize);
  Put32(timeOffset, &reqBuf_p, &rpcMsgSize);
  Put32(timeSourceFree, &reqBuf_p, &rpcMsgSize);
  Put32(peerDelaySelect, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)timeOperation, &reqBuf_p, &rpcMsgSize);
  Put32(srfIndex, &reqBuf_p, &rpcMsgSize);
  Put32(srfEnable, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)tagOperation, &reqBuf_p, &rpcMsgSize);
  Put64(macAddress, &reqBuf_p, &rpcMsgSize);
  Put32(macAddrSwapEn, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)vlanPcp, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)vlanDei, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)vlanOperation, &reqBuf_p, &rpcMsgSize);
  Put32(srcAddrReplace, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)portIdReplace, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_TxPortGetTxXformEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int entry,
    uint32_t *timeSize_p,
    uint32_t *timeOffset_p,
    uint32_t *timeSourceFree_p,
    uint32_t *peerDelaySelect_p,
    SES_timestampOperation_t *timeOperation_p,
    uint32_t *srfIndex_p,
    uint32_t *srfEnable_p,
    SES_tagOperation_t *tagOperation_p,
    uint64_t *macAddress_p,
    uint32_t *macAddrSwapEn_p,
    int *vlanPCP_p,
    int *vlanDEI_p,
    uint16_t *vlanID_p,
    SES_dynTblVlanTagOp_t *vlanOperation_p,
    uint32_t *srcAddrReplace_p,
    int *portIdReplace_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
      &SES_Frer_WhatDataArray[SES_TxPortGetTxXformEntry_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = (void *)timeSize_p;
  dataStore_p->argStore_p[1] = (void *)timeOffset_p;
  dataStore_p->argStore_p[2] = (void *)timeSourceFree_p;
  dataStore_p->argStore_p[3] = (void *)peerDelaySelect_p;
  dataStore_p->argStore_p[4] = (void *)timeOperation_p;
  dataStore_p->argStore_p[5] = (void *)srfIndex_p;
  dataStore_p->argStore_p[6] = (void *)srfEnable_p;
  dataStore_p->argStore_p[7] = (void *)tagOperation_p;
  dataStore_p->argStore_p[8] = (void *)macAddress_p;
  dataStore_p->argStore_p[9] = (void *)macAddrSwapEn_p;
  dataStore_p->argStore_p[10] = (void *)vlanPCP_p;
  dataStore_p->argStore_p[11] = (void *)vlanDEI_p;
  dataStore_p->argStore_p[12] = (void *)vlanID_p;
  dataStore_p->argStore_p[13] = (void *)vlanOperation_p;
  dataStore_p->argStore_p[14] = (void *)srcAddrReplace_p;
  dataStore_p->argStore_p[15] = (void *)portIdReplace_p;
  dataStore_p->numArgs = 16;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);
  if (rv != RPC_OK) {
    return rv;
  }

  // put args into message
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)entry, &reqBuf_p, &rpcMsgSize);

  // send request message
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetTxTransformIndex_non_blocking(sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_GetTxTransformIndex_TargetOP_1];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_ReturnTxTransformIndex_non_blocking(sesID_t sesId,
  uint8_t idx,
  uint8_t portMap,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_ReturnTxTransformIndex_TargetOP_1];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
    &reqBuf_p,
    &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetSeqGenAlgIndex_non_blocking(sesID_t sesId,
                                                  uint8_t portMap,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_GetSeqGenAlgIndex_TargetOP_1];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_ReturnSeqGenAlgIndex_non_blocking(sesID_t sesId,
                                                     uint8_t idx,
                                                     uint8_t portMap,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_ReturnSeqGenAlgIndex_TargetOP_1];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
* Configure a proxy for an FRER unaware talker for a stream
*/
int32_t SES_FrerConfigureTalkerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t*maskAndMatchParameters_p) {
  return SES_MX_FrerConfigureTalkerProxyForStream(DEFAULT_SES_DEVICE_ID,
                                                  frerParameters_p,
                                                  streamParameters_p,
                                                  maskAndMatchParameters_p);
}

/**
* Remove a proxy for an FRER unaware talker for a stream
*/
int32_t SES_FrerRemoveTalkerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p) {
  return SES_MX_FrerRemoveTalkerProxyForStream(DEFAULT_SES_DEVICE_ID,
                                               frerParameters_p,
                                               streamParameters_p);
}

/**
* Configure a proxy for an FRER unaware listener for a stream
*/
int32_t SES_FrerConfigureListenerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p) {
  return SES_MX_FrerConfigureListenerProxyForStream(DEFAULT_SES_DEVICE_ID,
                                                    frerParameters_p,
                                                    streamParameters_p,
                                                    maskAndMatchParameters_p);
}

/**
* Remove a proxy for an FRER unaware listener for a stream
*/
int32_t SES_FrerRemoveListenerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p) {
  return SES_MX_FrerRemoveListenerProxyForStream(DEFAULT_SES_DEVICE_ID,
                                                 frerParameters_p,
                                                 streamParameters_p);
}

/**
* Configure a relay system for a stream
*/
int32_t SES_FrerConfigureRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p) {
  return SES_MX_FrerConfigureRelaySystemForStream(DEFAULT_SES_DEVICE_ID,
                                                  frerParameters_p,
                                                  streamParameters_p,
                                                  maskAndMatchParameters_p);
}

/**
* Remove a relay system for a stream
*/
int32_t SES_FrerRemoveRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p) {
  return SES_MX_FrerRemoveRelaySystemForStream(DEFAULT_SES_DEVICE_ID,
                                               frerParameters_p,
                                               streamParameters_p);
}

/**
* Get FRER sequence recovery statistics for a port per stream
*/
int32_t SES_FrerGetSequenceRecoveryStatistics(
    SES_mac_t port,
    uint16_t requestNumIndexes,
    uint8_t *requestSrfIndexes_p,
    void *statisticsResponse_p,
    bool extendedStatistics)
{
  return SES_MX_FrerGetSequenceRecoveryStatistics(DEFAULT_SES_DEVICE_ID,
                                                  port,
                                                  requestNumIndexes,
                                                  requestSrfIndexes_p,
                                                  statisticsResponse_p,
                                                  extendedStatistics);
}
// Multi-SES function versions

/**
* Configure a proxy for an FRER unaware talker for a stream
*/
int32_t SES_MX_FrerConfigureTalkerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t*maskAndMatchParameters_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerConfigureTalkerProxyForStream_non_blocking(sesId,
                                                          frerParameters_p,
                                                          streamParameters_p,
                                                          maskAndMatchParameters_p,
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
* Remove a proxy for an FRER unaware talker for a stream
*/
int32_t SES_MX_FrerRemoveTalkerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerRemoveTalkerProxyForStream_non_blocking(sesId,
                                                       frerParameters_p,
                                                       streamParameters_p,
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
* Configure a proxy for an FRER unaware listener for a stream
*/
int32_t SES_MX_FrerConfigureListenerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerConfigureListenerProxyForStream_non_blocking(sesId,
                                                            frerParameters_p,
                                                            streamParameters_p,
                                                            maskAndMatchParameters_p,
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
* Remove a proxy for an FRER unaware listener for a stream
*/
int32_t SES_MX_FrerRemoveListenerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerRemoveListenerProxyForStream_non_blocking(sesId,
                                                         frerParameters_p,
                                                         streamParameters_p,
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
* Configure a relay system for a stream
*/
int32_t SES_MX_FrerConfigureRelaySystemForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerConfigureRelaySystemForStream_non_blocking(sesId,
                                                          frerParameters_p,
                                                          streamParameters_p,
                                                          maskAndMatchParameters_p,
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
* Remove a relay system for a stream
*/
int32_t SES_MX_FrerRemoveRelaySystemForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerRemoveRelaySystemForStream_non_blocking(sesId,
                                                       frerParameters_p,
                                                       streamParameters_p,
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
* Get FRER sequence recovery statistics for a port per stream
*/
int32_t SES_MX_FrerGetSequenceRecoveryStatistics(
    sesID_t sesId, 
    SES_mac_t port,
    uint16_t requestNumIndexes,
    uint8_t *requestSrfIndexes_p,
    void *statisticsResponse_p,
    bool extendedStatistics
  )
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FrerGetSequenceRecoveryStatistics_non_blocking(sesId,
                                                          port,
                                                          requestNumIndexes,
                                                          requestSrfIndexes_p,
                                                          statisticsResponse_p,
                                                          extendedStatistics,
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

  if (retVal == SES_PORT_OK && statisticsResponse_p != NULL) {
    uint64_t *u64 = (uint64_t *)statisticsResponse_p;
    size_t count = (size_t)requestNumIndexes * (extendedStatistics ?
                   (sizeof(TSN_frerPerPortPerStreamFullStatistics_t) / sizeof(uint64_t)) :
                   (sizeof(TSN_frerPerPortPerStreamLessStatistics_t) / sizeof(uint64_t)));
    for (size_t i = 0; i < count; i++) {
      u64[i] = le64toh(u64[i]);
    }
  }

  return retVal;
}

// Static Functions ***********************************************************
static int32_t SES_FrerConfigureTalkerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_ConfigureTalkerProxyForStream_TargetOP];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = frerParameters_p;
  dataStore_p->argStore_p[1] = streamParameters_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  CopyFrerAndStreamStructsIntoMessage(true,
                                      sesId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      maskAndMatchParameters_p,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_FrerRemoveTalkerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_RemoveTalkerProxyForStream_TargetOP];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = frerParameters_p;
  dataStore_p->argStore_p[1] = streamParameters_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  CopyFrerAndStreamStructsIntoMessage(false,
                                      sesId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      NULL,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_FrerConfigureListenerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_ConfigureListenerProxyForStream_TargetOP];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = frerParameters_p;
  dataStore_p->argStore_p[1] = streamParameters_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  CopyFrerAndStreamStructsIntoMessage(true,
                                      sesId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      maskAndMatchParameters_p,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_FrerRemoveListenerProxyForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_RemoveListenerProxyForStream_TargetOP];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = frerParameters_p;
  dataStore_p->argStore_p[1] = streamParameters_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  CopyFrerAndStreamStructsIntoMessage(false,
                                      sesId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      NULL,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_FrerConfigureRelaySystemForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_ConfigureRelaySystemForStream_TargetOP];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = frerParameters_p;
  dataStore_p->argStore_p[1] = streamParameters_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  CopyFrerAndStreamStructsIntoMessage(true,
                                      sesId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      maskAndMatchParameters_p,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_FrerRemoveRelaySystemForStream_non_blocking(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_RemoveRelaySystemForStream_TargetOP];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = frerParameters_p;
  dataStore_p->argStore_p[1] = streamParameters_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  CopyFrerAndStreamStructsIntoMessage(false,
                                      sesId,
                                      frerParameters_p,
                                      streamParameters_p,
                                      NULL,
                                      reqBuf_p,
                                      &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_FrerGetSequenceRecoveryStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t port,
    uint16_t requestNumIndexes,
    uint8_t *requestSrfIndexes_p,
    void *statisticsResponse_p,
    bool extendedStatistics,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Frer_WhatDataArray[SES_GetSequenceRecoveryStatistics_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t statisticsResponseSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save each pointer arg:
  dataStore_p->argStore_p[0] = statisticsResponse_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  /* Determine the maximum amount of statistics that can be fit in one RPC byte array. */
  if (!extendedStatistics)
    statisticsResponseSize = SES_FRER_NUM_MAX_STATS_PARAM * sizeof(TSN_frerPerPortPerStreamLessStatistics_t);
  else
    statisticsResponseSize = TSN_FRER_FULL_STATS_SRF * sizeof(TSN_frerPerPortPerStreamFullStatistics_t);

  // put args into message
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8((uint8_t)port, &reqBuf_p, &rpcMsgSize);
  Put16(requestNumIndexes, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)requestSrfIndexes_p,
        requestNumIndexes * sizeof(uint8_t),
        &reqBuf_p,
        &rpcMsgSize);
  PutBv(statisticsResponse_p, statisticsResponseSize, &reqBuf_p, &rpcMsgSize);
  Put8(extendedStatistics, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frerServiceCode,
                       SES_Frer_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static void CopyFrerAndStreamStructsIntoMessage(
    bool isConfiguration,
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p,
    uint8_t *buffer_p,
    int32_t *size_p)
{
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &buffer_p,
        size_p);
  PutBv((void *)frerParameters_p, sizeof(TSN_ieee802Dot1cbFrer_t), &buffer_p, size_p);
  PutBv((void *)streamParameters_p, sizeof(TSN_ieee802Dot1cbStream_t), &buffer_p, size_p);
  if (isConfiguration) {
    PutBv((void *)maskAndMatchParameters_p, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t), &buffer_p, size_p);
  }
}
