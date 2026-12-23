/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

// API Set descriptor data file for Manager #1 (API 1)
//
//   This file is used on the server and the client

#include <stddef.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h/ccPortApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccScheduledTraffic.h"
#include "../h_stock/ccScheduledTrafficCommon.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define SCH_GetGateParameters   NULL
#define SCH_SetTrafficClassMap  NULL
#define SCH_SetQueueMaxSduTable NULL
#define SCH_SetGateParameters   NULL
#define SCH_GetTrafficClassMap  NULL
#define SCH_GetQueueMaxSduTable NULL
#define SCH_GetQbvStats         NULL
#define SCH_GetGateOperational  NULL
#define SCH_ClearQbvStats       NULL


#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "SCH_interface.h"

#endif

// what data array data for SES SCHEDULED_TRAFFIC
const RPC_whatData_t CCScheduledTrafficWhatDataArray[] = {

 {"CCQbvGetGateParameters", CC_QbvGetGateParameters_TargetOP_1, (API_Func_fp_t)SCH_GetGateParameters, RPC_data_n32,
   { 4, 1, {RPC_data_n32}},
   { 4 + sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), 1, {RPC_data_bv} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"CCQbvSetTrafficClassMap", CC_QbvSetTrafficClassMap_TargetOP_1, (API_Func_fp_t)SCH_SetTrafficClassMap, RPC_data_n32,
   { 4 + 4 + sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t), 2, {RPC_data_n32, RPC_data_bv} },
   { 0, 0, {RPC_data_notUsed} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
 },

 {"CCQbvSetQueueMaxSduTable", CC_QbvSetQueueMaxSduTable_TargetOP_1, (API_Func_fp_t)SCH_SetQueueMaxSduTable, RPC_data_n32,
   { 4 + 4 + sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), 2, {RPC_data_n32, RPC_data_bv} },
   { 0, 0, {RPC_data_notUsed}},
   { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
 },

 {"CCQbvSetGateParameters", CC_QbvSetGateParameters_TargetOP_1, (API_Func_fp_t)SCH_SetGateParameters, RPC_data_n32,
   { 4 + 4 + sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), 2, {RPC_data_n32, RPC_data_bv} },
   { 0, 0, {RPC_data_notUsed} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
 },

 {"CCQbvGetTrafficClassMap", CC_QbvGetTrafficClassMap_TargetOP_1, (API_Func_fp_t)SCH_GetTrafficClassMap, RPC_data_n32,
   { 4, 1, {RPC_data_n32}},
   { 4 + sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t), 1, {RPC_data_bv} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"CCQbvGetQueueMaxSduTable", CC_QbvGetQueueMaxSduTable_TargetOP_1, (API_Func_fp_t)SCH_GetQueueMaxSduTable, RPC_data_n32,
   { 4, 1, {RPC_data_n32}},
   { 4 + sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), 1, {RPC_data_bv} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"CCQbvGetStats", CC_QbvGetStats_TargetOP_1, (API_Func_fp_t)SCH_GetQbvStats, RPC_data_n32,
 { 4, 1, {RPC_data_n32}},
 { 4 + sizeof(CC_qbvStats_t), 1, {RPC_data_bv} },
 { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"CCQbvGetGateOperational", CC_QbvGetGateOperational_TargetOP_1, (API_Func_fp_t)SCH_GetGateOperational, RPC_data_n32,
 { 4, 1, {RPC_data_n32}},
 { 4 + sizeof(TSN_ieee802_dot1q_sched_gate_oper_parameters_t), 1, {RPC_data_bv} },
 { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"CCQbvClearStats", CC_QbvClearStats_TargetOP_1, (API_Func_fp_t)SCH_ClearQbvStats, RPC_data_n32,
   { 4, 1, {RPC_data_n32} },
   { 0, 0, {RPC_data_notUsed} },
   { RPC_NA, 1, {RPC_data_n32} }
 },

 {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES SCHEDULED_TRAFFIC descriptor set structure
RPC_API_setDescriptor_t g_ccScheduledTrafficDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCScheduledTrafficSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_SCHEDULED_TRAFFIC_SERVICE_CODE, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_SCHEDULED_TRAFFIC_TARGET_ID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CCScheduledTrafficWhatDataArray,
    NULL  // end of list
  }
};
