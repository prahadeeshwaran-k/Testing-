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

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"

#include "../h_stock/ccRpcMacros.h"
#include "../h/ccStream.h"
#include "../h_stock/ccStreamCommon.h"
#include "../h_stock/ccDebug.h"

#include "../h_stock/ccRouteLibrary.h"

// Static Function Prototypes *************************************************
static int32_t CCAddStreamNonBlocking(ccID_t ccId,
                                          CC_streamEntry_t* stream_p,
                                          uint8_t portMap,
                                          CC_streamDynTblSeqMgmt_t sgaIrf,
                                          uint16_t* sltIndex_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p);

static int32_t CCRemoveStreamNonBlocking(ccID_t ccId,
                                             uint16_t sltIndex,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p);

static int32_t CCAddStreamBlockNonBlocking(ccID_t ccId,
                                               uint8_t *baseMacAddr_p,
                                               uint16_t vlanID,
                                               bool vlanMatch,
                                               bool sourceEntry,
                                               uint8_t *block_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p);

static int32_t CCRemoveStreamBlockNonBlocking(ccID_t ccId,
                                                  uint8_t block,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p);

static int32_t CCReadStreamBlockNonBlocking(ccID_t ccId,
                                                uint8_t block,
                                                uint8_t *active_p,
                                                uint8_t *baseMacAddr_p,
                                                uint16_t *vid_p,
                                                uint16_t *streamCtr_p,
                                                uint8_t *dftIdx_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p);

