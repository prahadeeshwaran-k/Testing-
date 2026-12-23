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

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"

#include "../h_stock/ccRpcMacros.h"

#include "../h/ccLldp.h"
#include "../h_stock/ccLldpCommon.h"
#include "../h_stock/ccDebug.h"

// Static Function Prototypes *************************************************
static int32_t CCLldpInitNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpTxSendNowNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpGetActivePeerIdsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t *peerIdMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpGetAdminConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpSetAdminConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpUpdateTxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvIdentifier_t *tlvId_p,
    uint8_t *tlvData_p,
    uint16_t tlvDataLen,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpRemoveTxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvIdentifier_t *tlvId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpQueryTxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
    CC_LLDP_tlvQueryOut_t *txTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpQueryRxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
    CC_LLDP_tlvQueryOut_t *rxTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpTxEnableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t txInterval,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpTxEnabledNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpRxEnableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpRxEnabledNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCLldpGetLocalSystemDataNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_localSystemData_t *localSysData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpGetRemoteStatisticsNonBlocking(
    ccID_t ccId,
    CC_LLDP_remoteStatistics_t *remoteStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpGetTxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_txStatistics_t *txStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpGetRxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_rxStatistics_t *rxStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpGetPortMacNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpSetPortMacNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpSetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpGetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpClearRemoteStatisticsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpClearTxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCLldpClearRxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCLldpInit(void) {
  return CCMxLldpInit(DEFAULT_CC_DEVICE_ID);
}

int32_t CCLldpStart(void) {
  return CCMxLldpStart(DEFAULT_CC_DEVICE_ID);
}

int32_t CCLldpTxSendNow(CC_mac_t mac) {
  return CCMxLldpTxSendNow(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCLldpGetActivePeerIds(CC_mac_t mac, uint32_t* peerIdMap_p) {
  return CCMxLldpGetActivePeerIds(DEFAULT_CC_DEVICE_ID, mac, peerIdMap_p);
}

int32_t CCLldpGetAdminConfig(CC_mac_t mac,
                               CC_LLDP_adminConfig_t* adminConfig_p) {
  return CCMxLldpGetAdminConfig(DEFAULT_CC_DEVICE_ID, mac, adminConfig_p);
}

int32_t CCLldpSetAdminConfig(CC_mac_t mac,
                               CC_LLDP_adminConfig_t* adminConfig_p) {
  return CCMxLldpSetAdminConfig(DEFAULT_CC_DEVICE_ID, mac, adminConfig_p);
}

int32_t CCLldpUpdateTxTlv(CC_mac_t mac,
                             CC_LLDP_tlvIdentifier_t* tlvId_p,
                             uint8_t* tlvData_p,
                             uint16_t tlvDataLen) {
  return CCMxLldpUpdateTxTlv(DEFAULT_CC_DEVICE_ID,
                                 mac,
                                 tlvId_p,
                                 tlvData_p,
                                 tlvDataLen);
}

int32_t CCLldpRemoveTxTlv(CC_mac_t mac,
                             CC_LLDP_tlvIdentifier_t* tlvId_p) {
  return CCMxLldpRemoveTxTlv(DEFAULT_CC_DEVICE_ID, mac, tlvId_p);
}

int32_t CCLldpQueryTxTlv(CC_mac_t mac,
                            CC_LLDP_tlvQueryIn_t* txTlvQueryIn_p,
                            CC_LLDP_tlvQueryOut_t* txTlvQueryOut_p) {
  return CCMxLldpQueryTxTlv(DEFAULT_CC_DEVICE_ID,
                                mac,
                                txTlvQueryIn_p,
                                txTlvQueryOut_p);
}

int32_t CCLldpQueryRxTlv(CC_mac_t mac,
                            CC_LLDP_tlvQueryIn_t* rxTlvQueryIn_p,
                            CC_LLDP_tlvQueryOut_t* rxTlvQueryOut_p) {
  return CCMxLldpQueryRxTlv(DEFAULT_CC_DEVICE_ID,
                                mac,
                                rxTlvQueryIn_p,
                                rxTlvQueryOut_p);
}

int32_t CCLldpTxEnable(CC_mac_t mac, uint16_t txInterval, bool enable) {
  return CCMxLldpTxEnable(DEFAULT_CC_DEVICE_ID, mac, txInterval, enable);
}

int32_t CCLldpTxEnabled(CC_mac_t mac, bool* enabled_p) {
  return CCMxLldpTxEnabled(DEFAULT_CC_DEVICE_ID, mac, enabled_p);
}

int32_t CCLldpRxEnable(CC_mac_t mac, bool enable) {
  return CCMxLldpRxEnable(DEFAULT_CC_DEVICE_ID, mac, enable);
}

int32_t CCLldpRxEnabled(CC_mac_t mac, bool* enabled_p) {
  return CCMxLldpRxEnabled(DEFAULT_CC_DEVICE_ID, mac, enabled_p);
}

int32_t CCLldpGetLocalSystemData(CC_mac_t mac,
                                    CC_LLDP_localSystemData_t* localSysData_p) {
  return CCMxLldpGetLocalSystemData(DEFAULT_CC_DEVICE_ID,
                                        mac,
                                        localSysData_p);
}

int32_t CCLldpGetRemoteStatistics(CC_LLDP_remoteStatistics_t* remoteStats_p) {

  return CCMxLldpGetRemoteStatistics(DEFAULT_CC_DEVICE_ID, remoteStats_p);
}

int32_t CCLldpGetTxStatistics(CC_mac_t mac,
                                 CC_LLDP_txStatistics_t* txStats_p) {
  return CCMxLldpGetTxStatistics(DEFAULT_CC_DEVICE_ID, mac, txStats_p);
}

int32_t CCLldpGetRxStatistics(CC_mac_t mac,
                                 CC_LLDP_rxStatistics_t* rxStats_p) {
  return CCMxLldpGetRxStatistics(DEFAULT_CC_DEVICE_ID, mac, rxStats_p);
}

int32_t CCLldpClearRemoteStatistics(void) {

  return CCMxLldpClearRemoteStatistics(DEFAULT_CC_DEVICE_ID);
}

int32_t CCLldpClearTxStatistics(CC_mac_t mac) {
  return CCMxLldpClearTxStatistics(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCLldpClearRxStatistics(CC_mac_t mac) {
  return CCMxLldpClearRxStatistics(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCLldpGetPortMac(CC_mac_t mac, uint8_t *addrBuf_p)
{
  return CCMxLldpGetPortMac(DEFAULT_CC_DEVICE_ID, mac, addrBuf_p);
}

int32_t CCLldpSetPortMac(CC_mac_t mac, uint8_t *addrBuf_p)
{
  return CCMxLldpSetPortMac(DEFAULT_CC_DEVICE_ID, mac, addrBuf_p);
}

int32_t CCLldpSetXmitPriority(CC_mac_t mac, uint8_t xmitPriority)
{
  return CCMxLldpSetXmitPriority(DEFAULT_CC_DEVICE_ID, mac, xmitPriority);
}

int32_t CCLldpGetXmitPriority(CC_mac_t mac)
{
  return CCMxLldpGetXmitPriority(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCMxLldpInit(ccID_t ccId)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpInitNonBlocking(ccId, NULL, sem, &retVal);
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

int32_t CCMxLldpStart(ccID_t ccId)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpStartNonBlocking(ccId, NULL, sem, &retVal);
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

int32_t CCMxLldpTxSendNow(ccID_t ccId, CC_mac_t mac)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpTxSendNowNonBlocking(ccId, mac, NULL, sem, &retVal);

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

int32_t CCMxLldpGetActivePeerIds(ccID_t ccId, CC_mac_t mac, uint32_t *peerIdMap_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetActivePeerIdsNonBlocking(ccId,
                                              mac,
                                              peerIdMap_p,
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

int32_t CCMxLldpGetAdminConfig(ccID_t ccId,
                                   CC_mac_t mac,
                                   CC_LLDP_adminConfig_t* adminConfig_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetAdminConfigNonBlocking(ccId,
                                            mac,
                                            adminConfig_p,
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

int32_t CCMxLldpSetAdminConfig(ccID_t ccId,
                                   CC_mac_t mac,
                                   CC_LLDP_adminConfig_t *adminConfig_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpSetAdminConfigNonBlocking(ccId,
                                            mac,
                                            adminConfig_p,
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

int32_t CCMxLldpUpdateTxTlv(ccID_t ccId,
                                CC_mac_t mac,
                                CC_LLDP_tlvIdentifier_t *tlvId_p,
                                uint8_t *tlvData_p,
                                uint16_t tlvDataLen)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpUpdateTxTlvNonBlocking(ccId,
                                         mac,
                                         tlvId_p,
                                         tlvData_p,
                                         tlvDataLen,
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

int32_t CCMxLldpRemoveTxTlv(ccID_t ccId,
                                CC_mac_t mac,
                                CC_LLDP_tlvIdentifier_t *tlvId_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpRemoveTxTlvNonBlocking(ccId,
                                         mac,
                                         tlvId_p,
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

int32_t CCMxLldpQueryTxTlv(ccID_t ccId,
                               CC_mac_t mac,
                               CC_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
                               CC_LLDP_tlvQueryOut_t *txTlvQueryOut_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpQueryTxTlvNonBlocking(ccId,
                                        mac,
                                        txTlvQueryIn_p,
                                        txTlvQueryOut_p,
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

int32_t CCMxLldpQueryRxTlv(ccID_t ccId,
                               CC_mac_t mac,
                               CC_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
                               CC_LLDP_tlvQueryOut_t *rxTlvQueryOut_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpQueryRxTlvNonBlocking(ccId,
                                        mac,
                                        rxTlvQueryIn_p,
                                        rxTlvQueryOut_p,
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

int32_t CCMxLldpTxEnable(ccID_t ccId,
                             CC_mac_t mac,
                             uint16_t txInterval,
                             bool enable)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpTxEnableNonBlocking(ccId,
                                      mac,
                                      txInterval,
                                      enable,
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

int32_t CCMxLldpTxEnabled(ccID_t ccId, CC_mac_t mac, bool *enabled_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpTxEnabledNonBlocking(ccId,
                                       mac,
                                       enabled_p,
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

int32_t CCMxLldpRxEnable(ccID_t ccId, CC_mac_t mac, bool enable)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpRxEnableNonBlocking(ccId,
                                      mac,
                                      enable,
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

int32_t CCMxLldpRxEnabled(ccID_t ccId, CC_mac_t mac, bool *enabled_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpRxEnabledNonBlocking(ccId,
                                       mac,
                                       enabled_p,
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

int32_t CCMxLldpGetLocalSystemData(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_localSystemData_t *localSysData_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetLocalSystemDataNonBlocking(ccId,
                                                mac,
                                                localSysData_p,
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

int32_t CCMxLldpGetRemoteStatistics(
    ccID_t ccId,
    CC_LLDP_remoteStatistics_t *remoteStats_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetRemoteStatisticsNonBlocking(ccId,
                                                 remoteStats_p,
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

int32_t CCMxLldpGetTxStatistics(ccID_t ccId,
                                    CC_mac_t mac,
                                    CC_LLDP_txStatistics_t *txStats_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetTxStatisticsNonBlocking(ccId,
                                             mac,
                                             txStats_p,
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

int32_t CCMxLldpGetRxStatistics(ccID_t ccId,
                                    CC_mac_t mac,
                                    CC_LLDP_rxStatistics_t *rxStats_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetRxStatisticsNonBlocking(ccId,
                                             mac,
                                             rxStats_p,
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

int32_t CCMxLldpClearRemoteStatistics(
    ccID_t ccId)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpClearRemoteStatisticsNonBlocking(ccId,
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

int32_t CCMxLldpClearTxStatistics(ccID_t ccId,
                                    CC_mac_t mac)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpClearTxStatisticsNonBlocking(ccId,
                                             mac,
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

int32_t CCMxLldpClearRxStatistics(ccID_t ccId,
                                    CC_mac_t mac)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpClearRxStatisticsNonBlocking(ccId,
                                             mac,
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

int32_t CCMxLldpGetPortMac(ccID_t ccId, CC_mac_t mac, uint8_t *addrBuf_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetPortMacNonBlocking(ccId,
                                        mac,
                                        addrBuf_p,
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

int32_t CCMxLldpSetPortMac(ccID_t ccId, CC_mac_t mac, uint8_t *addrBuf_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpSetPortMacNonBlocking(ccId,
                                        mac,
                                        addrBuf_p,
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

int32_t CCMxLldpSetXmitPriority(ccID_t ccId,
                                    CC_mac_t mac,
                                    uint8_t xmitPriority)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpSetXmitPriorityNonBlocking(ccId,
                                             mac,
                                             xmitPriority,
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

int32_t CCMxLldpGetXmitPriority(ccID_t ccId, CC_mac_t mac)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLldpGetXmitPriorityNonBlocking(ccId,
                                             mac,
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
// TODO: add rentrancy protection

static int32_t CCLldpInitNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_Init_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_Start_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpTxSendNowNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_SendNow_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetActivePeerIdsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t *peerIdMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetActivePeerIds_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = peerIdMap_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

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
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetAdminConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
	CC_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetAdminConfig_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = adminConfig_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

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

  rpcMsgSize = 0; // size starts at zero

  Put32(mac, &reqBuf_p, &rpcMsgSize);
  /* CC_LLDP_adminConfig_t CC_LLDP_adminConfig_t */
  Put32(sizeof(CC_LLDP_adminConfig_t), &reqBuf_p, &rpcMsgSize);
  Put32(adminConfig_p->lldpAdminConfig.adminStatus, &reqBuf_p, &rpcMsgSize);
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
  for (i = 0; i < CC_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->destMacAddr[i], &reqBuf_p, &rpcMsgSize);
  }
  for (i = 0; i < CC_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->portId[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portIdLen, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->portIdSubtype, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < CC_LLDP_PORT_DESC_MAX_LEN; i++) {
    Put8(adminConfig_p->portDesc[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portDescLen, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpSetAdminConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_adminConfig_t* adminConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_SetAdminConfig_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  rpcMsgSize = 0; // size starts at zero

  Put32(mac, &reqBuf_p, &rpcMsgSize);
  /* CC_LLDP_adminConfig_t CC_LLDP_adminConfig_t */
  Put32(sizeof(CC_LLDP_adminConfig_t), &reqBuf_p, &rpcMsgSize);
  Put32(adminConfig_p->lldpAdminConfig.adminStatus, &reqBuf_p, &rpcMsgSize);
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
  for (i = 0; i < CC_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->destMacAddr[i], &reqBuf_p, &rpcMsgSize);
  }
  for (i = 0; i < CC_LLDP_MAC_ADDRESS_LEN; i++) {
    Put8(adminConfig_p->portId[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portIdLen, &reqBuf_p, &rpcMsgSize);
  Put8(adminConfig_p->portIdSubtype, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < CC_LLDP_PORT_DESC_MAX_LEN; i++) {
    Put8(adminConfig_p->portDesc[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(adminConfig_p->portDescLen, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpUpdateTxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvIdentifier_t *tlvId_p,
    uint8_t *tlvData_p,
    uint16_t tlvDataLen,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_UpdateTxTlv_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint32_t tlvIdLen = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  rpcMsgSize = 0; // size starts at zero
  tlvIdLen = sizeof(CC_LLDP_tlvType_t) + sizeof(uint8_t) + tlvId_p->infoLen;

  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutBv(tlvId_p, tlvIdLen, &reqBuf_p, &rpcMsgSize);
  PutBv(tlvData_p, tlvDataLen, &reqBuf_p, &rpcMsgSize);
  Put16(tlvDataLen, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpRemoveTxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvIdentifier_t *tlvId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_RemoveTxTlv_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint32_t tlvIdLen = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  rpcMsgSize = 0; // size starts at zero
  tlvIdLen = sizeof(CC_LLDP_tlvType_t) + sizeof(uint8_t) + tlvId_p->infoLen;

  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutBv(tlvId_p, tlvIdLen, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpQueryTxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
    CC_LLDP_tlvQueryOut_t *txTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_QueryTxTlv_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  uint8_t *temp_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint32_t tlvIdLen = 0;
  uint32_t queryInLen;
  uint32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = txTlvQueryOut_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }
  // put args into message
  // Following args to be put in the buffer --
  //    mac
  //    tlvIdentifier
  //      ->  tlvType
  //      ->  eventType = 0xFF (Dummy)
  //      ->  infoLen
  //      ->  info (EXTRA)

  rpcMsgSize = 0; // size starts at zero
  tlvIdLen = sizeof(CC_LLDP_tlvType_t) + sizeof(uint8_t) +
             txTlvQueryIn_p->tlvId.infoLen;
  queryInLen = tlvIdLen + sizeof(CC_LLDP_uPeerId_t);

  Put32(mac, &reqBuf_p, &rpcMsgSize);

  /* PutBv CC_LLDP_tlvQueryIn_t */
  Put32(queryInLen, &reqBuf_p, &rpcMsgSize);
  Put32(txTlvQueryIn_p->uPeerId, &reqBuf_p, &rpcMsgSize);
  Put32(txTlvQueryIn_p->tlvId.tlvType, &reqBuf_p, &rpcMsgSize);
  Put8(txTlvQueryIn_p->tlvId.infoLen, &reqBuf_p, &rpcMsgSize);
  temp_p = (uint8_t*)&txTlvQueryIn_p->tlvId.orgSpecTlvInfo;
  for (i = 0; i < txTlvQueryIn_p->tlvId.infoLen; i++) {
    Put8(temp_p[i], &reqBuf_p, &rpcMsgSize);
  }

  /* PutBv CC_LLDP_tlvQueryOut_t */
  Put32(sizeof(CC_LLDP_tlvQueryOut_t), &reqBuf_p, &rpcMsgSize);
  Put16(txTlvQueryOut_p->tlvLen, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < CC_LLDP_TLV_MAX_LEN; i++) {
    Put8(txTlvQueryOut_p->tlvData[i], &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpQueryRxTlvNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
    CC_LLDP_tlvQueryOut_t *rxTlvQueryOut_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_QueryRxTlv_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  uint8_t *temp_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint32_t tlvIdLen = 0;
  uint32_t queryInLen;
  uint32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = rxTlvQueryOut_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }
  // put args into message
  // Following args to be put in the buffer --
  //    mac
  //    uPeerId
  //    tlvIdentifier
  //      ->  tlvType
  //      ->  eventType = 0xFF (Dummy)
  //      ->  infoLen
  //      ->  info (EXTRA)

  rpcMsgSize = 0; // size starts at zero
  tlvIdLen = sizeof(CC_LLDP_tlvType_t) + sizeof(uint8_t) +
             rxTlvQueryIn_p->tlvId.infoLen;
  queryInLen = tlvIdLen + sizeof(CC_LLDP_uPeerId_t);

  Put32(mac, &reqBuf_p, &rpcMsgSize);

  /* PutBv CC_LLDP_tlvQueryIn_t */
  Put32(queryInLen, &reqBuf_p, &rpcMsgSize);
  Put32(rxTlvQueryIn_p->uPeerId, &reqBuf_p, &rpcMsgSize);
  Put32(rxTlvQueryIn_p->tlvId.tlvType, &reqBuf_p, &rpcMsgSize);
  Put8(rxTlvQueryIn_p->tlvId.infoLen, &reqBuf_p, &rpcMsgSize);
  temp_p = (uint8_t*)&rxTlvQueryIn_p->tlvId.orgSpecTlvInfo;
  for (i = 0; i < rxTlvQueryIn_p->tlvId.infoLen; i++) {
    Put8(temp_p[i], &reqBuf_p, &rpcMsgSize);
  }

  /* PutBv CC_LLDP_tlvQueryOut_t */
  Put32(sizeof(CC_LLDP_tlvQueryOut_t), &reqBuf_p, &rpcMsgSize);
  Put16(rxTlvQueryOut_p->tlvLen, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < CC_LLDP_TLV_MAX_LEN; i++) {
    Put8(rxTlvQueryOut_p->tlvData[i], &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpTxEnableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t txInterval,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_TxEnable_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  rpcMsgSize = 0; // size starts at zero

  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(txInterval, &reqBuf_p, &rpcMsgSize);
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpTxEnabledNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_TxEnabled_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = enabled_p;
    dataStore_p->numArgs = 1; // so nothing in arg store...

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
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpRxEnableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_RxEnable_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  rpcMsgSize = 0; // size starts at zero

  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpRxEnabledNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_RxEnabled_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = enabled_p;
    dataStore_p->numArgs = 1; // so nothing in arg store...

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
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetLocalSystemDataNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_localSystemData_t *localSysData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetLocalSystemData_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = localSysData_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_LLDP_localSystemData_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetRemoteStatisticsNonBlocking(
    ccID_t ccId,
    CC_LLDP_remoteStatistics_t *remoteStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetRemoteStatistics_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = remoteStats_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  Put32(sizeof(CC_LLDP_remoteStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetTxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_txStatistics_t *txStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetTxStatistics_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = txStats_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_LLDP_txStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetRxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_LLDP_rxStatistics_t *rxStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetRxStatistics_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = rxStats_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_LLDP_rxStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetPortMacNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetPortMac_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->argStore_p[0] = addrBuf_p;
    dataStore_p->numArgs = 1; // 1 pointers saved in argStore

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
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(CC_LLDP_MAC_ADDRESS_LEN, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpSetPortMacNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_SetPortMac_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutMac(addrBuf_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpSetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_SetXmitPriority_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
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
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(xmitPriority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpGetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_GetXmitPriority_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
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
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpClearRemoteStatisticsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_ClrRemoteStatistics_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpClearTxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_ClrTxStatistics_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCLldpClearRxStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Lldp_WhatDataArray[LLDP_ClrRxStatistics_TargetOP];
  int32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0; // size starts at zero

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  sequenceNumber = CCRpcGetUniqueSequenceNumber();
  reqBuf_p = CCRpcGetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }
  txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // Pointers to be stored in argStore, for return values.
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;

  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_lldpServiceCode,
                       CC_Lldp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions ********************************************************
