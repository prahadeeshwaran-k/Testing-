/*
*  Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

/* Exclusionary ifdef */
#ifndef SES_MSTP_COMMON_H
#define SES_MSTP_COMMON_H

#include "RPC_defines.h"
#include "SES_interface_management.h"

// This file declares IGMP specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define SES_mstpServiceCode   SMP_serviceSesMstp
// defines specific to the individual functions within this API Set
#define SES_MSTP_TargetID     ((int32_t) 0)

// set of Family OP codes
typedef enum {
  SES_MstpStart_TargetOP_1,
  SES_MstpGetActiveStatus_TargetOP_1,
  SES_MstpEnableSpanningTreeAllPorts_TargetOP_1,
  SES_MstpEnableSpanningTreePort_TargetOP_1,
  SES_MstpGetEnStatus_TargetOP_1,
  SES_MstpSetProtocolVersion_TargetOP_1,
  SES_MstpGetProtocolVersion_TargetOP_1,
  SES_MstpCreateMstInstance_TargetOP_1,
  SES_MstpDeleteMstInstance_TargetOP_1,
  SES_MstpSetBridgePriority_TargetOP_1,
  SES_MstpGetBridgePriority_TargetOP_1,
  SES_MstpGetBridgeId_TargetOP_1,
  SES_MstpGetTimeSinceTcChange_TargetOP_1,
  SES_MstpGetTcChangeCount_TargetOP_1,
  SES_MstpSetBridgeMaxAge_TargetOP_1,
  SES_MstpGetBridgeMaxAge_TargetOP_1,
  SES_MstpGetMaxAge_TargetOP_1,
  SES_MstpSetMaxHops_TargetOP_1,
  SES_MstpGetMaxHops_TargetOP_1,
  SES_MstpSetBridgeForwardDelay_TargetOP_1,
  SES_MstpGetBridgeForwardDelay_TargetOP_1,
  SES_MstpGetForwardDelay_TargetOP_1,
  SES_MstpSetBridgeHelloTime_TargetOP_1,
  SES_MstpGetBridgeHelloTime_TargetOP_1,
  SES_MstpGetPortHelloTime_TargetOP_1,
  SES_MstpSetTxHoldCount_TargetOP_1,
  SES_MstpGetTxHoldCount_TargetOP_1,
  SES_MstpSetPortPriority_TargetOP_1,
  SES_MstpGetPortPriority_TargetOP_1,
  SES_MstpGetPortId_TargetOP_1,
  SES_MstpSetPortPathCost_TargetOP_1,
  SES_MstpGetPortPathCost_TargetOP_1,
  SES_MstpGetRootPathCost_TargetOP_1,
  SES_MstpGetRootPortId_TargetOP_1,
  SES_MstpSetAdminEdgePort_TargetOP_1,
  SES_MstpGetAdminEdgePort_TargetOP_1,
  SES_MstpGetOperEdgeStatus_TargetOP_1,
  SES_MstpSetAutoEdgePort_TargetOP_1,
  SES_MstpGetAutoEdgePort_TargetOP_1,
  SES_MstpSetAutoIsolatePort_TargetOP_1,
  SES_MstpGetAutoIsolatePort_TargetOP_1,
  SES_MstpGetIsolatePortStatus_TargetOP_1,
  SES_MstpGetDisputedPortStatus_TargetOP_1,
  SES_MstpForceBpduMigrationCheck_TargetOP_1,
  SES_MstpGetPortState_TargetOP_1,
  SES_MstpGetPortRole_TargetOP_1,
  SES_MstpGetDesignatedBridgeInfo_TargetOP_1,
  SES_MstpSetMstConfigName_TargetOP_1,
  SES_MstpSetMstRevision_TargetOP_1,
  SES_MstpSetVlanToMstiMap_TargetOP_1,
  SES_MstpGetVlanToMstiMap_TargetOP_1,
  SES_MstpGetActiveVlansInMsti_TargetOP_1,
  SES_MstpGetMstConfigId_TargetOP_1,
  SES_MstpGetCistRootId_TargetOP_1,
  SES_MstpGetRegionalRootId_TargetOP_1,
  SES_MstpSetRestrictedRole_TargetOP_1,
  SES_MstpGetRestrictedRole_TargetOP_1,
  SES_MstpSetRestrictedTcn_TargetOP_1,
  SES_MstpGetRestrictedTcn_TargetOP_1,
  SES_MstpSetAdminP2pMac_TargetOP_1,
  SES_MstpGetAdminP2pMac_TargetOP_1,
  SES_MstpGetOperP2pMac_TargetOP_1,
  SES_MstpGetActiveMstiCount_TargetOP_1,
  SES_MstpExcludeVlanFromMstp_TargetOP_1
} SES_mstpTargetOpCodes_t;

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_mstp_descData_g;

// The what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_MSTP_WhatDataArray[];

//---------------------------------------------------------------
// The function prototype for the SMP callback for this API Set
int32_t SES_MSTP_SmpMsgCallback(sesID_t sesId,
                                uint8_t function,
                                uint16_t size,
                                void *data_p);

#endif   // SES_MSTP_COMMON_H