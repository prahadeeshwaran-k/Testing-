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
#include "SMP_eth_fork.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_logical_mac.h"
#include "SES_logical_mac_common.h"
#include "SES_debug.h"

#include "SES_ROUTE_library.h"

// The size of SES_logicalMacConfig_t is fixed at 12 bytes
// to ensure consistency across 32-bit and 64-bit builds
#define SES_LOGICAL_MAC_CONFIG_SIZE  (12)

// Static Function Prototypes *************************************************
static int32_t SES_AddLogicalMac_non_blocking(
    sesID_t sesId,
    SES_logicalMacConfig_t *logicalMacConfig_p,
    SES_logicalMacReturns_t *logicalMacReturns_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_DeleteLogicalMac_non_blocking(sesID_t sesId,
                                                 int8_t entryIndex,
                                                 uint8_t *entryMacAddress_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p);

static int32_t SES_ConfigureLogicalMacFrame_non_blocking(sesID_t sesId,
                                                         uint8_t *tempAddr_p,
                                                         SES_mac_t mac,
                                                         uint8_t useDeviceMac,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p);

static int32_t SES_ApplyForwardMask_non_blocking(sesID_t sesId,
                                                 SES_mac_t mac,
                                                 uint8_t portMap,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_AddLogicalMac(SES_logicalMacConfig_t *logicalMacConfig_p,
                          SES_logicalMacReturns_t *logicalMacReturns_p)
{
  return SES_MX_AddLogicalMac(DEFAULT_SES_DEVICE_ID,
                              logicalMacConfig_p,
                              logicalMacReturns_p);
}

int32_t SES_DeleteLogicalMac(int8_t entryIndex,
                             uint8_t *entryMacAddress_p)
{
  return SES_MX_DeleteLogicalMac(DEFAULT_SES_DEVICE_ID,
                                 entryIndex,
                                 entryMacAddress_p);
}

int32_t SES_ConfigureLogicalMacFrame(uint8_t *tempAddr_p,
                                     SES_mac_t mac,
                                     uint8_t useDeviceMac)
{
  return SES_MX_ConfigureLogicalMacFrame(DEFAULT_SES_DEVICE_ID,
                                         tempAddr_p,
                                         mac,
                                         useDeviceMac);
}

int32_t SES_ApplyForwardMask(SES_mac_t mac, uint8_t portMap) {
  return SES_MX_ApplyForwardMask(DEFAULT_SES_DEVICE_ID, mac, portMap);
}

int32_t SES_MX_AddLogicalMac(sesID_t sesId,
                             SES_logicalMacConfig_t *logicalMacConfig_p,
                             SES_logicalMacReturns_t *logicalMacReturns_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddLogicalMac_non_blocking(sesId,
                                      logicalMacConfig_p,
                                      logicalMacReturns_p,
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

int32_t SES_MX_DeleteLogicalMac(sesID_t sesId,
                                int8_t entryIndex,
                                uint8_t *entryMacAddress_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_DeleteLogicalMac_non_blocking(sesId,
                                         entryIndex,
                                         entryMacAddress_p,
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

int32_t SES_MX_ConfigureLogicalMacFrame(sesID_t sesId,
                                        uint8_t *tempAddr_p,
                                        SES_mac_t mac,
                                        uint8_t useDeviceMac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ConfigureLogicalMacFrame_non_blocking(sesId,
                                                 tempAddr_p,
                                                 mac,
                                                 useDeviceMac,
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

int32_t SES_MX_ApplyForwardMask(sesID_t sesId,
                                SES_mac_t mac,
                                uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ApplyForwardMask_non_blocking(sesId,
                                         mac,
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

static int32_t SES_AddLogicalMac_non_blocking(
    sesID_t sesId,
    SES_logicalMacConfig_t *logicalMacConfig_p,
    SES_logicalMacReturns_t *logicalMacReturns_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_LogicalMac_WhatDataArray[SES_AddLogicalMac_TargetOP_1];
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
  dataStore_p->argStore_p[0] = logicalMacReturns_p;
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

  /* SES_logicalMacConfig_t */
  Put32(SES_LOGICAL_MAC_CONFIG_SIZE, &reqBuf_p, &rpcMsgSize);
  PutMac(logicalMacConfig_p->logicalMac, &reqBuf_p, &rpcMsgSize);
  Put8(logicalMacConfig_p->portMap, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)logicalMacConfig_p->deviceLinkPort, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  /* SES_logicalMacReturns_t */
  Put32(sizeof(SES_logicalMacReturns_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_logicalMacServiceCode,
                       SES_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  if ((rv == SES_PORT_OK) &&
      (logicalMacConfig_p->rxLogicalMacCallback)) {
    /* Add callback for rx frames with logical mac address */
    SES_RxStackProcessorFramesByMac(
      logicalMacConfig_p->logicalMac,
      (SES_rxCallback_tp)logicalMacConfig_p->rxLogicalMacCallback,
      NULL);
  }

  return rv;
}


static int32_t SES_DeleteLogicalMac_non_blocking(sesID_t sesId,
                                                 int8_t entryIndex,
                                                 uint8_t *entryMacAddress_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_LogicalMac_WhatDataArray[SES_DeleteLogicalMac_TargetOP_1];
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
  Put8((uint8_t)entryIndex, &reqBuf_p, &rpcMsgSize);
  PutMac(entryMacAddress_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_logicalMacServiceCode,
                       SES_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  if ((rv == SES_PORT_OK) &&
     (entryIndex >= 0)) {
    /* Add callback for rx frames with logical mac address */
    SMP_ForkRemoveMAC(entryMacAddress_p);
  }

  return rv;
}

static int32_t SES_ConfigureLogicalMacFrame_non_blocking(sesID_t sesId,
                                                         uint8_t *tempAddr_p,
                                                         SES_mac_t mac,
                                                         uint8_t useDeviceMac,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_LogicalMac_WhatDataArray[SES_ConfigureLogicalMacFrame_TargetOP_1];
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
  PutMac(tempAddr_p, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(useDeviceMac, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_logicalMacServiceCode,
                       SES_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_ApplyForwardMask_non_blocking(sesID_t sesId,
                                                 SES_mac_t mac,
                                                 uint8_t portMap,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_LogicalMac_WhatDataArray[SES_ApplyForwardMask_TargetOP_1];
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_logicalMacServiceCode,
                       SES_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
