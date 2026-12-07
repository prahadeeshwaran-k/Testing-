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

#include "SES_mstp.h"
#include "SES_mstp_common.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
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
static int32_t SES_MstpStart_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetSpanningTreeActiveStatus_non_blocking(
    sesID_t sesId,
    bool *active_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpEnableSpanningTreeAllPorts_non_blocking(
    sesID_t sesId,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpEnableSpanningTreePort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetSpanningTreeEnableStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *mstpEnStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetProtocolVersion_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetProtocolVersion_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpCreateMstInstance_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    uint16_t bridgePriority,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    uint8_t *mstId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpDeleteMstInstance_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetBridgePriority_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint16_t priority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetBridgePriority_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint16_t *priority_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetBridgeId_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetTimeSinceTcChange_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint32_t *time_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetTcChangeCount_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint32_t *count_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetBridgeMaxAge_non_blocking(
    sesID_t sesId,
    uint16_t maxAge,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetBridgeMaxAge_non_blocking(
    sesID_t sesId,
    uint16_t *maxAge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetMaxAge_non_blocking(
    sesID_t sesId,
    uint16_t *maxAge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetMaxHops_non_blocking(
    sesID_t sesId,
    uint8_t maxHops,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetMaxHops_non_blocking(
    sesID_t sesId,
    uint8_t *maxHops_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetBridgeForwardDelay_non_blocking(
    sesID_t sesId,
    uint16_t forwardDelay,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetBridgeForwardDelay_non_blocking(
    sesID_t sesId,
    uint16_t *forwardDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetForwardDelay_non_blocking(
    sesID_t sesId,
    uint16_t *forwardDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetBridgeHelloTime_non_blocking(
    sesID_t sesId,
    uint16_t helloTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetBridgeHelloTime_non_blocking(
    sesID_t sesId,
    uint16_t *helloTime_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetPortHelloTime_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t *helloTime_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetTxHoldCount_non_blocking(
    sesID_t sesId,
    uint16_t txHoldCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetTxHoldCount_non_blocking(
    sesID_t sesId,
    uint16_t *txHoldCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetPortPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    uint8_t priority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetPortPriority_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    uint8_t *priority_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetPortId_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetPortPathCost_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    bool external,
    uint32_t cost,
    bool autoPathCost,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetPortPathCost_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    bool external,
    uint32_t *cost_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetRootPathCost_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    bool external,
    uint32_t *cost_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetRootPortId_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetAdminEdgePort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool adminEdge,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetAdminEdgePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *adminEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetOperEdgePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *operEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetAutoEdgePort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool autoEdge,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetAutoEdgePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *autoEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetAutoIsolatePort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool autoIsolate,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetAutoIsolatePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *autoIsolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetIsolatePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *isolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetDisputedPortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    bool *dispute_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpForceBpduMigrationCheck_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetPortState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_state_t *portState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetPortRole_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_role_t *portRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetDesignatedBridgeInfo_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetMstConfigName_non_blocking(
    sesID_t sesId,
    const char *configName_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetMstRevision_non_blocking(
    sesID_t sesId,
    uint16_t revision,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetVlanToMstiMap_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetVlanToMstiMap_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint8_t length,
    char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetActiveVlansInMsti_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint16_t numVlans,
    uint16_t *vlanList_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetMstConfigId_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_config_id_t *mcid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetCistRootId_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetRegionalRootId_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetRestrictedRole_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool restrictedRole,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetRestrictedRoleStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *restrictedRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetRestrictedTcn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool restrictedTcn,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetRestrictedTcnStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *restrictedTcn_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpSetAdminP2pMac_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetAdminP2pMacStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetOperP2pMacStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *operP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpGetActiveMstiCount_non_blocking(
    sesID_t sesId,
    uint8_t *mstiCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_MstpExcludeVlanFromSpanningTree_non_blocking(
    sesID_t sesId,
    uint16_t vlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t SES_MstpStart(void)
{
  return SES_MX_MstpStart(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_MstpGetSpanningTreeActiveStatus(bool *active_p)
{
  return SES_MX_MstpGetSpanningTreeActiveStatus(DEFAULT_SES_DEVICE_ID,
                                                active_p);
}

int32_t SES_MstpEnableSpanningTreeAllPorts(bool enable)
{
  return SES_MX_MstpEnableSpanningTreeAllPorts(DEFAULT_SES_DEVICE_ID, enable);
}

int32_t SES_MstpEnableSpanningTreePort(SES_mac_t mac, bool enable)
{
  return SES_MX_MstpEnableSpanningTreePort(DEFAULT_SES_DEVICE_ID, mac, enable);
}

int32_t SES_MstpGetSpanningTreeEnableStatus(SES_mac_t mac, bool *mstpEnStatus_p)
{
  return SES_MX_MstpGetSpanningTreeEnableStatus(DEFAULT_SES_DEVICE_ID,
                                                mac,
                                                mstpEnStatus_p);
}

int32_t SES_MstpSetProtocolVersion(
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion)
{
  return SES_MX_MstpSetProtocolVersion(DEFAULT_SES_DEVICE_ID,
                                       protocolVersion);
}

int32_t SES_MstpGetProtocolVersion(
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p)
{
  return SES_MX_MstpGetProtocolVersion(DEFAULT_SES_DEVICE_ID,
                                       protocolVersion_p);
}

int32_t SES_MstpCreateMstInstance(
    uint8_t portMap,
    uint16_t bridgePriority,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    uint8_t *mstId_p)
{
  return SES_MX_MstpCreateMstInstance(DEFAULT_SES_DEVICE_ID,
                                      portMap,
                                      bridgePriority,
                                      length,
                                      vlanIds,
                                      mstId_p);
}

int32_t SES_MstpDeleteMstInstance(uint8_t msti)
{
  return SES_MX_MstpDeleteMstInstance(DEFAULT_SES_DEVICE_ID, msti);
}

int32_t SES_MstpSetBridgePriority(uint8_t msti, uint16_t priority)
{
  return SES_MX_MstpSetBridgePriority(DEFAULT_SES_DEVICE_ID,
                                      msti,
                                      priority);
}

int32_t SES_MstpGetBridgePriority(uint8_t msti, uint16_t *priority_p)
{
  return SES_MX_MstpGetBridgePriority(DEFAULT_SES_DEVICE_ID,
                                      msti,
                                      priority_p);
}

int32_t SES_MstpGetBridgeId(
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p)
{
  return SES_MX_MstpGetBridgeId(DEFAULT_SES_DEVICE_ID,
                                msti,
                                bridgeId_p);
}

int32_t SES_MstpGetTimeSinceTcChange(uint8_t msti,
                                     uint32_t *time_p)
{
  return SES_MX_MstpGetTimeSinceTcChange(DEFAULT_SES_DEVICE_ID,
                                         msti,
                                         time_p);
}

int32_t SES_MstpGetTcChangeCount(uint8_t msti,
                                 uint32_t *count_p)
{
  return SES_MX_MstpGetTcChangeCount(DEFAULT_SES_DEVICE_ID,
                                     msti,
                                     count_p);
}

int32_t SES_MstpSetBridgeMaxAge(uint16_t maxAge)
{
  return SES_MX_MstpSetBridgeMaxAge(DEFAULT_SES_DEVICE_ID, maxAge);
}

int32_t SES_MstpGetBridgeMaxAge(uint16_t *maxAge_p)
{
  return SES_MX_MstpGetBridgeMaxAge(DEFAULT_SES_DEVICE_ID, maxAge_p);
}

int32_t SES_MstpGetMaxAge(uint16_t *maxAge_p)
{
  return SES_MX_MstpGetMaxAge(DEFAULT_SES_DEVICE_ID, maxAge_p);
}

int32_t SES_MstpSetMaxHops(uint8_t maxHops)
{
  return SES_MX_MstpSetMaxHops(DEFAULT_SES_DEVICE_ID, maxHops);
}

int32_t SES_MstpGetMaxHops(uint8_t *maxHops_p)
{
  return SES_MX_MstpGetMaxHops(DEFAULT_SES_DEVICE_ID, maxHops_p);
}

int32_t SES_MstpSetBridgeForwardDelay(uint16_t forwardDelay)
{
  return SES_MX_MstpSetBridgeForwardDelay(DEFAULT_SES_DEVICE_ID,
                                          forwardDelay);
}

int32_t SES_MstpGetBridgeForwardDelay(uint16_t *forwardDelay_p)
{
  return SES_MX_MstpGetBridgeForwardDelay(DEFAULT_SES_DEVICE_ID,
                                          forwardDelay_p);
}

int32_t SES_MstpGetForwardDelay(uint16_t *forwardDelay_p)
{
  return SES_MX_MstpGetForwardDelay(DEFAULT_SES_DEVICE_ID,
                                    forwardDelay_p);
}

int32_t SES_MstpSetBridgeHelloTime(uint16_t helloTime)
{
  return SES_MX_MstpSetBridgeHelloTime(DEFAULT_SES_DEVICE_ID, helloTime);
}

int32_t SES_MstpGetBridgeHelloTime(uint16_t *helloTime_p)
{
  return SES_MX_MstpGetBridgeHelloTime(DEFAULT_SES_DEVICE_ID, helloTime_p);
}

int32_t SES_MstpGetPortHelloTime(SES_mac_t mac, uint16_t *helloTime_p)
{
  return SES_MX_MstpGetPortHelloTime(DEFAULT_SES_DEVICE_ID, mac, helloTime_p);
}

int32_t SES_MstpSetTxHoldCount(uint16_t txHoldCount)
{
  return SES_MX_MstpSetTxHoldCount(DEFAULT_SES_DEVICE_ID, txHoldCount);
}

int32_t SES_MstpGetTxHoldCount(uint16_t *txHoldCount_p)
{
  return SES_MX_MstpGetTxHoldCount(DEFAULT_SES_DEVICE_ID, txHoldCount_p);
}

int32_t SES_MstpSetPortPriority(SES_mac_t mac,
                                uint8_t msti,
                                uint8_t priority)
{
  return SES_MX_MstpSetPortPriority(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    msti,
                                    priority);
}

int32_t SES_MstpGetPortPriority(SES_mac_t mac,
                                uint8_t msti,
                                uint8_t *priority_p)
{
  return SES_MX_MstpGetPortPriority(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    msti,
                                    priority_p);
}

int32_t SES_MstpGetPortId(SES_mac_t mac,
                          uint8_t msti,
                          uint16_t *portId_p)
{
  return SES_MX_MstpGetPortId(DEFAULT_SES_DEVICE_ID,
                              mac,
                              msti,
                              portId_p);
}

int32_t SES_MstpSetPortPathCost(SES_mac_t mac,
                                uint8_t msti,
                                bool external,
                                uint32_t cost,
                                bool autoPathCost)
{
  return SES_MX_MstpSetPortPathCost(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    msti,
                                    external,
                                    cost,
                                    autoPathCost);
}

int32_t SES_MstpGetPortPathCost(SES_mac_t mac,
                                uint8_t msti,
                                bool external,
                                uint32_t *cost_p)
{
  return SES_MX_MstpGetPortPathCost(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    msti,
                                    external,
                                    cost_p);
}

int32_t SES_MstpGetRootPathCost(uint8_t msti, bool external, uint32_t *cost_p)
{
  return SES_MX_MstpGetRootPathCost(DEFAULT_SES_DEVICE_ID,
                                    msti,
                                    external,
                                    cost_p);
}

int32_t SES_MstpGetRootPortId(uint8_t msti,
                              uint16_t *portId_p)
{
  return SES_MX_MstpGetRootPortId(DEFAULT_SES_DEVICE_ID,
                                  msti,
                                  portId_p);
}

int32_t SES_MstpSetAdminEdgePort(SES_mac_t mac, bool adminEdge)
{
  return SES_MX_MstpSetAdminEdgePort(DEFAULT_SES_DEVICE_ID,
                                     mac,
                                     adminEdge);
}

int32_t SES_MstpGetAdminEdgePortStatus(SES_mac_t mac, bool *adminEdge_p)
{
  return SES_MX_MstpGetAdminEdgePortStatus(DEFAULT_SES_DEVICE_ID,
                                           mac,
                                           adminEdge_p);
}

int32_t SES_MstpGetOperEdgePortStatus(SES_mac_t mac, bool *operEdge_p)
{
  return SES_MX_MstpGetOperEdgePortStatus(DEFAULT_SES_DEVICE_ID,
                                          mac,
                                          operEdge_p);
}

int32_t SES_MstpSetAutoEdgePort(SES_mac_t mac, bool autoEdge)
{
  return SES_MX_MstpSetAutoEdgePort(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    autoEdge);
}

int32_t SES_MstpGetAutoEdgePortStatus(SES_mac_t mac, bool *autoEdge_p)
{
  return SES_MX_MstpGetAutoEdgePortStatus(DEFAULT_SES_DEVICE_ID,
                                          mac,
                                          autoEdge_p);
}

int32_t SES_MstpSetAutoIsolatePort(SES_mac_t mac, bool autoIsolate)
{
  return SES_MX_MstpSetAutoIsolatePort(DEFAULT_SES_DEVICE_ID,
                                       mac,
                                       autoIsolate);
}

int32_t SES_MstpGetAutoIsolatePortStatus(SES_mac_t mac, bool *autoIsolate_p)
{
  return SES_MX_MstpGetAutoIsolatePortStatus(DEFAULT_SES_DEVICE_ID,
                                             mac,
                                             autoIsolate_p);
}

int32_t SES_MstpGetIsolatePortStatus(SES_mac_t mac, bool *isolate_p)
{
  return SES_MX_MstpGetIsolatePortStatus(DEFAULT_SES_DEVICE_ID,
                                         mac,
                                         isolate_p);
}

int32_t SES_MstpGetDisputedPortStatus(SES_mac_t mac,
                                      uint8_t msti,
                                      bool *dispute_p)
{
  return SES_MX_MstpGetDisputedPortStatus(DEFAULT_SES_DEVICE_ID,
                                          mac,
                                          msti,
                                          dispute_p);
}

int32_t SES_MstpForceBpduMigrationCheck(SES_mac_t mac)
{
  return SES_MX_MstpForceBpduMigrationCheck(DEFAULT_SES_DEVICE_ID, mac);
}

int32_t SES_MstpGetPortState(SES_mac_t mac,
                             uint8_t msti,
                             TSN_ieee802_dot1q_mstp_port_state_t *portState_p)
{
  return SES_MX_MstpGetPortState(DEFAULT_SES_DEVICE_ID,
                                 mac,
                                 msti,
                                 portState_p);
}

int32_t SES_MstpGetPortRole(SES_mac_t mac,
                            uint8_t msti,
                            TSN_ieee802_dot1q_mstp_port_role_t *portRole_p)
{
  return SES_MX_MstpGetPortRole(DEFAULT_SES_DEVICE_ID,
                                mac,
                                msti,
                                portRole_p);
}

int32_t SES_MstpGetDesignatedBridgeInfo(
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p)
{
  return SES_MX_MstpGetDesignatedBridgeInfo(DEFAULT_SES_DEVICE_ID,
                                            mac,
                                            msti,
                                            bridgeId_p,
                                            portId_p);
}

int32_t SES_MstpSetMstConfigName(const char *configName_p)
{
  return SES_MX_MstpSetMstConfigName(DEFAULT_SES_DEVICE_ID,
                                     configName_p);
}

int32_t SES_MstpSetMstRevision(uint16_t revision)
{
  return SES_MX_MstpSetMstRevision(DEFAULT_SES_DEVICE_ID,
                                   revision);
}

int32_t SES_MstpSetVlanToMstiMap(
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN])
{
  return SES_MX_MstpSetVlanToMstiMap(DEFAULT_SES_DEVICE_ID,
                                     msti,
                                     length,
                                     vlanIds);
}

int32_t SES_MstpGetVlanToMstiMap(uint8_t msti,
                                 uint8_t length,
                                 char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN])
{
  return SES_MX_MstpGetVlanToMstiMap(DEFAULT_SES_DEVICE_ID,
                                     msti,
                                     length,
                                     vlanIds);
}

int32_t SES_MstpGetActiveVlansInMsti(uint8_t msti,
                                     uint16_t numVlans,
                                     uint16_t *vlanList_p)
{
  return SES_MX_MstpGetActiveVlansInMsti(DEFAULT_SES_DEVICE_ID,
                                         msti,
                                         numVlans,
                                         vlanList_p);
}

int32_t SES_MstpGetMstConfigId(TSN_ieee802_dot1q_mstp_config_id_t *mcid_p)
{
  return SES_MX_MstpGetMstConfigId(DEFAULT_SES_DEVICE_ID,
                                   mcid_p);
}

int32_t SES_MstpGetCistRootId(
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p)
{
  return SES_MX_MstpGetCistRootId(DEFAULT_SES_DEVICE_ID,
                                  cistRootId_p);
}

int32_t SES_MstpGetRegionalRootId(
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p)
{
  return SES_MX_MstpGetRegionalRootId(DEFAULT_SES_DEVICE_ID,
                                      msti,
                                      regionalRootId_p);
}

int32_t SES_MstpSetRestrictedRole(SES_mac_t mac, bool restrictedRole)
{
  return SES_MX_MstpSetRestrictedRole(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      restrictedRole);
}

int32_t SES_MstpGetRestrictedRoleStatus(SES_mac_t mac, bool *restrictedRole_p)
{
  return SES_MX_MstpGetRestrictedRoleStatus(DEFAULT_SES_DEVICE_ID,
                                            mac,
                                            restrictedRole_p);
}

int32_t SES_MstpSetRestrictedTcn(SES_mac_t mac, bool restrictedTcn)
{
  return SES_MX_MstpSetRestrictedTcn(DEFAULT_SES_DEVICE_ID,
                                     mac,
                                     restrictedTcn);
}

int32_t SES_MstpGetRestrictedTcnStatus(SES_mac_t mac, bool *restrictedTcn_p)
{
  return SES_MX_MstpGetRestrictedTcnStatus(DEFAULT_SES_DEVICE_ID,
                                           mac,
                                           restrictedTcn_p);
}

int32_t SES_MstpSetAdminP2pMac(SES_mac_t mac,
                               TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac)
{
  return SES_MX_MstpSetAdminP2pMac(DEFAULT_SES_DEVICE_ID,
                                   mac,
                                   adminP2pMac);
}

int32_t SES_MstpGetAdminP2pMacStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p)
{
  return SES_MX_MstpGetAdminP2pMacStatus(DEFAULT_SES_DEVICE_ID,
                                         mac,
                                         adminP2pMac_p);
}

int32_t SES_MstpGetOperP2pMacStatus(SES_mac_t mac, bool *operP2pMac_p)
{
  return SES_MX_MstpGetOperP2pMacStatus(DEFAULT_SES_DEVICE_ID,
                                        mac,
                                        operP2pMac_p);
}

int32_t SES_MstpGetActiveMstiCount(uint8_t *mstiCount_p)
{
  return SES_MX_MstpGetActiveMstiCount(DEFAULT_SES_DEVICE_ID, mstiCount_p);
}

int32_t SES_MstpExcludeVlanFromSpanningTree(uint16_t vlanId)
{
  return SES_MX_MstpExcludeVlanFromSpanningTree(DEFAULT_SES_DEVICE_ID, vlanId);
}

int32_t SES_MX_MstpStart(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpStart_non_blocking(sesId,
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

int32_t SES_MX_MstpGetSpanningTreeActiveStatus(sesID_t sesId, bool *active_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetSpanningTreeActiveStatus_non_blocking(sesId,
                                                        active_p,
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

int32_t SES_MX_MstpEnableSpanningTreeAllPorts(sesID_t sesId, bool enable)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpEnableSpanningTreeAllPorts_non_blocking(sesId,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_MstpEnableSpanningTreePort(sesID_t sesId,
                                          SES_mac_t mac,
                                          bool enable)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpEnableSpanningTreePort_non_blocking(sesId,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_MstpGetSpanningTreeEnableStatus(sesID_t sesId,
                                               SES_mac_t mac,
                                               bool *mstpEnStatus_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetSpanningTreeEnableStatus_non_blocking(sesId,
                                                        mac,
                                                        mstpEnStatus_p,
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

int32_t SES_MX_MstpSetProtocolVersion(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetProtocolVersion_non_blocking(sesId,
                                               protocolVersion,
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

int32_t SES_MX_MstpGetProtocolVersion(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetProtocolVersion_non_blocking(sesId,
                                               protocolVersion_p,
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

int32_t SES_MX_MstpCreateMstInstance(sesID_t sesId,
                                     uint8_t portMap,
                                     uint16_t bridgePriority,
                                     uint8_t length,
                                     const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
                                     uint8_t *mstId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpCreateMstInstance_non_blocking(sesId,
                                              portMap,
                                              bridgePriority,
                                              length,
                                              vlanIds,
                                              mstId_p,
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

int32_t SES_MX_MstpDeleteMstInstance(sesID_t sesId, uint8_t msti)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpDeleteMstInstance_non_blocking(sesId,
                                              msti,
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

int32_t SES_MX_MstpSetBridgePriority(sesID_t sesId,
                                     uint8_t msti,
                                     uint16_t priority)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetBridgePriority_non_blocking(sesId,
                                              msti,
                                              priority,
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

int32_t SES_MX_MstpGetBridgePriority(sesID_t sesId,
                                     uint8_t msti,
                                     uint16_t *priority_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetBridgePriority_non_blocking(sesId,
                                              msti,
                                              priority_p,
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

int32_t SES_MX_MstpGetBridgeId(
    sesID_t sesId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetBridgeId_non_blocking(sesId,
                                        msti,
                                        bridgeId_p,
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

int32_t SES_MX_MstpGetTimeSinceTcChange(sesID_t sesId,
                                        uint8_t msti,
                                        uint32_t *time_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetTimeSinceTcChange_non_blocking(sesId,
                                                 msti,
                                                 time_p,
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

int32_t SES_MX_MstpGetTcChangeCount(sesID_t sesId,
                                    uint8_t msti,
                                    uint32_t *count_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetTcChangeCount_non_blocking(sesId,
                                             msti,
                                             count_p,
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

int32_t SES_MX_MstpSetBridgeMaxAge(sesID_t sesId, uint16_t maxAge)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetBridgeMaxAge_non_blocking(sesId,
                                            maxAge,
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

int32_t SES_MX_MstpGetBridgeMaxAge(sesID_t sesId, uint16_t *maxAge_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetBridgeMaxAge_non_blocking(sesId,
                                            maxAge_p,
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

int32_t SES_MX_MstpGetMaxAge(sesID_t sesId, uint16_t *maxAge_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetMaxAge_non_blocking(sesId,
                                      maxAge_p,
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

int32_t SES_MX_MstpSetMaxHops(sesID_t sesId, uint8_t maxHops)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetMaxHops_non_blocking(sesId,
                                       maxHops,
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

int32_t SES_MX_MstpGetMaxHops(sesID_t sesId, uint8_t *maxHops_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetMaxHops_non_blocking(sesId,
                                       maxHops_p,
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

int32_t SES_MX_MstpSetBridgeForwardDelay(sesID_t sesId, uint16_t forwardDelay)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetBridgeForwardDelay_non_blocking(sesId,
                                                  forwardDelay,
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

int32_t SES_MX_MstpGetBridgeForwardDelay(sesID_t sesId,
                                         uint16_t *forwardDelay_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetBridgeForwardDelay_non_blocking(sesId,
                                                  forwardDelay_p,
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

int32_t SES_MX_MstpGetForwardDelay(sesID_t sesId, uint16_t *forwardDelay_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetForwardDelay_non_blocking(sesId,
                                            forwardDelay_p,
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

int32_t SES_MX_MstpSetBridgeHelloTime(sesID_t sesId, uint16_t helloTime)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetBridgeHelloTime_non_blocking(sesId,
                                               helloTime,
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

int32_t SES_MX_MstpGetBridgeHelloTime(sesID_t sesId, uint16_t *helloTime_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetBridgeHelloTime_non_blocking(sesId,
                                               helloTime_p,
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

int32_t SES_MX_MstpGetPortHelloTime(sesID_t sesId,
                                    SES_mac_t mac,
                                    uint16_t *helloTime_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetPortHelloTime_non_blocking(sesId,
                                             mac,
                                             helloTime_p,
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

int32_t SES_MX_MstpSetTxHoldCount(sesID_t sesId, uint16_t txHoldCount)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetTxHoldCount_non_blocking(sesId,
                                           txHoldCount,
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

int32_t SES_MX_MstpGetTxHoldCount(sesID_t sesId, uint16_t *txHoldCount_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetTxHoldCount_non_blocking(sesId,
                                           txHoldCount_p,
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

int32_t SES_MX_MstpSetPortPriority(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t msti,
                                   uint8_t priority)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetPortPriority_non_blocking(sesId,
                                            mac,
                                            msti,
                                            priority,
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

int32_t SES_MX_MstpGetPortPriority(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t msti,
                                   uint8_t *priority_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetPortPriority_non_blocking(sesId,
                                            mac,
                                            msti,
                                            priority_p,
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

int32_t SES_MX_MstpGetPortId(sesID_t sesId,
                             SES_mac_t mac,
                             uint8_t msti,
                             uint16_t *portId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetPortId_non_blocking(sesId,
                                      mac,
                                      msti,
                                      portId_p,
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

int32_t SES_MX_MstpSetPortPathCost(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t msti,
                                   bool external,
                                   uint32_t cost,
                                   bool autoPathCost)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetPortPathCost_non_blocking(sesId,
                                            mac,
                                            msti,
                                            external,
                                            cost,
                                            autoPathCost,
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

int32_t SES_MX_MstpGetPortPathCost(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t msti,
                                   bool external,
                                   uint32_t *cost_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetPortPathCost_non_blocking(sesId,
                                            mac,
                                            msti,
                                            external,
                                            cost_p,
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

int32_t SES_MX_MstpGetRootPathCost(sesID_t sesId,
                                   uint8_t msti,
                                   bool external,
                                   uint32_t *cost_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetRootPathCost_non_blocking(sesId,
                                            msti,
                                            external,
                                            cost_p,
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

int32_t SES_MX_MstpGetRootPortId(sesID_t sesId,
                                 uint8_t msti,
                                 uint16_t *portId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetRootPortId_non_blocking(sesId,
                                          msti,
                                          portId_p,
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

int32_t SES_MX_MstpSetAdminEdgePort(sesID_t sesId,
                                    SES_mac_t mac,
                                    bool adminEdge)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetAdminEdgePort_non_blocking(sesId,
                                             mac,
                                             adminEdge,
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

int32_t SES_MX_MstpGetAdminEdgePortStatus(sesID_t sesId,
                                          SES_mac_t mac,
                                          bool *adminEdge_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetAdminEdgePortStatus_non_blocking(sesId,
                                                   mac,
                                                   adminEdge_p,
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

int32_t SES_MX_MstpGetOperEdgePortStatus(sesID_t sesId,
                                         SES_mac_t mac,
                                         bool *operEdge_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetOperEdgePortStatus_non_blocking(sesId,
                                                  mac,
                                                  operEdge_p,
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

int32_t SES_MX_MstpSetAutoEdgePort(sesID_t sesId,
                                   SES_mac_t mac,
                                   bool autoEdge)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetAutoEdgePort_non_blocking(sesId,
                                             mac,
                                             autoEdge,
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

int32_t SES_MX_MstpGetAutoEdgePortStatus(sesID_t sesId,
                                         SES_mac_t mac,
                                         bool *autoEdge_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetAutoEdgePortStatus_non_blocking(sesId,
                                                  mac,
                                                  autoEdge_p,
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

int32_t SES_MX_MstpSetAutoIsolatePort(sesID_t sesId,
                                      SES_mac_t mac,
                                      bool autoIsolate)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetAutoIsolatePort_non_blocking(sesId,
                                               mac,
                                               autoIsolate,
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

int32_t SES_MX_MstpGetAutoIsolatePortStatus(sesID_t sesId,
                                            SES_mac_t mac,
                                            bool *autoIsolate_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetAutoIsolatePortStatus_non_blocking(sesId,
                                                     mac,
                                                     autoIsolate_p,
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

int32_t SES_MX_MstpGetIsolatePortStatus(sesID_t sesId,
                                        SES_mac_t mac,
                                        bool *isolate_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetIsolatePortStatus_non_blocking(sesId,
                                                 mac,
                                                 isolate_p,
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

int32_t SES_MX_MstpGetDisputedPortStatus(sesID_t sesId,
                                         SES_mac_t mac,
                                         uint8_t msti,
                                         bool *dispute_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetDisputedPortStatus_non_blocking(sesId,
                                                  mac,
                                                  msti,
                                                  dispute_p,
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

int32_t SES_MX_MstpForceBpduMigrationCheck(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpForceBpduMigrationCheck_non_blocking(sesId,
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

int32_t SES_MX_MstpGetPortState(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_state_t *portState_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetPortState_non_blocking(sesId,
                                         mac,
                                         msti,
                                         portState_p,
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

int32_t SES_MX_MstpGetPortRole(sesID_t sesId,
                               SES_mac_t mac,
                               uint8_t msti,
                               TSN_ieee802_dot1q_mstp_port_role_t *portRole_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetPortRole_non_blocking(sesId,
                                        mac,
                                        msti,
                                        portRole_p,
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

int32_t SES_MX_MstpGetDesignatedBridgeInfo(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetDesignatedBridgeInfo_non_blocking(sesId,
                                                    mac,
                                                    msti,
                                                    bridgeId_p,
                                                    portId_p,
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

int32_t SES_MX_MstpSetMstConfigName(sesID_t sesId,
                                    const char *configName_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetMstConfigName_non_blocking(sesId,
                                             configName_p,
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

int32_t SES_MX_MstpSetMstRevision(sesID_t sesId, uint16_t revision)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetMstRevision_non_blocking(sesId,
                                           revision,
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

int32_t SES_MX_MstpSetVlanToMstiMap(
    sesID_t sesId,
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN])
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetVlanToMstiMap_non_blocking(sesId,
                                             msti,
                                             length,
                                             vlanIds,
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

int32_t SES_MX_MstpGetVlanToMstiMap(
    sesID_t sesId,
    uint8_t msti,
    uint8_t length,
    char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN])
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetVlanToMstiMap_non_blocking(sesId,
                                             msti,
                                             length,
                                             vlanIds,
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

int32_t SES_MX_MstpGetActiveVlansInMsti(sesID_t sesId,
                                        uint8_t msti,
                                        uint16_t numVlans,
                                        uint16_t *vlanList_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetActiveVlansInMsti_non_blocking(sesId,
                                                 msti,
                                                 numVlans,
                                                 vlanList_p,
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

int32_t SES_MX_MstpGetMstConfigId(sesID_t sesId,
                                  TSN_ieee802_dot1q_mstp_config_id_t *mcid_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetMstConfigId_non_blocking(sesId,
                                           mcid_p,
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

int32_t SES_MX_MstpGetCistRootId(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetCistRootId_non_blocking(sesId,
                                          cistRootId_p,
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

int32_t SES_MX_MstpGetRegionalRootId(
    sesID_t sesId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetRegionalRootId_non_blocking(sesId,
                                             msti,
                                             regionalRootId_p,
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

int32_t SES_MX_MstpSetRestrictedRole(sesID_t sesId,
                                     SES_mac_t mac,
                                     bool restrictedRole)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetRestrictedRole_non_blocking(sesId,
                                              mac,
                                              restrictedRole,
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

int32_t SES_MX_MstpGetRestrictedRoleStatus(sesID_t sesId,
                                           SES_mac_t mac,
                                           bool *restrictedRole_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetRestrictedRoleStatus_non_blocking(sesId,
                                                    mac,
                                                    restrictedRole_p,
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

int32_t SES_MX_MstpSetRestrictedTcn(sesID_t sesId,
                                    SES_mac_t mac,
                                    bool restrictedTcn)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetRestrictedTcn_non_blocking(sesId,
                                             mac,
                                             restrictedTcn,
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

int32_t SES_MX_MstpGetRestrictedTcnStatus(sesID_t sesId,
                                          SES_mac_t mac,
                                          bool *restrictedTcn_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetRestrictedTcnStatus_non_blocking(sesId,
                                                   mac,
                                                   restrictedTcn_p,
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

int32_t SES_MX_MstpSetAdminP2pMac(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpSetAdminP2pMac_non_blocking(sesId,
                                           mac,
                                           adminP2pMac,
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

int32_t SES_MX_MstpGetAdminP2pMacStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetAdminP2pMacStatus_non_blocking(sesId,
                                                 mac,
                                                 adminP2pMac_p,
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

int32_t SES_MX_MstpGetOperP2pMacStatus(sesID_t sesId,
                                       SES_mac_t mac,
                                       bool *operP2pMac_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetOperP2pMacStatus_non_blocking(sesId,
                                                mac,
                                                operP2pMac_p,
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

int32_t SES_MX_MstpGetActiveMstiCount(sesID_t sesId, uint8_t *mstiCount_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpGetActiveMstiCount_non_blocking(sesId,
                                               mstiCount_p,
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

int32_t SES_MX_MstpExcludeVlanFromSpanningTree(sesID_t sesId, uint16_t vlanId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MstpExcludeVlanFromSpanningTree_non_blocking(sesId,
                                                        vlanId,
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

// End Functions ***************************************************************

// Static Functions ************************************************************
static int32_t SES_MstpStart_non_blocking(sesID_t sesId,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpStart_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetSpanningTreeActiveStatus_non_blocking(
    sesID_t sesId,
    bool *active_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetActiveStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)active_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpEnableSpanningTreeAllPorts_non_blocking(
    sesID_t sesId,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpEnableSpanningTreeAllPorts_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpEnableSpanningTreePort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpEnableSpanningTreePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetSpanningTreeEnableStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *mstpEnStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetEnStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)mstpEnStatus_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetProtocolVersion_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetProtocolVersion_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put32((uint32_t)protocolVersion, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetProtocolVersion_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetProtocolVersion_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)protocolVersion_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpCreateMstInstance_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    uint16_t bridgePriority,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    uint8_t *mstId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpCreateMstInstance_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  uint8_t i;
  uint8_t j;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)mstId_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put16(bridgePriority, &reqBuf_p, &rpcMsgSize);
  Put8(length, &reqBuf_p, &rpcMsgSize);

  //Putbv 1st byte indicating total size
  Put32((length * SES_MSTP_VLAN_RANGE_NAME_LEN), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < length; i++) {
    for (j = 0; j < SES_MSTP_VLAN_RANGE_NAME_LEN && vlanIds[i][j] != '\0'; j++) {
      Put8((uint8_t)vlanIds[i][j], &reqBuf_p, &rpcMsgSize);
    }
    // Fill the remaining array with NULL
    for (; j < SES_MSTP_VLAN_RANGE_NAME_LEN; j++) {
      Put8('\0', &reqBuf_p, &rpcMsgSize);
    }
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpDeleteMstInstance_non_blocking(sesID_t sesId,
                                                      uint8_t msti,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpDeleteMstInstance_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpSetBridgePriority_non_blocking(sesID_t sesId,
                                                      uint8_t msti,
                                                      uint16_t priority,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetBridgePriority_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put16(priority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetBridgePriority_non_blocking(sesID_t sesId,
                                                      uint8_t msti,
                                                      uint16_t *priority_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetBridgePriority_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void*)priority_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetBridgeId_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetBridgeId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)bridgeId_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetTimeSinceTcChange_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint32_t *time_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetTimeSinceTcChange_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)time_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetTcChangeCount_non_blocking(sesID_t sesId,
                                                     uint8_t msti,
                                                     uint32_t *count_p,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetTcChangeCount_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)count_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetBridgeMaxAge_non_blocking(sesID_t sesId,
                                                    uint16_t maxAge,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetBridgeMaxAge_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put16(maxAge, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetBridgeMaxAge_non_blocking(sesID_t sesId,
                                                    uint16_t *maxAge_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetBridgeMaxAge_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)maxAge_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetMaxAge_non_blocking(sesID_t sesId,
                                              uint16_t *maxAge_p,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetMaxAge_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)maxAge_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpSetMaxHops_non_blocking(sesID_t sesId,
                                               uint8_t maxHops,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetMaxHops_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put8(maxHops, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetMaxHops_non_blocking(sesID_t sesId,
                                               uint8_t *maxHops_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetMaxHops_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)maxHops_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetBridgeForwardDelay_non_blocking(
    sesID_t sesId,
    uint16_t forwardDelay,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetBridgeForwardDelay_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put32(forwardDelay, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetBridgeForwardDelay_non_blocking(
    sesID_t sesId,
    uint16_t *forwardDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetBridgeForwardDelay_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)forwardDelay_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetForwardDelay_non_blocking(sesID_t sesId,
                                                    uint16_t *forwardDelay_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetForwardDelay_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)forwardDelay_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetBridgeHelloTime_non_blocking(
    sesID_t sesId,
    uint16_t helloTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetBridgeHelloTime_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put16(helloTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetBridgeHelloTime_non_blocking(
    sesID_t sesId,
    uint16_t *helloTime_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetBridgeHelloTime_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)helloTime_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetPortHelloTime_non_blocking(sesID_t sesId,
                                                     SES_mac_t mac, 
                                                     uint16_t *helloTime_p,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetPortHelloTime_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)helloTime_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetTxHoldCount_non_blocking(sesID_t sesId,
                                                   uint16_t txHoldCount,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetTxHoldCount_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put16(txHoldCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                      SES_mstpServiceCode,
                      SES_MSTP_TargetID,
                      whatDataEntry_p->targetOp,
                      sequenceNumber,
                      rpcMsgSize,
                      txBuf_p);
  return rv;

}

static int32_t SES_MstpGetTxHoldCount_non_blocking(sesID_t sesId,
                                                   uint16_t *txHoldCount_p,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetTxHoldCount_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)txHoldCount_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpSetPortPriority_non_blocking(sesID_t sesId,
                                                    SES_mac_t mac,
                                                    uint8_t msti,
                                                    uint8_t priority,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetPortPriority_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(priority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetPortPriority_non_blocking(sesID_t sesId,
                                                    SES_mac_t mac,
                                                    uint8_t msti,
                                                    uint8_t *priority_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetPortPriority_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)priority_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetPortId_non_blocking(sesID_t sesId,
                                              SES_mac_t mac,
                                              uint8_t msti,
                                              uint16_t *portId_p,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetPortId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)portId_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetPortPathCost_non_blocking(sesID_t sesId,
                                                    SES_mac_t mac,
                                                    uint8_t msti,
                                                    bool external,
                                                    uint32_t cost,
                                                    bool autoPathCost,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetPortPathCost_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(external, &reqBuf_p, &rpcMsgSize);
  Put32(cost, &reqBuf_p, &rpcMsgSize);
  Put8(autoPathCost, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetPortPathCost_non_blocking(sesID_t sesId,
                                                    SES_mac_t mac,
                                                    uint8_t msti,
                                                    bool external,
                                                    uint32_t *cost_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetPortPathCost_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)cost_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(external, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetRootPathCost_non_blocking(sesID_t sesId,
                                                    uint8_t msti,
                                                    bool external,
                                                    uint32_t *cost_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetRootPathCost_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)cost_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(external, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetRootPortId_non_blocking(sesID_t sesId,
                                                  uint8_t msti,
                                                  uint16_t *portId_p,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetRootPortId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)portId_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpSetAdminEdgePort_non_blocking(sesID_t sesId,
                                                     SES_mac_t mac,
                                                     bool adminEdge,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetAdminEdgePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put8(adminEdge, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetAdminEdgePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *adminEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetAdminEdgePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)adminEdge_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetOperEdgePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *operEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetOperEdgeStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)operEdge_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetAutoEdgePort_non_blocking(sesID_t sesId,
                                                    SES_mac_t mac,
                                                    bool autoEdge,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetAutoEdgePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put8(autoEdge, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetAutoEdgePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *autoEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetAutoEdgePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)autoEdge_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetAutoIsolatePort_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool autoIsolate,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetAutoIsolatePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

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
  Put8(autoIsolate, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                      SES_mstpServiceCode,
                      SES_MSTP_TargetID,
                      whatDataEntry_p->targetOp,
                      sequenceNumber,
                      rpcMsgSize,
                      txBuf_p);
  return rv;

}

static int32_t SES_MstpGetAutoIsolatePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *autoIsolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetAutoIsolatePort_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)autoIsolate_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetIsolatePortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *isolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetIsolatePortStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)isolate_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetDisputedPortStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    bool *dispute_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetDisputedPortStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)dispute_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}


static int32_t SES_MstpForceBpduMigrationCheck_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpForceBpduMigrationCheck_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetPortState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_state_t *portState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetPortState_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)portState_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetPortRole_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_role_t *portRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetPortRole_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)portRole_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetDesignatedBridgeInfo_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetDesignatedBridgeInfo_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 2;
  dataStore_p->argStore_p[0] = (void *)bridgeId_p;
  dataStore_p->argStore_p[1] = (void *)portId_p;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetMstConfigName_non_blocking(sesID_t sesId,
                                                     const char *configName_p,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetMstConfigName_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  uint8_t i;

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
  /*
  * If the Configuration Name is less than 32 characters, the text string should
  * be terminated by the NULL character, with the remainder of the 32-octet
  * field filled with NULL characters. Otherwise, the text string is encoded
  * with no terminating NULL character
  */
  Put32(TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN,
        &reqBuf_p,
        &rpcMsgSize);
  for ((i = 0);
       ((i < TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN) && (configName_p[i] != 0));
       i++) {
    Put8((uint8_t)configName_p[i], &reqBuf_p, &rpcMsgSize);
  }

  for (; i < TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN; i++) {
    Put8(0, &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetMstRevision_non_blocking(sesID_t sesId,
                                                   uint16_t revision,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetMstRevision_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put16(revision, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetVlanToMstiMap_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetVlanToMstiMap_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  uint8_t i;
  uint8_t j;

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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(length, &reqBuf_p, &rpcMsgSize);

  //Putbv 1st byte indicating total size
  Put32((length * SES_MSTP_VLAN_RANGE_NAME_LEN), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < length; i++) {
    for (j = 0; j < SES_MSTP_VLAN_RANGE_NAME_LEN && vlanIds[i][j] != '\0'; j++) {
      Put8((uint8_t)vlanIds[i][j], &reqBuf_p, &rpcMsgSize);
    }
    // Fill the remaining array with NULL
    for (; j < SES_MSTP_VLAN_RANGE_NAME_LEN; j++) {
      Put8('\0', &reqBuf_p, &rpcMsgSize);
    }
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetVlanToMstiMap_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint8_t length,
    char vlanIds[][SES_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetVlanToMstiMap_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)vlanIds;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(length, &reqBuf_p, &rpcMsgSize);
  
  //Putbv 1st element indicating total array size
  Put32((length * SES_MSTP_VLAN_RANGE_NAME_LEN), 
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetActiveVlansInMsti_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    uint16_t numVlans,
    uint16_t *vlanList_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetActiveVlansInMsti_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)vlanList_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put16(numVlans, &reqBuf_p, &rpcMsgSize); 

  //Putbv 1st element indicating total array size 
  Put32((numVlans * sizeof(uint16_t)),
         &reqBuf_p,
         &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetMstConfigId_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_config_id_t *mcid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetMstConfigId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)mcid_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
   //Putbv 1st byte indicating total size
  Put32(sizeof(TSN_ieee802_dot1q_mstp_config_id_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpGetCistRootId_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetCistRootId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)cistRootId_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
               &reqBuf_p,
               &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetRegionalRootId_non_blocking(
    sesID_t sesId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetRegionalRootId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)regionalRootId_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetRestrictedRole_non_blocking(sesID_t sesId,
                                                      SES_mac_t mac,
                                                      bool restrictedRole,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetRestrictedRole_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put8(restrictedRole, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetRestrictedRoleStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *restrictedRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetRestrictedRole_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 1;
  dataStore_p->argStore_p[0] = (void *)restrictedRole_p;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetRestrictedTcn_non_blocking(sesID_t sesId,
                                                     SES_mac_t mac,
                                                     bool restrictedTcn,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetRestrictedTcn_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put8(restrictedTcn, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetRestrictedTcnStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *restrictedTcn_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetRestrictedTcn_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 1;
  dataStore_p->argStore_p[0] = (void *)restrictedTcn_p;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpSetAdminP2pMac_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpSetAdminP2pMac_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put32((uint32_t)adminP2pMac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetAdminP2pMacStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetAdminP2pMac_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)adminP2pMac_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetOperP2pMacStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    bool *operP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetOperP2pMac_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)operP2pMac_p;
  dataStore_p->numArgs = 1;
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
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_MstpGetActiveMstiCount_non_blocking(
    sesID_t sesId,
    uint8_t *mstiCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpGetActiveMstiCount_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = (void *)mstiCount_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t SES_MstpExcludeVlanFromSpanningTree_non_blocking(
    sesID_t sesId,
    uint16_t vlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_MSTP_WhatDataArray[SES_MstpExcludeVlanFromMstp_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;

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
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_mstpServiceCode,
                       SES_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}
