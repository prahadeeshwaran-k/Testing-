/*
 * Copyright (c) 2022 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <endian.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"

#include "RPC_macros.h"

#include "SES_lldp.h"
#include "SES_lldp_common.h"
#include "SES_debug.h"

// Static Function Prototypes *************************************************
static int32_t SES_LLDP_Init_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_Start_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_TxSendNow_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_GetActivePeerIds_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t *peerIdMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_GetAdminConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_SetAdminConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_UpdateTxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvIdentifier_t *tlvId_p,
    uint8_t *tlvData_p,
    uint16_t tlvDataLen,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_RemoveTxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvIdentifier_t *tlvId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_QueryTxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
    SES_LLDP_tlvQueryOut_t *txTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_QueryRxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
    SES_LLDP_tlvQueryOut_t *rxTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_TxEnable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t txInterval,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_TxEnabled_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_RxEnable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_RxEnabled_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_LLDP_GetLocalSystemData_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_localSystemData_t *localSysData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_GetRemoteStatistics_non_blocking(
    sesID_t sesId,
    SES_LLDP_remoteStatistics_t *remoteStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_GetTxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_txStatistics_t *txStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_GetRxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_rxStatistics_t *rxStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_GetPortMac_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_SetPortMac_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_SetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_GetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_ClearRemoteStatistics_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_ClearTxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_LLDP_ClearRxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_LLDP_Init(void) {
  return SES_MX_LLDP_Init(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_LLDP_Start(void) {
  return SES_MX_LLDP_Start(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_LLDP_TxSendNow(SES_mac_t mac) {
  return SES_MX_LLDP_TxSendNow(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_LLDP_GetActivePeerIds(SES_mac_t mac, uint32_t* peerIdMap_p) {
  return SES_MX_LLDP_GetActivePeerIds(DEFAULT_SES_DEVICE_ID, mac, peerIdMap_p);
}

int32_t SES_LLDP_GetAdminConfig(SES_mac_t mac,
                               SES_LLDP_adminConfig_t* adminConfig_p) {
  return SES_MX_LLDP_GetAdminConfig(DEFAULT_SES_DEVICE_ID, mac, adminConfig_p);
}

int32_t SES_LLDP_SetAdminConfig(SES_mac_t mac,
                               SES_LLDP_adminConfig_t* adminConfig_p) {
  return SES_MX_LLDP_SetAdminConfig(DEFAULT_SES_DEVICE_ID, mac, adminConfig_p);
}

int32_t SES_LLDP_UpdateTxTlv(SES_mac_t mac,
                             SES_LLDP_tlvIdentifier_t* tlvId_p,
                             uint8_t* tlvData_p,
                             uint16_t tlvDataLen) {
  return SES_MX_LLDP_UpdateTxTlv(DEFAULT_SES_DEVICE_ID,
                                 mac,
                                 tlvId_p,
                                 tlvData_p,
                                 tlvDataLen);
}

int32_t SES_LLDP_RemoveTxTlv(SES_mac_t mac,
                             SES_LLDP_tlvIdentifier_t* tlvId_p) {
  return SES_MX_LLDP_RemoveTxTlv(DEFAULT_SES_DEVICE_ID, mac, tlvId_p);
}

int32_t SES_LLDP_QueryTxTlv(SES_mac_t mac,
                            SES_LLDP_tlvQueryIn_t* txTlvQueryIn_p,
                            SES_LLDP_tlvQueryOut_t* txTlvQueryOut_p) {
  return SES_MX_LLDP_QueryTxTlv(DEFAULT_SES_DEVICE_ID,
                                mac,
                                txTlvQueryIn_p,
                                txTlvQueryOut_p);
}

int32_t SES_LLDP_QueryRxTlv(SES_mac_t mac,
                            SES_LLDP_tlvQueryIn_t* rxTlvQueryIn_p,
                            SES_LLDP_tlvQueryOut_t* rxTlvQueryOut_p) {
  return SES_MX_LLDP_QueryRxTlv(DEFAULT_SES_DEVICE_ID,
                                mac,
                                rxTlvQueryIn_p,
                                rxTlvQueryOut_p);
}

int32_t SES_LLDP_TxEnable(SES_mac_t mac, uint16_t txInterval, bool enable) {
  return SES_MX_LLDP_TxEnable(DEFAULT_SES_DEVICE_ID, mac, txInterval, enable);
}

int32_t SES_LLDP_TxEnabled(SES_mac_t mac, bool* enabled_p) {
  return SES_MX_LLDP_TxEnabled(DEFAULT_SES_DEVICE_ID, mac, enabled_p);
}

int32_t SES_LLDP_RxEnable(SES_mac_t mac, bool enable) {
  return SES_MX_LLDP_RxEnable(DEFAULT_SES_DEVICE_ID, mac, enable);
}

int32_t SES_LLDP_RxEnabled(SES_mac_t mac, bool* enabled_p) {
  return SES_MX_LLDP_RxEnabled(DEFAULT_SES_DEVICE_ID, mac, enabled_p);
}

int32_t SES_LLDP_GetLocalSystemData(SES_mac_t mac,
                                    SES_LLDP_localSystemData_t* localSysData_p) {
  return SES_MX_LLDP_GetLocalSystemData(DEFAULT_SES_DEVICE_ID,
                                        mac,
                                        localSysData_p);
}

int32_t SES_LLDP_GetRemoteStatistics(SES_LLDP_remoteStatistics_t* remoteStats_p) {

  return SES_MX_LLDP_GetRemoteStatistics(DEFAULT_SES_DEVICE_ID, remoteStats_p);
}

int32_t SES_LLDP_GetTxStatistics(SES_mac_t mac,
                                 SES_LLDP_txStatistics_t* txStats_p) {
  return SES_MX_LLDP_GetTxStatistics(DEFAULT_SES_DEVICE_ID, mac, txStats_p);
}

int32_t SES_LLDP_GetRxStatistics(SES_mac_t mac,
                                 SES_LLDP_rxStatistics_t* rxStats_p) {
  return SES_MX_LLDP_GetRxStatistics(DEFAULT_SES_DEVICE_ID, mac, rxStats_p);
}

int32_t SES_LLDP_ClearRemoteStatistics(void) {

  return SES_MX_LLDP_ClearRemoteStatistics(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_LLDP_ClearTxStatistics(SES_mac_t mac) {
  return SES_MX_LLDP_ClearTxStatistics(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_LLDP_ClearRxStatistics(SES_mac_t mac) {
  return SES_MX_LLDP_ClearRxStatistics(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_LLDP_GetPortMac(SES_mac_t mac, uint8_t *addrBuf_p)
{
  return SES_MX_LLDP_GetPortMac(DEFAULT_SES_DEVICE_ID, mac, addrBuf_p);
}

int32_t SES_LLDP_SetPortMac(SES_mac_t mac, uint8_t *addrBuf_p)
{
  return SES_MX_LLDP_SetPortMac(DEFAULT_SES_DEVICE_ID, mac, addrBuf_p);
}

int32_t SES_LLDP_SetXmitPriority(SES_mac_t mac, uint8_t xmitPriority)
{
  return SES_MX_LLDP_SetXmitPriority(DEFAULT_SES_DEVICE_ID, mac, xmitPriority);
}

int32_t SES_LLDP_GetXmitPriority(SES_mac_t mac)
{
  return SES_MX_LLDP_GetXmitPriority(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_MX_LLDP_Init(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_Init_non_blocking(sesId, NULL, sem, &retVal);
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

int32_t SES_MX_LLDP_Start(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_Start_non_blocking(sesId, NULL, sem, &retVal);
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

int32_t SES_MX_LLDP_TxSendNow(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_TxSendNow_non_blocking(sesId, mac, NULL, sem, &retVal);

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

int32_t SES_MX_LLDP_GetActivePeerIds(sesID_t sesId, SES_mac_t mac, uint32_t *peerIdMap_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetActivePeerIds_non_blocking(sesId,
                                              mac,
                                              peerIdMap_p,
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

int32_t SES_MX_LLDP_GetAdminConfig(sesID_t sesId,
                                   SES_mac_t mac,
                                   SES_LLDP_adminConfig_t* adminConfig_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetAdminConfig_non_blocking(sesId,
                                            mac,
                                            adminConfig_p,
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

int32_t SES_MX_LLDP_SetAdminConfig(sesID_t sesId,
                                   SES_mac_t mac,
                                   SES_LLDP_adminConfig_t *adminConfig_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_SetAdminConfig_non_blocking(sesId,
                                            mac,
                                            adminConfig_p,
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

int32_t SES_MX_LLDP_UpdateTxTlv(sesID_t sesId,
                                SES_mac_t mac,
                                SES_LLDP_tlvIdentifier_t *tlvId_p,
                                uint8_t *tlvData_p,
                                uint16_t tlvDataLen)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_UpdateTxTlv_non_blocking(sesId,
                                         mac,
                                         tlvId_p,
                                         tlvData_p,
                                         tlvDataLen,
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

int32_t SES_MX_LLDP_RemoveTxTlv(sesID_t sesId,
                                SES_mac_t mac,
                                SES_LLDP_tlvIdentifier_t *tlvId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_RemoveTxTlv_non_blocking(sesId,
                                         mac,
                                         tlvId_p,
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

int32_t SES_MX_LLDP_QueryTxTlv(sesID_t sesId,
                               SES_mac_t mac,
                               SES_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
                               SES_LLDP_tlvQueryOut_t *txTlvQueryOut_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_QueryTxTlv_non_blocking(sesId,
                                        mac,
                                        txTlvQueryIn_p,
                                        txTlvQueryOut_p,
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

int32_t SES_MX_LLDP_QueryRxTlv(sesID_t sesId,
                               SES_mac_t mac,
                               SES_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
                               SES_LLDP_tlvQueryOut_t *rxTlvQueryOut_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_QueryRxTlv_non_blocking(sesId,
                                        mac,
                                        rxTlvQueryIn_p,
                                        rxTlvQueryOut_p,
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

int32_t SES_MX_LLDP_TxEnable(sesID_t sesId,
                             SES_mac_t mac,
                             uint16_t txInterval,
                             bool enable)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_TxEnable_non_blocking(sesId,
                                      mac,
                                      txInterval,
                                      enable,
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

int32_t SES_MX_LLDP_TxEnabled(sesID_t sesId, SES_mac_t mac, bool *enabled_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_TxEnabled_non_blocking(sesId,
                                       mac,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_LLDP_RxEnable(sesID_t sesId, SES_mac_t mac, bool enable)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_RxEnable_non_blocking(sesId,
                                      mac,
                                      enable,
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

int32_t SES_MX_LLDP_RxEnabled(sesID_t sesId, SES_mac_t mac, bool *enabled_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_RxEnabled_non_blocking(sesId,
                                       mac,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_LLDP_GetLocalSystemData(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_localSystemData_t *localSysData_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetLocalSystemData_non_blocking(sesId,
                                                mac,
                                                localSysData_p,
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

int32_t SES_MX_LLDP_GetRemoteStatistics(
    sesID_t sesId,
    SES_LLDP_remoteStatistics_t *remoteStats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetRemoteStatistics_non_blocking(sesId,
                                                 remoteStats_p,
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

  if (retVal == SES_PORT_OK && remoteStats_p != NULL) {
    uint32_t *u32 = (uint32_t *)remoteStats_p;
    for (size_t i = 0; i < sizeof(SES_LLDP_remoteStatistics_t) / sizeof(uint32_t); i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;
}

int32_t SES_MX_LLDP_GetTxStatistics(sesID_t sesId,
                                    SES_mac_t mac,
                                    SES_LLDP_txStatistics_t *txStats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetTxStatistics_non_blocking(sesId,
                                             mac,
                                             txStats_p,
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

  if (retVal == SES_PORT_OK && txStats_p != NULL) {
    uint32_t *u32 = (uint32_t *)txStats_p;
    for (size_t i = 0; i < sizeof(SES_LLDP_txStatistics_t) / sizeof(uint32_t); i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;
}

int32_t SES_MX_LLDP_GetRxStatistics(sesID_t sesId,
                                    SES_mac_t mac,
                                    SES_LLDP_rxStatistics_t *rxStats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetRxStatistics_non_blocking(sesId,
                                             mac,
                                             rxStats_p,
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

  if (retVal == SES_PORT_OK && rxStats_p != NULL) {
    uint32_t *u32 = (uint32_t *)rxStats_p;
    for (size_t i = 0; i < sizeof(SES_LLDP_rxStatistics_t) / sizeof(uint32_t); i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;
}

int32_t SES_MX_LLDP_ClearRemoteStatistics(
    sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_ClearRemoteStatistics_non_blocking(sesId,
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

int32_t SES_MX_LLDP_ClearTxStatistics(sesID_t sesId,
                                    SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_ClearTxStatistics_non_blocking(sesId,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_LLDP_ClearRxStatistics(sesID_t sesId,
                                    SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_ClearRxStatistics_non_blocking(sesId,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_LLDP_GetPortMac(sesID_t sesId, SES_mac_t mac, uint8_t *addrBuf_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetPortMac_non_blocking(sesId,
                                        mac,
                                        addrBuf_p,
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

int32_t SES_MX_LLDP_SetPortMac(sesID_t sesId, SES_mac_t mac, uint8_t *addrBuf_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_SetPortMac_non_blocking(sesId,
                                        mac,
                                        addrBuf_p,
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

int32_t SES_MX_LLDP_SetXmitPriority(sesID_t sesId,
                                    SES_mac_t mac,
                                    uint8_t xmitPriority)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_SetXmitPriority_non_blocking(sesId,
                                             mac,
                                             xmitPriority,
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

int32_t SES_MX_LLDP_GetXmitPriority(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LLDP_GetXmitPriority_non_blocking(sesId,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}
// Static Functions ***********************************************************
// TODO: add rentrancy protection

static int32_t SES_LLDP_Init_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_Init_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_Start_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_Start_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_TxSendNow_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_SendNow_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetActivePeerIds_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t *peerIdMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetActivePeerIds_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = peerIdMap_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetAdminConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetAdminConfig_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = adminConfig_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  /* SES_LLDP_adminConfig_t SES_LLDP_adminConfig_t */
  Put32(sizeof(SES_LLDP_adminConfig_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)adminConfig_p->lldpAdminConfig.adminStatus, &reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->lldpAdminConfig.msgFastTx, &reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->lldpAdminConfig.msgTxInterval, &reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->lldpAdminConfig.notificationInterval, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.tlvsTxEnable, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.msgTxHold, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.notificationEnable, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.reInitDelay, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.txCreditMax, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.txFastInit, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.peerSupPerPort, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.enableEndLldpduTlv, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->vlanTagControlInfo, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->vlanTagEn, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->destMacAddr[i], &reqBuf_p, &rpcMsgSize);
  }
  for (i = 0; i < SES_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->portId[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portIdLen, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->portIdSubtype, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_LLDP_PORT_DESC_MAX_LEN; i++) {
    Put8(adminConfig_p->portDesc[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portDescLen, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_SetAdminConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_SetAdminConfig_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  /* SES_LLDP_adminConfig_t SES_LLDP_adminConfig_t */
  Put32(sizeof(SES_LLDP_adminConfig_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)adminConfig_p->lldpAdminConfig.adminStatus, &reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->lldpAdminConfig.msgFastTx, &reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->lldpAdminConfig.msgTxInterval, &reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->lldpAdminConfig.notificationInterval, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.tlvsTxEnable, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.msgTxHold, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.notificationEnable, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.reInitDelay, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.txCreditMax, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.txFastInit, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.peerSupPerPort, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->lldpAdminConfig.enableEndLldpduTlv, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put16(adminConfig_p->vlanTagControlInfo, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->vlanTagEn, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->destMacAddr[i], &reqBuf_p, &rpcMsgSize);
  }
  for (i = 0; i < SES_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->portId[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portIdLen, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->portIdSubtype, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_LLDP_PORT_DESC_MAX_LEN; i++) {
    Put8(adminConfig_p->portDesc[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portDescLen, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_UpdateTxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvIdentifier_t *tlvId_p,
    uint8_t *tlvData_p,
    uint16_t tlvDataLen,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_UpdateTxTlv_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint32_t tlvIdLen = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  tlvIdLen = sizeof(SES_LLDP_tlvType_t) + sizeof(uint8_t) + tlvId_p->infoLen;

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutBv(tlvId_p, (int32_t)tlvIdLen, &reqBuf_p, &rpcMsgSize);
  PutBv(tlvData_p, tlvDataLen, &reqBuf_p, &rpcMsgSize);
  Put16(tlvDataLen, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_RemoveTxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvIdentifier_t *tlvId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_RemoveTxTlv_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint32_t tlvIdLen = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  tlvIdLen = sizeof(SES_LLDP_tlvType_t) + sizeof(uint8_t) + tlvId_p->infoLen;

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutBv(tlvId_p, (int32_t)tlvIdLen, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_QueryTxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
    SES_LLDP_tlvQueryOut_t *txTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_QueryTxTlv_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  uint8_t *temp_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint32_t tlvIdLen = 0;
  uint32_t queryInLen;
  uint32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = txTlvQueryOut_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  // Following args to be put in the buffer --
  //    mac
  //    tlvIdentifier
  //      ->  tlvType
  //      ->  eventType = 0xFF (Dummy)
  //      ->  infoLen
  //      ->  info (EXTRA)

  tlvIdLen = sizeof(SES_LLDP_tlvType_t) + sizeof(uint8_t) +
             txTlvQueryIn_p->tlvId.infoLen;
  queryInLen = tlvIdLen + sizeof(SES_LLDP_uPeerId_t);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* PutBv SES_LLDP_tlvQueryIn_t */
  Put32(queryInLen, &reqBuf_p, &rpcMsgSize);
  Put32(txTlvQueryIn_p->uPeerId, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)txTlvQueryIn_p->tlvId.tlvType, &reqBuf_p, &rpcMsgSize);
  Put8(txTlvQueryIn_p->tlvId.infoLen, &reqBuf_p, &rpcMsgSize);
  temp_p = (uint8_t*)&txTlvQueryIn_p->tlvId.orgSpecTlvInfo;
  for (i = 0; i < txTlvQueryIn_p->tlvId.infoLen; i++) {
    Put8(temp_p[i], &reqBuf_p, &rpcMsgSize);
  }

  /* PutBv SES_LLDP_tlvQueryOut_t */
  Put32(sizeof(SES_LLDP_tlvQueryOut_t), &reqBuf_p, &rpcMsgSize);
  Put16(txTlvQueryOut_p->tlvLen, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_LLDP_TLV_MAX_LEN; i++) {
    Put8(txTlvQueryOut_p->tlvData[i], &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_QueryRxTlv_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
    SES_LLDP_tlvQueryOut_t *rxTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_QueryRxTlv_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  uint8_t *temp_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint32_t tlvIdLen = 0;
  uint32_t queryInLen;
  uint32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = rxTlvQueryOut_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  // Following args to be put in the buffer --
  //    mac
  //    uPeerId
  //    tlvIdentifier
  //      ->  tlvType
  //      ->  eventType = 0xFF (Dummy)
  //      ->  infoLen
  //      ->  info (EXTRA)

  tlvIdLen = sizeof(SES_LLDP_tlvType_t) + sizeof(uint8_t) +
             rxTlvQueryIn_p->tlvId.infoLen;
  queryInLen = tlvIdLen + sizeof(SES_LLDP_uPeerId_t);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* PutBv SES_LLDP_tlvQueryIn_t */
  Put32(queryInLen, &reqBuf_p, &rpcMsgSize);
  Put32(rxTlvQueryIn_p->uPeerId, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)rxTlvQueryIn_p->tlvId.tlvType, &reqBuf_p, &rpcMsgSize);
  Put8(rxTlvQueryIn_p->tlvId.infoLen, &reqBuf_p, &rpcMsgSize);
  temp_p = (uint8_t*)&rxTlvQueryIn_p->tlvId.orgSpecTlvInfo;
  for (i = 0; i < rxTlvQueryIn_p->tlvId.infoLen; i++) {
    Put8(temp_p[i], &reqBuf_p, &rpcMsgSize);
  }

  /* PutBv SES_LLDP_tlvQueryOut_t */
  Put32(sizeof(SES_LLDP_tlvQueryOut_t), &reqBuf_p, &rpcMsgSize);
  Put16(rxTlvQueryOut_p->tlvLen, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < SES_LLDP_TLV_MAX_LEN; i++) {
    Put8(rxTlvQueryOut_p->tlvData[i], &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_TxEnable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t txInterval,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_TxEnable_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(txInterval, &reqBuf_p, &rpcMsgSize);
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_TxEnabled_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_TxEnabled_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = enabled_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_RxEnable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_RxEnable_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_RxEnabled_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_RxEnabled_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = enabled_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetLocalSystemData_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_localSystemData_t *localSysData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetLocalSystemData_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = localSysData_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_LLDP_localSystemData_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetRemoteStatistics_non_blocking(
    sesID_t sesId,
    SES_LLDP_remoteStatistics_t *remoteStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetRemoteStatistics_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = remoteStats_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(SES_LLDP_remoteStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetTxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_txStatistics_t *txStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetTxStatistics_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = txStats_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_LLDP_txStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetRxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_rxStatistics_t *rxStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetRxStatistics_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = rxStats_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_LLDP_rxStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetPortMac_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetPortMac_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->argStore_p[0] = addrBuf_p;
  dataStore_p->numArgs = 1; // 1 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(SES_LLDP_MAC_ADDRESS_LEN, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_SetPortMac_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_SetPortMac_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutMac(addrBuf_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_SetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_SetXmitPriority_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(xmitPriority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_GetXmitPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_GetXmitPriority_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_ClearRemoteStatistics_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_ClrRemoteStatistics_TargetOP];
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
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_ClearTxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_ClrTxStatistics_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_LLDP_ClearRxStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Lldp_WhatDataArray[LLDP_ClrRxStatistics_TargetOP];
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

  // Pointers to be stored in argStore, for return values.
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_lldpServiceCode,
                       SES_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions ********************************************************
