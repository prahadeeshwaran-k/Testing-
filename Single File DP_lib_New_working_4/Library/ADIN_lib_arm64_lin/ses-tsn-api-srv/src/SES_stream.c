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
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"

#include "RPC_macros.h"
#include "SES_stream.h"
#include "SES_stream_common.h"
#include "SES_debug.h"

#include "SES_ROUTE_library.h"

// Static Function Prototypes *************************************************
static int32_t SES_AddStream_non_blocking(sesID_t sesId,
                                          SES_streamEntry_t* stream_p,
                                          uint8_t portMap,
                                          SES_streamDynTblSeqMgmt_t sgaIrf,
                                          uint16_t* sltIndex_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p);

static int32_t SES_RemoveStream_non_blocking(sesID_t sesId,
                                             uint16_t sltIndex,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p);

static int32_t SES_AddStreamBlock_non_blocking(sesID_t sesId,
                                               uint8_t *baseMacAddr_p,
                                               uint16_t vlanID,
                                               bool vlanMatch,
                                               bool sourceEntry,
                                               uint8_t *block_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p);

static int32_t SES_RemoveStreamBlock_non_blocking(sesID_t sesId,
                                                  uint8_t block,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p);

static int32_t SES_ReadStreamBlock_non_blocking(sesID_t sesId,
                                                uint8_t block,
                                                uint8_t *active_p,
                                                uint8_t *baseMacAddr_p,
                                                uint16_t *vid_p,
                                                uint16_t *streamCtr_p,
                                                uint8_t *dftIdx_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p);

