/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

// API Set descriptor data file for Manager #1 (API 1)
//
//   This file is used on the server and the client

#include <stdlib.h>
#include <stdbool.h>

#include "../h/ccSwitchTime.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccSwitchTimeCommon.h"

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
const RPC_whatData_t CC_SwitchTime_WhatDataArray[] = {
  // CC_TimeEnable_TargetOP_1
  { "CC_TimeSetTuning", CC_TimeSetTuning_TargetOP_1, (API_Func_fp_t)ETH_TimeSetTuning, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },        // request provides 3 int args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } },  // to call API, pass in 3 ints

  // CCTimeGetState_TargetOP_1
  { "CC_TimeGetState", CCTimeGetState_TargetOP_1, (API_Func_fp_t)ETH_TimeGetState, RPC_data_n32,
    { 4, 1, { RPC_data_n32 } },               // request provides 1 arg that is CC_timer_t
    { sizeof(bool), 1, {RPC_data_n8} }, //  response will have 1 bool value
    { RPC_NA, 2, { RPC_data_n32, RPC_data_r8} } },     // to call API, pass in 2 CC_timer_t and bool

  // CCTimeTune_TargetOP_1
  { "CC_TimeTune", CCTimeTune_TargetOP_1, (API_Func_fp_t)ETH_TimeTune, RPC_data_n32,
    { 2*(4 + sizeof(CC_timeSpec_t)) + 4, 3, {RPC_data_bv, RPC_data_bv, RPC_data_n32} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                        // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_bv, RPC_data_bv, RPC_data_n32} } },           // to call API, pass in 3 args

  // CCTimeEnableDiagPulse_TargetOP_1
  { "CC_TimeEnableDiagnosticPulse", CCTimeEnableDiagPulse_TargetOP_1, (API_Func_fp_t)ETH_TimeEnableDiagnosticPulse, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed}  },         // request provides 0 args
    { 0, 0, {RPC_data_notUsed} }, // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed}  } },  // to call API, pass 0 args

  // CCTimeDisableDiagPulse_TargetOP_1
  { "CC_TimeDisableDiagnosticPulse", CCTimeDisableDiagPulse_TargetOP_1, (API_Func_fp_t)ETH_TimeDisableDiagnosticPulse, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },          // request provides 0 args
    { 0, 0, {RPC_data_notUsed} },          // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed}  } },  // to call API, pass 0 args

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES switch time descriptor set structure
RPC_API_setDescriptor_t g_ccSwitchTimeDescData = {
  1,    // majorVersion
  0,    // minorVersion

  CCSwitchTimeSmpMsgCallback,             // call back function pointer
  (SMP_service_t)CC_switchTimeServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_SwitchTime_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_SwitchTime_WhatDataArray,
    NULL  // end of list
  }
};
