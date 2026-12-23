/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <stdio.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccPreemption.h"
#include "../h_stock/ccPreemptionCommon.h"
#include "../h_stock/ccDebug.h"

#define CC_AECTLV_SYNC_DATA_SIZE (12)

// Static Function Prototypes *************************************************

static int32_t CCPreemptSetSupportNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool support,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSetIgnorePeerNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool ignore,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSetMinFragmentSizeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int minFragmentSize,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSetVerifyPeriodNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t time_MS,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSetVerifyDisableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool disable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSetExpressQueueMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t mask,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetSupportNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetIgnorePeerNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetMinFragmentSizeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetVerifyPeriodNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetVerifyDisableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetExpressQueueMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetVerifyStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetPeerEnableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetPeerSupportedNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetPeerActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptProcessSettingsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptGetConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSetConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptSyncAECTLVNonBlocking(
    ccID_t ccId,
    char *rxData_p,
    char *txData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptCollectStatsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_preemptionStats_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPreemptClearStatsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t CCPreemptSetSupport(CC_mac_t mac, bool support)
{
  return CCMxPreemptSetSupport(DEFAULT_CC_DEVICE_ID, mac, support);
}

int32_t CCPreemptSetIgnorePeer(CC_mac_t mac, bool ignore)
{
  return CCMxPreemptSetIgnorePeer(DEFAULT_CC_DEVICE_ID, mac, ignore);
}

int32_t CCPreemptSetMinFragmentSize(CC_mac_t mac,
                                       int minFragmentSize)
{
  return CCMxPreemptSetMinFragmentSize(DEFAULT_CC_DEVICE_ID,
                                           mac,
                                           minFragmentSize);
}

int32_t CCPreemptSetVerifyPeriod(CC_mac_t mac, uint8_t time_MS)
{
  return CCMxPreemptSetVerifyPeriod(DEFAULT_CC_DEVICE_ID, mac, time_MS);
}

int32_t CCPreemptSetVerifyDisable(CC_mac_t mac,
                                     bool disable)
{
  return CCMxPreemptSetVerifyDisable(DEFAULT_CC_DEVICE_ID, mac, disable);
}

int32_t CCPreemptSetExpressQueueMask(CC_mac_t mac, uint8_t mask)
{
  return CCMxPreemptSetExpressQueueMask(DEFAULT_CC_DEVICE_ID, mac, mask);
}

int32_t CCPreemptGetSupport(CC_mac_t mac)
{
  return CCMxPreemptGetSupport(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetIgnorePeer(CC_mac_t mac)
{
  return CCMxPreemptGetIgnorePeer(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetMinFragmentSize(CC_mac_t mac)
{
  return CCMxPreemptGetMinFragmentSize(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetVerifyPeriod(CC_mac_t mac)
{
  return CCMxPreemptGetVerifyPeriod(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetVerifyDisable(CC_mac_t mac)
{
  return CCMxPreemptGetVerifyDisable(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetExpressQueueMask(CC_mac_t mac)
{
  return CCMxPreemptGetExpressQueueMask(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetActive(CC_mac_t mac)
{
  return CCMxPreemptGetActive(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetVerifyStatus(CC_mac_t mac)
{
  return CCMxPreemptGetVerifyStatus(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetPeerEnable(CC_mac_t mac)
{
  return CCMxPreemptGetPeerEnable(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetPeerSupported(CC_mac_t mac)
{
  return CCMxPreemptGetPeerSupported(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptGetPeerActive(CC_mac_t mac)
{
  return CCMxPreemptGetPeerActive(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCPreemptProcessSettings(void)
{
  return CCMxPreemptProcessSettings(DEFAULT_CC_DEVICE_ID);
}

int32_t CCPreemptGetPreemptionState(
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p)
{
  return CCMxPreemptGetPreemptionState(DEFAULT_CC_DEVICE_ID, mac, state_p);
}

int32_t CCPreemptGetPreemptionConfig(
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  return CCMxPreemptGetPreemptionConfig(DEFAULT_CC_DEVICE_ID,
                                            mac,
                                            config_p);
}

int32_t CCPreemptSetPreemptionConfig(
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  return CCMxPreemptSetPreemptionConfig(DEFAULT_CC_DEVICE_ID,
                                            mac,
                                            config_p);
}

int32_t CCPreemptSyncAECTLV(char* rxData_p, char* txData_p)
{
  return CCMxPreemptSyncAECTLV(DEFAULT_CC_DEVICE_ID,
                                   rxData_p,
                                   txData_p);
}

int32_t CCPreemptCollectStats(CC_mac_t mac,
                                 CC_preemptionStats_t* stats_p)
{
  return CCMxPreemptCollectStats(DEFAULT_CC_DEVICE_ID,
                                     mac,
                                     stats_p);
}

int32_t CCPreemptClearStats(CC_mac_t mac)
{
  return CCMxPreemptClearStats(DEFAULT_CC_DEVICE_ID,
                                   mac);
}


int32_t CCMxPreemptSetSupport(ccID_t ccId,
                                  CC_mac_t mac,
                                  bool support)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetSupportNonBlocking(ccId,
                                           mac,
                                           support,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == CC_PORT_OK) 
  {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT)
    {
      // response timeout/error
      printf("\n\tSES_PORT_TIMEOUT : %X", rv);
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else
  {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxPreemptSetIgnorePeer(ccID_t ccId, CC_mac_t mac, bool ignore)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetIgnorePeerNonBlocking(ccId,
                                              mac,
                                              ignore,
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

int32_t CCMxPreemptSetMinFragmentSize(ccID_t ccId,CC_mac_t mac, int minFragmentSize)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetMinFragmentSizeNonBlocking(ccId,
                                                   mac,
                                                   minFragmentSize,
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

int32_t CCMxPreemptSetVerifyPeriod(ccID_t ccId, CC_mac_t mac, uint8_t time_MS)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetVerifyPeriodNonBlocking(ccId,
                                                mac,
                                                time_MS,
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

int32_t CCMxPreemptSetVerifyDisable(ccID_t ccId,
                                        CC_mac_t mac,
                                        bool disable)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetVerifyDisableNonBlocking(ccId,
                                                 mac,
                                                 disable,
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

int32_t CCMxPreemptSetExpressQueueMask(ccID_t ccId,
                                           CC_mac_t mac,
                                           uint8_t mask)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetExpressQueueMaskNonBlocking(ccId,
                                                    mac,
                                                    mask,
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

int32_t CCMxPreemptGetSupport(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();


  rv = CCPreemptGetSupportNonBlocking(ccId,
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

int32_t CCMxPreemptGetIgnorePeer(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetIgnorePeerNonBlocking(ccId,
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

int32_t CCMxPreemptGetMinFragmentSize(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetMinFragmentSizeNonBlocking(ccId,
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

int32_t CCMxPreemptGetVerifyPeriod(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetVerifyPeriodNonBlocking(ccId,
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

int32_t CCMxPreemptGetVerifyDisable(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetVerifyDisableNonBlocking(ccId,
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

int32_t CCMxPreemptGetExpressQueueMask(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetExpressQueueMaskNonBlocking(ccId,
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

int32_t CCMxPreemptGetActive(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetActiveNonBlocking(ccId,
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

int32_t CCMxPreemptGetVerifyStatus(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetVerifyStatusNonBlocking(ccId,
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

int32_t CCMxPreemptGetPeerEnable(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetPeerEnableNonBlocking(ccId,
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

int32_t CCMxPreemptGetPeerSupported(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetPeerSupportedNonBlocking(ccId,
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

int32_t CCMxPreemptGetPeerActive(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetPeerActiveNonBlocking(ccId,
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

int32_t CCMxPreemptProcessSettings(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptProcessSettingsNonBlocking(ccId,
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

int32_t CCMxPreemptGetPreemptionState(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetStateNonBlocking(ccId,
                                         mac,
                                         state_p,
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

int32_t CCMxPreemptGetPreemptionConfig(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptGetConfigNonBlocking(ccId,
                                          mac,
                                          config_p,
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

int32_t CCMxPreemptSetPreemptionConfig(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSetConfigNonBlocking(ccId,
                                          mac,
                                          config_p,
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

int32_t CCMxPreemptCollectStats(ccID_t ccId,
                                    CC_mac_t mac,
                                    CC_preemptionStats_t *stats_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptCollectStatsNonBlocking(ccId,
                                             mac,
                                             stats_p,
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

int32_t CCMxPreemptClearStats(ccID_t ccId,
    CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptClearStatsNonBlocking(ccId,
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

int32_t CCMxPreemptSyncAECTLV(ccID_t ccId, char *rxData_p, char *txData_p)
{
  int32_t rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPreemptSyncAECTLVNonBlocking(ccId,
                                           rxData_p,
                                           txData_p,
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

// End Functions **************************************************************

// Static Functions ***********************************************************

static int32_t CCPreemptSetSupportNonBlocking(ccID_t ccId,
                                                   CC_mac_t mac,
                                                   bool support,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetSupport_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32((support == true), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSetIgnorePeerNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool ignore,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetIgnorePeer_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(ignore, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSetMinFragmentSizeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int minFragmentSize,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetMinFragmentSize_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32(minFragmentSize, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSetVerifyPeriodNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t time_MS,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetVerifyPeriod_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put8(time_MS, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSetVerifyDisableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool disable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetVerifyDisable_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32((disable == true), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSetExpressQueueMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t mask,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetExpressQueueMask_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put8(mask, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetSupportNonBlocking(ccID_t ccId,
                                                   CC_mac_t mac,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetSupport_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetIgnorePeerNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetIgnorePeer_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetMinFragmentSizeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetMinFragmentSize_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetVerifyPeriodNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetVerifyPeriod_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetVerifyDisableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetVerifyDisable_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetExpressQueueMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetExpressQueueMask_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetActiveNonBlocking(ccID_t ccId,
                                                  CC_mac_t mac,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetActive_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetVerifyStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetVerifyStatus_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetPeerEnableNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetPeerEnable_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetPeerSupportedNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetPeerSupported_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetPeerActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetPeerActive_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptProcessSettingsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_ProcessSettings_TargetOP];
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

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // message requires no args
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptGetStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetState_TargetOP];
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
    dataStore_p->argStore_p[0] = state_p;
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

  // message requires no args
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_frame_preemption_state_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}


static int32_t CCPreemptGetConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_GetConfig_TargetOP];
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
    dataStore_p->argStore_p[0] = config_p;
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

  // message requires no args
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_frame_preemption_config_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSetConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SetConfig_TargetOP];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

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

  // message requires no args
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_frame_preemption_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_frame_preemption_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(config_p->preempt_enabled, &reqBuf_p, &rpcMsgSize);
  Put8(config_p->ignore_peer, &reqBuf_p, &rpcMsgSize);
  Put8(config_p->verify_disable, &reqBuf_p, &rpcMsgSize);
  Put8(config_p->fragment_size, &reqBuf_p, &rpcMsgSize);
  Put32(config_p->verify_period, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_IEEE802_DOT1Q_PREEMPTION_TRAFFIC_CLASSES; i++) {
    Put8(config_p->preemption_table[i].traffic_class, &reqBuf_p, &rpcMsgSize);
    PutPad16(&reqBuf_p, &rpcMsgSize);
    PutPad8(&reqBuf_p, &rpcMsgSize);
    Put32(config_p->preemption_table[i].queue_status, &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptSyncAECTLVNonBlocking(
    ccID_t ccId,
    char *rxData_p,
    char *txData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Preemption_WhatDataArray[PREEMPT_SyncAECTLV_TargetOP];
  int32_t sequenceNumber = CCRpcGetUniqueSequenceNumber();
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = txData_p;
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
  PutBv((void *)rxData_p, CC_AECTLV_SYNC_DATA_SIZE, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)txData_p, CC_AECTLV_SYNC_DATA_SIZE, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptCollectStatsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_preemptionStats_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t *whatDataEntry_p =
      &CC_Preemption_WhatDataArray[PREEMPT_GetStats_TargetOP];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = stats_p;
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

  // message requires no args
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_preemptionStats_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPreemptClearStatsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t *whatDataEntry_p =
      &CC_Preemption_WhatDataArray[PREEMPT_ClrStats_TargetOP];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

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

  // message requires no args
  rpcMsgSize = 0; // size starts at zero
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_preemptionServiceCode,
                       CC_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
