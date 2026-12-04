/*
 * Copyright (c) 2024 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
 */

// Includes *******************************************************************
#include <stdlib.h>

#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_igmp.h"
#include "SES_igmp_common.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
#define SES_BLOCK_TIMEOUT  (2500)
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

static int32_t SES_IgmpEnable_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_IgmpDisable_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_IgmpSetGroupTimeout_non_blocking(
    sesID_t sesId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_IgmpSetRouterTimeout_non_blocking(
    sesID_t sesId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_IgmpGetStatus_non_blocking(
    sesID_t sesId,
    SES_igmpStatus_t *status_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t SES_IgmpEnable(void)
{
  return SES_MX_IgmpEnable(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_IgmpDisable(void)
{
  return SES_MX_IgmpDisable(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_IgmpSetGroupTimeout(uint32_t seconds)
{
  return SES_MX_IgmpSetGroupTimeout(DEFAULT_SES_DEVICE_ID, seconds);
}

int32_t SES_IgmpSetRouterTimeout(uint32_t seconds)
{
  return SES_MX_IgmpSetRouterTimeout(DEFAULT_SES_DEVICE_ID, seconds);
}

int32_t SES_IgmpGetStatus(SES_igmpStatus_t *status_p)
{
  return SES_MX_IgmpGetStatus(DEFAULT_SES_DEVICE_ID, status_p);
}

int32_t SES_MX_IgmpEnable(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_IgmpEnable_non_blocking(
     sesId,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_IgmpDisable(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_IgmpDisable_non_blocking(
     sesId,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_IgmpSetGroupTimeout(sesID_t sesId, uint32_t seconds)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_IgmpSetGroupTimeout_non_blocking(
     sesId,
     seconds,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_IgmpSetRouterTimeout(sesID_t sesId, uint32_t seconds)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_IgmpSetRouterTimeout_non_blocking(
     sesId,
     seconds,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_IgmpGetStatus(sesID_t sesId, SES_igmpStatus_t *status_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_IgmpGetStatus_non_blocking(
     sesId,
     status_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

static int32_t SES_IgmpEnable_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Igmp_WhatDataArray[SES_Enable_TargetOP_1];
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

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_igmpServiceCode,
                       SES_Igmp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_IgmpDisable_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Igmp_WhatDataArray[SES_Disable_TargetOP_1];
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

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_igmpServiceCode,
                       SES_Igmp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_IgmpSetGroupTimeout_non_blocking(
    sesID_t sesId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Igmp_WhatDataArray[SES_GroupTimeout_TargetOP_1];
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

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(seconds, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_igmpServiceCode,
                       SES_Igmp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_IgmpSetRouterTimeout_non_blocking(
    sesID_t sesId,
    uint32_t seconds,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Igmp_WhatDataArray[SES_RouterTimeout_TargetOP_1];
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

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(seconds, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_igmpServiceCode,
                       SES_Igmp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_IgmpGetStatus_non_blocking(
    sesID_t sesId,
    SES_igmpStatus_t *status_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Igmp_WhatDataArray[SES_GetStatus_TargetOP_1];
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

  // save pointer arg
  dataStore_p->argStore_p[0] = status_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(SES_igmpStatus_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_igmpServiceCode,
                       SES_Igmp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