static int32_t SES_ReadStreamSlt_non_blocking(
    sesID_t sesId,
    uint16_t sltIndex,
    int *streamOverride_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *cutThrough_p,
    SES_streamDynTblSeqMgmt_t *sequenceMgmt_p,
    int *vlanOverride_p,
    int *rxSequenceSet_p,
    int *rxSequenceSetValid_p,
    int *transmitFilter_p,
    int *transmitFilterValid_p,
    int *receiveFilter_p,
    int *receiveFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_AddStream(SES_streamEntry_t *stream_p,
                      uint8_t portMap,
                      SES_streamDynTblSeqMgmt_t sgaIrf,
                      uint16_t *sltIndex_p)
{
  return SES_MX_AddStream(DEFAULT_SES_DEVICE_ID,
                          stream_p,
                          portMap,
                          sgaIrf,
                          sltIndex_p);
}

int32_t SES_RemoveStream(uint16_t sltIndex)
{
  return SES_MX_RemoveStream(DEFAULT_SES_DEVICE_ID, sltIndex);
}

int32_t SES_AddStreamBlock(uint8_t *baseMacAddr_p,
                           uint16_t vlanID,
                           bool vlanMatch,
                           bool sourceEntry,
                           uint8_t *block_p)
{
  return SES_MX_AddStreamBlock(DEFAULT_SES_DEVICE_ID,
                               baseMacAddr_p,
                               vlanID,
                               vlanMatch,
                               sourceEntry,
                               block_p);
}

int32_t SES_RemoveStreamBlock(uint8_t block)
{
  return SES_MX_RemoveStreamBlock(DEFAULT_SES_DEVICE_ID, block);
}

int32_t SES_ReadStreamBlock(uint8_t block,
                            uint8_t *active_p,
                            uint8_t *baseMacAddr_p,
                            uint16_t *vid_p,
                            uint16_t *streamCtr_p,
                            uint8_t *dftIdx_p)
{
  return SES_MX_ReadStreamBlock(DEFAULT_SES_DEVICE_ID,
                                block,
                                active_p,
                                baseMacAddr_p,
                                vid_p,
                                streamCtr_p,
                                dftIdx_p);
}

int32_t SES_ReadStreamSlt(uint16_t sltIndex,
                          int *streamOverride_p,
                          uint8_t *portMap_p,
                          int *sendToAE_p,
                          int *cutThrough_p,
                          SES_streamDynTblSeqMgmt_t *sequenceMgmt_p,
                          int *vlanOverride_p,
                          int *rxSequenceSet_p,
                          int *rxSequenceSetValid_p,
                          int *transmitFilter_p,
                          int *transmitFilterValid_p,
                          int *receiveFilter_p,
                          int *receiveFilterValid_p)
{
  return SES_MX_ReadStreamSlt(DEFAULT_SES_DEVICE_ID,
                              sltIndex,
                              streamOverride_p,
                              portMap_p,
                              sendToAE_p,
                              cutThrough_p,
                              sequenceMgmt_p,
                              vlanOverride_p,
                              rxSequenceSet_p,
                              rxSequenceSetValid_p,
                              transmitFilter_p,
                              transmitFilterValid_p,
                              receiveFilter_p,
                              receiveFilterValid_p);
}

int32_t SES_MX_AddStream(sesID_t sesId,
                         SES_streamEntry_t* stream_p,
                         uint8_t portMap,
                         SES_streamDynTblSeqMgmt_t sgaIrf,
                         uint16_t* sltIndex_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_OK;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddStream_non_blocking(sesId,
                                  stream_p,
                                  portMap,
                                  sgaIrf,
                                  sltIndex_p,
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

int32_t SES_MX_RemoveStream(sesID_t sesId, uint16_t sltIndex)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RemoveStream_non_blocking(sesId,
                                     sltIndex,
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

int32_t SES_MX_AddStreamBlock(sesID_t sesId,
                              uint8_t *baseMacAddr_p,
                              uint16_t vlanID,
                              bool vlanMatch,
                              bool sourceEntry,
                              uint8_t *block_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_OK;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddStreamBlock_non_blocking(sesId,
                                       baseMacAddr_p,
                                       vlanID,
                                       vlanMatch,
                                       sourceEntry,
                                       block_p,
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

int32_t SES_MX_RemoveStreamBlock(sesID_t sesId, uint8_t block)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RemoveStreamBlock_non_blocking(sesId,
                                          block,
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

int32_t SES_MX_ReadStreamBlock(sesID_t sesId,
                               uint8_t block,
                               uint8_t *active_p,
                               uint8_t *baseMacAddr_p,
                               uint16_t *vid_p,
                               uint16_t *streamCtr_p,
                               uint8_t *dftIdx_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReadStreamBlock_non_blocking(sesId,
                                        block,
                                        active_p,
                                        baseMacAddr_p,
                                        vid_p,
                                        streamCtr_p,
                                        dftIdx_p,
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

int32_t SES_MX_ReadStreamSlt(sesID_t sesId,
                             uint16_t sltIndex,
                             int *streamOverride_p,
                             uint8_t *portMap_p,
                             int *sendToAE_p,
                             int *cutThrough_p,
                             SES_streamDynTblSeqMgmt_t *sequenceMgmt_p,
                             int *vlanOverride_p,
                             int *rxSequenceSet_p,
                             int *rxSequenceSetValid_p,
                             int *transmitFilter_p,
                             int *transmitFilterValid_p,
                             int *receiveFilter_p,
                             int *receiveFilterValid_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReadStreamSlt_non_blocking(sesId,
                                      sltIndex,
                                      streamOverride_p,
                                      portMap_p,
                                      sendToAE_p,
                                      cutThrough_p,
                                      sequenceMgmt_p,
                                      vlanOverride_p,
                                      rxSequenceSet_p,
                                      rxSequenceSetValid_p,
                                      transmitFilter_p,
                                      transmitFilterValid_p,
                                      receiveFilter_p,
                                      receiveFilterValid_p,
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


static int32_t SES_AddStream_non_blocking(sesID_t sesId,
                                          SES_streamEntry_t* stream_p,
                                          uint8_t portMap,
                                          SES_streamDynTblSeqMgmt_t sgaIrf,
                                          uint16_t* sltIndex_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Stream_WhatDataArray[SES_AddStream_TargetOP_1];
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
  dataStore_p->argStore_p[0] = sltIndex_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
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

  /* SES_streamEntry_t */
  Put32(sizeof(SES_streamEntry_t), &reqBuf_p, &rpcMsgSize);
  PutMac(stream_p->macVlan.macAddr, &reqBuf_p, &rpcMsgSize);
  Put16(stream_p->macVlan.vid, &reqBuf_p, &rpcMsgSize);
  Put8(stream_p->macVlan.srcEnable, &reqBuf_p, &rpcMsgSize);
  Put8(stream_p->macVlan.pad, &reqBuf_p, &rpcMsgSize);
  Put16((uint16_t)stream_p->indices.strmFilterIndex, &reqBuf_p, &rpcMsgSize);
  Put16((uint16_t)stream_p->indices.sgaIrfIndex, &reqBuf_p, &rpcMsgSize);
  Put16((uint16_t)stream_p->indices.txXformIndex, &reqBuf_p, &rpcMsgSize);

  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)sgaIrf, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_streamServiceCode,
                       SES_Stream_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_RemoveStream_non_blocking(sesID_t sesId,
                                             uint16_t sltIndex,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Stream_WhatDataArray[SES_RemoveStream_TargetOP_1];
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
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
  Put16(sltIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_streamServiceCode,
                       SES_Stream_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_AddStreamBlock_non_blocking(sesID_t sesId,
                                               uint8_t *baseMacAddr_p,
                                               uint16_t vlanID,
                                               bool vlanMatch,
                                               bool sourceEntry,
                                               uint8_t *block_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Stream_WhatDataArray[SES_AddStreamBlock_TargetOP_1];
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
  dataStore_p->argStore_p[0] = block_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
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
  PutMac(baseMacAddr_p, &reqBuf_p, &rpcMsgSize);
  Put16(vlanID, &reqBuf_p, &rpcMsgSize);
  Put8(vlanMatch, &reqBuf_p, &rpcMsgSize);
  Put8(sourceEntry, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_streamServiceCode,
                       SES_Stream_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_RemoveStreamBlock_non_blocking(sesID_t sesId,
                                                  uint8_t block,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Stream_WhatDataArray[SES_RemoveStreamBlock_TargetOP_1];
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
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
  Put8(block, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_streamServiceCode,
                       SES_Stream_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_ReadStreamBlock_non_blocking(sesID_t sesId,
                                                uint8_t block,
                                                uint8_t *active_p,
                                                uint8_t *baseMacAddr_p,
                                                uint16_t *vid_p,
                                                uint16_t *streamCtr_p,
                                                uint8_t *dftIdx_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Stream_WhatDataArray[SES_ReadStreamBlock_TargetOP_1];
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
  dataStore_p->argStore_p[0] = active_p;
  dataStore_p->argStore_p[1] = baseMacAddr_p;
  dataStore_p->argStore_p[2] = vid_p;
  dataStore_p->argStore_p[3] = streamCtr_p;
  dataStore_p->argStore_p[4] = dftIdx_p;
  dataStore_p->numArgs = 5; // 1 pointer saved in argStore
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
  Put8(block, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)baseMacAddr_p, 5, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_streamServiceCode,
                       SES_Stream_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_ReadStreamSlt_non_blocking(
    sesID_t sesId,
    uint16_t sltIndex,
    int *streamOverride_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *cutThrough_p,
    SES_streamDynTblSeqMgmt_t *sequenceMgmt_p,
    int *vlanOverride_p,
    int *rxSequenceSet_p,
    int *rxSequenceSetValid_p,
    int *transmitFilter_p,
    int *transmitFilterValid_p,
    int *receiveFilter_p,
    int *receiveFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Stream_WhatDataArray[SES_ReadStreamSlt_TargetOP_1];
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
  dataStore_p->argStore_p[0] = streamOverride_p;
  dataStore_p->argStore_p[1] = portMap_p;
  dataStore_p->argStore_p[2] = sendToAE_p;
  dataStore_p->argStore_p[3] = cutThrough_p;
  dataStore_p->argStore_p[4] = sequenceMgmt_p;
  dataStore_p->argStore_p[5] = vlanOverride_p;
  dataStore_p->argStore_p[6] = rxSequenceSet_p;
  dataStore_p->argStore_p[7] = rxSequenceSetValid_p;
  dataStore_p->argStore_p[8] = transmitFilter_p;
  dataStore_p->argStore_p[9] = transmitFilterValid_p;
  dataStore_p->argStore_p[10] = receiveFilter_p;
  dataStore_p->argStore_p[11] = receiveFilterValid_p;
  dataStore_p->numArgs = 12; // 1 pointer saved in argStore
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
  Put16(sltIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_streamServiceCode,
                       SES_Stream_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