static int32_t CCReadStreamSltNonBlocking(
    ccID_t ccId,
    uint16_t sltIndex,
    int *streamOverride_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *cutThrough_p,
    CC_streamDynTblSeqMgmt_t *sequenceMgmt_p,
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

int32_t CCAddStream(CC_streamEntry_t *stream_p,
                      uint8_t portMap,
                      CC_streamDynTblSeqMgmt_t sgaIrf,
                      uint16_t *sltIndex_p)
{
  return CCMxAddStream(DEFAULT_CC_DEVICE_ID,
                          stream_p,
                          portMap,
                          sgaIrf,
                          sltIndex_p);
}

int32_t CCRemoveStream(uint16_t sltIndex)
{
  return CCMxRemoveStream(DEFAULT_CC_DEVICE_ID, sltIndex);
}

int32_t CCAddStreamBlock(uint8_t *baseMacAddr_p,
                           uint16_t vlanID,
                           bool vlanMatch,
                           bool sourceEntry,
                           uint8_t *block_p)
{
  return CCMxAddStreamBlock(DEFAULT_CC_DEVICE_ID,
                               baseMacAddr_p,
                               vlanID,
                               vlanMatch,
                               sourceEntry,
                               block_p);
}

int32_t CCRemoveStreamBlock(uint8_t block)
{
  return CCMxRemoveStreamBlock(DEFAULT_CC_DEVICE_ID, block);
}

int32_t CCReadStreamBlock(uint8_t block,
                            uint8_t *active_p,
                            uint8_t *baseMacAddr_p,
                            uint16_t *vid_p,
                            uint16_t *streamCtr_p,
                            uint8_t *dftIdx_p)
{
  return CCMxReadStreamBlock(DEFAULT_CC_DEVICE_ID,
                                block,
                                active_p,
                                baseMacAddr_p,
                                vid_p,
                                streamCtr_p,
                                dftIdx_p);
}

int32_t CCReadStreamSlt(uint16_t sltIndex,
                          int *streamOverride_p,
                          uint8_t *portMap_p,
                          int *sendToAE_p,
                          int *cutThrough_p,
                          CC_streamDynTblSeqMgmt_t *sequenceMgmt_p,
                          int *vlanOverride_p,
                          int *rxSequenceSet_p,
                          int *rxSequenceSetValid_p,
                          int *transmitFilter_p,
                          int *transmitFilterValid_p,
                          int *receiveFilter_p,
                          int *receiveFilterValid_p)
{
  return CCMxReadStreamSlt(DEFAULT_CC_DEVICE_ID,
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

int32_t CCMxAddStream(ccID_t ccId,
                         CC_streamEntry_t* stream_p,
                         uint8_t portMap,
                         CC_streamDynTblSeqMgmt_t sgaIrf,
                         uint16_t* sltIndex_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_OK;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddStreamNonBlocking(ccId,
                                  stream_p,
                                  portMap,
                                  sgaIrf,
                                  sltIndex_p,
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

int32_t CCMxRemoveStream(ccID_t ccId, uint16_t sltIndex)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRemoveStreamNonBlocking(ccId,
                                     sltIndex,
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

int32_t CCMxAddStreamBlock(ccID_t ccId,
                              uint8_t *baseMacAddr_p,
                              uint16_t vlanID,
                              bool vlanMatch,
                              bool sourceEntry,
                              uint8_t *block_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_OK;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddStreamBlockNonBlocking(ccId,
                                       baseMacAddr_p,
                                       vlanID,
                                       vlanMatch,
                                       sourceEntry,
                                       block_p,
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

int32_t CCMxRemoveStreamBlock(ccID_t ccId, uint8_t block)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRemoveStreamBlockNonBlocking(ccId,
                                          block,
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

int32_t CCMxReadStreamBlock(ccID_t ccId,
                               uint8_t block,
                               uint8_t *active_p,
                               uint8_t *baseMacAddr_p,
                               uint16_t *vid_p,
                               uint16_t *streamCtr_p,
                               uint8_t *dftIdx_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReadStreamBlockNonBlocking(ccId,
                                        block,
                                        active_p,
                                        baseMacAddr_p,
                                        vid_p,
                                        streamCtr_p,
                                        dftIdx_p,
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

int32_t CCMxReadStreamSlt(ccID_t ccId,
                             uint16_t sltIndex,
                             int *streamOverride_p,
                             uint8_t *portMap_p,
                             int *sendToAE_p,
                             int *cutThrough_p,
                             CC_streamDynTblSeqMgmt_t *sequenceMgmt_p,
                             int *vlanOverride_p,
                             int *rxSequenceSet_p,
                             int *rxSequenceSetValid_p,
                             int *transmitFilter_p,
                             int *transmitFilterValid_p,
                             int *receiveFilter_p,
                             int *receiveFilterValid_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReadStreamSltNonBlocking(ccId,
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


static int32_t CCAddStreamNonBlocking(ccID_t ccId,
                                          CC_streamEntry_t* stream_p,
                                          uint8_t portMap,
                                          CC_streamDynTblSeqMgmt_t sgaIrf,
                                          uint16_t* sltIndex_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCStreamWhatDataArray[CC_AddStream_TargetOP_1];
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
    dataStore_p->argStore_p[0] = sltIndex_p;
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

  /* CC_streamEntry_t */
  Put32(sizeof(CC_streamEntry_t), &reqBuf_p, &rpcMsgSize);
  PutMac(stream_p->macVlan.macAddr, &reqBuf_p, &rpcMsgSize);
  Put16(stream_p->macVlan.vid, &reqBuf_p, &rpcMsgSize);
  Put8(stream_p->macVlan.srcEnable, &reqBuf_p, &rpcMsgSize);
  Put8(stream_p->macVlan.pad, &reqBuf_p, &rpcMsgSize);
  Put16(stream_p->indices.strmFilterIndex, &reqBuf_p, &rpcMsgSize);
  Put16(stream_p->indices.sgaIrfIndex, &reqBuf_p, &rpcMsgSize);
  Put16(stream_p->indices.txXformIndex, &reqBuf_p, &rpcMsgSize);

  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put32(sgaIrf, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_STREAM_SERVICE_CODE,
                       CC_STREAM_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCRemoveStreamNonBlocking(ccID_t ccId,
                                             uint16_t sltIndex,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCStreamWhatDataArray[CC_RemoveStream_TargetOP_1];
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
  Put16(sltIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_STREAM_SERVICE_CODE,
                       CC_STREAM_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCAddStreamBlockNonBlocking(ccID_t ccId,
                                               uint8_t *baseMacAddr_p,
                                               uint16_t vlanID,
                                               bool vlanMatch,
                                               bool sourceEntry,
                                               uint8_t *block_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCStreamWhatDataArray[CC_AddStreamBlock_TargetOP_1];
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
    dataStore_p->argStore_p[0] = block_p;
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
  PutMac(baseMacAddr_p, &reqBuf_p, &rpcMsgSize);
  Put16(vlanID, &reqBuf_p, &rpcMsgSize);
  Put8(vlanMatch, &reqBuf_p, &rpcMsgSize);
  Put8(sourceEntry, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_STREAM_SERVICE_CODE,
                       CC_STREAM_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCRemoveStreamBlockNonBlocking(ccID_t ccId,
                                                  uint8_t block,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCStreamWhatDataArray[CC_RemoveStreamBlock_TargetOP_1];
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
  Put8(block, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_STREAM_SERVICE_CODE,
                       CC_STREAM_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCReadStreamBlockNonBlocking(ccID_t ccId,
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
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCStreamWhatDataArray[CC_ReadStreamBlock_TargetOP_1];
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
    dataStore_p->argStore_p[0] = active_p;
    dataStore_p->argStore_p[1] = baseMacAddr_p;
    dataStore_p->argStore_p[2] = vid_p;
    dataStore_p->argStore_p[3] = streamCtr_p;
    dataStore_p->argStore_p[4] = dftIdx_p;
    dataStore_p->numArgs = 5; // 1 pointer saved in argStore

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
  Put8(block, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)baseMacAddr_p, 5, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_STREAM_SERVICE_CODE,
                       CC_STREAM_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCReadStreamSltNonBlocking(
    ccID_t ccId,
    uint16_t sltIndex,
    int *streamOverride_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *cutThrough_p,
    CC_streamDynTblSeqMgmt_t *sequenceMgmt_p,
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
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCStreamWhatDataArray[CC_ReadStreamSlt_TargetOP_1];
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
  Put16(sltIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_STREAM_SERVICE_CODE,
                       CC_STREAM_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
