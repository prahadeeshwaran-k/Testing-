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

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccVlan.h"
#include "../h_stock/ccVlanCommon.h"
#include "../h_stock/ccDebug.h"

#include "../h_stock/ccRouteLibrary.h"

// Static Function Prototypes *************************************************
static int32_t CCSetVlanRxPcpMapNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t* rxPcpMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanRxPcpMapNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t* rxPcpMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetVlanSingleRxPcpMapNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t origninalPcp,
    uint8_t newPcp,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCDisableVlanRxPcpRemapNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCEnableVlanRxPcpRemapNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanRxPcpRemapStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t* remapState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetVlanPortRemapStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t remapState,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanPortRemapStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *remapState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanPortRemapFreeSlotNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t* slot_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCAddVlanPortRemapEntryNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t  origVID,
    uint16_t  newVID,
    uint16_t* slot_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanPortRemapEntryNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t  slot,
    uint16_t* origVID_p,
    uint16_t* newVID_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCDeleteVlanPortRemapEntryNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t slot,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetVlanModeNonBlocking(
    ccID_t ccId,
    uint16_t VID,
    uint16_t map,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanModeNonBlocking(
    ccID_t ccId,
    uint16_t VID,
    uint16_t *map_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetVlanPortModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t VID,
    CC_vlanMode_t mode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanPortModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t VID,
    CC_vlanMode_t *mode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetVlanPortModeAllNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_vlanMode_t mode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCTransitionVlanPortModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t VID,
    CC_vlanMode_t mode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetVlanPortTypeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t vid_start,
    uint16_t vid_end,
    uint8_t vlanHeaderPcp,
    CC_vlanPortType_t type,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCResetVlanPortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanPortTypeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_vlanPortType_t *type_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanForwardingListNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *vidList_p,
    uint16_t *vidCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetVlanTxFilterIndexNonBlocking(
    ccID_t ccId,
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
int32_t CCSetVlanRxPcpMap(CC_mac_t mac, uint8_t* rxPcpMap_p)
{
  return CCMxSetVlanRxPcpMap(DEFAULT_CC_DEVICE_ID, mac, rxPcpMap_p);
}

/**
 * Get PCP map of a receive mac
 */
int32_t CCGetVlanRxPcpMap(CC_mac_t mac, uint8_t* rxPcpMap_p)
{
  return CCMxGetVlanRxPcpMap(DEFAULT_CC_DEVICE_ID, mac, rxPcpMap_p);
}

/**
 * Set PCP map for a specific PCP value on a mac
 */
int32_t CCSetVlanSingleRxPcpMap(CC_mac_t mac,
                                  uint8_t origninalPcp,
                                  uint8_t newPcp)
{
  return CCMxSetVlanSingleRxPcpMap(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      origninalPcp,
                                      newPcp);
}

/**
 * Disable PCP remapping on a mac
 */
int32_t CCDisableVlanRxPcpRemap(CC_mac_t mac)
{
  return CCMxDisableVlanRxPcpRemap(DEFAULT_CC_DEVICE_ID, mac);
}

/**
 * Enable PCP remapping on a mac
 */
int32_t CCEnableVlanRxPcpRemap(CC_mac_t mac)
{
  return CCMxEnableVlanRxPcpRemap(DEFAULT_CC_DEVICE_ID, mac);
}

/**
 * Get PCP remapping state of a mac
 */
int32_t CCGetVlanRxPcpRemapState(CC_mac_t mac, uint8_t* remapState_p)
{
  return CCMxGetVlanRxPcpRemapState(DEFAULT_CC_DEVICE_ID,
                                       mac,
                                       remapState_p);
}

/**
 * Enable/Disable remapping of VLAN ID at a receive mac
 */
int32_t CCSetVlanPortRemapState(CC_mac_t mac, uint8_t remapState)
{
  return CCMxSetVlanPortRemapState(DEFAULT_CC_DEVICE_ID, mac, remapState);
}

/**
 * Get VLAN remapping state on a receive mac
 */
int32_t CCGetVlanPortRemapState(CC_mac_t mac, uint8_t* remapState_p)
{
  return CCMxGetVlanPortRemapState(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      remapState_p);
}

/**
 * Get next open VLAN remap slot for a receive mac
 */
int32_t CCGetVlanPortRemapFreeSlot(CC_mac_t mac, uint16_t* slot_p)
{
  return CCMxGetVlanPortRemapFreeSlot(DEFAULT_CC_DEVICE_ID, mac, slot_p);
}

/**
 * Add new remapping entry for a receive mac
 */
int32_t CCAddVlanPortRemapEntry(CC_mac_t mac,
                                  uint16_t origVID,
                                  uint16_t newVID,
                                  uint16_t* slot_p)
{
  return CCMxAddVlanPortRemapEntry(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      origVID,
                                      newVID,
                                      slot_p);
}

/**
 * Get remapping entry for a receive mac
 */
int32_t CCGetVlanPortRemapEntry(CC_mac_t mac,
                                  uint16_t slot,
                                  uint16_t* origVID_p,
                                  uint16_t* newVID_p)
{
  return CCMxGetVlanPortRemapEntry(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      slot,
                                      origVID_p,
                                      newVID_p);
}

/**
 * Delete existing remapping entry for a receive mac
 */
int32_t CCDeleteVlanPortRemapEntry(CC_mac_t mac, uint16_t slot)
{
  return CCMxDeleteVlanPortRemapEntry(DEFAULT_CC_DEVICE_ID, mac, slot);
}

/**
 * Set VLAN operating mode for all ports
 */
int32_t CCSetVlanMode(uint16_t VID, uint16_t map)
{
  return CCMxSetVlanMode(DEFAULT_CC_DEVICE_ID, VID, map);
}

/**
 * Get VLAN operating mode for all ports
 */
int32_t CCGetVlanMode(uint16_t VID, uint16_t* map_p)
{
  return CCMxGetVlanMode(DEFAULT_CC_DEVICE_ID, VID, map_p);
}

/**
 * Set VLAN operating mode for specific mac
 */
int32_t CCSetVlanPortMode(CC_mac_t mac,
                            uint16_t VID,
                            CC_vlanMode_t mode)
{
  return CCMxSetVlanPortMode(DEFAULT_CC_DEVICE_ID, mac, VID, mode);
}

/**
 * Get VLAN operating mode for specific mac
 */
int32_t CCGetVlanPortMode(CC_mac_t mac,
                            uint16_t VID,
                            CC_vlanMode_t* mode_p)
{
  return CCMxGetVlanPortMode(DEFAULT_CC_DEVICE_ID, mac, VID, mode_p);
}

/**
 * Set VLAN operating mode for specific mac for all possible 4095 VLANs
 */
int32_t CCSetVlanPortModeAll(CC_mac_t mac, CC_vlanMode_t mode)
{
  return CCMxSetVlanPortModeAll(DEFAULT_CC_DEVICE_ID, mac, mode);
}

/**
 * Transition operating VLAN mode for a configured VLAN
 */
int32_t CCTransitionVlanPortMode(CC_mac_t mac,
                                   uint16_t VID,
                                   CC_vlanMode_t mode)
{
  return CCMxTransitionVlanPortMode(DEFAULT_CC_DEVICE_ID,
                                       mac,
                                       VID,
                                       mode);
}

/*
 * Set Vlan type for specific port
 */
int32_t CCSetVlanPortType(CC_mac_t mac,
                            uint16_t vid_start,
                            uint16_t vid_end,
                            uint8_t vlanHeaderPcp,
                            CC_vlanPortType_t type)
{
  return CCMxSetVlanPortType(DEFAULT_CC_DEVICE_ID,
                                mac,
                                vid_start,
                                vid_end,
                                vlanHeaderPcp,
                                type);
}

/*
 * Reset Vlan type for specific port
 */
int32_t CCResetVlanPort(CC_mac_t mac)
{
  return CCMxResetVlanPort(DEFAULT_CC_DEVICE_ID,
                                  mac);
}

/*
 * Get Vlan type for specific port
 */
int32_t CCGetVlanPortType(CC_mac_t mac, CC_vlanPortType_t *type_p)
{
  return CCMxGetVlanPortType(DEFAULT_CC_DEVICE_ID, mac, type_p);
}

/*
 * Get forwarding VLAN list for a specific port
 */
int32_t CCGetVlanForwardingList(CC_mac_t mac,
                                  uint16_t *vidList_p,
                                  uint16_t *vidCount_p)
{
  return CCMxGetVlanForwardingList(DEFAULT_CC_DEVICE_ID, 
                                      mac, 
                                      vidList_p, 
                                      vidCount_p);
}

int32_t CCGetVlanTxFilterIndex(int16_t *addRedundancyTagAndVlanIdx_p,
                                 int16_t *removeRedundancyTagAndVlanIdx_p,
                                 int16_t *vlanOnlyIdx_p)
{
  return CCMxGetVlanTxFilterIndex(DEFAULT_CC_DEVICE_ID,
                                     addRedundancyTagAndVlanIdx_p,
                                     removeRedundancyTagAndVlanIdx_p,
                                     vlanOnlyIdx_p);
}

/**
 * Set PCP map on a receive mac
 */
int32_t CCMxSetVlanRxPcpMap(ccID_t ccId,
                               CC_mac_t mac,
                               uint8_t* rxPcpMap_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanRxPcpMapNonBlocking(ccId,
                                        mac,
                                        rxPcpMap_p,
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

/**
 * Get PCP map of a receive mac
 */
int32_t CCMxGetVlanRxPcpMap(ccID_t ccId,
                               CC_mac_t mac,
                               uint8_t* rxPcpMap_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanRxPcpMapNonBlocking(ccId,
                                        mac,
                                        rxPcpMap_p,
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

/**
 * Set PCP map for a specific PCP value on a mac
 */
int32_t CCMxSetVlanSingleRxPcpMap(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint8_t origninalPcp,
                                     uint8_t newPcp)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanSingleRxPcpMapNonBlocking(ccId,
                                              mac,
                                              origninalPcp,
                                              newPcp,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == RPC_OK) {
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

/**
 * Disable PCP remapping on a mac
 */
int32_t CCMxDisableVlanRxPcpRemap(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCDisableVlanRxPcpRemapNonBlocking(ccId,
                                              mac,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == RPC_OK) {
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

/**
 * Enable PCP remapping on a mac
 */
int32_t CCMxEnableVlanRxPcpRemap(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCEnableVlanRxPcpRemapNonBlocking(ccId,
                                             mac,
                                             NULL,
                                             sem,
                                             &retVal);
  if (rv == RPC_OK) {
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

/**
 * Get PCP remapping state of a mac
 */
int32_t CCMxGetVlanRxPcpRemapState(ccID_t ccId,
                                      CC_mac_t mac,
                                      uint8_t* remapState_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanRxPcpRemapStateNonBlocking(ccId,
                                               mac,
                                               remapState_p,
                                               NULL,
                                               sem,
                                               &retVal);
  if (rv == RPC_OK) {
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

/**
 * Enable/Disable remapping of VLAN ID at a receive mac
 */
int32_t CCMxSetVlanPortRemapState(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint8_t remapState)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanPortRemapStateNonBlocking(ccId,
                                              mac,
                                              remapState,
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

/**
 * Get VLAN remapping state on a receive mac
 */
int32_t CCMxGetVlanPortRemapState(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint8_t* remapState_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanPortRemapStateNonBlocking(ccId,
                                              mac,
                                              remapState_p,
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

/**
 * Get next open VLAN remap slot for a receive mac
 */
int32_t CCMxGetVlanPortRemapFreeSlot(ccID_t ccId,
                                        CC_mac_t mac,
                                        uint16_t* slot_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanPortRemapFreeSlotNonBlocking(ccId,
                                                 mac,
                                                 slot_p,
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

/**
 * Add new remapping entry for a receive mac
 */
int32_t CCMxAddVlanPortRemapEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint16_t origVID,
                                     uint16_t newVID,
                                     uint16_t* slot_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddVlanPortRemapEntryNonBlocking(ccId,
                                              mac,
                                              origVID,
                                              newVID,
                                              slot_p,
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

/**
 * Get remapping entry for a receive mac
 */
int32_t CCMxGetVlanPortRemapEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint16_t slot,
                                     uint16_t* origVID_p,
                                     uint16_t* newVID_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanPortRemapEntryNonBlocking(ccId,
                                              mac,
                                              slot,
                                              origVID_p,
                                              newVID_p,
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

/**
 * Delete existing remapping entry for a receive mac
 */
int32_t CCMxDeleteVlanPortRemapEntry(ccID_t ccId,
                                        CC_mac_t mac,
                                        uint16_t slot)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCDeleteVlanPortRemapEntryNonBlocking(ccId,
                                                 mac,
                                                 slot,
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

/**
 * Set VLAN operating mode for all ports
 */
int32_t CCMxSetVlanMode(ccID_t ccId,
                           uint16_t VID,
                           uint16_t map)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanModeNonBlocking(ccId,
                                    VID,
                                    map,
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

/**
 * Get VLAN operating mode for all ports
 */
int32_t CCMxGetVlanMode(ccID_t ccId,
                           uint16_t VID,
                           uint16_t* map_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanModeNonBlocking(ccId,
                                    VID,
                                    map_p,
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

/**
 * Set VLAN operating mode for specific mac
 */
int32_t CCMxSetVlanPortMode(ccID_t ccId,
                               CC_mac_t mac,
                               uint16_t VID,
                               CC_vlanMode_t mode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanPortModeNonBlocking(ccId,
                                        mac,
                                        VID,
                                        mode,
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

/**
 * Get VLAN operating mode for specific mac
 */
int32_t CCMxGetVlanPortMode(ccID_t ccId,
                               CC_mac_t mac,
                               uint16_t VID,
                               CC_vlanMode_t* mode_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanPortModeNonBlocking(ccId,
                                        mac,
                                        VID,
                                        mode_p,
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

/**
 * Set VLAN operating mode for specific mac for all possible 4095 VLANs
 */
int32_t CCMxSetVlanPortModeAll(ccID_t ccId,
                                  CC_mac_t mac,
                                  CC_vlanMode_t mode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanPortModeAllNonBlocking(ccId,
                                           mac,
                                           mode,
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

/**
 * Transition operating VLAN mode for a configured VLAN
 */
int32_t CCMxTransitionVlanPortMode(ccID_t ccId,
                                      CC_mac_t mac,
                                      uint16_t VID,
                                      CC_vlanMode_t mode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCTransitionVlanPortModeNonBlocking(ccId,
                                               mac,
                                               VID,
                                               mode,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
* Enable Inserting VLAN Header on a mac
*/
int32_t CCMxSetVlanPortType(ccID_t ccId,
                               CC_mac_t mac,
                               uint16_t vid_start,
                               uint16_t vid_end,
                               uint8_t vlanHeaderPcp,
                               CC_vlanPortType_t type)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetVlanPortTypeNonBlocking(ccId,
                                        mac,
                                        vid_start,
                                        vid_end,
                                        vlanHeaderPcp,
                                        type,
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

/**
* Remove all existing access/trunk configurations
*/
int32_t CCMxResetVlanPort(ccID_t ccId,
                                 CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCResetVlanPortNonBlocking(ccId,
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

int32_t CCMxGetVlanPortType(ccID_t ccId,
                               CC_mac_t mac,
                               CC_vlanPortType_t *type_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanPortTypeNonBlocking(ccId,
                                        mac,
                                        type_p,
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

int32_t CCMxGetVlanForwardingList(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint16_t *vidList_p,
                                     uint16_t *vidCount_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanForwardingListNonBlocking(ccId,
                                              mac,
                                              vidList_p,
                                              vidCount_p,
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

  /* RPC already decoded the count and the scalar VLAN getters. */
  if (retVal == CC_PORT_OK && vidList_p != NULL && vidCount_p != NULL) {
    if (*vidCount_p > CC_VLAN_FORWARDING_LIST_BYTES / sizeof(*vidList_p))
      return CC_PORT_ERROR;
    for (uint16_t i = 0; i < *vidCount_p; ++i)
      vidList_p[i] = _SWAP16(vidList_p[i]);
  }
  return retVal;
}

int32_t CCMxGetVlanTxFilterIndex(ccID_t ccId,
                                    int16_t *addRedundancyTagAndVlanIdx_p,
                                    int16_t *removeRedundancyTagAndVlanIdx_p,
                                    int16_t *vlanOnlyIdx_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetVlanTxFilterIndexNonBlocking(ccId,
                                             addRedundancyTagAndVlanIdx_p,
                                             removeRedundancyTagAndVlanIdx_p,
                                             vlanOnlyIdx_p,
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

/**
 * Set PCP map on a receive mac - Non-blocking RPC
 */
static int32_t CCSetVlanRxPcpMapNonBlocking(ccID_t ccId,
                                                CC_mac_t mac,
                                                uint8_t* rxPcpMap_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanRxPcpMap_TargetOP_1];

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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutBv(rxPcpMap_p, sizeof(uint8_t) * CC_VLAN_MAX_PCP_COUNT,
        &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get PCP map of a receive mac - Non-blocking RPC
 */
static int32_t CCGetVlanRxPcpMapNonBlocking(ccID_t ccId,
                                                CC_mac_t mac,
                                                uint8_t* rxPcpMap_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanRxPcpMap_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = rxPcpMap_p;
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
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(uint8_t) * CC_VLAN_MAX_PCP_COUNT, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Set PCP map on a receive mac - Non-blocking RPC
 */
static int32_t CCSetVlanSingleRxPcpMapNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      uint8_t originalPcp,
                                                      uint8_t newPcp,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanSingleRxPcpMap_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(originalPcp, &reqBuf_p, &rpcMsgSize);
  Put8(newPcp, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Disable PCP remapping on a mac - Non-blocking RPC
 */
static int32_t CCDisableVlanRxPcpRemapNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_DisableVlanRxPcpRemap_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Enable PCP remapping on a mac - Non-blocking RPC
 */
static int32_t CCEnableVlanRxPcpRemapNonBlocking(ccID_t ccId,
                                                     CC_mac_t mac,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_EnableVlanRxPcpRemap_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get PCP remapping state of a mac - Non-blocking RPC
 */
static int32_t CCGetVlanRxPcpRemapStateNonBlocking(ccID_t ccId,
                                                       CC_mac_t mac,
                                                       uint8_t* remapState_p,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanRxPcpRemapState_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = remapState_p;
    dataStore_p->numArgs = 1;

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Enable/Disable remapping of VLAN ID at a receive mac - Non-blocking RPC
 */
static int32_t CCSetVlanPortRemapStateNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      uint8_t remapState,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanPortRemapState_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(remapState, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get VLAN remapping state on a receive mac - Non-blocking RPC
 */
static int32_t CCGetVlanPortRemapStateNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      uint8_t* remapState_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanPortRemapState_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = remapState_p;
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
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get next open VLAN remap slot for a receive mac - Non-blocking RPC
 */
static int32_t CCGetVlanPortRemapFreeSlotNonBlocking(ccID_t ccId,
                                                         CC_mac_t mac,
                                                         uint16_t* slot_p,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanPortRemapFreeSlot_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = slot_p;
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
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Add new remapping entry for a receive mac - Non-blocking RPC
 */
static int32_t CCAddVlanPortRemapEntryNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      uint16_t  origVID,
                                                      uint16_t  newVID,
                                                      uint16_t* slot_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_AddVlanPortRemapEntry_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = slot_p;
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
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(origVID, &reqBuf_p, &rpcMsgSize);
  Put16(newVID, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  Put16(*slot_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get remapping entry for a receive mac - Non-blocking RPC
 */
static int32_t CCGetVlanPortRemapEntryNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      uint16_t  slot,
                                                      uint16_t* origVID_p,
                                                      uint16_t* newVID_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanPortRemapEntry_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = origVID_p;
    dataStore_p->argStore_p[1] = newVID_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(slot, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Delete existing remapping entry for a receive mac - Non-blocking RPC
 */
static int32_t CCDeleteVlanPortRemapEntryNonBlocking(ccID_t ccId,
                                                         CC_mac_t mac,
                                                         uint16_t slot,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_DeleteVlanPortRemapEntry_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(slot, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set VLAN operating mode for all ports - Non-blocking RPC
*/
static int32_t CCSetVlanModeNonBlocking(ccID_t ccId,
                                            uint16_t VID,
                                            uint16_t map,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanMode_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);
  Put16(map, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Get VLAN operating mode for all ports - Non-blocking RPC
*/
static int32_t CCGetVlanModeNonBlocking(ccID_t ccId,
                                            uint16_t VID,
                                            uint16_t* map_p,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanMode_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = map_p;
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
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set VLAN operating mode for specific mac - Non-blocking RPC
*/
static int32_t CCSetVlanPortModeNonBlocking(ccID_t ccId,
                                                CC_mac_t mac,
                                                uint16_t VID,
                                                CC_vlanMode_t mode,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanPortMode_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);
  Put32(mode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Get VLAN operating mode for specific mac - Non-blocking RPC
*/
static int32_t CCGetVlanPortModeNonBlocking(ccID_t ccId,
                                                CC_mac_t mac,
                                                uint16_t VID,
                                                CC_vlanMode_t* mode_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanPortMode_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = mode_p;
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
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set VLAN operating port mode for all possible 4095 VLANs - Non-blocking RPC
*/
static int32_t CCSetVlanPortModeAllNonBlocking(ccID_t ccId,
                                                   CC_mac_t mac,
                                                   CC_vlanMode_t mode,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanPortModeAll_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(mode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Transition operating VLAN mode for a configured VLAN - Non-blocking RPC
*/
static int32_t CCTransitionVlanPortModeNonBlocking(ccID_t ccId,
                                                       CC_mac_t mac,
                                                       uint16_t VID,
                                                       CC_vlanMode_t mode,
                                                       RPC_cbFunc_tp callback_fp,
                                                       RPC_sem_t semaphore,
                                                       int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_TransitionVlanPortMode_TargetOP_1];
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

    // No output args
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(VID, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)mode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Set vlan port type for specific port - Non-blocking RPC
*/
static int32_t CCSetVlanPortTypeNonBlocking(ccID_t ccId,
                                                CC_mac_t mac,
                                                uint16_t vid_start,
                                                uint16_t vid_end,
                                                uint8_t vlanHeaderPcp,
                                                CC_vlanPortType_t type,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_SetVlanPortType_TargetOP_1];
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

    // No output args
    dataStore_p->numArgs = 0;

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(vid_start, &reqBuf_p, &rpcMsgSize);
  Put16(vid_end, &reqBuf_p, &rpcMsgSize);
  Put8(vlanHeaderPcp, &reqBuf_p, &rpcMsgSize);
  Put32(type, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Reset vlan port type for specific port
*/
static int32_t CCResetVlanPortNonBlocking(ccID_t ccId,
                                                  CC_mac_t mac,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_ResetVlanPort_TargetOP_1];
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

    // No output args
    dataStore_p->numArgs = 0;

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
* Get vlan port type for specific port - Non-blocking RPC
*/
static int32_t CCGetVlanPortTypeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_vlanPortType_t *type_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanPortType_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = type_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
    &reqBuf_p,
    &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_vlanPortType_t), &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get forwarding VLAN list for a specific port - Non-blocking RPC
 */
static int32_t CCGetVlanForwardingListNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *vidList_p,
    uint16_t *vidCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanForwardingList_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = vidList_p;
    dataStore_p->argStore_p[1] = vidCount_p;
    dataStore_p->numArgs = 2; // 2 pointer saved in argStore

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(CC_VLAN_FORWARDING_LIST_BYTES, &reqBuf_p, &rpcMsgSize);
  
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetVlanTxFilterIndexNonBlocking(
    ccID_t ccId,
    int16_t *addRedundancyTagAndVlanIdx_p,
    int16_t *removeRedundancyTagAndVlanIdx_p,
    int16_t *vlanOnlyIdx_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Vlan_WhatDataArray[CC_GetVlanTxFilterIndex_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = addRedundancyTagAndVlanIdx_p;
    dataStore_p->argStore_p[1] = removeRedundancyTagAndVlanIdx_p;
    dataStore_p->argStore_p[2] = vlanOnlyIdx_p;
    dataStore_p->numArgs = 3;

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_vlanServiceCode,
                       CC_Vlan_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
