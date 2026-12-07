/*
 * Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
 */

//   This file is used on the server and the client

#include <stddef.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"
#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_mrp.h"
#include "SES_mrp_common.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_MrpStart                 NULL
#define ETH_MrpGetInstanceConfig     NULL
#define ETH_MrpSetInstanceConfig     NULL
#define ETH_MrpGetBestManagerInfo    NULL
#define ETH_MrpGetRingPortInfo       NULL
#define ETH_MrpSetRingPorts          NULL
#define ETH_MrpGetDomainError        NULL
#define ETH_MrpGetDomainStatistics   NULL
#define ETH_MrpClearDomainError      NULL
#define ETH_MrpResetRoundTripDelays  NULL
#define ETH_MrpSetXmitPriority       NULL
#define ETH_MrpGetXmitPriority       NULL
#define ETH_MrpVerifyEnabled         NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES MRP
const RPC_whatData_t SES_MRP_WhatDataArray[] = {

  { "SES_MrpStart", SES_MrpStart_TargetOP, (API_Func_fp_t)ETH_MrpStart, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },           // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },       // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} },      // to call API, pass in 1 arg
  },
  { "SES_MrpGetInstanceConfig", SES_MrpGetInstanceConfig_TargetOP, (API_Func_fp_t)ETH_MrpGetInstanceConfig, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_n32} },                                        // request provides 1 arg
    { 4 + sizeof(SES_mrpInstanceInfo_t), 1, {RPC_data_bv} },               // response will have the instance configuration, result code conveys p/f
    { 4 + sizeof(SES_mrpInstanceInfo_t), 2, {RPC_data_n32, RPC_data_rv} }, // to call API, pass in 2 arg
  },
  { "SES_MrpSetInstanceConfig", SES_MrpSetInstanceConfig_TargetOP, (API_Func_fp_t)ETH_MrpSetInstanceConfig, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },    // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} },     // to call API, pass in 2 arg
  },
  { "SES_MrpGetRingPortInfo", SES_MrpGetRingPortInfo_TargetOP, (API_Func_fp_t)ETH_MrpGetRingPortInfo, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_n32} },                             // request provides 1 arg
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                 // response will have the port information, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_rv, RPC_data_rv} },    // to call API, pass in 3 arg
  },
  { "SES_MrpSetRingPorts", SES_MrpSetRingPorts_TargetOP, (API_Func_fp_t)ETH_MrpSetRingPorts, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },          // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                                   // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },      // to call API, pass in 3 arg
  },
  { "SES_MrpGetBestManagerInfo", SES_MrpGetBestManagerInfo_TargetOP, (API_Func_fp_t)ETH_MrpGetBestManagerInfo, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_n32} },                                       // request provides 1 arg
    { 4 + sizeof(SES_mrpManagerInfo_t), 1, {RPC_data_bv} },               // response will have the manager information, result code conveys p/f
    { 4 + sizeof(SES_mrpManagerInfo_t), 2, {RPC_data_n32, RPC_data_rv} }, // to call API, pass in 2 arg
  },
  { "SES_MrpGetDomainStatistics", SES_MrpGetDomainStatistics_TargetOP, (API_Func_fp_t)ETH_MrpGetDomainStatistics, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_n32} },                                       // request provides 1 arg
    { 4 + sizeof(SES_mrpStatistics_t), 1, {RPC_data_bv} },                // response will have the statistics, result code conveys p/f
    { 4 + sizeof(SES_mrpStatistics_t), 2, {RPC_data_n32, RPC_data_rv} },  // to call API, pass in 2 arg
  },
  { "SES_MrpGetDomainError", SES_MrpGetDomainError_TargetOP, (API_Func_fp_t)ETH_MrpGetDomainError, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_n32}},                                        // request provides 1 arg
    { 4 + sizeof(SES_mrpErrors_t), 1, {RPC_data_bv} },                    // response will have domain error information, result code conveys p/f
    { 4 + sizeof(SES_mrpErrors_t), 2, {RPC_data_n32, RPC_data_rv} },      // to call API, pass in 2 arg
  },
  { "SES_MrpClearDomainError", SES_MrpClearDomainError_TargetOP, (API_Func_fp_t)ETH_MrpClearDomainError, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },   // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} },  // to call API, pass in 1 arg
  },
  { "SES_MrpResetRoundTripDelays", SES_MrpResetRoundTripDelays_TargetOP, (API_Func_fp_t)ETH_MrpResetRoundTripDelays, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },   // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} },  // to call API, pass in 1 arg
  },
  { "SES_MrpSetXmitPriority", SES_MrpSetXmitPriority_TargetOP, (API_Func_fp_t)ETH_MrpSetXmitPriority, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },     // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                            // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },// to call API, pass in 3 arg
  },
  { "SES_MrpGetXmitPriority", SES_MrpGetXmitPriority_TargetOP, (API_Func_fp_t)ETH_MrpGetXmitPriority, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },      // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },               // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32,RPC_data_n32} }, // to call API, pass in 2 arg
  },
  { "SES_MrpVerifyEnabled", SES_MrpVerifyEnabled_TargetOP, (API_Func_fp_t)ETH_MrpVerifyEnabled, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_n32}},                // request provides 1 arg
    { RPC_VAR, 1, {RPC_data_n8} },                // response says if MRP is enabled
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8} }    // to call API, pass in 2 args
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES MRP descriptor set structure
RPC_API_setDescriptor_t SES_mrp_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_MRP_SmpMsgCallback,            //call back function pointer
  (SMP_service_t)SES_mrpServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_MRP_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_MRP_WhatDataArray,
    NULL  // end of list
  }
};
