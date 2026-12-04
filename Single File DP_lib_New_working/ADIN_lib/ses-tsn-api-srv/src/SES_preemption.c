/*
 * Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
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

#include "SES_preemption.h"
#include "SES_preemption_common.h"
#include "SES_debug.h"

#define SES_AECTLV_SYNC_DATA_SIZE (12)

// Static Function Prototypes *************************************************

static int32_t SES_PREEMPT_SetSupport_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool support,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SetIgnorePeer_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool ignore,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SetMinFragmentSize_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int minFragmentSize,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SetVerifyPeriod_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t time_MS,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SetVerifyDisable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool disable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SetExpressQueueMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t mask,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetSupport_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetIgnorePeer_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetMinFragmentSize_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetVerifyPeriod_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetVerifyDisable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetExpressQueueMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetVerifyStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetPeerEnable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetPeerSupported_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetPeerActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_ProcessSettings_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_GetConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SetConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_SyncAECTLV_non_blocking(
    sesID_t sesId,
    char *rxData_p,
    char *txData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_CollectStats_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_preemptionStats_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PREEMPT_ClearStats_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t SES_PREEMPT_SetSupport(SES_mac_t mac, bool support)
{
  return SES_MX_PREEMPT_SetSupport(DEFAULT_SES_DEVICE_ID, mac, support);
}

int32_t SES_PREEMPT_SetIgnorePeer(SES_mac_t mac, bool ignore)
{
  return SES_MX_PREEMPT_SetIgnorePeer(DEFAULT_SES_DEVICE_ID, mac, ignore);
}

int32_t SES_PREEMPT_SetMinFragmentSize(SES_mac_t mac,
                                       int minFragmentSize)
{
  return SES_MX_PREEMPT_SetMinFragmentSize(DEFAULT_SES_DEVICE_ID,
                                           mac,
                                           minFragmentSize);
}

int32_t SES_PREEMPT_SetVerifyPeriod(SES_mac_t mac, uint8_t time_MS)
{
  return SES_MX_PREEMPT_SetVerifyPeriod(DEFAULT_SES_DEVICE_ID, mac, time_MS);
}

int32_t SES_PREEMPT_SetVerifyDisable(SES_mac_t mac,
                                     bool disable)
{
  return SES_MX_PREEMPT_SetVerifyDisable(DEFAULT_SES_DEVICE_ID, mac, disable);
}

int32_t SES_PREEMPT_SetExpressQueueMask(SES_mac_t mac, uint8_t mask)
{
  return SES_MX_PREEMPT_SetExpressQueueMask(DEFAULT_SES_DEVICE_ID, mac, mask);
}

int32_t SES_PREEMPT_GetSupport(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetSupport(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetIgnorePeer(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetIgnorePeer(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetMinFragmentSize(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetMinFragmentSize(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetVerifyPeriod(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetVerifyPeriod(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetVerifyDisable(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetVerifyDisable(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetExpressQueueMask(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetExpressQueueMask(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetActive(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetActive(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetVerifyStatus(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetVerifyStatus(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetPeerEnable(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetPeerEnable(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetPeerSupported(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetPeerSupported(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_GetPeerActive(SES_mac_t mac)
{
  return SES_MX_PREEMPT_GetPeerActive(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_PREEMPT_ProcessSettings(void)
{
  return SES_MX_PREEMPT_ProcessSettings(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_PREEMPT_GetPreemptionState(
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p)
{
  return SES_MX_PREEMPT_GetPreemptionState(DEFAULT_SES_DEVICE_ID, mac, state_p);
}

int32_t SES_PREEMPT_GetPreemptionConfig(
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  return SES_MX_PREEMPT_GetPreemptionConfig(DEFAULT_SES_DEVICE_ID,
                                            mac,
                                            config_p);
}

int32_t SES_PREEMPT_SetPreemptionConfig(
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  return SES_MX_PREEMPT_SetPreemptionConfig(DEFAULT_SES_DEVICE_ID,
                                            mac,
                                            config_p);
}

int32_t SES_PREEMPT_SyncAECTLV(char* rxData_p, char* txData_p)
{
  return SES_MX_PREEMPT_SyncAECTLV(DEFAULT_SES_DEVICE_ID,
                                   rxData_p,
                                   txData_p);
}


#if 0
int32_t SES_PREEMPT_CollectStats(SES_mac_t mac,
                                 SES_preemptionStats_t* stats_p)
{
  return SES_MX_PREEMPT_CollectStats(DEFAULT_SES_DEVICE_ID,
                                     mac,
                                     stats_p);
}
#endif


int32_t SES_PREEMPT_CollectStats(SES_mac_t mac,
                                 SES_preemptionStats_t* stats_p)
{
  // 1. Call the original MX function and capture the return value
  int32_t retVal = SES_MX_PREEMPT_CollectStats(DEFAULT_SES_DEVICE_ID,
                                               mac,
                                               stats_p);

  // 2. If successful and the pointer is valid, swap the data fields
  // Note: Replace SES_PORT_OK with 0 if your code uses 0 for success
  if (retVal == SES_PORT_OK && stats_p != NULL) {
    stats_p->supported               = __builtin_bswap32(stats_p->supported);
    stats_p->verifyStatus            = (SES_preemptionVerifyStatus_t)__builtin_bswap32((uint32_t)stats_p->verifyStatus);
    stats_p->enableTx                = __builtin_bswap32(stats_p->enableTx);
    stats_p->verifyDisableTx         = __builtin_bswap32(stats_p->verifyDisableTx);
    stats_p->statusTx                = __builtin_bswap32(stats_p->statusTx);
    stats_p->verifyTimeMs            = __builtin_bswap32(stats_p->verifyTimeMs);
    stats_p->addFragSize             = __builtin_bswap32(stats_p->addFragSize);
    stats_p->frameAssemblyErrorCount = __builtin_bswap32(stats_p->frameAssemblyErrorCount);
    stats_p->frameSmdErrorCount      = __builtin_bswap32(stats_p->frameSmdErrorCount);
    stats_p->frameAssemblyOkCount    = __builtin_bswap32(stats_p->frameAssemblyOkCount);
    stats_p->fragCountRx             = __builtin_bswap32(stats_p->fragCountRx);
    stats_p->fragCountTx             = __builtin_bswap32(stats_p->fragCountTx);
    stats_p->holdCount               = __builtin_bswap32(stats_p->holdCount);
  }

  // 3. Return the original status
  return retVal;
}


int32_t SES_PREEMPT_ClearStats(SES_mac_t mac)
{
  return SES_MX_PREEMPT_ClearStats(DEFAULT_SES_DEVICE_ID,
                                   mac);
}


int32_t SES_MX_PREEMPT_SetSupport(sesID_t sesId,
                                  SES_mac_t mac,
                                  bool support)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetSupport_non_blocking(sesId,
                                           mac,
                                           support,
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

int32_t SES_MX_PREEMPT_SetIgnorePeer(sesID_t sesId, SES_mac_t mac, bool ignore)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetIgnorePeer_non_blocking(sesId,
                                              mac,
                                              ignore,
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

int32_t SES_MX_PREEMPT_SetMinFragmentSize(sesID_t sesId,SES_mac_t mac, int minFragmentSize)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetMinFragmentSize_non_blocking(sesId,
                                                   mac,
                                                   minFragmentSize,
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

int32_t SES_MX_PREEMPT_SetVerifyPeriod(sesID_t sesId, SES_mac_t mac, uint8_t time_MS)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetVerifyPeriod_non_blocking(sesId,
                                                mac,
                                                time_MS,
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

int32_t SES_MX_PREEMPT_SetVerifyDisable(sesID_t sesId,
                                        SES_mac_t mac,
                                        bool disable)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetVerifyDisable_non_blocking(sesId,
                                                 mac,
                                                 disable,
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

int32_t SES_MX_PREEMPT_SetExpressQueueMask(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint8_t mask)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetExpressQueueMask_non_blocking(sesId,
                                                    mac,
                                                    mask,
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

int32_t SES_MX_PREEMPT_GetSupport(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();


  rv = SES_PREEMPT_GetSupport_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetIgnorePeer(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetIgnorePeer_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetMinFragmentSize(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetMinFragmentSize_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetVerifyPeriod(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetVerifyPeriod_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetVerifyDisable(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetVerifyDisable_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetExpressQueueMask(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetExpressQueueMask_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetActive(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetActive_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetVerifyStatus(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetVerifyStatus_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetPeerEnable(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetPeerEnable_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetPeerSupported(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetPeerSupported_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetPeerActive(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetPeerActive_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_ProcessSettings(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_ProcessSettings_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_GetPreemptionState(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetState_non_blocking(sesId,
                                         mac,
                                         state_p,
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

int32_t SES_MX_PREEMPT_GetPreemptionConfig(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_GetConfig_non_blocking(sesId,
                                          mac,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_PREEMPT_SetPreemptionConfig(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SetConfig_non_blocking(sesId,
                                          mac,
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
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_PREEMPT_CollectStats(sesID_t sesId,
                                    SES_mac_t mac,
                                    SES_preemptionStats_t *stats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_CollectStats_non_blocking(sesId,
                                             mac,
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
  }
  else {
    retVal = rv;
  }

  if (retVal == SES_PORT_OK && stats_p != NULL) {
    stats_p->supported               = ntohl(stats_p->supported);
    stats_p->verifyStatus            = (SES_preemptionVerifyStatus_t)ntohl((uint32_t)stats_p->verifyStatus);
    stats_p->enableTx                = ntohl(stats_p->enableTx);
    stats_p->verifyDisableTx         = ntohl(stats_p->verifyDisableTx);
    stats_p->statusTx                = ntohl(stats_p->statusTx);
    stats_p->verifyTimeMs            = ntohl(stats_p->verifyTimeMs);
    stats_p->addFragSize             = ntohl(stats_p->addFragSize);
    stats_p->frameAssemblyErrorCount = ntohl(stats_p->frameAssemblyErrorCount);
    stats_p->frameSmdErrorCount      = ntohl(stats_p->frameSmdErrorCount);
    stats_p->frameAssemblyOkCount    = ntohl(stats_p->frameAssemblyOkCount);
    stats_p->fragCountRx             = ntohl(stats_p->fragCountRx);
    stats_p->fragCountTx             = ntohl(stats_p->fragCountTx);
    stats_p->holdCount               = ntohl(stats_p->holdCount);
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}


int32_t SES_MX_PREEMPT_ClearStats(sesID_t sesId,
    SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_ClearStats_non_blocking(sesId,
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

int32_t SES_MX_PREEMPT_SyncAECTLV(sesID_t sesId, char *rxData_p, char *txData_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PREEMPT_SyncAECTLV_non_blocking(sesId,
                                           rxData_p,
                                           txData_p,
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

// End Functions **************************************************************

// Static Functions ***********************************************************

static int32_t SES_PREEMPT_SetSupport_non_blocking(sesID_t sesId,
                                                   SES_mac_t mac,
                                                   bool support,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetSupport_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((support == true), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SetIgnorePeer_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool ignore,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetIgnorePeer_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(ignore, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SetMinFragmentSize_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int minFragmentSize,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetMinFragmentSize_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)minFragmentSize, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SetVerifyPeriod_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t time_MS,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetVerifyPeriod_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(time_MS, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SetVerifyDisable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool disable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetVerifyDisable_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((disable == true), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SetExpressQueueMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t mask,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetExpressQueueMask_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(mask, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetSupport_non_blocking(sesID_t sesId,
                                                   SES_mac_t mac,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetSupport_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetIgnorePeer_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetIgnorePeer_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetMinFragmentSize_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetMinFragmentSize_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetVerifyPeriod_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetVerifyPeriod_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetVerifyDisable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetVerifyDisable_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetExpressQueueMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetExpressQueueMask_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetActive_non_blocking(sesID_t sesId,
                                                  SES_mac_t mac,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetActive_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetVerifyStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetVerifyStatus_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetPeerEnable_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetPeerEnable_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetPeerSupported_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetPeerSupported_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetPeerActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetPeerActive_TargetOP];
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

  /* no pointer args */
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
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_ProcessSettings_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_ProcessSettings_TargetOP];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_GetState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetState_TargetOP];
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
  dataStore_p->argStore_p[0] = state_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_frame_preemption_state_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}


static int32_t SES_PREEMPT_GetConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_GetConfig_TargetOP];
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_frame_preemption_config_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SetConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SetConfig_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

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
    Put32(((uint32_t)config_p->preemption_table[i].queue_status), &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_SyncAECTLV_non_blocking(
    sesID_t sesId,
    char *rxData_p,
    char *txData_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Preemption_WhatDataArray[PREEMPT_SyncAECTLV_TargetOP];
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
  dataStore_p->argStore_p[0] = txData_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  PutBv((void *)rxData_p, SES_AECTLV_SYNC_DATA_SIZE, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)txData_p, SES_AECTLV_SYNC_DATA_SIZE, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_CollectStats_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_preemptionStats_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t *whatDataEntry_p =
      &SES_Preemption_WhatDataArray[PREEMPT_GetStats_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_preemptionStats_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PREEMPT_ClearStats_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t *whatDataEntry_p =
      &SES_Preemption_WhatDataArray[PREEMPT_ClrStats_TargetOP];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_preemptionServiceCode,
                       SES_Preemption_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
