/*
 * Copyright (c) 2024 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
 */

// API Set descriptor data file for Manager #1 (API 1)
// This file is used on the server and the client

#include <stddef.h>

#include "RPC_data_types.h"
#include "RPC_defines.h"

#include "SES_mstp_common.h"
#include "SES_mstp.h"

#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:
#define MSTP_MGR_Start                          NULL
#define MSTP_MGR_GetSpanningTreeActiveStatus    NULL
#define MSTP_MGR_EnableSpanningTreeAllPorts     NULL
#define MSTP_MGR_EnableSpanningTreePort         NULL 
#define MSTP_MGR_GetSpanningTreeEnableStatus    NULL
#define MSTP_MGR_SetProtocolVersion             NULL
#define MSTP_MGR_GetProtocolVersion             NULL
#define MSTP_MGR_CreateMstInstance              NULL
#define MSTP_MGR_DeleteMstInstance              NULL
#define MSTP_MGR_SetBridgePriority              NULL
#define MSTP_MGR_GetBridgePriority              NULL
#define MSTP_MGR_GetBridgeId                    NULL
#define MSTP_MGR_GetTimeSinceTcChange           NULL
#define MSTP_MGR_GetTcChangeCount               NULL
#define MSTP_MGR_SetBridgeMaxAge                NULL
#define MSTP_MGR_GetBridgeMaxAge                NULL
#define MSTP_MGR_GetMaxAge                      NULL
#define MSTP_MGR_SetMaxHops                     NULL
#define MSTP_MGR_GetMaxHops                     NULL
#define MSTP_MGR_SetBridgeForwardDelay          NULL
#define MSTP_MGR_GetBridgeForwardDelay          NULL
#define MSTP_MGR_GetForwardDelay                NULL
#define MSTP_MGR_SetBridgeHelloTime             NULL
#define MSTP_MGR_GetBridgeHelloTime             NULL
#define MSTP_MGR_GetPortHelloTime               NULL
#define MSTP_MGR_SetTxHoldCount                 NULL
#define MSTP_MGR_GetTxHoldCount                 NULL
#define MSTP_MGR_SetPortPriority                NULL
#define MSTP_MGR_GetPortPriority                NULL
#define MSTP_MGR_GetPortId                      NULL
#define MSTP_MGR_SetPortPathCost                NULL
#define MSTP_MGR_GetPortPathCost                NULL
#define MSTP_MGR_GetRootPathCost                NULL
#define MSTP_MGR_GetRootPortId                  NULL
#define MSTP_MGR_SetAdminEdgePort               NULL
#define MSTP_MGR_GetAdminEdgePortStatus         NULL
#define MSTP_MGR_GetOperEdgePortStatus          NULL
#define MSTP_MGR_SetAutoEdgePort                NULL
#define MSTP_MGR_GetAutoEdgePortStatus          NULL
#define MSTP_MGR_SetAutoIsolatePort             NULL
#define MSTP_MGR_GetAutoIsolatePortStatus       NULL
#define MSTP_MGR_GetIsolatePortStatus           NULL
#define MSTP_MGR_GetDisputedPortStatus          NULL
#define MSTP_MGR_ForceBpduMigrationCheck        NULL
#define MSTP_MGR_GetPortState                   NULL
#define MSTP_MGR_GetPortRole                    NULL
#define MSTP_MGR_GetDesignatedBridgeInfo        NULL
#define MSTP_MGR_SetMstConfigName               NULL
#define MSTP_MGR_SetMstRevision                 NULL
#define MSTP_MGR_SetVlanToMstiMap               NULL
#define MSTP_MGR_GetVlanToMstiMap               NULL
#define MSTP_MGR_GetActiveVlansInMsti           NULL
#define MSTP_MGR_GetMstConfigId                 NULL
#define MSTP_MGR_GetCistRootId                  NULL
#define MSTP_MGR_GetRegionalRootId              NULL
#define MSTP_MGR_SetRestrictedRole              NULL
#define MSTP_MGR_GetRestrictedRoleStatus        NULL
#define MSTP_MGR_SetRestrictedTcn               NULL
#define MSTP_MGR_GetRestrictedTcnStatus         NULL
#define MSTP_MGR_SetAdminP2pMac                 NULL
#define MSTP_MGR_GetAdminP2pMacStatus           NULL
#define MSTP_MGR_GetOperP2pMacStatus            NULL
#define MSTP_MGR_GetActiveMstiCount             NULL
#define MSTP_MGR_ExcludeVlanFromSpanningTree    NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "MSTP_MGR_interface.h"

