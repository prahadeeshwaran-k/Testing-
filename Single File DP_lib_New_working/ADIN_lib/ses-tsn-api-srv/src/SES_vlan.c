/*
 * Copyright (c) 2021 - 2025 Analog Devices, Inc. All Rights Reserved.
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

#include "SES_vlan.h"
#include "SES_vlan_common.h"
#include "SES_debug.h"

#include "SES_ROUTE_library.h"

// Static Function Prototypes *************************************************
static int32_t SES_SetVlanRxPcpMap_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t* rxPcpMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanRxPcpMap_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t* rxPcpMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetVlanSingleRxPcpMap_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t origninalPcp,
    uint8_t newPcp,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_DisableVlanRxPcpRemap_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_EnableVlanRxPcpRemap_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanRxPcpRemapState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t* remapState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetVlanPortRemapState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t remapState,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanPortRemapState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *remapState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanPortRemapFreeSlot_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t* slot_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_AddVlanPortRemapEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t  origVID,
    uint16_t  newVID,
    uint16_t* slot_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanPortRemapEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t  slot,
    uint16_t* origVID_p,
    uint16_t* newVID_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_DeleteVlanPortRemapEntry_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t slot,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetVlanMode_non_blocking(
    sesID_t sesId,
    uint16_t VID,
    uint16_t map,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanMode_non_blocking(
    sesID_t sesId,
    uint16_t VID,
    uint16_t *map_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetVlanPortMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t VID,
    SES_vlanMode_t mode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanPortMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t VID,
    SES_vlanMode_t *mode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetVlanPortModeAll_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_vlanMode_t mode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_TransitionVlanPortMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t VID,
    SES_vlanMode_t mode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetVlanPortType_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t vid_start,
    uint16_t vid_end,
    uint8_t vlanHeaderPcp,
    SES_vlanPortType_t type,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_ResetVlanPort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanPortType_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_vlanPortType_t *type_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanForwardingList_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t *vidList_p,
    uint16_t *vidCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetVlanTxFilterIndex_non_blocking(
    sesID_t sesId,
    int16_t *addRedundancyTagAndVlanIdx_p,
    int16_t *removeRedundancyTagAndVlanIdx_p,
    int16_t *vlanOnlyIdx_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
 * Set PCP map on a receive mac
 */
int32_t SES_SetVlanRxPcpMap(SES_mac_t mac, uint8_t* rxPcpMap_p)
{
  return SES_MX_SetVlanRxPcpMap(DEFAULT_SES_DEVICE_ID, mac, rxPcpMap_p);
}

/**
 * Get PCP map of a receive mac
 */
int32_t SES_GetVlanRxPcpMap(SES_mac_t mac, uint8_t* rxPcpMap_p)
{
  return SES_MX_GetVlanRxPcpMap(DEFAULT_SES_DEVICE_ID, mac, rxPcpMap_p);
}

/**
 * Set PCP map for a specific PCP value on a mac
 */
int32_t SES_SetVlanSingleRxPcpMap(SES_mac_t mac,
                                  uint8_t origninalPcp,
                                  uint8_t newPcp)
{
  return SES_MX_SetVlanSingleRxPcpMap(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      origninalPcp,
                                      newPcp);
}

/**
 * Disable PCP remapping on a mac
 */
int32_t SES_DisableVlanRxPcpRemap(SES_mac_t mac)
{
  return SES_MX_DisableVlanRxPcpRemap(DEFAULT_SES_DEVICE_ID, mac);
}

/**
 * Enable PCP remapping on a mac
 */
int32_t SES_EnableVlanRxPcpRemap(SES_mac_t mac)
{
  return SES_MX_EnableVlanRxPcpRemap(DEFAULT_SES_DEVICE_ID, mac);
}

/**
 * Get PCP remapping state of a mac
 */
int32_t SES_GetVlanRxPcpRemapState(SES_mac_t mac, uint8_t* remapState_p)
{
  return SES_MX_GetVlanRxPcpRemapState(DEFAULT_SES_DEVICE_ID,
                                       mac,
                                       remapState_p);
}

/**
 * Enable/Disable remapping of VLAN ID at a receive mac
 */
int32_t SES_SetVlanPortRemapState(SES_mac_t mac, uint8_t remapState)
{
  return SES_MX_SetVlanPortRemapState(DEFAULT_SES_DEVICE_ID, mac, remapState);
}

