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

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_switch_time.h"
#include "SES_switch_time_common.h"

#ifndef SERVER_SIDE
  // On the client the RPC layer is not required to call the manager APIs so
  // we do not need to link the ses-proxy-srv to the manager libraries
  // instead we must provide a set of null pointers to allow the 'what data'
  // to be created:

// ETH_time_interface.h
  #define ETH_TimeSetTuning                      NULL
  #define ETH_TimeGetState                       NULL
  #define ETH_TimeTune                           NULL
  #define ETH_TimeEnableDiagnosticPulse          NULL
  #define ETH_TimeDisableDiagnosticPulse         NULL
#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "ETH_time_interface.h"
#endif

// what data array data for SES Switch Time
const RPC_whatData_t SES_SwitchTime_WhatDataArray[] = {
  // SES_TimeEnable_TargetOP_1
  { "SES_TimeEnable", SES_TimeSetTuning_TargetOP_1, (API_Func_fp_t)ETH_TimeSetTuning, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },        // request provides 3 int args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } },  // to call API, pass in 3 ints

  // SES_TimeGetState_TargetOP_1
  { "SES_TimeGetState", SES_TimeGetState_TargetOP_1, (API_Func_fp_t)ETH_TimeGetState, RPC_data_n32,
    { 4, 1, { RPC_data_n32 } },               // request provides 1 arg that is SES_timer_t
    { sizeof(bool), 1, {RPC_data_n8} }, //  response will have 1 bool value
    { RPC_NA, 2, { RPC_data_n32, RPC_data_r8} } },     // to call API, pass in 2 SES_timer_t and bool

  // SES_TimeTune_TargetOP_1
  { "SES_TimeTune", SES_TimeTune_TargetOP_1, (API_Func_fp_t)ETH_TimeTune, RPC_data_n32,
    { 2*(4 + sizeof(SES_timeSpec_t)) + 4, 3, {RPC_data_bv, RPC_data_bv, RPC_data_n32} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                        // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_bv, RPC_data_bv, RPC_data_n32} } },           // to call API, pass in 3 args

  // SES_TimeEnableDiagPulse_TargetOP_1
  { "SES_TimeEnableDiagPulse", SES_TimeEnableDiagPulse_TargetOP_1, (API_Func_fp_t)ETH_TimeEnableDiagnosticPulse, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed}  },         // request provides 0 args
    { 0, 0, {RPC_data_notUsed} }, // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed}  } },  // to call API, pass 0 args

  // SES_TimeDisableDiagPulse_TargetOP_1
  { "SES_TimeDisableDiagPulse", SES_TimeDisableDiagPulse_TargetOP_1, (API_Func_fp_t)ETH_TimeDisableDiagnosticPulse, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },          // request provides 0 args
    { 0, 0, {RPC_data_notUsed} },          // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed}  } },  // to call API, pass 0 args

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES switch time descriptor set structure
RPC_API_setDescriptor_t SES_SwitchTime_descData_g = {
  1,    // majorVersion
  0,    // minorVersion

  SES_SwitchTime_SmpMsgCallback,             // call back function pointer
  (SMP_service_t)SES_switchTimeServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_SwitchTime_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_SwitchTime_WhatDataArray,
    NULL  // end of list
  }
};
