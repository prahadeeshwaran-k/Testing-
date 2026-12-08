/*
*  Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

// API Set descriptor data file for Manager #1 (API 1)
//
//   This file is used on the server and the client

#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_preemption.h"
#include "SES_preemption_common.h"

#ifndef SERVER_SIDE
  // On the client the RPC layer is not required to call the manager APIs so
  // we do not need to link the ses-proxy-srv to the manager libraries
  // instead we must provide a set of null pointers to allow the 'what data'
  // to be created:
  #define PRE_SetSupport                 NULL
  #define PRE_SetIgnorePeer              NULL
  #define PRE_SetMinFragmentSize         NULL
  #define PRE_SetVerifyPeriod            NULL
  #define PRE_SetVerifyDisable           NULL
  #define PRE_SetExpressQueueMask        NULL
  #define PRE_GetSupport                 NULL
  #define PRE_GetIgnorePeer              NULL
  #define PRE_GetMinFragmentSize         NULL
  #define PRE_GetVerifyPeriod            NULL
  #define PRE_GetVerifyDisable           NULL
  #define PRE_GetExpressQueueMask        NULL
  #define PRE_GetActive                  NULL
  #define PRE_GetVerifyStatus            NULL
  #define PRE_GetPeerEnable              NULL
  #define PRE_GetPeerSupported           NULL
  #define PRE_GetPeerActive              NULL
  #define PRE_ProcessSettings            NULL
  #define PRE_GetStateWrapper            NULL
  #define PRE_GetConfigWrapper           NULL
  #define PRE_SetConfiguration           NULL
  #define PRE_GetStatistics              NULL
  #define PRE_ClearStatistics            NULL
  #define PRE_SyncAECTLV                 NULL

#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "LLDP_MGR_interface.h"
  #include "PRE_interface.h"

int32_t PRE_GetStateWrapper(
    uint32_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p)
{

  TSN_ieee802_dot1q_frame_preemption_state_t state = {0};
  *state_p = state;
  return PRE_GetState(mac, state_p);
}

int32_t PRE_GetConfigWrapper(
    uint32_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p)
{
  TSN_ieee802_dot1q_frame_preemption_config_t config = {0};
  *config_p = config;
  return PRE_GetConfiguration(mac, config_p);
}

#endif

// what data array data for SES Switch
const RPC_whatData_t SES_Preemption_WhatDataArray[] = {
  { "PREEMPT_SetSupport", PREEMPT_SetSupport_TargetOP, (API_Func_fp_t)PRE_SetSupport, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 2 args

  { "PREEMPT_SetIgnorePeer", PREEMPT_SetIgnorePeer_TargetOP, (API_Func_fp_t)PRE_SetIgnorePeer, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 2 args

  { "PREEMPT_SetMinFragmentSize", PREEMPT_SetMinFragmentSize_TargetOP, (API_Func_fp_t)PRE_SetMinFragmentSize, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 2 args, 2nd arg is enum 0=64,1=128,2=192,3=256

  { "PREEMPT_SetVerifyPeriod", PREEMPT_SetVerifyPeriod_TargetOP, (API_Func_fp_t)PRE_SetVerifyPeriod, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_p8} },   // request provides 2 args and 1 pad
    { 0, 0, {RPC_data_notUsed} },                         // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },         // to call API, pass in 2 args

  { "PREEMPT_SetVerifyDisable", PREEMPT_SetVerifyDisable_TargetOP, (API_Func_fp_t)PRE_SetVerifyDisable, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 2 args

  { "PREEMPT_SetExpressQueueMask", PREEMPT_SetExpressQueueMask_TargetOP, (API_Func_fp_t)PRE_SetExpressQueueMask, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_p8} },   // request provides 2 args and 1 pad
    { 0, 0, {RPC_data_notUsed} },                         // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },         // to call API, pass in 2 args

  { "PREEMPT_GetSupport", PREEMPT_GetSupport_TargetOP, (API_Func_fp_t)PRE_GetSupport, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetIgnorePeer", PREEMPT_GetIgnorePeer_TargetOP, (API_Func_fp_t)PRE_GetIgnorePeer, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetMinFragmentSize", PREEMPT_GetMinFragmentSize_TargetOP, (API_Func_fp_t)PRE_GetMinFragmentSize, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer: enum 0=64,1=128,2=192,3=256
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetVerifyPeriod", PREEMPT_GetVerifyPeriod_TargetOP, (API_Func_fp_t)PRE_GetVerifyPeriod, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetVerifyDisable", PREEMPT_GetVerifyDisable_TargetOP, (API_Func_fp_t)PRE_GetVerifyDisable, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetExpressQueueMask", PREEMPT_GetExpressQueueMask_TargetOP, (API_Func_fp_t)PRE_GetExpressQueueMask, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetActive", PREEMPT_GetActive_TargetOP, (API_Func_fp_t)PRE_GetActive, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetVerifyStatus", PREEMPT_GetVerifyStatus_TargetOP, (API_Func_fp_t)PRE_GetVerifyStatus, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer: enum 0=unknown, 1=initial 2=verifying, 3=success, 4=fail, 5=disabled
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetPeerEnable", PREEMPT_GetPeerEnable_TargetOP, (API_Func_fp_t)PRE_GetPeerEnable, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetPeerSupported", PREEMPT_GetPeerSupported_TargetOP, (API_Func_fp_t)PRE_GetPeerSupported, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_GetPeerActive", PREEMPT_GetPeerActive_TargetOP, (API_Func_fp_t)PRE_GetPeerActive, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code returns answer
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 arg

  { "PREEMPT_ProcessSettings", PREEMPT_ProcessSettings_TargetOP, (API_Func_fp_t)PRE_ProcessSettings, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} }, // request provides 0 arg
    { 0, 0, {RPC_data_notUsed} }, // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed} } },// to call API, no args

  { "PREEMPT_GetState", PREEMPT_GetState_TargetOP, (API_Func_fp_t)PRE_GetStateWrapper, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  { "PREEMPT_GetConfig", PREEMPT_GetConfig_TargetOP, (API_Func_fp_t)PRE_GetConfigWrapper, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  { "PREEMPT_SetConfig", PREEMPT_SetConfig_TargetOP, (API_Func_fp_t)PRE_SetConfiguration, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} } },

  { "PREEMPT_SyncAECTLV", PREEMPT_SyncAECTLV_TargetOP, (API_Func_fp_t)PRE_SyncAECTLV, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_bv} },  // request provides 1 arg
    { RPC_VAR, 1, {RPC_data_bv} }, // response provides 1 arg
    { RPC_NA, 2, {RPC_data_bv, RPC_data_rv} } }, // to call API, pass in 2 arg

  { "PREEMPT_GetStats", PREEMPT_GetStats_TargetOP, (API_Func_fp_t)PRE_GetStatistics, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  { "PREEMPT_ClrStats", PREEMPT_ClrStats_TargetOP, (API_Func_fp_t)PRE_ClearStatistics, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },  // response provides 1 arg
    { RPC_NA, 1, {RPC_data_n32} }   // to call API, pass in 2 args
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES TSN descriptor set structure
RPC_API_setDescriptor_t SES_preemption_descData_g = {
  1,    // majorVersion
  0,    // minorVersion

  SES_Preemption_SmpMsgCallback,             // call back function pointer
  (SMP_service_t)SES_preemptionServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Preemption_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Preemption_WhatDataArray,
    NULL  // end of list
  }
};
