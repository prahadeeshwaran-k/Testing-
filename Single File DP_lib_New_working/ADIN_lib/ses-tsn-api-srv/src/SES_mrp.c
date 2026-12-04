/*
* Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc.
* and its licensors.
*
*/

#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <endian.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SMP_eth_fork.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_mrp.h"
#include "SES_mrp_common.h"
#include "SES_debug.h"

#include "SES_ROUTE_library.h"

// Static Function Prototypes *************************************************
static int32_t SES_MrpStart_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpGetInstanceConfig_non_blocking(
    sesID_t sesId,
    SES_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpSetInstanceConfig_non_blocking(
    sesID_t sesId,
    SES_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpGetRingPortInfo_non_blocking(
    sesID_t sesId,
    SES_mrpPortInfo_t *rPort1Info_p,
    SES_mrpPortInfo_t *rPort2Info_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpSetRingPorts_non_blocking(
    sesID_t sesId,
    SES_mac_t rPort1Mac,
    SES_mac_t rPort2Mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpGetBestManagerInfo_non_blocking(
    sesID_t sesId,
    SES_mrpManagerInfo_t *bstMgrInfo_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpGetDomainStatistics_non_blocking(
    sesID_t sesId,
    SES_mrpStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpResetRoundTripDelays_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpGetDomainError_non_blocking(
    sesID_t sesId,
    SES_mrpErrors_t *errors_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpClearDomainError_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpSetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpGetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MrpVerifyEnabled_non_blocking(
    sesID_t sesId,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_MrpStart(void)
{
  return SES_MX_MrpStart(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_MrpGetInstanceConfig(SES_mrpInstanceInfo_t *config_p)
{
  return SES_MX_MrpGetInstanceConfig(DEFAULT_SES_DEVICE_ID, config_p);
}

int32_t SES_MrpSetInstanceConfig(SES_mrpInstanceInfo_t *config_p)
{
  return SES_MX_MrpSetInstanceConfig(DEFAULT_SES_DEVICE_ID, config_p);
}

int32_t SES_MrpResetRoundTripDelays(void)
{
  return SES_MX_MrpResetRoundTripDelays(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_MrpGetRingPortInfo(SES_mrpPortInfo_t *rPort1Info_p,
                               SES_mrpPortInfo_t *rPort2Info_p)
{
  return SES_MX_MrpGetRingPortInfo(DEFAULT_SES_DEVICE_ID,
                                   rPort1Info_p,
                                   rPort2Info_p);
}

int32_t SES_MrpSetRingPorts(SES_mac_t rPort1Mac, SES_mac_t rPort2Mac)
{
  return SES_MX_MrpSetRingPorts(DEFAULT_SES_DEVICE_ID, rPort1Mac, rPort2Mac);
}

int32_t SES_MrpGetBestManagerInfo(SES_mrpManagerInfo_t *bstMgrInfo_p)
{
  return SES_MX_MrpGetBestManagerInfo(DEFAULT_SES_DEVICE_ID, bstMgrInfo_p);
}

int32_t SES_MrpGetDomainError(SES_mrpErrors_t *errors_p)
{
  return SES_MX_MrpGetDomainError(DEFAULT_SES_DEVICE_ID, errors_p);
}

int32_t SES_MrpClearDomainError(void)
{
  return SES_MX_MrpClearDomainError(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_MrpGetDomainStatistics(SES_mrpStatistics_t *stats_p)
{
  return SES_MX_MrpGetDomainStatistics(DEFAULT_SES_DEVICE_ID, stats_p);
}

int32_t SES_MrpSetXmitPriority(SES_mac_t mac, uint8_t xmitPriority)
{
  return SES_MX_MrpSetXmitPriority(DEFAULT_SES_DEVICE_ID, mac, xmitPriority);
}

int32_t SES_MrpGetXmitPriority(SES_mac_t mac)
{
  return SES_MX_MrpGetXmitPriority(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_MrpVerifyEnabled(bool *enabled_p)
{
  return SES_MX_MrpVerifyEnabled(DEFAULT_SES_DEVICE_ID, enabled_p);
}

int32_t SES_MX_MrpStart(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpStart_non_blocking(sesId,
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

int32_t SES_MX_MrpGetInstanceConfig(sesID_t sesId,
                                    SES_mrpInstanceInfo_t *config_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpGetInstanceConfig_non_blocking(sesId,
                                             config_p,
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

int32_t SES_MX_MrpSetInstanceConfig(sesID_t sesId,
                                    SES_mrpInstanceInfo_t *config_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpSetInstanceConfig_non_blocking(sesId,
                                             config_p,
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

int32_t SES_MX_MrpGetRingPortInfo(sesID_t sesId,
                                  SES_mrpPortInfo_t *rPort1Info_p,
                                  SES_mrpPortInfo_t *rPort2Info_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpGetRingPortInfo_non_blocking(sesId,
                                           rPort1Info_p,
                                           rPort2Info_p,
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

int32_t SES_MX_MrpSetRingPorts(sesID_t sesId,
                               SES_mac_t rPort1Mac,
                               SES_mac_t rPort2Mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpSetRingPorts_non_blocking(sesId,
                                        rPort1Mac,
                                        rPort2Mac,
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

int32_t SES_MX_MrpGetBestManagerInfo(sesID_t sesId,
                                     SES_mrpManagerInfo_t *bstMgrInfo_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpGetBestManagerInfo_non_blocking(sesId,
                                           bstMgrInfo_p,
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

  if (retVal == SES_PORT_OK && bstMgrInfo_p != NULL) {
    bstMgrInfo_p->priority = le16toh(bstMgrInfo_p->priority);
  }

  return retVal;

}

int32_t SES_MX_MrpGetDomainError(sesID_t sesId,
                                 SES_mrpErrors_t *errors_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpGetDomainError_non_blocking(sesId,
                                          errors_p,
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

int32_t SES_MX_MrpGetDomainStatistics(sesID_t sesId,
                                      SES_mrpStatistics_t *stats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpGetDomainStatistics_non_blocking(sesId,
                                               stats_p,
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

  if (retVal == SES_PORT_OK && stats_p != NULL) {
    uint32_t *u32 = (uint32_t *)stats_p;
    for (size_t i = 0; i < sizeof(SES_mrpStatistics_t) / sizeof(uint32_t); i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;

}

int32_t SES_MX_MrpClearDomainError(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpClearDomainError_non_blocking(sesId,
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

int32_t SES_MX_MrpResetRoundTripDelays(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpResetRoundTripDelays_non_blocking(sesId,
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

int32_t SES_MX_MrpSetXmitPriority(sesID_t sesId,
                                  SES_mac_t mac,
                                  uint8_t xmitPriority)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpSetXmitPriority_non_blocking(sesId,
                                           mac,
                                           xmitPriority,
                                           NULL,
                                           sem,
                                           &retVal );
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

int32_t SES_MX_MrpGetXmitPriority(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpGetXmitPriority_non_blocking(sesId,
                                           mac,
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

int32_t SES_MX_MrpVerifyEnabled(sesID_t sesId,
                                bool *enabled_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MrpVerifyEnabled_non_blocking(sesId,
                                         enabled_p,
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

// Static Functions ***********************************************************

static int32_t SES_MrpStart_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpStart_TargetOP];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpGetInstanceConfig_non_blocking(
    sesID_t sesId,
    SES_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpGetInstanceConfig_TargetOP];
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
  dataStore_p->argStore_p[0] = config_p;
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

  /* SES_instanceInfo_t */
  Put32(sizeof(SES_mrpInstanceInfo_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpSetInstanceConfig_non_blocking(
    sesID_t sesId,
    SES_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpSetInstanceConfig_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint8_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = config_p;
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

  /* SES_instanceInfo_t */
  Put32(sizeof(SES_mrpInstanceInfo_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_MRP_OUI_SIZE; i++)
    Put8(config_p->oui[i], &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_MRP_DOMAIN_UUID_SIZE; i++)
    Put8(config_p->domainUUID[i], &reqBuf_p, &rpcMsgSize);
  Put8(config_p->reactOnLinkChange, &reqBuf_p, &rpcMsgSize);
  Put8(config_p->isBlockedSupported, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  Put16(config_p->priority, &reqBuf_p, &rpcMsgSize);
  Put16(config_p->domainVlanID, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)config_p->ringRole, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)config_p->autoMgrActiveRole, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)config_p->ringState, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)config_p->recoveryRate, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_MrpGetRingPortInfo_non_blocking(
    sesID_t sesId,
    SES_mrpPortInfo_t *rPort1Info_p,
    SES_mrpPortInfo_t *rPort2Info_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpGetRingPortInfo_TargetOP];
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
  dataStore_p->argStore_p[0] = rPort1Info_p;
  dataStore_p->argStore_p[1] = rPort2Info_p;
  dataStore_p->numArgs = 2; // 2 pointers saved in argStore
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

  /* SES_port_t */
  Put32(sizeof(SES_mrpPortInfo_t), &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_mrpPortInfo_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpSetRingPorts_non_blocking(
    sesID_t sesId,
    SES_mac_t rPort1Mac,
    SES_mac_t rPort2Mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpSetRingPorts_TargetOP];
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
  dataStore_p->numArgs = 0; // no pointer saved in argStore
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

  Put32((uint32_t)rPort1Mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)rPort2Mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpGetBestManagerInfo_non_blocking(
    sesID_t sesId,
    SES_mrpManagerInfo_t *bstMgrInfo_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpGetBestManagerInfo_TargetOP];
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
  dataStore_p->argStore_p[0] = bstMgrInfo_p;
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

  /* SES_managerInfo_t */
  Put32(sizeof(SES_mrpManagerInfo_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpResetRoundTripDelays_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpResetRoundTripDelays_TargetOP];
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
  dataStore_p->numArgs = 0; // no output pointers saved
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
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpGetDomainStatistics_non_blocking(
    sesID_t sesId,
    SES_mrpStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpGetDomainStatistics_TargetOP];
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
  dataStore_p->argStore_p[0] = stats_p;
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

  /* SES_statistics_t */
  Put32(sizeof(SES_mrpStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_MrpGetDomainError_non_blocking(
    sesID_t sesId,
    SES_mrpErrors_t *errors_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpGetDomainError_TargetOP];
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
  dataStore_p->argStore_p[0] = errors_p;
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

  /* SES_errors_t */
  Put32(sizeof(SES_mrpErrors_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpClearDomainError_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpClearDomainError_TargetOP];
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
  dataStore_p->numArgs = 0; // no output pointers saved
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
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_MrpSetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p )
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpSetXmitPriority_TargetOP];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize );
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize );
  Put8(xmitPriority, &reqBuf_p, &rpcMsgSize );

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p );
  return rv;
}

static int32_t SES_MrpGetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p )
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpGetXmitPriority_TargetOP];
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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize );
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize );

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p );
  return rv;
}

static int32_t SES_MrpVerifyEnabled_non_blocking(
    sesID_t sesId,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MRP_WhatDataArray[SES_MrpVerifyEnabled_TargetOP];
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
  dataStore_p->argStore_p[0] = enabled_p;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mrpServiceCode,
                       SES_MRP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

// End Static Functions ********************************************************
