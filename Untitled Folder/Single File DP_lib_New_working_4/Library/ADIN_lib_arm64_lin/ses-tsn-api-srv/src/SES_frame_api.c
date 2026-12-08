/*
 * Copyright (c) 2022 - 2026 Analog Devices, Inc. All Rights Reserved.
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
#include "SMP_eth_fork.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_codes.h"
#include "SES_frame_api.h"
#include "SES_frame_api_common.h"
#include "SES_debug.h"

#include "SES_ROUTE_library.h"


#define SES_NUMB_PORTS (6)
#define SES_NUMB_TIMESTAMP_REGS (3)
#define SES_TRANSMIT_FRAME_DATA_SIZE (32)
/* using the last index into the array to represent a local device */
#define SMP_SP_DEVICE (SES_MAX_DEVICES)

typedef struct {
  SES_txCallback_tp cb_fp;
  void *cbParam_p;
}SES_txCallbackStore_t;

RPC_sem_t SES_txProtectionSem_g = NULL;
static SES_txCallbackStore_t SES_txTimestampCb_g[SES_MAX_DEVICES][SES_NUMB_PORTS][SES_NUMB_TIMESTAMP_REGS] = {0};

// Static Function Prototypes *************************************************
static int32_t SES_XmitFrame_non_blocking(sesID_t sesId,
                                          SES_transmitFrameData_t *txData_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p,
                                          uint32_t timeout);

static void SES_TxResponseCheck(int retVal,
                                int reservedWord,
                                void *responseData_p);

static int32_t SES_RxSesFramesByMac_non_blocking(sesID_t sesId,
                                                 uint8_t* mac_p,
                                                 uint32_t attributeRequest,
                                                 SES_rxCallback_tp callback_p,
                                                 void *cbParam_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p);

static int32_t SES_RxSesFramesByEtype_non_blocking(sesID_t sesId,
                                                   uint16_t ethertype,
                                                   uint16_t ethertypeMask,
                                                   uint8_t matchCount,
                                                   const SES_matchData_t *matchData_p,
                                                   uint32_t attributeRequest,
                                                   SES_rxCallback_tp callback_p,
                                                   void *cbParam_p,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p);

static int32_t SES_RxSesFramesByEtypeOnly_non_blocking(sesID_t sesId,
                                                       uint16_t ethertype,
                                                       uint32_t attributeRequest,
                                                       SES_rxCallback_tp callback_p,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p);

static int32_t SES_SetCollectorQueuePriority_non_blocking(sesID_t sesId,
                                                          uint8_t map,
                                                          RPC_cbFunc_tp callback_fp,
                                                          RPC_sem_t semaphore,
                                                          int32_t *retVal_p);

