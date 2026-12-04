/*
* Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc. and
* its licensors.
*/

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SMP_eth_fork.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_ROUTE_library.h"

#include "SES_codes.h"
#include "SES_debug.h"
#include "SES_event.h"
#include "SES_switch.h"
#include "SES_sendlist.h"
#include "SES_sendlist_common.h"

#define SES_MAC_SIZE       (6)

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
static int32_t SES_SendListCreate_non_blocking(
    sesID_t sesId,
    int32_t sublistCount,
    uint32_t repeatPeriod_ns,
    int32_t lpbkPort,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SublistCreate_non_blocking(
    sesID_t sesId,
    int32_t sublistIdx,
    int32_t listLength,
    uint32_t startOffset_ns,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_RegisterFrame_non_blocking(
    sesID_t sesId,
    int32_t* frameID_p,
    int32_t frameSize,
    int32_t generateFCS,
    int32_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_AddFrameToSublist_non_blocking(
    sesID_t sesId,
    int32_t frameID,
    int32_t sublist,
    int32_t sublistIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SendListStart_non_blocking(
    sesID_t sesId,
    uint32_t startTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_UpdateRegisteredFrame_non_blocking(
    sesID_t sesId,
    int32_t frameID,
    int32_t frameEnable,
    int32_t frameSize,
    uint8_t *frameData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_StopRegisteredFrame_non_blocking(
    sesID_t sesId,
    int32_t frameID,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_SendListCreate(int32_t sublistCount,
                           uint32_t repeatPeriod_ns,
                           int32_t lpbkPort)
{
  return SES_MX_SendListCreate(DEFAULT_SES_DEVICE_ID,
                               sublistCount,
                               repeatPeriod_ns,
                               lpbkPort);
}

int32_t SES_SublistCreate(int32_t sublistIdx,
                          int32_t listLength,
                          uint32_t startOffset_ns)
{
  return SES_MX_SublistCreate(DEFAULT_SES_DEVICE_ID,
                              sublistIdx,
                              listLength,
                              startOffset_ns);
}

int32_t SES_RegisterFrame(int32_t* frameID_p,
                          int32_t frameSize,
                          int32_t generateFCS,
                          int32_t xmitPriority)
{
  return SES_MX_RegisterFrame(DEFAULT_SES_DEVICE_ID,
                              frameID_p,
                              frameSize,
                              generateFCS,
                              xmitPriority);
}

int32_t SES_AddFrameToSublist(int32_t frameID,
                              int32_t sublist,
                              int32_t sublistIndex)
{
  return SES_MX_AddFrameToSublist(DEFAULT_SES_DEVICE_ID,
                                  frameID,
                                  sublist,
                                  sublistIndex);
}

int32_t SES_SendListStart(uint32_t startTime)
{
  return SES_MX_SendListStart(DEFAULT_SES_DEVICE_ID, startTime);
}

int32_t SES_UpdateRegisteredFrame(int32_t frameID,
                                  int32_t frameEnable,
                                  int32_t frameSize,
                                  uint8_t *frameData_p)
{
  return SES_MX_UpdateRegisteredFrame(DEFAULT_SES_DEVICE_ID,
                                      frameID,
                                      frameEnable,
                                      frameSize,
                                      frameData_p);
}

int32_t SES_StopRegisteredFrame(int32_t frameID)
{
  return SES_MX_StopRegisteredFrame(DEFAULT_SES_DEVICE_ID, frameID);
}

int32_t SES_MX_SendListCreate(sesID_t sesId,
                              int32_t sublistCount,
                              uint32_t repeatPeriod_ns,
                              int32_t lpbkPort)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SendListCreate_non_blocking(sesId,
                                       sublistCount,
                                       repeatPeriod_ns,
                                       lpbkPort,
                                       NULL,
                                       sem,
                                       &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_SublistCreate(sesID_t sesId,
                             int32_t sublistIdx,
                             int32_t listLength,
                             uint32_t startOffset_ns)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SublistCreate_non_blocking(sesId,
                                      sublistIdx,
                                      listLength,
                                      startOffset_ns,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_RegisterFrame(sesID_t sesId,
                             int32_t* frameID_p,
                             int32_t frameSize,
                             int32_t generateFCS,
                             int32_t xmitPriority)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RegisterFrame_non_blocking(sesId,
                                      frameID_p,
                                      frameSize,
                                      generateFCS,
                                      xmitPriority,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_AddFrameToSublist(sesID_t sesId,
                                 int32_t frameID,
                                 int32_t sublist,
                                 int32_t sublistIndex)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddFrameToSublist_non_blocking(sesId,
                                          frameID,
                                          sublist,
                                          sublistIndex,
                                          NULL,
                                          sem,
                                          &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_SendListStart(sesID_t sesId, uint32_t startTime)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SendListStart_non_blocking(sesId,
                                      startTime,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_UpdateRegisteredFrame(sesID_t sesId,
                                     int32_t frameID,
                                     int32_t frameEnable,
                                     int32_t frameSize,
                                     uint8_t *frameData_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_UpdateRegisteredFrame_non_blocking(sesId,
                                              frameID,
                                              frameEnable,
                                              frameSize,
                                              frameData_p,
                                              NULL,
                                              sem,
                                              &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_StopRegisteredFrame(sesID_t sesId, int32_t frameID)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_StopRegisteredFrame_non_blocking(sesId,
                                            frameID,
                                            NULL,
                                            sem,
                                            &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

// End Functions **************************************************************

// Static Functions ***********************************************************

/**
*
*/
static int32_t SES_SendListCreate_non_blocking(
    sesID_t sesId,
    int32_t sublistCount,
    uint32_t repeatPeriod_ns,
    int32_t lpbkPort,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_SendListCreate_TargetOP];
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
  Put32((uint32_t)sublistCount, &reqBuf_p, &rpcMsgSize);
  Put32(repeatPeriod_ns, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)lpbkPort, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SublistCreate_non_blocking(
    sesID_t sesId,
    int32_t sublistIdx,
    int32_t listLength,
    uint32_t startOffset_ns,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_SublistCreate_TargetOP];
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
  Put32((uint32_t)sublistIdx, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)listLength, &reqBuf_p, &rpcMsgSize);
  Put32(startOffset_ns, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_RegisterFrame_non_blocking(
    sesID_t sesId,
    int32_t* frameID_p,
    int32_t frameSize,
    int32_t generateFCS,
    int32_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_RegisterFrame_TargetOP];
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
  dataStore_p->argStore_p[0] = (void*)frameID_p;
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
  Put32((uint32_t)frameSize, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)generateFCS, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)xmitPriority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_AddFrameToSublist_non_blocking(
    sesID_t sesId,
    int32_t frameID,
    int32_t sublist,
    int32_t sublistIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_AddFrameToSublist_TargetOP];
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
  Put32((uint32_t)frameID, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)sublist, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)sublistIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SendListStart_non_blocking(
    sesID_t sesId,
    uint32_t startTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_SendListStart_TargetOP];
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
  Put32(startTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_UpdateRegisteredFrame_non_blocking(
    sesID_t sesId,
    int32_t frameID,
    int32_t frameEnable,
    int32_t frameSize,
    uint8_t *frameData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_UpdateRegisteredFrame_TargetOP];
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
  Put32((uint32_t)frameID, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)frameEnable, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)frameSize, &reqBuf_p, &rpcMsgSize);
  PutBv(frameData_p, frameSize, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_StopRegisteredFrame_non_blocking(
    sesID_t sesId,
    int32_t frameID,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_SendList_WhatDataArray[SES_StopRegisteredFrame_TargetOP];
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
  Put32((uint32_t)frameID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_sendListServiceCode,
                       SES_SendList_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
