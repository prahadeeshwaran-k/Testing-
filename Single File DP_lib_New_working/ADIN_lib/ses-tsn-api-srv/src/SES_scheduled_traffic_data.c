/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

// API Set descriptor data file for Manager #1 (API 1)
//
//   This file is used on the server and the client

#include <stddef.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"
#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_scheduled_traffic.h"
#include "SES_scheduled_traffic_common.h"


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
const RPC_whatData_t SES_Scheduled_traffic_WhatDataArray[] = {

 {"SES_QbvGetGateParameters", SES_QbvGetGateParameters_TargetOP_1, (API_Func_fp_t)SCH_GetGateParameters, RPC_data_n32,
   { 4, 1, {RPC_data_n32}},
   { 4 + sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), 1, {RPC_data_bv} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"SES_QbvSetTrafficClassMap", SES_QbvSetTrafficClassMap_TargetOP_1, (API_Func_fp_t)SCH_SetTrafficClassMap, RPC_data_n32,
   { 4 + 4 + sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t), 2, {RPC_data_n32, RPC_data_bv} },
   { 0, 0, {RPC_data_notUsed} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
 },

 {"SES_QbvSetQueueMaxSduTable", SES_QbvSetQueueMaxSduTable_TargetOP_1, (API_Func_fp_t)SCH_SetQueueMaxSduTable, RPC_data_n32,
   { 4 + 4 + sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), 2, {RPC_data_n32, RPC_data_bv} },
   { 0, 0, {RPC_data_notUsed}},
   { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
 },

 {"SES_QbvSetGateParameters", SES_QbvSetGateParameters_TargetOP_1, (API_Func_fp_t)SCH_SetGateParameters, RPC_data_n32,
   { 4 + 4 + sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), 2, {RPC_data_n32, RPC_data_bv} },
   { 0, 0, {RPC_data_notUsed} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
 },

 {"SES_QbvGetTrafficClassMap", SES_QbvGetTrafficClassMap_TargetOP_1, (API_Func_fp_t)SCH_GetTrafficClassMap, RPC_data_n32,
   { 4, 1, {RPC_data_n32}},
   { 4 + sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t), 1, {RPC_data_bv} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"SES_QbvGetQueueMaxSduTable", SES_QbvGetQueueMaxSduTable_TargetOP_1, (API_Func_fp_t)SCH_GetQueueMaxSduTable, RPC_data_n32,
   { 4, 1, {RPC_data_n32}},
   { 4 + sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), 1, {RPC_data_bv} },
   { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"SES_QbvGetStats", SES_QbvGetStats_TargetOP_1, (API_Func_fp_t)SCH_GetQbvStats, RPC_data_n32,
 { 4, 1, {RPC_data_n32}},
 { 4 + sizeof(SES_qbvStats_t), 1, {RPC_data_bv} },
 { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"SES_QbvGetGateOperational", SES_QbvGetGateOperational_TargetOP_1, (API_Func_fp_t)SCH_GetGateOperational, RPC_data_n32,
 { 4, 1, {RPC_data_n32}},
 { 4 + sizeof(TSN_ieee802_dot1q_sched_gate_oper_parameters_t), 1, {RPC_data_bv} },
 { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
 },

 {"SES_QbvClearStats", SES_QbvClearStats_TargetOP_1, (API_Func_fp_t)SCH_ClearQbvStats, RPC_data_n32,
   { 4, 1, {RPC_data_n32} },
   { 0, 0, {RPC_data_notUsed} },
   { RPC_NA, 1, {RPC_data_n32} }
 },

 {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES SCHEDULED_TRAFFIC descriptor set structure
RPC_API_setDescriptor_t SES_scheduled_traffic_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_Scheduled_traffic_SmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_scheduled_trafficServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Scheduled_traffic_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Scheduled_traffic_WhatDataArray,
    NULL  // end of list
  }
};