static int32_t SES_GetCollectorQueuePriority_non_blocking(sesID_t sesId,
                                                          uint8_t *map_p,
                                                          RPC_cbFunc_tp callback_fp,
                                                          RPC_sem_t semaphore,
                                                          int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_XmitFrame(SES_transmitFrameData_t* txData_p)
{
  return SES_MX_XmitFrame(DEFAULT_SES_DEVICE_ID, txData_p);
}

int32_t SES_RxSesFramesByMac(uint8_t* mac_p,
                             uint32_t attributeRequest,
                             SES_rxCallback_tp callback_p,
                             void *cbParam_p)
{
  return SES_MX_RxSesFramesByMac(DEFAULT_SES_DEVICE_ID,
                                 mac_p,
                                 attributeRequest,
                                 callback_p,
                                 cbParam_p);
}

int32_t SES_RxSesFramesByEtype(uint16_t ethertype,
                               uint16_t ethertypeMask,
                               uint8_t matchCount,
                               const SES_matchData_t *matchData_p,
                               uint32_t attributeRequest,
                               SES_rxCallback_tp callback_p,
                               void *cbParam_p)
{
  return SES_MX_RxSesFramesByEtype(DEFAULT_SES_DEVICE_ID,
                                   ethertype,
                                   ethertypeMask,
                                   matchCount,
                                   matchData_p,
                                   attributeRequest,
                                   callback_p,
                                   cbParam_p);
}

int32_t SES_RxSesFramesByEtypeOnly(uint16_t ethertype,
                                   uint32_t attributeRequest,
                                   SES_rxCallback_tp callback_p)
{
  return SES_MX_RxSesFramesByEtypeOnly(DEFAULT_SES_DEVICE_ID,
                                       ethertype,
                                       attributeRequest,
                                       callback_p);
}

int32_t SES_SetCollectorQueuePriority(uint8_t map)
{
  return SES_MX_SetCollectorQueuePriority(DEFAULT_SES_DEVICE_ID, map);
}

int32_t SES_GetCollectorQueuePriority(uint8_t *map_p)
{
  return SES_MX_GetCollectorQueuePriority(DEFAULT_SES_DEVICE_ID, map_p);
}

int32_t SES_MX_XmitFrame(sesID_t sesId,
                         SES_transmitFrameData_t *txData_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;
  SES_txCallback_tp holdCallback_p = NULL;
  SES_frameAttributes_t frameAttributes = {0};

  if (((txData_p->frameType == SES_standardFrame) ||
    (txData_p->frameType == SES_lldpFrame)) &&
    (txData_p->cb_p != NULL)) {
    holdCallback_p = txData_p->cb_p;
    txData_p->cb_p = NULL;
  }

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_XmitFrame_non_blocking(sesId,
                                  txData_p,
                                  SES_TxResponseCheck,
                                  sem,
                                  &retVal,
                                  (SES_PORT_XMIT_BLOCK_TIMEOUT +
                                  (SES_PORT_XMIT_BLOCK_TIMEOUT >> 1)));

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_XMIT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
    if (holdCallback_p != NULL)
      holdCallback_p(txData_p->cbParam_p, &frameAttributes);
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;

}

int32_t SES_XmitFrameRaw(uint32_t interfaceId, uint32_t size, void* data_p)
{
  int32_t rv;
  SES_PORT_intfType_t intfType;

  if((interfaceId < 0) || (size == 0) || (data_p == NULL))
    return SES_PARAM_ERROR;

  rv = SES_ROUTE_GetInterfaceType(interfaceId, &intfType);
  if (rv == SES_ROUTE_PARAM_ERROR)
    return SES_PARAM_ERROR;

  if (intfType == SES_PORT_spiInterface)
    return SES_PARAM_ERROR;

  rv = SES_ROUTE_SendFrame(interfaceId, size, data_p);

  return rv;
}

int32_t SES_RxStackProcessorFramesByMac(uint8_t* mac_p,
                                        SES_rxCallback_tp callback_p,
                                        void *cbParam_p)
{
  int32_t rv;

  if ((mac_p == NULL) || (callback_p == NULL))
    return SES_PARAM_ERROR;

  rv = SES_ROUTE_UpdateFilterAllInterfaces(mac_p,
                                           0, // ethertype
                                           SES_PORT_filterOperationAddDstMac);
  if (rv < 0)
    return rv;

  rv = SMP_ForkRegisterMacForDevice(SMP_SP_DEVICE, mac_p, 0, callback_p, cbParam_p);
  return rv;
}

int32_t SES_RxStackProcessorFramesByEtype(uint16_t ethertype,
                                          SES_rxCallback_tp callback_p,
                                          void *cbParam_p)
{
  int32_t rv;

  if (callback_p == NULL)
    return SES_PARAM_ERROR;

  rv = SES_ROUTE_UpdateFilterAllInterfaces(NULL, // mac_p
                                           ethertype,
                                           SES_PORT_filterOperationAddEtype);
  if (rv < 0)
    return rv;

  rv = SMP_ForkRegisterEthertypeForDevice(SMP_SP_DEVICE,
                                          ethertype,
                                          0xFFFF,
                                          0,
                                          NULL,
                                          0,
                                          callback_p,
                                          cbParam_p);
  return rv;
}

int32_t SES_MX_RxSesFramesByMac(sesID_t sesId,
                                uint8_t* mac_p,
                                uint32_t attributeRequest,
                                SES_rxCallback_tp callback_p,
                                void *cbParam_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RxSesFramesByMac_non_blocking(sesId,
                                         mac_p,
                                         attributeRequest,
                                         callback_p,
                                         cbParam_p,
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

int32_t SES_MX_RxSesFramesByEtype(sesID_t sesId,
                                  uint16_t ethertype,
                                  uint16_t ethertypeMask,
                                  uint8_t matchCount,
                                  const SES_matchData_t *matchData_p,
                                  uint32_t attributeRequest,
                                  SES_rxCallback_tp callback_p,
                                  void *cbParam_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RxSesFramesByEtype_non_blocking(sesId,
                                           ethertype,
                                           ethertypeMask,
                                           matchCount,
                                           matchData_p,
                                           attributeRequest,
                                           callback_p,
                                           cbParam_p,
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

int32_t SES_MX_RxSesFramesByEtypeOnly(sesID_t sesId,
                                      uint16_t ethertype,
                                      uint32_t attributeRequest,
                                      SES_rxCallback_tp callback_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RxSesFramesByEtypeOnly_non_blocking(sesId,
                                               ethertype,
                                               attributeRequest,
                                               callback_p,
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

int32_t SES_MX_SetCollectorQueuePriority(sesID_t sesId, uint8_t map)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetCollectorQueuePriority_non_blocking(sesId,
                                                  map,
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

int32_t SES_MX_GetCollectorQueuePriority(sesID_t sesId, uint8_t *map_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCollectorQueuePriority_non_blocking(sesId,
                                                  map_p,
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

static int32_t SES_XmitFrame_non_blocking(sesID_t sesId,
                                          SES_transmitFrameData_t *txData_p,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t *retVal_p,
                                          uint32_t timeout)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_FrameApi_WhatDataArray[SES_XmitFrame_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  SES_txCallbackStore_t *addEntry_p;
  int32_t portIdx = 0;
  int32_t tsIdx = 0;
  int32_t rpcMsgSize = 0;
  SES_messageElement_t argsElement, frameLengthElement, frameElement;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (txData_p->data_p == NULL)
    return RPC_ERROR;

  if (txData_p->byteCount > SES_L2_MAX_FRAME_LENGTH)
    return SES_PARAM_ERROR;

  tsIdx = (int32_t)(txData_p->frameType - SES_timestampFrameSync);
  if ((tsIdx >= 0) && (tsIdx < SES_NUMB_TIMESTAMP_REGS)) {
    if ((txData_p->cb_p == NULL) ||
      ((uintptr_t)txData_p->cb_p == SES_REMOTE_CALLBACK)) {
      return RPC_ERROR;
    } else {
      for (portIdx = 0; portIdx < SES_NUMB_PORTS; portIdx++) {
        if (txData_p->ses.egressPortMap&(0x01 << portIdx)) {
          break;
        }
      }
      if (portIdx >= SES_NUMB_PORTS) {
        return RPC_ERROR;
      }

      SES_PORT_WaitSemaphore(SES_txProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
      addEntry_p = &(SES_txTimestampCb_g[sesId][portIdx][tsIdx]);
      if (addEntry_p->cb_fp != NULL) {
        SES_PORT_SignalSemaphore(SES_txProtectionSem_g);
        return RPC_ERROR;
      }
      addEntry_p->cb_fp = txData_p->cb_p;
      addEntry_p->cbParam_p = txData_p->cbParam_p;
      txData_p->cb_p = (SES_txCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK;
      SES_PORT_SignalSemaphore(SES_txProtectionSem_g);
    }
  } /* frameType check */

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    if ((txData_p->cb_p == (SES_txCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK)) {
      SES_PORT_WaitSemaphore(SES_txProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
      addEntry_p = &(SES_txTimestampCb_g[sesId][portIdx][tsIdx]);
      addEntry_p->cb_fp = NULL;
      addEntry_p->cbParam_p = NULL;
      SES_PORT_SignalSemaphore(SES_txProtectionSem_g);
    }
    return rv;
  }

  txBuf_p = reqBuf_p;

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore

  if (txData_p->cb_p == (SES_txCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK) {
    /* using argStore_p array to hold indexes into global data array
     * for case where transmit request is rejected by the firmware
     */
    dataStore_p->argStore_p[0] = (void *)(uintptr_t)SES_REMOTE_CALLBACK;
    dataStore_p->argStore_p[1] = (void *)(intptr_t)portIdx;
    dataStore_p->argStore_p[2] = (void *)(intptr_t)tsIdx;
  }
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

  /* SES_transmitFrameData_t */
  //fixed the size of structure due to difference in 32 and 64 bit builds.
  Put32(SES_TRANSMIT_FRAME_DATA_SIZE, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)txData_p->frameType, &reqBuf_p, &rpcMsgSize);
  Put32(txData_p->pad, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(uintptr_t)txData_p->data_p, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)txData_p->byteCount, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(uintptr_t)txData_p->cb_p, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(uintptr_t)txData_p->cbParam_p, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.generateFcs, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.xmitPriority, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.egressPortMap, &reqBuf_p, &rpcMsgSize);
  Put8(txData_p->ses.transformId, &reqBuf_p, &rpcMsgSize);
  Put32(txData_p->ses.attributeRequest, &reqBuf_p, &rpcMsgSize);

  /* Instead of putting the frame data in the request buffer, create two
   * message elements that are linked -- one with the args and one with
   * the frame data following */

  // Populate the args element (everything but the frame data)
  argsElement.length = rpcMsgSize;    // Size of the arg data built so far
  argsElement.data_p = txBuf_p;       // Address where the arg data started
  argsElement.next_p = &frameLengthElement; // Address of the frame length element

  frameLengthElement.length = 4;              // Number of length bytes
  frameLengthElement.data_p = &txData_p->byteCount; // Address where frame length is stored
  frameLengthElement.next_p = &frameElement;  // Address of the frame element

  // Populate the frame element
  frameElement.length = txData_p->byteCount;  // Frame size
  frameElement.data_p = txData_p->data_p;     // Address of the frame data
  frameElement.next_p = NULL;                 // No further elements for now

  // send request message:
  rv = RPC_SendRequestByElements(sesId,
                                 SES_frameApiServiceCode,
                                 SES_FrameApi_TargetID,
                                 whatDataEntry_p->targetOp,
                                 sequenceNumber,
                                 &argsElement);

  /* Special case for now, use the provided timeout */
  dataStore_p->timerVal = timeout;

  if ((rv < 0) && (txData_p->cb_p == (SES_txCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK)) {
    SES_PORT_WaitSemaphore(SES_txProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
    addEntry_p = &(SES_txTimestampCb_g[sesId][portIdx][tsIdx]);
    addEntry_p->cb_fp = NULL;
    addEntry_p->cbParam_p = NULL;
    SES_PORT_SignalSemaphore(SES_txProtectionSem_g);
  }

  // Return the request buffer
  RPC_ReturnReqBuf(txBuf_p);

  return rv;
}

/* this function calls the callback registered by the user, when a transmit
 * timestamp is returned by SES
 */
int32_t SES_TxTimestampCallback(sesID_t sesId,
                                uint32_t operation,
                                uint32_t outputSize,
                                uint8_t *data_p)
{
  SES_txCallbackStore_t *popEntry_p;
  int32_t* i_p = (int32_t*)data_p;
  int32_t portIdx = *i_p++;
  int32_t tsIdx = *i_p++;
  SES_frameAttributes_t *attributeData_p = (SES_frameAttributes_t *)i_p;
  /* eliminate warnings for unused parameters */
  (void)outputSize;
  (void)operation;

  SES_PORT_WaitSemaphore(SES_txProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
  popEntry_p = &(SES_txTimestampCb_g[sesId][portIdx][tsIdx]);
  if (popEntry_p->cb_fp != NULL) {
    attributeData_p->sesId = sesId;
    popEntry_p->cb_fp(popEntry_p->cbParam_p, attributeData_p);
    popEntry_p->cb_fp = NULL;
    popEntry_p->cbParam_p = NULL;
  }
  SES_PORT_SignalSemaphore(SES_txProtectionSem_g);
  return SES_OK;
}

/* this function checks the response data from the transmit request,
 * if the request for transmit was rejected, this function clears the user
 * defined callback state to enable subsequent requests
 */
static void SES_TxResponseCheck(int retVal,
                                int reservedWord,
                                void *responseData_p)
{
  static uint32_t indexErrorCnt_g = 0;
  int32_t portIdx;
  int32_t tsIdx;
  sesID_t sesId;
  SES_txCallbackStore_t *popEntry_p;
  RPC_responseDataDescriptor_t* dataStore_p = responseData_p;
  /* eliminate warnings for unused parameters */
  (void)reservedWord;

  if ((retVal != SES_OK) &&
    (dataStore_p->argStore_p[0] == (void *)(uintptr_t)SES_REMOTE_CALLBACK)) {
    /* transmit request failed clean out timestamp  */
    portIdx = (int32_t)(intptr_t)(dataStore_p->argStore_p[1]);
    if ((portIdx < 0) || (portIdx >= SES_NUMB_PORTS)) {
      indexErrorCnt_g++;
      return;
    }
    tsIdx = (int32_t)(intptr_t)(dataStore_p->argStore_p[2]);
    if ((tsIdx < 0) || (tsIdx >= SES_NUMB_TIMESTAMP_REGS)) {
      indexErrorCnt_g++;
      return;
    }
    sesId = (sesID_t)(intptr_t)(dataStore_p->argStore_p[3]);
    if ((sesId < 0) || (sesId >= SES_MAX_DEVICES)) {
      indexErrorCnt_g++;
      return;
    }
    SES_PORT_WaitSemaphore(SES_txProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
    popEntry_p = &(SES_txTimestampCb_g[sesId][portIdx][tsIdx]);
    popEntry_p->cb_fp = NULL;
    popEntry_p->cbParam_p = NULL;
    SES_PORT_SignalSemaphore(SES_txProtectionSem_g);
  }

  return;
}

static int32_t SES_RxSesFramesByMac_non_blocking(sesID_t sesId,
                                                 uint8_t* mac_p,
                                                 uint32_t attributeRequest,
                                                 SES_rxCallback_tp callback_p,
                                                 void *cbParam_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_FrameApi_WhatDataArray[SES_RxSesFramesByMac_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (callback_p != (SES_rxCallback_tp)(uintptr_t)SES_REMOTE_FORWARD) {
    rv = SMP_ForkRegisterMacForDevice(sesId, mac_p, attributeRequest, callback_p, cbParam_p);
    if (rv < 0) {
      return SES_ERROR;
    }
    callback_p = (SES_rxCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK;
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
  PutMac(mac_p, &reqBuf_p, &rpcMsgSize);
  Put32(attributeRequest, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(intptr_t)callback_p, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(intptr_t)cbParam_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frameApiServiceCode,
                       SES_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_RxSesFramesByEtype_non_blocking(sesID_t sesId,
                                                   uint16_t ethertype,
                                                   uint16_t ethertypeMask,
                                                   uint8_t matchCount,
                                                   const SES_matchData_t *matchData_p,
                                                   uint32_t attributeRequest,
                                                   SES_rxCallback_tp callback_p,
                                                   void *cbParam_p,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int i, j;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_FrameApi_WhatDataArray[SES_RxSesFramesByEtype_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  uint16_t totalSize = 0;
  int32_t rpcMsgSize = 0;

  if ((matchCount > SES_MATCH_COUNT) ||
      ((callback_fp == NULL) && (semaphore == NULL))) {
    return RPC_ERROR;
  }

  if (callback_p != (SES_rxCallback_tp)(uintptr_t)SES_REMOTE_FORWARD) {
    rv = SMP_ForkRegisterEthertypeForDevice(sesId,
                                            ethertype,
                                            ethertypeMask,
                                            matchCount,
                                            matchData_p,
                                            attributeRequest,
                                            callback_p,
                                            cbParam_p);
    if (rv < 0) {
      return SES_ERROR;
    }
    callback_p = (SES_rxCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK;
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
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  Put16(ethertypeMask, &reqBuf_p, &rpcMsgSize);
  Put8(matchCount, &reqBuf_p, &rpcMsgSize);

  for (i = 0; i < matchCount; i++)
    totalSize += (uint16_t)(16 + (2 * matchData_p[i].length)); // pads included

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
  Put32((uint32_t)(intptr_t)callback_p, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(intptr_t)cbParam_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frameApiServiceCode,
                       SES_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_RxSesFramesByEtypeOnly_non_blocking(sesID_t sesId,
                                                       uint16_t ethertype,
                                                       uint32_t attributeRequest,
                                                       SES_rxCallback_tp callback_p,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_FrameApi_WhatDataArray[SES_RxSesFramesByEtypeOnly_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (callback_p != (SES_rxCallback_tp)(uintptr_t)SES_REMOTE_FORWARD) {
    rv = SMP_ForkRegisterEthertypeForDevice(sesId,
                                            ethertype,
                                            0xFFFF,
                                            0,
                                            NULL,
                                            attributeRequest,
                                            callback_p,
                                            NULL);
    if (rv < 0) {
      return rv;
    }
    callback_p = (SES_rxCallback_tp)(uintptr_t)SES_REMOTE_CALLBACK;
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
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  Put32(attributeRequest, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(intptr_t)callback_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frameApiServiceCode,
                       SES_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

/* this function redirects a response message that includes the received frame
 * and requested attribute to the fork for processing
 */
int32_t SES_RxTimestampCallback(sesID_t sesId,
                                uint32_t operation,
                                uint32_t outputSize,
                                uint8_t *data_p)
{
  int32_t rv;
  int32_t byteCnt = 0;
  SES_frameAttributes_t attributeData;
  uint8_t *u8_p;
  void *frameData_p;
  /* eliminate warnings for unused parameters */
  (void)outputSize;
  (void)operation;

  u8_p = (uint8_t *)data_p;
  memcpy(&byteCnt, u8_p, sizeof(int32_t));

  u8_p += sizeof(int32_t);
  memcpy(&attributeData, u8_p, sizeof(attributeData));

  u8_p += sizeof(SES_frameAttributes_t);
  frameData_p = (void *)u8_p;

  rv = SMP_ForkReceiveMessage(sesId,
                              SES_PORT_ethInterface,
                              byteCnt,
                              frameData_p,
                              (int32_t)attributeData.port,
                              0,
                              &(attributeData.timestamp));
  return rv;
}

static int32_t SES_SetCollectorQueuePriority_non_blocking(sesID_t sesId,
                                                          uint8_t map,
                                                          RPC_cbFunc_tp callback_fp,
                                                          RPC_sem_t semaphore,
                                                          int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_FrameApi_WhatDataArray[SES_SetCollectorQueuePriority_TargetOp];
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
  Put8(map, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frameApiServiceCode,
                       SES_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_GetCollectorQueuePriority_non_blocking(sesID_t sesId,
                                                          uint8_t *map_p,
                                                          RPC_cbFunc_tp callback_fp,
                                                          RPC_sem_t semaphore,
                                                          int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_FrameApi_WhatDataArray[SES_GetCollectorQueuePriority_TargetOp];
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
  dataStore_p->numArgs = 1;
  dataStore_p->argStore_p[0] = map_p;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_frameApiServiceCode,
                       SES_FrameApi_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}