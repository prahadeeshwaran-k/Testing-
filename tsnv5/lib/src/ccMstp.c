/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
 */

// Includes *******************************************************************
#include <stdlib.h>

#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccMstp.h"
#include "../h_stock/ccMstpCommon.h"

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
static int32_t CCMstpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetSpanningTreeActiveStatusNonBlocking(
    ccID_t ccId,
    bool *active_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpEnableSpanningTreeAllPortsNonBlocking(
    ccID_t ccId,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpEnableSpanningTreePortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetSpanningTreeEnableStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *mstpEnStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetProtocolVersionNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetProtocolVersionNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpCreateMstInstanceNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    uint16_t bridgePriority,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    uint8_t *mstId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpDeleteMstInstanceNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetBridgePriorityNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint16_t priority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetBridgePriorityNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint16_t *priority_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetBridgeIdNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetTimeSinceTcChangeNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint32_t *time_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetTcChangeCountNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint32_t *count_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetBridgeMaxAgeNonBlocking(
    ccID_t ccId,
    uint16_t maxAge,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetBridgeMaxAgeNonBlocking(
    ccID_t ccId,
    uint16_t *maxAge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetMaxAgeNonBlocking(
    ccID_t ccId,
    uint16_t *maxAge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetMaxHopsNonBlocking(
    ccID_t ccId,
    uint8_t maxHops,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetMaxHopsNonBlocking(
    ccID_t ccId,
    uint8_t *maxHops_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetBridgeForwardDelayNonBlocking(
    ccID_t ccId,
    uint16_t forwardDelay,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetBridgeForwardDelayNonBlocking(
    ccID_t ccId,
    uint16_t *forwardDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetForwardDelayNonBlocking(
    ccID_t ccId,
    uint16_t *forwardDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetBridgeHelloTimeNonBlocking(
    ccID_t ccId,
    uint16_t helloTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetBridgeHelloTimeNonBlocking(
    ccID_t ccId,
    uint16_t *helloTime_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetPortHelloTimeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *helloTime_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetTxHoldCountNonBlocking(
    ccID_t ccId,
    uint16_t txHoldCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetTxHoldCountNonBlocking(
    ccID_t ccId,
    uint16_t *txHoldCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetPortPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    uint8_t priority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetPortPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    uint8_t *priority_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetPortIdNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetPortPathCostNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    bool external,
    uint32_t cost,
    bool autoPathCost,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetPortPathCostNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    bool external,
    uint32_t *cost_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetRootPathCostNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    bool external,
    uint32_t *cost_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetRootPortIdNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetAdminEdgePortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool adminEdge,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetAdminEdgePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *adminEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetOperEdgePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *operEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetAutoEdgePortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool autoEdge,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetAutoEdgePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *autoEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetAutoIsolatePortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool autoIsolate,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetAutoIsolatePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *autoIsolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetIsolatePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *isolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetDisputedPortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    bool *dispute_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpForceBpduMigrationCheckNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetPortStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_state_t *portState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetPortRoleNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_role_t *portRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetDesignatedBridgeInfoNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetMstConfigNameNonBlocking(
    ccID_t ccId,
    const char *configName_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetMstRevisionNonBlocking(
    ccID_t ccId,
    uint16_t revision,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetVlanToMstiMapNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetVlanToMstiMapNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint8_t length,
    char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetActiveVlansInMstiNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint16_t numVlans,
    uint16_t *vlanList_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetMstConfigIdNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_config_id_t *mcid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetCistRootIdNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetRegionalRootIdNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetRestrictedRoleNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool restrictedRole,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetRestrictedRoleStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *restrictedRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetRestrictedTcnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool restrictedTcn,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetRestrictedTcnStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *restrictedTcn_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpSetAdminP2pMacNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetAdminP2pMacStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetOperP2pMacStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *operP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpGetActiveMstiCountNonBlocking(
    ccID_t ccId,
    uint8_t *mstiCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCMstpExcludeVlanFromSpanningTreeNonBlocking(
    ccID_t ccId,
    uint16_t vlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t CCMstpStart(void)
{
  return CCMxStart(DEFAULT_CC_DEVICE_ID);
}

int32_t CCMstpGetSpanningTreeActiveStatus(bool *active_p)
{
  return CCMxGetSpanningTreeActiveStatus(DEFAULT_CC_DEVICE_ID,
                                                active_p);
}

int32_t CCMstpEnableSpanningTreeAllPorts(bool enable)
{
  return CCMxEnableSpanningTreeAllPorts(DEFAULT_CC_DEVICE_ID, enable);
}

int32_t CCMstpEnableSpanningTreePort(CC_mac_t mac, bool enable)
{
  return CCMxEnableSpanningTreePort(DEFAULT_CC_DEVICE_ID, mac, enable);
}

int32_t CCMstpGetSpanningTreeEnableStatus(CC_mac_t mac, bool *mstpEnStatus_p)
{
  return CCMxGetSpanningTreeEnableStatus(DEFAULT_CC_DEVICE_ID,
                                                mac,
                                                mstpEnStatus_p);
}

int32_t CCMstpSetProtocolVersion(
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion)
{
  return CCMxSetProtocolVersion(DEFAULT_CC_DEVICE_ID,
                                       protocolVersion);
}

int32_t CCMstpGetProtocolVersion(
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p)
{
  return CCMxGetProtocolVersion(DEFAULT_CC_DEVICE_ID,
                                       protocolVersion_p);
}

int32_t CCMstpCreateMstInstance(
    uint8_t portMap,
    uint16_t bridgePriority,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    uint8_t *mstId_p)
{
  return CCMxCreateMstInstance(DEFAULT_CC_DEVICE_ID,
                                      portMap,
                                      bridgePriority,
                                      length,
                                      vlanIds,
                                      mstId_p);
}

int32_t CCMstpDeleteMstInstance(uint8_t msti)
{
  return CCMxDeleteMstInstance(DEFAULT_CC_DEVICE_ID, msti);
}

int32_t CCMstpSetBridgePriority(uint8_t msti, uint16_t priority)
{
  return CCMxSetBridgePriority(DEFAULT_CC_DEVICE_ID,
                                      msti,
                                      priority);
}

int32_t CCMstpGetBridgePriority(uint8_t msti, uint16_t *priority_p)
{
  return CCMxGetBridgePriority(DEFAULT_CC_DEVICE_ID,
                                      msti,
                                      priority_p);
}

int32_t CCMstpGetBridgeId(
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p)
{
  return CCMxGetBridgeId(DEFAULT_CC_DEVICE_ID,
                                msti,
                                bridgeId_p);
}

int32_t CCMstpGetTimeSinceTcChange(uint8_t msti,
                                     uint32_t *time_p)
{
  return CCMxGetTimeSinceTcChange(DEFAULT_CC_DEVICE_ID,
                                         msti,
                                         time_p);
}

int32_t CCMstpGetTcChangeCount(uint8_t msti,
                                 uint32_t *count_p)
{
  return CCMxGetTcChangeCount(DEFAULT_CC_DEVICE_ID,
                                     msti,
                                     count_p);
}

int32_t CCMstpSetBridgeMaxAge(uint16_t maxAge)
{
  return CCMxSetBridgeMaxAge(DEFAULT_CC_DEVICE_ID, maxAge);
}

int32_t CCMstpGetBridgeMaxAge(uint16_t *maxAge_p)
{
  return CCMxGetBridgeMaxAge(DEFAULT_CC_DEVICE_ID, maxAge_p);
}

int32_t CCMstpGetMaxAge(uint16_t *maxAge_p)
{
  return CCMxGetMaxAge(DEFAULT_CC_DEVICE_ID, maxAge_p);
}

int32_t CCMstpSetMaxHops(uint8_t maxHops)
{
  return CCMxSetMaxHops(DEFAULT_CC_DEVICE_ID, maxHops);
}

int32_t CCMstpGetMaxHops(uint8_t *maxHops_p)
{
  return CCMxGetMaxHops(DEFAULT_CC_DEVICE_ID, maxHops_p);
}

int32_t CCMstpSetBridgeForwardDelay(uint16_t forwardDelay)
{
  return CCMxSetBridgeForwardDelay(DEFAULT_CC_DEVICE_ID,
                                          forwardDelay);
}

int32_t CCMstpGetBridgeForwardDelay(uint16_t *forwardDelay_p)
{
  return CCMxGetBridgeForwardDelay(DEFAULT_CC_DEVICE_ID,
                                          forwardDelay_p);
}

int32_t CCMstpGetForwardDelay(uint16_t *forwardDelay_p)
{
  return CCMxGetForwardDelay(DEFAULT_CC_DEVICE_ID,
                                    forwardDelay_p);
}

int32_t CCMstpSetBridgeHelloTime(uint16_t helloTime)
{
  return CCMxSetBridgeHelloTime(DEFAULT_CC_DEVICE_ID, helloTime);
}

int32_t CCMstpGetBridgeHelloTime(uint16_t *helloTime_p)
{
  return CCMxGetBridgeHelloTime(DEFAULT_CC_DEVICE_ID, helloTime_p);
}

int32_t CCMstpGetPortHelloTime(CC_mac_t mac, uint16_t *helloTime_p)
{
  return CCMxGetPortHelloTime(DEFAULT_CC_DEVICE_ID, mac, helloTime_p);
}

int32_t CCMstpSetTxHoldCount(uint16_t txHoldCount)
{
  return CCMxSetTxHoldCount(DEFAULT_CC_DEVICE_ID, txHoldCount);
}

int32_t CCMstpGetTxHoldCount(uint16_t *txHoldCount_p)
{
  return CCMxGetTxHoldCount(DEFAULT_CC_DEVICE_ID, txHoldCount_p);
}

int32_t CCMstpSetPortPriority(CC_mac_t mac,
                                uint8_t msti,
                                uint8_t priority)
{
  return CCMxSetPortPriority(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    msti,
                                    priority);
}

int32_t CCMstpGetPortPriority(CC_mac_t mac,
                                uint8_t msti,
                                uint8_t *priority_p)
{
  return CCMxGetPortPriority(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    msti,
                                    priority_p);
}

int32_t CCMstpGetPortId(CC_mac_t mac,
                          uint8_t msti,
                          uint16_t *portId_p)
{
  return CCMxGetPortId(DEFAULT_CC_DEVICE_ID,
                              mac,
                              msti,
                              portId_p);
}

int32_t CCMstpSetPortPathCost(CC_mac_t mac,
                                uint8_t msti,
                                bool external,
                                uint32_t cost,
                                bool autoPathCost)
{
  return CCMxSetPortPathCost(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    msti,
                                    external,
                                    cost,
                                    autoPathCost);
}

int32_t CCMstpGetPortPathCost(CC_mac_t mac,
                                uint8_t msti,
                                bool external,
                                uint32_t *cost_p)
{
  return CCMxGetPortPathCost(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    msti,
                                    external,
                                    cost_p);
}

int32_t CCMstpGetRootPathCost(uint8_t msti, bool external, uint32_t *cost_p)
{
  return CCMxGetRootPathCost(DEFAULT_CC_DEVICE_ID,
                                    msti,
                                    external,
                                    cost_p);
}

int32_t CCMstpGetRootPortId(uint8_t msti,
                              uint16_t *portId_p)
{
  return CCMxGetRootPortId(DEFAULT_CC_DEVICE_ID,
                                  msti,
                                  portId_p);
}

int32_t CCMstpSetAdminEdgePort(CC_mac_t mac, bool adminEdge)
{
  return CCMxSetAdminEdgePort(DEFAULT_CC_DEVICE_ID,
                                     mac,
                                     adminEdge);
}

int32_t CCMstpGetAdminEdgePortStatus(CC_mac_t mac, bool *adminEdge_p)
{
  return CCMxGetAdminEdgePortStatus(DEFAULT_CC_DEVICE_ID,
                                           mac,
                                           adminEdge_p);
}

int32_t CCMstpGetOperEdgePortStatus(CC_mac_t mac, bool *operEdge_p)
{
  return CCMxGetOperEdgePortStatus(DEFAULT_CC_DEVICE_ID,
                                          mac,
                                          operEdge_p);
}

int32_t CCMstpSetAutoEdgePort(CC_mac_t mac, bool autoEdge)
{
  return CCMxSetAutoEdgePort(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    autoEdge);
}

int32_t CCMstpGetAutoEdgePortStatus(CC_mac_t mac, bool *autoEdge_p)
{
  return CCMxGetAutoEdgePortStatus(DEFAULT_CC_DEVICE_ID,
                                          mac,
                                          autoEdge_p);
}

int32_t CCMstpSetAutoIsolatePort(CC_mac_t mac, bool autoIsolate)
{
  return CCMxSetAutoIsolatePort(DEFAULT_CC_DEVICE_ID,
                                       mac,
                                       autoIsolate);
}

int32_t CCMstpGetAutoIsolatePortStatus(CC_mac_t mac, bool *autoIsolate_p)
{
  return CCMxGetAutoIsolatePortStatus(DEFAULT_CC_DEVICE_ID,
                                             mac,
                                             autoIsolate_p);
}

int32_t CCMstpGetIsolatePortStatus(CC_mac_t mac, bool *isolate_p)
{
  return CCMxGetIsolatePortStatus(DEFAULT_CC_DEVICE_ID,
                                         mac,
                                         isolate_p);
}

int32_t CCMstpGetDisputedPortStatus(CC_mac_t mac,
                                      uint8_t msti,
                                      bool *dispute_p)
{
  return CCMxGetDisputedPortStatus(DEFAULT_CC_DEVICE_ID,
                                          mac,
                                          msti,
                                          dispute_p);
}

int32_t CCMstpForceBpduMigrationCheck(CC_mac_t mac)
{
  return CCMxForceBpduMigrationCheck(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCMstpGetPortState(CC_mac_t mac,
                             uint8_t msti,
                             TSN_ieee802_dot1q_mstp_port_state_t *portState_p)
{
  return CCMxGetPortState(DEFAULT_CC_DEVICE_ID,
                                 mac,
                                 msti,
                                 portState_p);
}

int32_t CCMstpGetPortRole(CC_mac_t mac,
                            uint8_t msti,
                            TSN_ieee802_dot1q_mstp_port_role_t *portRole_p)
{
  return CCMxGetPortRole(DEFAULT_CC_DEVICE_ID,
                                mac,
                                msti,
                                portRole_p);
}

int32_t CCMstpGetDesignatedBridgeInfo(
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p)
{
  return CCMxGetDesignatedBridgeInfo(DEFAULT_CC_DEVICE_ID,
                                            mac,
                                            msti,
                                            bridgeId_p,
                                            portId_p);
}

int32_t CCMstpSetMstConfigName(const char *configName_p)
{
  return CCMxSetMstConfigName(DEFAULT_CC_DEVICE_ID,
                                     configName_p);
}

int32_t CCMstpSetMstRevision(uint16_t revision)
{
  return CCMxSetMstRevision(DEFAULT_CC_DEVICE_ID,
                                   revision);
}

int32_t CCMstpSetVlanToMstiMap(
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN])
{
  return CCMxSetVlanToMstiMap(DEFAULT_CC_DEVICE_ID,
                                     msti,
                                     length,
                                     vlanIds);
}

int32_t CCMstpGetVlanToMstiMap(uint8_t msti,
                                 uint8_t length,
                                 char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN])
{
  return CCMxGetVlanToMstiMap(DEFAULT_CC_DEVICE_ID,
                                     msti,
                                     length,
                                     vlanIds);
}

int32_t CCMstpGetActiveVlansInMsti(uint8_t msti,
                                     uint16_t numVlans,
                                     uint16_t *vlanList_p)
{
  return CCMxGetActiveVlansInMsti(DEFAULT_CC_DEVICE_ID,
                                         msti,
                                         numVlans,
                                         vlanList_p);
}

int32_t CCMstpGetMstConfigId(TSN_ieee802_dot1q_mstp_config_id_t *mcid_p)
{
  return CCMxGetMstConfigId(DEFAULT_CC_DEVICE_ID,
                                   mcid_p);
}

int32_t CCMstpGetCistRootId(
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p)
{
  return CCMxGetCistRootId(DEFAULT_CC_DEVICE_ID,
                                  cistRootId_p);
}

int32_t CCMstpGetRegionalRootId(
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p)
{
  return CCMxGetRegionalRootId(DEFAULT_CC_DEVICE_ID,
                                      msti,
                                      regionalRootId_p);
}

int32_t CCMstpSetRestrictedRole(CC_mac_t mac, bool restrictedRole)
{
  return CCMxSetRestrictedRole(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      restrictedRole);
}

int32_t CCMstpGetRestrictedRoleStatus(CC_mac_t mac, bool *restrictedRole_p)
{
  return CCMxGetRestrictedRoleStatus(DEFAULT_CC_DEVICE_ID,
                                            mac,
                                            restrictedRole_p);
}

int32_t CCMstpSetRestrictedTcn(CC_mac_t mac, bool restrictedTcn)
{
  return CCMxSetRestrictedTcn(DEFAULT_CC_DEVICE_ID,
                                     mac,
                                     restrictedTcn);
}

int32_t CCMstpGetRestrictedTcnStatus(CC_mac_t mac, bool *restrictedTcn_p)
{
  return CCMxGetRestrictedTcnStatus(DEFAULT_CC_DEVICE_ID,
                                           mac,
                                           restrictedTcn_p);
}

int32_t CCMstpSetAdminP2pMac(CC_mac_t mac,
                               TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac)
{
  return CCMxSetAdminP2pMac(DEFAULT_CC_DEVICE_ID,
                                   mac,
                                   adminP2pMac);
}

int32_t CCMstpGetAdminP2pMacStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p)
{
  return CCMxGetAdminP2pMacStatus(DEFAULT_CC_DEVICE_ID,
                                         mac,
                                         adminP2pMac_p);
}

int32_t CCMstpGetOperP2pMacStatus(CC_mac_t mac, bool *operP2pMac_p)
{
  return CCMxGetOperP2pMacStatus(DEFAULT_CC_DEVICE_ID,
                                        mac,
                                        operP2pMac_p);
}

int32_t CCMstpGetActiveMstiCount(uint8_t *mstiCount_p)
{
  return CCMxGetActiveMstiCount(DEFAULT_CC_DEVICE_ID, mstiCount_p);
}

int32_t CCMstpExcludeVlanFromSpanningTree(uint16_t vlanId)
{
  return CCMxExcludeVlanFromSpanningTree(DEFAULT_CC_DEVICE_ID, vlanId);
}

int32_t CCMxStart(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpStartNonBlocking(ccId,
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

int32_t CCMxGetSpanningTreeActiveStatus(ccID_t ccId, bool *active_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetSpanningTreeActiveStatusNonBlocking(ccId,
                                                        active_p,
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

int32_t CCMxEnableSpanningTreeAllPorts(ccID_t ccId, bool enable)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpEnableSpanningTreeAllPortsNonBlocking(ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxEnableSpanningTreePort(ccID_t ccId,
                                          CC_mac_t mac,
                                          bool enable)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpEnableSpanningTreePortNonBlocking(ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxGetSpanningTreeEnableStatus(ccID_t ccId,
                                               CC_mac_t mac,
                                               bool *mstpEnStatus_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetSpanningTreeEnableStatusNonBlocking(ccId,
                                                        mac,
                                                        mstpEnStatus_p,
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

int32_t CCMxSetProtocolVersion(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetProtocolVersionNonBlocking(ccId,
                                               protocolVersion,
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

int32_t CCMxGetProtocolVersion(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetProtocolVersionNonBlocking(ccId,
                                               protocolVersion_p,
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

int32_t CCMxCreateMstInstance(ccID_t ccId,
                                     uint8_t portMap,
                                     uint16_t bridgePriority,
                                     uint8_t length,
                                     const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
                                     uint8_t *mstId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpCreateMstInstanceNonBlocking(ccId,
                                              portMap,
                                              bridgePriority,
                                              length,
                                              vlanIds,
                                              mstId_p,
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

int32_t CCMxDeleteMstInstance(ccID_t ccId, uint8_t msti)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpDeleteMstInstanceNonBlocking(ccId,
                                              msti,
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

int32_t CCMxSetBridgePriority(ccID_t ccId,
                                     uint8_t msti,
                                     uint16_t priority)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetBridgePriorityNonBlocking(ccId,
                                              msti,
                                              priority,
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

int32_t CCMxGetBridgePriority(ccID_t ccId,
                                     uint8_t msti,
                                     uint16_t *priority_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetBridgePriorityNonBlocking(ccId,
                                              msti,
                                              priority_p,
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

int32_t CCMxGetBridgeId(
    ccID_t ccId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetBridgeIdNonBlocking(ccId,
                                        msti,
                                        bridgeId_p,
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

int32_t CCMxGetTimeSinceTcChange(ccID_t ccId,
                                        uint8_t msti,
                                        uint32_t *time_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetTimeSinceTcChangeNonBlocking(ccId,
                                                 msti,
                                                 time_p,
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

int32_t CCMxGetTcChangeCount(ccID_t ccId,
                                    uint8_t msti,
                                    uint32_t *count_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetTcChangeCountNonBlocking(ccId,
                                             msti,
                                             count_p,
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

int32_t CCMxSetBridgeMaxAge(ccID_t ccId, uint16_t maxAge)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetBridgeMaxAgeNonBlocking(ccId,
                                            maxAge,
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

int32_t CCMxGetBridgeMaxAge(ccID_t ccId, uint16_t *maxAge_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetBridgeMaxAgeNonBlocking(ccId,
                                            maxAge_p,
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

int32_t CCMxGetMaxAge(ccID_t ccId, uint16_t *maxAge_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetMaxAgeNonBlocking(ccId,
                                      maxAge_p,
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

int32_t CCMxSetMaxHops(ccID_t ccId, uint8_t maxHops)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetMaxHopsNonBlocking(ccId,
                                       maxHops,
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

int32_t CCMxGetMaxHops(ccID_t ccId, uint8_t *maxHops_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetMaxHopsNonBlocking(ccId,
                                       maxHops_p,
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

int32_t CCMxSetBridgeForwardDelay(ccID_t ccId, uint16_t forwardDelay)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetBridgeForwardDelayNonBlocking(ccId,
                                                  forwardDelay,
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

int32_t CCMxGetBridgeForwardDelay(ccID_t ccId,
                                         uint16_t *forwardDelay_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetBridgeForwardDelayNonBlocking(ccId,
                                                  forwardDelay_p,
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

int32_t CCMxGetForwardDelay(ccID_t ccId, uint16_t *forwardDelay_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetForwardDelayNonBlocking(ccId,
                                            forwardDelay_p,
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

int32_t CCMxSetBridgeHelloTime(ccID_t ccId, uint16_t helloTime)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetBridgeHelloTimeNonBlocking(ccId,
                                               helloTime,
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

int32_t CCMxGetBridgeHelloTime(ccID_t ccId, uint16_t *helloTime_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetBridgeHelloTimeNonBlocking(ccId,
                                               helloTime_p,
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

int32_t CCMxGetPortHelloTime(ccID_t ccId,
                                    CC_mac_t mac,
                                    uint16_t *helloTime_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetPortHelloTimeNonBlocking(ccId,
                                             mac,
                                             helloTime_p,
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

int32_t CCMxSetTxHoldCount(ccID_t ccId, uint16_t txHoldCount)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetTxHoldCountNonBlocking(ccId,
                                           txHoldCount,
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

int32_t CCMxGetTxHoldCount(ccID_t ccId, uint16_t *txHoldCount_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetTxHoldCountNonBlocking(ccId,
                                           txHoldCount_p,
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

int32_t CCMxSetPortPriority(ccID_t ccId,
                                   CC_mac_t mac,
                                   uint8_t msti,
                                   uint8_t priority)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetPortPriorityNonBlocking(ccId,
                                            mac,
                                            msti,
                                            priority,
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

int32_t CCMxGetPortPriority(ccID_t ccId,
                                   CC_mac_t mac,
                                   uint8_t msti,
                                   uint8_t *priority_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetPortPriorityNonBlocking(ccId,
                                            mac,
                                            msti,
                                            priority_p,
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

int32_t CCMxGetPortId(ccID_t ccId,
                             CC_mac_t mac,
                             uint8_t msti,
                             uint16_t *portId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetPortIdNonBlocking(ccId,
                                      mac,
                                      msti,
                                      portId_p,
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

int32_t CCMxSetPortPathCost(ccID_t ccId,
                                   CC_mac_t mac,
                                   uint8_t msti,
                                   bool external,
                                   uint32_t cost,
                                   bool autoPathCost)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetPortPathCostNonBlocking(ccId,
                                            mac,
                                            msti,
                                            external,
                                            cost,
                                            autoPathCost,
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

int32_t CCMxGetPortPathCost(ccID_t ccId,
                                   CC_mac_t mac,
                                   uint8_t msti,
                                   bool external,
                                   uint32_t *cost_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetPortPathCostNonBlocking(ccId,
                                            mac,
                                            msti,
                                            external,
                                            cost_p,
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

int32_t CCMxGetRootPathCost(ccID_t ccId,
                                   uint8_t msti,
                                   bool external,
                                   uint32_t *cost_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetRootPathCostNonBlocking(ccId,
                                            msti,
                                            external,
                                            cost_p,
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

int32_t CCMxGetRootPortId(ccID_t ccId,
                                 uint8_t msti,
                                 uint16_t *portId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetRootPortIdNonBlocking(ccId,
                                          msti,
                                          portId_p,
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

int32_t CCMxSetAdminEdgePort(ccID_t ccId,
                                    CC_mac_t mac,
                                    bool adminEdge)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetAdminEdgePortNonBlocking(ccId,
                                             mac,
                                             adminEdge,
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

int32_t CCMxGetAdminEdgePortStatus(ccID_t ccId,
                                          CC_mac_t mac,
                                          bool *adminEdge_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetAdminEdgePortStatusNonBlocking(ccId,
                                                   mac,
                                                   adminEdge_p,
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

int32_t CCMxGetOperEdgePortStatus(ccID_t ccId,
                                         CC_mac_t mac,
                                         bool *operEdge_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetOperEdgePortStatusNonBlocking(ccId,
                                                  mac,
                                                  operEdge_p,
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

int32_t CCMxSetAutoEdgePort(ccID_t ccId,
                                   CC_mac_t mac,
                                   bool autoEdge)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetAutoEdgePortNonBlocking(ccId,
                                             mac,
                                             autoEdge,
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

int32_t CCMxGetAutoEdgePortStatus(ccID_t ccId,
                                         CC_mac_t mac,
                                         bool *autoEdge_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetAutoEdgePortStatusNonBlocking(ccId,
                                                  mac,
                                                  autoEdge_p,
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

int32_t CCMxSetAutoIsolatePort(ccID_t ccId,
                                      CC_mac_t mac,
                                      bool autoIsolate)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetAutoIsolatePortNonBlocking(ccId,
                                               mac,
                                               autoIsolate,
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

int32_t CCMxGetAutoIsolatePortStatus(ccID_t ccId,
                                            CC_mac_t mac,
                                            bool *autoIsolate_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetAutoIsolatePortStatusNonBlocking(ccId,
                                                     mac,
                                                     autoIsolate_p,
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

int32_t CCMxGetIsolatePortStatus(ccID_t ccId,
                                        CC_mac_t mac,
                                        bool *isolate_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetIsolatePortStatusNonBlocking(ccId,
                                                 mac,
                                                 isolate_p,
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

int32_t CCMxGetDisputedPortStatus(ccID_t ccId,
                                         CC_mac_t mac,
                                         uint8_t msti,
                                         bool *dispute_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetDisputedPortStatusNonBlocking(ccId,
                                                  mac,
                                                  msti,
                                                  dispute_p,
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

int32_t CCMxForceBpduMigrationCheck(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpForceBpduMigrationCheckNonBlocking(ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxGetPortState(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_state_t *portState_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetPortStateNonBlocking(ccId,
                                         mac,
                                         msti,
                                         portState_p,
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

int32_t CCMxGetPortRole(ccID_t ccId,
                               CC_mac_t mac,
                               uint8_t msti,
                               TSN_ieee802_dot1q_mstp_port_role_t *portRole_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetPortRoleNonBlocking(ccId,
                                        mac,
                                        msti,
                                        portRole_p,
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

int32_t CCMxGetDesignatedBridgeInfo(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetDesignatedBridgeInfoNonBlocking(ccId,
                                                    mac,
                                                    msti,
                                                    bridgeId_p,
                                                    portId_p,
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

int32_t CCMxSetMstConfigName(ccID_t ccId,
                                    const char *configName_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetMstConfigNameNonBlocking(ccId,
                                             configName_p,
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

int32_t CCMxSetMstRevision(ccID_t ccId, uint16_t revision)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetMstRevisionNonBlocking(ccId,
                                           revision,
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

int32_t CCMxSetVlanToMstiMap(
    ccID_t ccId,
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN])
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetVlanToMstiMapNonBlocking(ccId,
                                             msti,
                                             length,
                                             vlanIds,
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

int32_t CCMxGetVlanToMstiMap(
    ccID_t ccId,
    uint8_t msti,
    uint8_t length,
    char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN])
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetVlanToMstiMapNonBlocking(ccId,
                                             msti,
                                             length,
                                             vlanIds,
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

int32_t CCMxGetActiveVlansInMsti(ccID_t ccId,
                                        uint8_t msti,
                                        uint16_t numVlans,
                                        uint16_t *vlanList_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetActiveVlansInMstiNonBlocking(ccId,
                                                 msti,
                                                 numVlans,
                                                 vlanList_p,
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

int32_t CCMxGetMstConfigId(ccID_t ccId,
                                  TSN_ieee802_dot1q_mstp_config_id_t *mcid_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetMstConfigIdNonBlocking(ccId,
                                           mcid_p,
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

int32_t CCMxGetCistRootId(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetCistRootIdNonBlocking(ccId,
                                          cistRootId_p,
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

int32_t CCMxGetRegionalRootId(
    ccID_t ccId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetRegionalRootIdNonBlocking(ccId,
                                             msti,
                                             regionalRootId_p,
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

int32_t CCMxSetRestrictedRole(ccID_t ccId,
                                     CC_mac_t mac,
                                     bool restrictedRole)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetRestrictedRoleNonBlocking(ccId,
                                              mac,
                                              restrictedRole,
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

int32_t CCMxGetRestrictedRoleStatus(ccID_t ccId,
                                           CC_mac_t mac,
                                           bool *restrictedRole_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetRestrictedRoleStatusNonBlocking(ccId,
                                                    mac,
                                                    restrictedRole_p,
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

int32_t CCMxSetRestrictedTcn(ccID_t ccId,
                                    CC_mac_t mac,
                                    bool restrictedTcn)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetRestrictedTcnNonBlocking(ccId,
                                             mac,
                                             restrictedTcn,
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

int32_t CCMxGetRestrictedTcnStatus(ccID_t ccId,
                                          CC_mac_t mac,
                                          bool *restrictedTcn_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetRestrictedTcnStatusNonBlocking(ccId,
                                                   mac,
                                                   restrictedTcn_p,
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

int32_t CCMxSetAdminP2pMac(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpSetAdminP2pMacNonBlocking(ccId,
                                           mac,
                                           adminP2pMac,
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

int32_t CCMxGetAdminP2pMacStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetAdminP2pMacStatusNonBlocking(ccId,
                                                 mac,
                                                 adminP2pMac_p,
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

int32_t CCMxGetOperP2pMacStatus(ccID_t ccId,
                                       CC_mac_t mac,
                                       bool *operP2pMac_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetOperP2pMacStatusNonBlocking(ccId,
                                                mac,
                                                operP2pMac_p,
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

int32_t CCMxGetActiveMstiCount(ccID_t ccId, uint8_t *mstiCount_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpGetActiveMstiCountNonBlocking(ccId,
                                               mstiCount_p,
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

int32_t CCMxExcludeVlanFromSpanningTree(ccID_t ccId, uint16_t vlanId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMstpExcludeVlanFromSpanningTreeNonBlocking(ccId,
                                                        vlanId,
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

// End Functions ***************************************************************

// Static Functions ************************************************************
static int32_t CCMstpStartNonBlocking(ccID_t ccId,
                                          RPC_cbFunc_tp callback_fp,
                                          RPC_sem_t semaphore,
                                          int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpStart_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetSpanningTreeActiveStatusNonBlocking(
    ccID_t ccId,
    bool *active_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetActiveStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)active_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpEnableSpanningTreeAllPortsNonBlocking(
    ccID_t ccId,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpEnableSpanningTreeAllPorts_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpEnableSpanningTreePortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool enable,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpEnableSpanningTreePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetSpanningTreeEnableStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *mstpEnStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetEnStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)mstpEnStatus_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetProtocolVersionNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_protocol_version_t protocolVersion,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetProtocolVersion_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)protocolVersion, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_mstpServiceCode,
    CC_MSTP_TargetID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);
  return rv;

}

static int32_t CCMstpGetProtocolVersionNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_protocol_version_t *protocolVersion_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetProtocolVersion_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)protocolVersion_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpCreateMstInstanceNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    uint16_t bridgePriority,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    uint8_t *mstId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpCreateMstInstance_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  uint8_t i;
  uint8_t j;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)mstId_p;
    dataStore_p->numArgs = 1;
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
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put16(bridgePriority, &reqBuf_p, &rpcMsgSize);
  Put8(length, &reqBuf_p, &rpcMsgSize);

  //Putbv 1st byte indicating total size
  Put32((length * CC_MSTP_VLAN_RANGE_NAME_LEN), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < length; i++) {
    for (j = 0; j < CC_MSTP_VLAN_RANGE_NAME_LEN && vlanIds[i][j] != '\0'; j++) {
      Put8(vlanIds[i][j], &reqBuf_p, &rpcMsgSize);
    }
    // Fill the remaining array with NULL
    for (; j < CC_MSTP_VLAN_RANGE_NAME_LEN; j++) {
      Put8('\0', &reqBuf_p, &rpcMsgSize);
    }
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpDeleteMstInstanceNonBlocking(ccID_t ccId,
                                                      uint8_t msti,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpDeleteMstInstance_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpSetBridgePriorityNonBlocking(ccID_t ccId,
                                                      uint8_t msti,
                                                      uint16_t priority,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetBridgePriority_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put16(priority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetBridgePriorityNonBlocking(ccID_t ccId,
                                                      uint8_t msti,
                                                      uint16_t *priority_p,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetBridgePriority_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void*)priority_p;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetBridgeIdNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetBridgeId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)bridgeId_p;
    dataStore_p->numArgs = 1;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetTimeSinceTcChangeNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint32_t *time_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetTimeSinceTcChange_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)time_p;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetTcChangeCountNonBlocking(ccID_t ccId,
                                                     uint8_t msti,
                                                     uint32_t *count_p,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetTcChangeCount_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)count_p;
    dataStore_p->numArgs = 1;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetBridgeMaxAgeNonBlocking(ccID_t ccId,
                                                    uint16_t maxAge,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetBridgeMaxAge_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(maxAge, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetBridgeMaxAgeNonBlocking(ccID_t ccId,
                                                    uint16_t *maxAge_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetBridgeMaxAge_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)maxAge_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetMaxAgeNonBlocking(ccID_t ccId,
                                              uint16_t *maxAge_p,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetMaxAge_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)maxAge_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpSetMaxHopsNonBlocking(ccID_t ccId,
                                               uint8_t maxHops,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetMaxHops_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(maxHops, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetMaxHopsNonBlocking(ccID_t ccId,
                                               uint8_t *maxHops_p,
                                               RPC_cbFunc_tp callback_fp,
                                               RPC_sem_t semaphore,
                                               int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetMaxHops_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)maxHops_p;
    dataStore_p->numArgs = 1;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetBridgeForwardDelayNonBlocking(
    ccID_t ccId,
    uint16_t forwardDelay,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetBridgeForwardDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(forwardDelay, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetBridgeForwardDelayNonBlocking(
    ccID_t ccId,
    uint16_t *forwardDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetBridgeForwardDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)forwardDelay_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetForwardDelayNonBlocking(ccID_t ccId,
                                                    uint16_t *forwardDelay_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetForwardDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)forwardDelay_p;
    dataStore_p->numArgs = 1;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetBridgeHelloTimeNonBlocking(
    ccID_t ccId,
    uint16_t helloTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetBridgeHelloTime_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(helloTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetBridgeHelloTimeNonBlocking(
    ccID_t ccId,
    uint16_t *helloTime_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetBridgeHelloTime_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)helloTime_p;
    dataStore_p->numArgs = 1;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetPortHelloTimeNonBlocking(ccID_t ccId,
                                                     CC_mac_t mac, 
                                                     uint16_t *helloTime_p,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetPortHelloTime_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)helloTime_p;
    dataStore_p->numArgs = 1;
    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetTxHoldCountNonBlocking(ccID_t ccId,
                                                   uint16_t txHoldCount,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetTxHoldCount_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(txHoldCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                      CC_mstpServiceCode,
                      CC_MSTP_TargetID,
                      whatDataEntry_p->targetOp,
                      sequenceNumber,
                      rpcMsgSize,
                      txBuf_p);
  return rv;

}

static int32_t CCMstpGetTxHoldCountNonBlocking(ccID_t ccId,
                                                   uint16_t *txHoldCount_p,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetTxHoldCount_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)txHoldCount_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpSetPortPriorityNonBlocking(ccID_t ccId,
                                                    CC_mac_t mac,
                                                    uint8_t msti,
                                                    uint8_t priority,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetPortPriority_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(priority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetPortPriorityNonBlocking(ccID_t ccId,
                                                    CC_mac_t mac,
                                                    uint8_t msti,
                                                    uint8_t *priority_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetPortPriority_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)priority_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetPortIdNonBlocking(ccID_t ccId,
                                              CC_mac_t mac,
                                              uint8_t msti,
                                              uint16_t *portId_p,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetPortId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)portId_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetPortPathCostNonBlocking(ccID_t ccId,
                                                    CC_mac_t mac,
                                                    uint8_t msti,
                                                    bool external,
                                                    uint32_t cost,
                                                    bool autoPathCost,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetPortPathCost_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(external, &reqBuf_p, &rpcMsgSize);
  Put32(cost, &reqBuf_p, &rpcMsgSize);
  Put8(autoPathCost, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetPortPathCostNonBlocking(ccID_t ccId,
                                                    CC_mac_t mac,
                                                    uint8_t msti,
                                                    bool external,
                                                    uint32_t *cost_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetPortPathCost_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)cost_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(external, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetRootPathCostNonBlocking(ccID_t ccId,
                                                    uint8_t msti,
                                                    bool external,
                                                    uint32_t *cost_p,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetRootPathCost_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)cost_p;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(external, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetRootPortIdNonBlocking(ccID_t ccId,
                                                  uint8_t msti,
                                                  uint16_t *portId_p,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetRootPortId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)portId_p;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpSetAdminEdgePortNonBlocking(ccID_t ccId,
                                                     CC_mac_t mac,
                                                     bool adminEdge,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetAdminEdgePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(adminEdge, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetAdminEdgePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *adminEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetAdminEdgePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)adminEdge_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetOperEdgePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *operEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetOperEdgeStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)operEdge_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetAutoEdgePortNonBlocking(ccID_t ccId,
                                                    CC_mac_t mac,
                                                    bool autoEdge,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetAutoEdgePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(autoEdge, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetAutoEdgePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *autoEdge_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetAutoEdgePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)autoEdge_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetAutoIsolatePortNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool autoIsolate,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetAutoIsolatePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(autoIsolate, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                      CC_mstpServiceCode,
                      CC_MSTP_TargetID,
                      whatDataEntry_p->targetOp,
                      sequenceNumber,
                      rpcMsgSize,
                      txBuf_p);
  return rv;

}

static int32_t CCMstpGetAutoIsolatePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *autoIsolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetAutoIsolatePort_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)autoIsolate_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetIsolatePortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *isolate_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetIsolatePortStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)isolate_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetDisputedPortStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    bool *dispute_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetDisputedPortStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)dispute_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}


static int32_t CCMstpForceBpduMigrationCheckNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpForceBpduMigrationCheck_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetPortStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_state_t *portState_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetPortState_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)portState_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetPortRoleNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_port_role_t *portRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetPortRole_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)portRole_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetDesignatedBridgeInfoNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *bridgeId_p,
    uint16_t *portId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetDesignatedBridgeInfo_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->numArgs = 2;
    dataStore_p->argStore_p[0] = (void *)bridgeId_p;
    dataStore_p->argStore_p[1] = (void *)portId_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetMstConfigNameNonBlocking(ccID_t ccId,
                                                     const char *configName_p,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetMstConfigName_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  uint8_t i;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  /*
  * If the Configuration Name is less than 32 characters, the text string should
  * be terminated by the NULL character, with the remainder of the 32-octet
  * field filled with NULL characters. Otherwise, the text string is encoded
  * with no terminating NULL character
  */
  for ((i = 0);
       ((i < TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN) && (configName_p[i] != 0));
       i++) {
    Put8(configName_p[i], &reqBuf_p, &rpcMsgSize);
  }

  for (; i < TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN; i++) {
    Put8(0, &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetMstRevisionNonBlocking(ccID_t ccId,
                                                   uint16_t revision,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetMstRevision_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(revision, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetVlanToMstiMapNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint8_t length,
    const char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetVlanToMstiMap_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  uint8_t i;
  uint8_t j;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(length, &reqBuf_p, &rpcMsgSize);

  //Putbv 1st byte indicating total size
  Put32((length * CC_MSTP_VLAN_RANGE_NAME_LEN), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < length; i++) {
    for (j = 0; j < CC_MSTP_VLAN_RANGE_NAME_LEN && vlanIds[i][j] != '\0'; j++) {
      Put8(vlanIds[i][j], &reqBuf_p, &rpcMsgSize);
    }
    // Fill the remaining array with NULL
    for (; j < CC_MSTP_VLAN_RANGE_NAME_LEN; j++) {
      Put8('\0', &reqBuf_p, &rpcMsgSize);
    }
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetVlanToMstiMapNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint8_t length,
    char vlanIds[][CC_MSTP_VLAN_RANGE_NAME_LEN],
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetVlanToMstiMap_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)vlanIds;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put8(length, &reqBuf_p, &rpcMsgSize);
  
  //Putbv 1st element indicating total array size
  Put32((length * CC_MSTP_VLAN_RANGE_NAME_LEN), 
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetActiveVlansInMstiNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    uint16_t numVlans,
    uint16_t *vlanList_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetActiveVlansInMsti_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)vlanList_p;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put16(numVlans, &reqBuf_p, &rpcMsgSize); 

  //Putbv 1st element indicating total array size 
  Put32((numVlans * sizeof(uint16_t)),
         &reqBuf_p,
         &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetMstConfigIdNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_config_id_t *mcid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetMstConfigId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)mcid_p;
    dataStore_p->numArgs = 1;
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

   //Putbv 1st byte indicating total size
  Put32(sizeof(TSN_ieee802_dot1q_mstp_config_id_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpGetCistRootIdNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *cistRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetCistRootId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)cistRootId_p;
    dataStore_p->numArgs = 1;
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
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
               &reqBuf_p,
               &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetRegionalRootIdNonBlocking(
    ccID_t ccId,
    uint8_t msti,
    TSN_ieee802_dot1q_mstp_bridge_identifier_t *regionalRootId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetRegionalRootId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)regionalRootId_p;
    dataStore_p->numArgs = 1;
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
  Put8(msti, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ieee802_dot1q_mstp_bridge_identifier_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetRestrictedRoleNonBlocking(ccID_t ccId,
                                                      CC_mac_t mac,
                                                      bool restrictedRole,
                                                      RPC_cbFunc_tp callback_fp,
                                                      RPC_sem_t semaphore,
                                                      int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetRestrictedRole_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(restrictedRole, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetRestrictedRoleStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *restrictedRole_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetRestrictedRole_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->numArgs = 1;
    dataStore_p->argStore_p[0] = (void *)restrictedRole_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetRestrictedTcnNonBlocking(ccID_t ccId,
                                                     CC_mac_t mac,
                                                     bool restrictedTcn,
                                                     RPC_cbFunc_tp callback_fp,
                                                     RPC_sem_t semaphore,
                                                     int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetRestrictedTcn_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(restrictedTcn, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetRestrictedTcnStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *restrictedTcn_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetRestrictedTcn_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->numArgs = 1;
    dataStore_p->argStore_p[0] = (void *)restrictedTcn_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpSetAdminP2pMacNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t adminP2pMac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpSetAdminP2pMac_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)adminP2pMac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetAdminP2pMacStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_mstp_admin_p2p_t *adminP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetAdminP2pMac_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)adminP2pMac_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetOperP2pMacStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    bool *operP2pMac_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetOperP2pMac_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)operP2pMac_p;
    dataStore_p->numArgs = 1;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCMstpGetActiveMstiCountNonBlocking(
    ccID_t ccId,
    uint8_t *mstiCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpGetActiveMstiCount_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->argStore_p[0] = (void *)mstiCount_p;
    dataStore_p->numArgs = 1;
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
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}

static int32_t CCMstpExcludeVlanFromSpanningTreeNonBlocking(
    ccID_t ccId,
    uint16_t vlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_MSTP_WhatDataArray[CC_MstpExcludeVlanFromMstp_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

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
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_mstpServiceCode,
                       CC_MSTP_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;

}