#endif

// what data array data for SES MSTP
const RPC_whatData_t SES_MSTP_WhatDataArray[] = {
  { "SES_MstpStart", SES_MstpStart_TargetOP_1, (API_Func_fp_t)MSTP_MGR_Start, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                     // request provides 0 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 0, {RPC_data_notUsed} } },              // to call API, pass in 0 arg

  { "SES_MstpGetActiveStatus", SES_MstpGetActiveStatus_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetSpanningTreeActiveStatus, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                     // request provides 0 arg
    { 1, 1, {RPC_data_n8} },                          // response will have MSTP active status
    { RPC_NA, 1, {RPC_data_r8} } },                   // to call API, pass in 1 arg

  { "SES_MstpEnableSpanningTreeAllPorts", SES_MstpEnableSpanningTreeAllPorts_TargetOP_1, (API_Func_fp_t)MSTP_MGR_EnableSpanningTreeAllPorts, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                          // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 1, {RPC_data_n8} } },                   // to call API, pass in 1 arg

  { "SES_MstpEnableSpanningTreePort", SES_MstpEnableSpanningTreePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_EnableSpanningTreePort, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },            // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },     // to call API, pass in 2 arg
    
  { "SES_MstpGetEnStatus", SES_MstpGetEnStatus_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetSpanningTreeEnableStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                         // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                          // response will have MSTP enable status
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8} } },     // to call API, pass in 2 arg

  { "SES_MstpSetProtocolVersion", SES_MstpSetProtocolVersion_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetProtocolVersion, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 1, {RPC_data_n32} } },                  // to call API, pass in 1 arg

  { "SES_MstpGetProtocolVersion", SES_MstpGetProtocolVersion_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetProtocolVersion, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                     // request provides 0 arg
    { 4, 1, {RPC_data_n32} },                         // response will have protocol version
    { RPC_NA, 1, {RPC_data_r32} } },                  // to call API, pass in 1 arg

  { "SES_MstpCreateMstInstance", SES_MstpCreateMstInstance_TargetOP_1, (API_Func_fp_t)MSTP_MGR_CreateMstInstance, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n8, RPC_data_n16, RPC_data_n8, RPC_data_bv} },                // request provides 4 arg
    { 1, 1, {RPC_data_n8} },                                                              // response will have MSTID
    { RPC_NA, 5, {RPC_data_n8, RPC_data_n16, RPC_data_n8, RPC_data_bv, RPC_data_r8} } },  // to call API, pass in 5 arg

  { "SES_MstpDeleteMstInstance", SES_MstpDeleteMstInstance_TargetOP_1, (API_Func_fp_t)MSTP_MGR_DeleteMstInstance, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                          // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 1, {RPC_data_n8} } },                   // to call API, pass in 1 arg
 
  { "SES_MstpSetBridgePriority", SES_MstpSetBridgePriority_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetBridgePriority, RPC_data_n32,
    { 3, 2, {RPC_data_n8, RPC_data_n16} },            // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 2, {RPC_data_n8, RPC_data_n16} } },     // to call API, pass in 2 arg

  { "SES_MstpGetBridgePriority", SES_MstpGetBridgePriority_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetBridgePriority, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                          // request provides 1 arg
    { 2, 1, {RPC_data_n16} },                         // response will have bridge priority
    { RPC_NA, 2, {RPC_data_n8, RPC_data_r16} } },     // to call API, pass in 1 arg

  { "SES_MstpGetBridgeId", SES_MstpGetBridgeId_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetBridgeId, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                          // request provides 1 arg
    { RPC_VAR, 1, {RPC_data_bv} },                    // response will have bridge ID
    { RPC_NA, 2, {RPC_data_n8, RPC_data_rv} } },      // to call API, pass in 2 arg

  { "SES_MstpGetTimeSinceTcChange", SES_MstpGetTimeSinceTcChange_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetTimeSinceTcChange, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                          // request provides 1 arg
    { 4 , 1, {RPC_data_n32} },                        // response will have time since topology change
    { RPC_NA, 2, {RPC_data_n8, RPC_data_r32}} },      // to call API, pass in 2 arg

  { "SES_MstpGetTcChangeCount", SES_MstpGetTcChangeCount_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetTcChangeCount, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                         // request provides 1 arg
    { 4 , 1, {RPC_data_n32} },                       // response will have topology change count
    { RPC_NA, 2, {RPC_data_n8, RPC_data_r32}} },     // to call API, pass in 2 arg
    
  { "SES_MstpSetBridgeMaxAge", SES_MstpSetBridgeMaxAge_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetBridgeMaxAge, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },                        // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_n16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetBridgeMaxAge", SES_MstpGetBridgeMaxAge_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetBridgeMaxAge, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 2, 1, {RPC_data_n16} },                        // response will have bridge max age
    { RPC_NA, 1, {RPC_data_r16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetMaxAge", SES_MstpGetMaxAge_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetMaxAge, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 2, 1, {RPC_data_n16} },                        // response will have max age
    { RPC_NA, 1, {RPC_data_r16} } },                 // to call API, pass in 1 arg

  { "SES_MstpSetMaxHops", SES_MstpSetMaxHops_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetMaxHops, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_n8} } },                  // to call API, pass in 1 arg

  { "SES_MstpGetMaxHops", SES_MstpGetMaxHops_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetMaxHops, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 1, 1, {RPC_data_n8} },                         // response will have max hops
    { RPC_NA, 1, {RPC_data_r8} } },                  // to call API, pass in 1 arg

  { "SES_MstpSetBridgeForwardDelay", SES_MstpSetBridgeForwardDelay_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetBridgeForwardDelay, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },                        // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_n16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetBridgeForwardDelay", SES_MstpGetBridgeForwardDelay_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetBridgeForwardDelay, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 2, 1, {RPC_data_n16} },                        // response will have bridge forward delay
    { RPC_NA, 1, {RPC_data_r16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetForwardDelay", SES_MstpGetForwardDelay_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetForwardDelay, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 2, 1, {RPC_data_n16} },                        // response will have forward delay
    { RPC_NA, 1, {RPC_data_r16} } },                 // to call API, pass in 1 arg

  { "SES_MstpSetBridgeHelloTime", SES_MstpSetBridgeHelloTime_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetBridgeHelloTime, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },                        // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_n16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetBridgeHelloTime", SES_MstpGetBridgeHelloTime_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetBridgeHelloTime, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 2, 1, {RPC_data_n16} },                        // response will have bridge hello time
    { RPC_NA, 1, {RPC_data_r16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetPortHelloTime", SES_MstpGetPortHelloTime_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetPortHelloTime, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                        // request provides 1 arg
    { 2, 1, {RPC_data_n16} },                        // response will have port hello time
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r16} } },   // to call API, pass in 2 arg
    
  { "SES_MstpSetBridgeTxHoldCount", SES_MstpSetTxHoldCount_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetTxHoldCount, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },                        // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_n16} } },                 // to call API, pass in 1 arg

  { "SES_MstpGetBridgeTxHoldCount", SES_MstpGetTxHoldCount_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetTxHoldCount, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                    // request provides 0 arg
    { 2, 1, {RPC_data_n16} },                        // response will have tx hold count
    { RPC_NA, 1, {RPC_data_r16} } },                 // to call API, pass in 1 arg

  { "SES_MstpSetPortPriority", SES_MstpSetPortPriority_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetPortPriority, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },         // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                               // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} } },  // to call API, pass in 3 arg

  { "SES_MstpGetPortPriority", SES_MstpGetPortPriority_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetPortPriority, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },                      // request provides 2 arg
    { 1, 1, {RPC_data_n8} },                                    // response will have port priority
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_r8}} },   // to call API, pass in 3 arg

  { "SES_MstpGetPortId", SES_MstpGetPortId_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetPortId, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },                       // request provides 2 arg
    { 2, 1, {RPC_data_n16} },                                    // response will have port ID
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_r16}} },   // to call API, pass in 3 arg

  { "SES_MstpSetPortPathCost", SES_MstpSetPortPathCost_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetPortPathCost, RPC_data_n32,
    { 11, 5, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n8} },         // request provides 5 arg
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n8} } },   // to call API, pass in 5 arg

  { "SES_MstpGetPortCost", SES_MstpGetPortPathCost_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetPortPathCost, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },                        // request provides 3 arg
    { 4, 1, {RPC_data_n32} },                                                  // response will have port cost
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_r32}} },    // to call API, pass in 4 arg

  { "SES_MstpGetRootPathCost", SES_MstpGetRootPathCost_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetRootPathCost, RPC_data_n32,
    { 2, 2, {RPC_data_n8, RPC_data_n8} },                        // request provides 2 arg
    { 4, 1, {RPC_data_n32} },                                    // response will have cost
    { RPC_NA, 3, {RPC_data_n8, RPC_data_n8, RPC_data_r32}} },    // to call API, pass in 3 arg

  { "SES_MstpGetRootPortId", SES_MstpGetRootPortId_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetRootPortId, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                        // request provides 1 arg
    { 2, 1, {RPC_data_n16} },                       // response will have root port ID
    { RPC_NA, 2, {RPC_data_n8, RPC_data_r16}} },    // to call API, pass in 2 arg

  { "SES_MstpSetAdminEdgePort", SES_MstpSetAdminEdgePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetAdminEdgePort, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },          // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },   // to call API, pass in 2 arg

  { "SES_MstpGetAdminEdgePort", SES_MstpGetAdminEdgePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetAdminEdgePortStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                        // response will have admin edge value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },    // to call API, pass in 2 arg

  { "SES_MstpGetOperEdgeStatus", SES_MstpGetOperEdgeStatus_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetOperEdgePortStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                        // response will have oper edge value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },    // to call API, pass in 2 arg
    
  { "SES_MstpSetAutoEdgePort", SES_MstpSetAutoEdgePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetAutoEdgePort, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },           // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },    // to call API, pass in 2 arg

  { "SES_MstpGetAutoEdgePort", SES_MstpGetAutoEdgePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetAutoEdgePortStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                        // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                         // response will have auto edge value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },     // to call API, pass in 2 arg

  { "SES_MstpSetAutoIsolatePort", SES_MstpSetAutoIsolatePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetAutoIsolatePort, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },           // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },    // to call API, pass in 2 arg

  { "SES_MstpGetAutoIsolatePort", SES_MstpGetAutoIsolatePort_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetAutoIsolatePortStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                        // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                         // response will have auto isolate value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },     // to call API, pass in 2 arg

  { "SES_MstpGetIsolatePortStatus", SES_MstpGetIsolatePortStatus_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetIsolatePortStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                         // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                          // response will have isolate value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },      // to call API, pass in 2 arg

  { "SES_MstpGetDisputedPortStatus", SES_MstpGetDisputedPortStatus_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetDisputedPortStatus, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },                       // request provides 2 arg
    { 1, 1, {RPC_data_n8} },                                     // response will have disputed value
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_r8}} },    // to call API, pass in 3 arg
    
  { "SES_MstpForceBpduMigrationCheck", SES_MstpForceBpduMigrationCheck_TargetOP_1, (API_Func_fp_t)MSTP_MGR_ForceBpduMigrationCheck, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response
    { RPC_NA, 1, {RPC_data_n32} } },                  // to call API, pass in 1 arg

  { "SES_MstpGetPortState", SES_MstpGetPortState_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetPortState, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },                          // request provides 2 arg
    { 4, 1, {RPC_data_n32} },                                       // response will have port state
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_r32}} },      // to call API, pass in 3 arg

  { "SES_MstpGetPortRole", SES_MstpGetPortRole_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetPortRole, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },                          // request provides 2 arg
    { 4, 1, {RPC_data_n32} },                                       // response will have port role
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_r32}} },      // to call API, pass in 3 arg

  { "SES_MstpGetDesignatedBridgeInfo", SES_MstpGetDesignatedBridgeInfo_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetDesignatedBridgeInfo, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },                                       // request provides 2 arg
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_n16} },                                 // response will have designated bridge and port ID
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n8, RPC_data_rv, RPC_data_r16}} },      // to call API, pass in 4 arg

  { "SES_MstpSetMstConfigName", SES_MstpSetMstConfigName_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetMstConfigName, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_bv} },                   // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_bv} } },                  // to call API, pass in 1 arg

  { "SES_MstpSetMstRevision", SES_MstpSetMstRevision_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetMstRevision, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },                        // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                    // empty response
    { RPC_NA, 1, {RPC_data_n16} } },                 // to call API, pass in 1 arg

  { "SES_MstpSetVlanToMstiMap", SES_MstpSetVlanToMstiMap_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetVlanToMstiMap, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n8,RPC_data_n8, RPC_data_bv,} },         // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                                    // empty response
    { RPC_NA, 3, {RPC_data_n8, RPC_data_n8, RPC_data_bv} } },        // to call API, pass in 3 arg

  { "SES_MstpGetVlanToMstiMap", SES_MstpGetVlanToMstiMap_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetVlanToMstiMap, RPC_data_n32,
    { 2, 2, {RPC_data_n8, RPC_data_n8} },                          // request provides 2 arg
    { RPC_VAR, 1, {RPC_data_bv} },                                 //  response will have VLAN ID list
    { RPC_NA, 3, {RPC_data_n8, RPC_data_n8, RPC_data_rv}} },       // to call API, pass in 3 arg

  { "SES_MstpGetActiveVlansInMsti", SES_MstpGetActiveVlansInMsti_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetActiveVlansInMsti, RPC_data_n32,
    { 3, 2, {RPC_data_n8, RPC_data_n16} },                         // request provides 2 arg
    { RPC_VAR, 1, {RPC_data_bv} },                                 //  response will have active VLAN ID list
    { RPC_NA, 3, {RPC_data_n8, RPC_data_n16, RPC_data_rv}} },      // to call API, pass in 3 arg

  { "SES_MstpGetMstConfigId", SES_MstpGetMstConfigId_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetMstConfigId, RPC_data_n32,
    { 0, 0, {RPC_data_n32, RPC_data_n8} },          // request provides 0 arg
    { RPC_VAR, 1, {RPC_data_bv} },                  // response will have MST Config ID
    { RPC_NA, 1, {RPC_data_rv}} },                  // to call API, pass in 1 arg

  { "SES_MstpGetCistRootId", SES_MstpGetCistRootId_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetCistRootId, RPC_data_n32,
    { 0, 0, {RPC_data_n32, RPC_data_n8} },         // request provides 0 arg
    { RPC_VAR, 1, {RPC_data_bv} },                 // response will have port's CIST bridge ID
    { RPC_NA, 1, {RPC_data_rv}} },                 // to call API, pass in 1 arg

  { "SES_MstpGetRegionalRootId", SES_MstpGetRegionalRootId_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetRegionalRootId, RPC_data_n32,
    { 1, 1, {RPC_data_n8} },                       // request provides 1 arg
    { RPC_VAR, 1, {RPC_data_bv} },                 // response will have port's regional root ID
    { RPC_NA, 2, {RPC_data_n8, RPC_data_rv}} },    // to call API, pass in 2 arg

  { "SES_MstpSetRestrictedRole", SES_MstpSetRestrictedRole_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetRestrictedRole, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },         // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                  // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8}} },   // to call API, pass in 2 arg

  { "SES_MstpGetRestrictedRole", SES_MstpGetRestrictedRole_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetRestrictedRoleStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                      // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                       // response will have restricted role
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },   // to call API, pass in 2 arg

  { "SES_MstpSetRestrictedTcn", SES_MstpSetRestrictedTcn_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetRestrictedTcn, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },         // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                  // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8}} },   // to call API, pass in 2 arg

  { "SES_MstpGetRestrictedTcn", SES_MstpGetRestrictedTcn_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetRestrictedTcnStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                      // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                       // response will have restricted TCN
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8}} },   // to call API, pass in 2 arg

  { "SES_MstpSetAdminP2pMac", SES_MstpSetAdminP2pMac_TargetOP_1, (API_Func_fp_t)MSTP_MGR_SetAdminP2pMac, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                  // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32}} },  // to call API, pass in 2 arg

  { "SES_MstpGetAdminP2pMac", SES_MstpGetAdminP2pMac_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetAdminP2pMacStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                      // request provides 1 arg
    { 4, 1, {RPC_data_n32} },                      // response will have admin point to point value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32}} },  // to call API, pass in 2 arg

  { "SES_MstpGetOperP2pMac", SES_MstpGetOperP2pMac_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetOperP2pMacStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                      // request provides 1 arg
    { 4, 1, {RPC_data_n32} },                      // response will have operational point to point value
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32}} },  // to call API, pass in 2 arg

  { "SES_MstpGetActiveMstiCount", SES_MstpGetActiveMstiCount_TargetOP_1, (API_Func_fp_t)MSTP_MGR_GetActiveMstiCount, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                 // request provides 0 arg
    { 1, 1, {RPC_data_n8} },                      // response will have MSTI count
    { RPC_NA, 1, {RPC_data_r8}} },                // to call API, pass in 1 arg

  { "SES_MstpExcludeVlanFromMstp", SES_MstpExcludeVlanFromMstp_TargetOP_1, (API_Func_fp_t)MSTP_MGR_ExcludeVlanFromSpanningTree, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },                     // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                 // empty response
    { RPC_NA, 1, {RPC_data_n16}} },               // to call API, pass in 1 arg

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES MSTP descriptor set structure
RPC_API_setDescriptor_t SES_mstp_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_MSTP_SmpMsgCallback,              //call back function pointer
  (SMP_service_t)SES_mstpServiceCode,   //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_MSTP_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_MSTP_WhatDataArray,
    NULL  // end of list
  }
};
