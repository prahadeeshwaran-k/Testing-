/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

/* Exclusionary ifdef */
#ifndef CC_MSTP_COMMON_H
#define CC_MSTP_COMMON_H

#include "ccRpcDefines.h"
#include "../h/ccInterfaceManagement.h"

// This file declares IGMP specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define CC_mstpServiceCode   SMP_serviceSesMstp
// defines specific to the individual functions within this API Set
#define CC_MSTP_TargetID     ((int32_t) 0)

// set of Family OP codes
typedef enum {
  CC_MstpStart_TargetOP_1,
  CC_MstpGetActiveStatus_TargetOP_1,
  CC_MstpEnableSpanningTreeAllPorts_TargetOP_1,
  CC_MstpEnableSpanningTreePort_TargetOP_1,
  CC_MstpGetEnStatus_TargetOP_1,
  CC_MstpSetProtocolVersion_TargetOP_1,
  CC_MstpGetProtocolVersion_TargetOP_1,
  CC_MstpCreateMstInstance_TargetOP_1,
  CC_MstpDeleteMstInstance_TargetOP_1,
  CC_MstpSetBridgePriority_TargetOP_1,
  CC_MstpGetBridgePriority_TargetOP_1,
  CC_MstpGetBridgeId_TargetOP_1,
  CC_MstpGetTimeSinceTcChange_TargetOP_1,
  CC_MstpGetTcChangeCount_TargetOP_1,
  CC_MstpSetBridgeMaxAge_TargetOP_1,
  CC_MstpGetBridgeMaxAge_TargetOP_1,
  CC_MstpGetMaxAge_TargetOP_1,
  CC_MstpSetMaxHops_TargetOP_1,
  CC_MstpGetMaxHops_TargetOP_1,
  CC_MstpSetBridgeForwardDelay_TargetOP_1,
  CC_MstpGetBridgeForwardDelay_TargetOP_1,
  CC_MstpGetForwardDelay_TargetOP_1,
  CC_MstpSetBridgeHelloTime_TargetOP_1,
  CC_MstpGetBridgeHelloTime_TargetOP_1,
  CC_MstpGetPortHelloTime_TargetOP_1,
  CC_MstpSetTxHoldCount_TargetOP_1,
  CC_MstpGetTxHoldCount_TargetOP_1,
  CC_MstpSetPortPriority_TargetOP_1,
  CC_MstpGetPortPriority_TargetOP_1,
  CC_MstpGetPortId_TargetOP_1,
  CC_MstpSetPortPathCost_TargetOP_1,
  CC_MstpGetPortPathCost_TargetOP_1,
  CC_MstpGetRootPathCost_TargetOP_1,
  CC_MstpGetRootPortId_TargetOP_1,
  CC_MstpSetAdminEdgePort_TargetOP_1,
  CC_MstpGetAdminEdgePort_TargetOP_1,
  CC_MstpGetOperEdgeStatus_TargetOP_1,
  CC_MstpSetAutoEdgePort_TargetOP_1,
  CC_MstpGetAutoEdgePort_TargetOP_1,
  CC_MstpSetAutoIsolatePort_TargetOP_1,
  CC_MstpGetAutoIsolatePort_TargetOP_1,
  CC_MstpGetIsolatePortStatus_TargetOP_1,
  CC_MstpGetDisputedPortStatus_TargetOP_1,
  CC_MstpForceBpduMigrationCheck_TargetOP_1,
  CC_MstpGetPortState_TargetOP_1,
  CC_MstpGetPortRole_TargetOP_1,
  CC_MstpGetDesignatedBridgeInfo_TargetOP_1,
  CC_MstpSetMstConfigName_TargetOP_1,
  CC_MstpSetMstRevision_TargetOP_1,
  CC_MstpSetVlanToMstiMap_TargetOP_1,
  CC_MstpGetVlanToMstiMap_TargetOP_1,
  CC_MstpGetActiveVlansInMsti_TargetOP_1,
  CC_MstpGetMstConfigId_TargetOP_1,
  CC_MstpGetCistRootId_TargetOP_1,
  CC_MstpGetRegionalRootId_TargetOP_1,
  CC_MstpSetRestrictedRole_TargetOP_1,
  CC_MstpGetRestrictedRole_TargetOP_1,
  CC_MstpSetRestrictedTcn_TargetOP_1,
  CC_MstpGetRestrictedTcn_TargetOP_1,
  CC_MstpSetAdminP2pMac_TargetOP_1,
  CC_MstpGetAdminP2pMac_TargetOP_1,
  CC_MstpGetOperP2pMac_TargetOP_1,
  CC_MstpGetActiveMstiCount_TargetOP_1,
  CC_MstpExcludeVlanFromMstp_TargetOP_1
} CC_mstpTargetOpCodes_t;

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  g_ccMstpDescData;

// The what data pointers for API Family within this API Set
extern const RPC_whatData_t CC_MSTP_WhatDataArray[];

//---------------------------------------------------------------
// The function prototype for the SMP callback for this API Set
int32_t CCMstpSmpMsgCallback(ccID_t ccId,
                                uint8_t function,
                                uint16_t size,
                                void *data_p);

#endif /* CC_MSTP_COMMON_H */