/**
 * Get VLAN remapping state on a receive mac
 */
int32_t SES_GetVlanPortRemapState(SES_mac_t mac, uint8_t* remapState_p)
{
  return SES_MX_GetVlanPortRemapState(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      remapState_p);
}

/**
 * Get next open VLAN remap slot for a receive mac
 */
int32_t SES_GetVlanPortRemapFreeSlot(SES_mac_t mac, uint16_t* slot_p)
{
  return SES_MX_GetVlanPortRemapFreeSlot(DEFAULT_SES_DEVICE_ID, mac, slot_p);
}

/**
 * Add new remapping entry for a receive mac
 */
int32_t SES_AddVlanPortRemapEntry(SES_mac_t mac,
                                  uint16_t origVID,
                                  uint16_t newVID,
                                  uint16_t* slot_p)
{
  return SES_MX_AddVlanPortRemapEntry(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      origVID,
                                      newVID,
                                      slot_p);
}

/**
 * Get remapping entry for a receive mac
 */
int32_t SES_GetVlanPortRemapEntry(SES_mac_t mac,
                                  uint16_t slot,
                                  uint16_t* origVID_p,
                                  uint16_t* newVID_p)
{
  return SES_MX_GetVlanPortRemapEntry(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      slot,
                                      origVID_p,
                                      newVID_p);
}

/**
 * Delete existing remapping entry for a receive mac
 */
int32_t SES_DeleteVlanPortRemapEntry(SES_mac_t mac, uint16_t slot)
{
  return SES_MX_DeleteVlanPortRemapEntry(DEFAULT_SES_DEVICE_ID, mac, slot);
}

/**
 * Set VLAN operating mode for all ports
 */
int32_t SES_SetVlanMode(uint16_t VID, uint16_t map)
{
  return SES_MX_SetVlanMode(DEFAULT_SES_DEVICE_ID, VID, map);
}

/**
 * Get VLAN operating mode for all ports
 */
int32_t SES_GetVlanMode(uint16_t VID, uint16_t* map_p)
{
  return SES_MX_GetVlanMode(DEFAULT_SES_DEVICE_ID, VID, map_p);
}

/**
 * Set VLAN operating mode for specific mac
 */
int32_t SES_SetVlanPortMode(SES_mac_t mac,
                            uint16_t VID,
                            SES_vlanMode_t mode)
{
  return SES_MX_SetVlanPortMode(DEFAULT_SES_DEVICE_ID, mac, VID, mode);
}

/**
 * Get VLAN operating mode for specific mac
 */
int32_t SES_GetVlanPortMode(SES_mac_t mac,
                            uint16_t VID,
                            SES_vlanMode_t* mode_p)
{
  return SES_MX_GetVlanPortMode(DEFAULT_SES_DEVICE_ID, mac, VID, mode_p);
}

/**
 * Set VLAN operating mode for specific mac for all possible 4095 VLANs
 */
int32_t SES_SetVlanPortModeAll(SES_mac_t mac, SES_vlanMode_t mode)
{
  return SES_MX_SetVlanPortModeAll(DEFAULT_SES_DEVICE_ID, mac, mode);
}

/**
 * Transition operating VLAN mode for a configured VLAN
 */
int32_t SES_TransitionVlanPortMode(SES_mac_t mac,
                                   uint16_t VID,
                                   SES_vlanMode_t mode)
{
  return SES_MX_TransitionVlanPortMode(DEFAULT_SES_DEVICE_ID,
                                       mac,
                                       VID,
                                       mode);
}

/*
 * Set Vlan type for specific port
 */
int32_t SES_SetVlanPortType(SES_mac_t mac,
                            uint16_t vid_start,
                            uint16_t vid_end,
                            uint8_t vlanHeaderPcp,
                            SES_vlanPortType_t type)
{
  return SES_MX_SetVlanPortType(DEFAULT_SES_DEVICE_ID,
                                mac,
                                vid_start,
                                vid_end,
                                vlanHeaderPcp,
                                type);
}

/*
 * Reset Vlan type for specific port
 */
int32_t SES_ResetVlanPort(SES_mac_t mac)
{
  return SES_MX_ResetVlanPort(DEFAULT_SES_DEVICE_ID,
                                  mac);
}

/*
 * Get Vlan type for specific port
 */
int32_t SES_GetVlanPortType(SES_mac_t mac, SES_vlanPortType_t *type_p)
{
  return SES_MX_GetVlanPortType(DEFAULT_SES_DEVICE_ID, mac, type_p);
}

/*
 * Get forwarding VLAN list for a specific port
 */
int32_t SES_GetVlanForwardingList(SES_mac_t mac,
                                  uint16_t *vidList_p,
                                  uint16_t *vidCount_p)
{
  return SES_MX_GetVlanForwardingList(DEFAULT_SES_DEVICE_ID, 
                                      mac, 
                                      vidList_p, 
                                      vidCount_p);
}

int32_t SES_GetVlanTxFilterIndex(int16_t *addRedundancyTagAndVlanIdx_p,
                                 int16_t *removeRedundancyTagAndVlanIdx_p,
                                 int16_t *vlanOnlyIdx_p)
{
  return SES_MX_GetVlanTxFilterIndex(DEFAULT_SES_DEVICE_ID,
                                     addRedundancyTagAndVlanIdx_p,
                                     removeRedundancyTagAndVlanIdx_p,
                                     vlanOnlyIdx_p);
}

/**
 * Set PCP map on a receive mac
 */
int32_t SES_MX_SetVlanRxPcpMap(sesID_t sesId,
                               SES_mac_t mac,
                               uint8_t* rxPcpMap_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanRxPcpMap_non_blocking(sesId,
                                        mac,
                                        rxPcpMap_p,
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

/**
 * Get PCP map of a receive mac
 */
int32_t SES_MX_GetVlanRxPcpMap(sesID_t sesId,
                               SES_mac_t mac,
                               uint8_t* rxPcpMap_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanRxPcpMap_non_blocking(sesId,
                                        mac,
                                        rxPcpMap_p,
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

/**
 * Set PCP map for a specific PCP value on a mac
 */
int32_t SES_MX_SetVlanSingleRxPcpMap(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint8_t origninalPcp,
                                     uint8_t newPcp)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanSingleRxPcpMap_non_blocking(sesId,
                                              mac,
                                              origninalPcp,
                                              newPcp,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == RPC_OK) {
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

/**
 * Disable PCP remapping on a mac
 */
int32_t SES_MX_DisableVlanRxPcpRemap(sesID_t sesId, SES_mac_t mac)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_DisableVlanRxPcpRemap_non_blocking(sesId,
                                              mac,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == RPC_OK) {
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

/**
 * Enable PCP remapping on a mac
 */
int32_t SES_MX_EnableVlanRxPcpRemap(sesID_t sesId, SES_mac_t mac)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_EnableVlanRxPcpRemap_non_blocking(sesId,
                                             mac,
                                             NULL,
                                             sem,
                                             &retVal);
  if (rv == RPC_OK) {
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

/**
 * Get PCP remapping state of a mac
 */
int32_t SES_MX_GetVlanRxPcpRemapState(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint8_t* remapState_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanRxPcpRemapState_non_blocking(sesId,
                                               mac,
                                               remapState_p,
                                               NULL,
                                               sem,
                                               &retVal);
  if (rv == RPC_OK) {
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

/**
 * Enable/Disable remapping of VLAN ID at a receive mac
 */
int32_t SES_MX_SetVlanPortRemapState(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint8_t remapState)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanPortRemapState_non_blocking(sesId,
                                              mac,
                                              remapState,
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

/**
 * Get VLAN remapping state on a receive mac
 */
int32_t SES_MX_GetVlanPortRemapState(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint8_t* remapState_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanPortRemapState_non_blocking(sesId,
                                              mac,
                                              remapState_p,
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

/**
 * Get next open VLAN remap slot for a receive mac
 */
int32_t SES_MX_GetVlanPortRemapFreeSlot(sesID_t sesId,
                                        SES_mac_t mac,
                                        uint16_t* slot_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanPortRemapFreeSlot_non_blocking(sesId,
                                                 mac,
                                                 slot_p,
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

/**
 * Add new remapping entry for a receive mac
 */
int32_t SES_MX_AddVlanPortRemapEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint16_t origVID,
                                     uint16_t newVID,
                                     uint16_t* slot_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddVlanPortRemapEntry_non_blocking(sesId,
                                              mac,
                                              origVID,
                                              newVID,
                                              slot_p,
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

  if (retVal == SES_PORT_OK && slot_p != NULL) {
    *slot_p = le16toh(*slot_p);
  }

  return retVal;
}

/**
 * Get remapping entry for a receive mac
 */
int32_t SES_MX_GetVlanPortRemapEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint16_t slot,
                                     uint16_t* origVID_p,
                                     uint16_t* newVID_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanPortRemapEntry_non_blocking(sesId,
                                              mac,
                                              slot,
                                              origVID_p,
                                              newVID_p,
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

/**
 * Delete existing remapping entry for a receive mac
 */
int32_t SES_MX_DeleteVlanPortRemapEntry(sesID_t sesId,
                                        SES_mac_t mac,
                                        uint16_t slot)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_DeleteVlanPortRemapEntry_non_blocking(sesId,
                                                 mac,
                                                 slot,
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

/**
 * Set VLAN operating mode for all ports
 */
int32_t SES_MX_SetVlanMode(sesID_t sesId,
                           uint16_t VID,
                           uint16_t map)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanMode_non_blocking(sesId,
                                    VID,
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

/**
 * Get VLAN operating mode for all ports
 */
int32_t SES_MX_GetVlanMode(sesID_t sesId,
                           uint16_t VID,
                           uint16_t* map_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanMode_non_blocking(sesId,
                                    VID,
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

/**
 * Set VLAN operating mode for specific mac
 */
int32_t SES_MX_SetVlanPortMode(sesID_t sesId,
                               SES_mac_t mac,
                               uint16_t VID,
                               SES_vlanMode_t mode)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanPortMode_non_blocking(sesId,
                                        mac,
                                        VID,
                                        mode,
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

/**
 * Get VLAN operating mode for specific mac
 */
int32_t SES_MX_GetVlanPortMode(sesID_t sesId,
                               SES_mac_t mac,
                               uint16_t VID,
                               SES_vlanMode_t* mode_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanPortMode_non_blocking(sesId,
                                        mac,
                                        VID,
                                        mode_p,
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

/**
 * Set VLAN operating mode for specific mac for all possible 4095 VLANs
 */
int32_t SES_MX_SetVlanPortModeAll(sesID_t sesId,
                                  SES_mac_t mac,
                                  SES_vlanMode_t mode)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanPortModeAll_non_blocking(sesId,
                                           mac,
                                           mode,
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

/**
 * Transition operating VLAN mode for a configured VLAN
 */
int32_t SES_MX_TransitionVlanPortMode(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint16_t VID,
                                      SES_vlanMode_t mode)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_TransitionVlanPortMode_non_blocking(sesId,
                                               mac,
                                               VID,
                                               mode,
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

/**
* Enable Inserting VLAN Header on a mac
*/
int32_t SES_MX_SetVlanPortType(sesID_t sesId,
                               SES_mac_t mac,
                               uint16_t vid_start,
                               uint16_t vid_end,
                               uint8_t vlanHeaderPcp,
                               SES_vlanPortType_t type)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetVlanPortType_non_blocking(sesId,
                                        mac,
                                        vid_start,
                                        vid_end,
                                        vlanHeaderPcp,
                                        type,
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

/**
* Remove all existing access/trunk configurations
*/
int32_t SES_MX_ResetVlanPort(sesID_t sesId,
                                 SES_mac_t mac)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ResetVlanPort_non_blocking(sesId,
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

int32_t SES_MX_GetVlanPortType(sesID_t sesId,
                               SES_mac_t mac,
                               SES_vlanPortType_t *type_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanPortType_non_blocking(sesId,
                                        mac,
                                        type_p,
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

int32_t SES_MX_GetVlanForwardingList(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint16_t *vidList_p,
                                     uint16_t *vidCount_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanForwardingList_non_blocking(sesId,
                                              mac,
                                              vidList_p,
                                              vidCount_p,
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

  if (retVal == SES_PORT_OK && vidList_p != NULL && vidCount_p != NULL) {
    for (uint16_t i = 0; i < *vidCount_p; i++) {
      vidList_p[i] = le16toh(vidList_p[i]);
    }
  }

  return retVal;
}

int32_t SES_MX_GetVlanTxFilterIndex(sesID_t sesId,
                                    int16_t *addRedundancyTagAndVlanIdx_p,
                                    int16_t *removeRedundancyTagAndVlanIdx_p,
                                    int16_t *vlanOnlyIdx_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetVlanTxFilterIndex_non_blocking(sesId,
                                             addRedundancyTagAndVlanIdx_p,
                                             removeRedundancyTagAndVlanIdx_p,
                                             vlanOnlyIdx_p,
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

/**
 * Set PCP map on a receive mac - Non-blocking RPC
 */
static int32_t SES_SetVlanRxPcpMap_non_blocking(sesID_t sesId,
                                                SES_mac_t mac,
                                                uint8_t* rxPcpMap_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanRxPcpMap_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutBv(rxPcpMap_p, sizeof(uint8_t) * SES_VLAN_MAX_PCP_COUNT,
        &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get PCP map of a receive mac - Non-blocking RPC
 */
static int32_t SES_GetVlanRxPcpMap_non_blocking(sesID_t sesId,
                                                SES_mac_t mac,
                                                uint8_t* rxPcpMap_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanRxPcpMap_TargetOP_1];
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
  dataStore_p->argStore_p[0] = rxPcpMap_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(uint8_t) * SES_VLAN_MAX_PCP_COUNT, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Set PCP map on a receive mac - Non-blocking RPC
 */
static int32_t SES_SetVlanSingleRxPcpMap_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      uint8_t originalPcp,
                                                      uint8_t newPcp,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanSingleRxPcpMap_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(originalPcp, &reqBuf_p, &rpcMsgSize);
  Put8(newPcp, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Disable PCP remapping on a mac - Non-blocking RPC
 */
static int32_t SES_DisableVlanRxPcpRemap_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_DisableVlanRxPcpRemap_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Enable PCP remapping on a mac - Non-blocking RPC
 */
static int32_t SES_EnableVlanRxPcpRemap_non_blocking(sesID_t sesId,
                                                     SES_mac_t mac,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_EnableVlanRxPcpRemap_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get PCP remapping state of a mac - Non-blocking RPC
 */
static int32_t SES_GetVlanRxPcpRemapState_non_blocking(sesID_t sesId,
                                                       SES_mac_t mac,
                                                       uint8_t* remapState_p,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanRxPcpRemapState_TargetOP_1];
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
  dataStore_p->argStore_p[0] = remapState_p;
  dataStore_p->numArgs = 1;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Enable/Disable remapping of VLAN ID at a receive mac - Non-blocking RPC
 */
static int32_t SES_SetVlanPortRemapState_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      uint8_t remapState,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanPortRemapState_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(remapState, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get VLAN remapping state on a receive mac - Non-blocking RPC
 */
static int32_t SES_GetVlanPortRemapState_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      uint8_t* remapState_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanPortRemapState_TargetOP_1];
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
  dataStore_p->argStore_p[0] = remapState_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get next open VLAN remap slot for a receive mac - Non-blocking RPC
 */
static int32_t SES_GetVlanPortRemapFreeSlot_non_blocking(sesID_t sesId,
                                                         SES_mac_t mac,
                                                         uint16_t* slot_p,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanPortRemapFreeSlot_TargetOP_1];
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
  dataStore_p->argStore_p[0] = slot_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Add new remapping entry for a receive mac - Non-blocking RPC
 */
static int32_t SES_AddVlanPortRemapEntry_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      uint16_t  origVID,
                                                      uint16_t  newVID,
                                                      uint16_t* slot_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_AddVlanPortRemapEntry_TargetOP_1];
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
  dataStore_p->argStore_p[0] = slot_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(origVID, &reqBuf_p, &rpcMsgSize);
  Put16(newVID, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  Put16(*slot_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get remapping entry for a receive mac - Non-blocking RPC
 */
static int32_t SES_GetVlanPortRemapEntry_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      uint16_t  slot,
                                                      uint16_t* origVID_p,
                                                      uint16_t* newVID_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanPortRemapEntry_TargetOP_1];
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
  dataStore_p->argStore_p[0] = origVID_p;
  dataStore_p->argStore_p[1] = newVID_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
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
  Put16(slot, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Delete existing remapping entry for a receive mac - Non-blocking RPC
 */
static int32_t SES_DeleteVlanPortRemapEntry_non_blocking(sesID_t sesId,
                                                         SES_mac_t mac,
                                                         uint16_t slot,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_DeleteVlanPortRemapEntry_TargetOP_1];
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
  
  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(slot, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set VLAN operating mode for all ports - Non-blocking RPC
*/
static int32_t SES_SetVlanMode_non_blocking(sesID_t sesId,
                                            uint16_t VID,
                                            uint16_t map,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanMode_TargetOP_1];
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

  // No output args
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
  Put16(VID, &reqBuf_p, &rpcMsgSize);
  Put16(map, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Get VLAN operating mode for all ports - Non-blocking RPC
*/
static int32_t SES_GetVlanMode_non_blocking(sesID_t sesId,
                                            uint16_t VID,
                                            uint16_t* map_p,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanMode_TargetOP_1];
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
  dataStore_p->argStore_p[0] = map_p;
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
  Put16(VID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set VLAN operating mode for specific mac - Non-blocking RPC
*/
static int32_t SES_SetVlanPortMode_non_blocking(sesID_t sesId,
                                                SES_mac_t mac,
                                                uint16_t VID,
                                                SES_vlanMode_t mode,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanPortMode_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)mode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Get VLAN operating mode for specific mac - Non-blocking RPC
*/
static int32_t SES_GetVlanPortMode_non_blocking(sesID_t sesId,
                                                SES_mac_t mac,
                                                uint16_t VID,
                                                SES_vlanMode_t* mode_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanPortMode_TargetOP_1];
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
  dataStore_p->argStore_p[0] = mode_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set VLAN operating port mode for all possible 4095 VLANs - Non-blocking RPC
*/
static int32_t SES_SetVlanPortModeAll_non_blocking(sesID_t sesId,
                                                   SES_mac_t mac,
                                                   SES_vlanMode_t mode,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanPortModeAll_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)mode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Transition operating VLAN mode for a configured VLAN - Non-blocking RPC
*/
static int32_t SES_TransitionVlanPortMode_non_blocking(sesID_t sesId,
                                                       SES_mac_t mac,
                                                       uint16_t VID,
                                                       SES_vlanMode_t mode,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_TransitionVlanPortMode_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)mode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set vlan port type for specific port - Non-blocking RPC
*/
static int32_t SES_SetVlanPortType_non_blocking(sesID_t sesId,
                                                SES_mac_t mac,
                                                uint16_t vid_start,
                                                uint16_t vid_end,
                                                uint8_t vlanHeaderPcp,
                                                SES_vlanPortType_t type,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_SetVlanPortType_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(vid_start, &reqBuf_p, &rpcMsgSize);
  Put16(vid_end, &reqBuf_p, &rpcMsgSize);
  Put8(vlanHeaderPcp, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)type, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Reset vlan port type for specific port
*/
static int32_t SES_ResetVlanPort_non_blocking(sesID_t sesId,
                                                  SES_mac_t mac,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_ResetVlanPort_TargetOP_1];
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

  // No output args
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Get vlan port type for specific port - Non-blocking RPC
*/
static int32_t SES_GetVlanPortType_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_vlanPortType_t *type_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanPortType_TargetOP_1];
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
  dataStore_p->argStore_p[0] = type_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_vlanPortType_t), &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get forwarding VLAN list for a specific port - Non-blocking RPC
 */
static int32_t SES_GetVlanForwardingList_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t *vidList_p,
    uint16_t *vidCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanForwardingList_TargetOP_1];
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
  dataStore_p->argStore_p[0] = vidList_p;
  dataStore_p->argStore_p[1] = vidCount_p;
  dataStore_p->numArgs = 2; // 2 pointer saved in argStore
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
  Put32(128, &reqBuf_p, &rpcMsgSize);
  
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetVlanTxFilterIndex_non_blocking(
    sesID_t sesId,
    int16_t *addRedundancyTagAndVlanIdx_p,
    int16_t *removeRedundancyTagAndVlanIdx_p,
    int16_t *vlanOnlyIdx_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Vlan_WhatDataArray[SES_GetVlanTxFilterIndex_TargetOP_1];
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
  dataStore_p->argStore_p[0] = addRedundancyTagAndVlanIdx_p;
  dataStore_p->argStore_p[1] = removeRedundancyTagAndVlanIdx_p;
  dataStore_p->argStore_p[2] = vlanOnlyIdx_p;
  dataStore_p->numArgs = 3;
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
                       SES_vlanServiceCode,
                       SES_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
