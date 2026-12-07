/*
*  Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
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
#include "SES_lldp.h"
#include "SES_lldp_common.h"

#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:
#define LLDP_MGR_Init                   NULL
#define LLDP_MGR_Start                  NULL
#define LLDP_MGR_TxSendNow              NULL
#define LLDP_MGR_GetActivePeerIds       NULL
#define LLDP_MGR_GetAdminConfig         NULL
#define LLDP_MGR_SetAdminConfig         NULL
#define LLDP_MGR_UpdateTxTlv            NULL
#define LLDP_MGR_RemoveTxTlv            NULL
#define LLDP_MGR_QueryTxTlv             NULL
#define LLDP_MGR_QueryRxTlv             NULL
#define LLDP_MGR_TxEnable               NULL
#define LLDP_MGR_TxEnabled              NULL
#define LLDP_MGR_RxEnable               NULL
#define LLDP_MGR_RxEnabled              NULL
#define LLDP_MGR_GetLocalSystemData     NULL
#define LLDP_MGR_GetRemoteStatistics    NULL
#define LLDP_MGR_GetTxStatistics        NULL
#define LLDP_MGR_GetRxStatistics        NULL
#define LLDP_MGR_GetPortMac             NULL
#define LLDP_MGR_SetPortMac             NULL
#define LLDP_MGR_SetXmitPriority        NULL
#define LLDP_MGR_GetXmitPriority        NULL
#define LLDP_MGR_ClearRemoteStatistics    NULL
#define LLDP_MGR_ClearTxStatistics        NULL
#define LLDP_MGR_ClearRxStatistics        NULL

#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "LLDP_MGR_interface.h"
#endif

// what data array data for SES Switch
const RPC_whatData_t SES_Lldp_WhatDataArray[] = {
  { "LLDP_MGR_Init", LLDP_Init_TargetOP, (API_Func_fp_t)LLDP_MGR_Init, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                   // request provides 0 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed} } },            // to call API, pass in 0 arg

  { "LLDP_MGR_Start", LLDP_Start_TargetOP, (API_Func_fp_t)LLDP_MGR_Start, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                   // request provides 0 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed} } },            // to call API, pass in 0 arg

  { "LLDP_SendNow", LLDP_SendNow_TargetOP, (API_Func_fp_t)LLDP_MGR_TxSendNow, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} } },                // to call API, pass in 1 arg

  { "LLDP_GetActivePeerIds", LLDP_GetActivePeerIds_TargetOP, (API_Func_fp_t)LLDP_MGR_GetActivePeerIds, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 2 arg
    { 4, 1, {RPC_data_n32} },                       // response returns PeerIdMap (32b)
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32} } },  // to call API, pass in 2 args

  { "LLDP_GetAdminConfig", LLDP_GetAdminConfig_TargetOP, (API_Func_fp_t)LLDP_MGR_GetAdminConfig, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_brv} },   // request provides 2 args
    { RPC_VAR, 1, {RPC_data_bv} },                  // AdminConfig returned in response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_brv} } },  // to call API, pass in 2 args

  { "LLDP_SetAdminConfig", LLDP_SetAdminConfig_TargetOP, (API_Func_fp_t)LLDP_MGR_SetAdminConfig, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },    // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} } },   // to call API, pass in 2 args

  { "LLDP_UpdateTxTlv", LLDP_UpdateTxTlv_TargetOP, (API_Func_fp_t)LLDP_MGR_UpdateTxTlv, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_n16} },
                                                  // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_n16} } },

  { "LLDP_RemoveTxTlv", LLDP_RemoveTxTlv_TargetOP, (API_Func_fp_t)LLDP_MGR_RemoveTxTlv, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },
                                                  // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} } },

  { "LLDP_QueryTxTlv", LLDP_QueryTxTlv_TargetOP, (API_Func_fp_t)LLDP_MGR_QueryTxTlv, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_bv, RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },                  // response returns 1 struct, size varies
    { RPC_NA, 3, {RPC_data_n32, RPC_data_bv, RPC_data_brv} } },

  { "LLDP_QueryRxTlv", LLDP_QueryRxTlv_TargetOP, (API_Func_fp_t)LLDP_MGR_QueryRxTlv, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_bv, RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },                  // response returns 1 struct, size varies
    { RPC_NA, 3, {RPC_data_n32, RPC_data_bv, RPC_data_brv} } },

  { "LLDP_TxEnable", LLDP_TxEnable_TargetOP, (API_Func_fp_t)LLDP_MGR_TxEnable, RPC_data_n32,
    { 7, 3, {RPC_data_n32, RPC_data_n16, RPC_data_n8} },          // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_n8} } },   // to call API, pass in 3 args

  { "LLDP_TxEnabled", LLDP_TxEnabled_TargetOP, (API_Func_fp_t)LLDP_MGR_TxEnabled, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                        // response returns 1 boolean
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8} } },   // to call API, pass in 2 args

  { "LLDP_RxEnable", LLDP_RxEnable_TargetOP, (API_Func_fp_t)LLDP_MGR_RxEnable, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },          // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },   // to call API, pass in 2 args

  { "LLDP_RxEnabled", LLDP_RxEnabled_TargetOP, (API_Func_fp_t)LLDP_MGR_RxEnabled, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 1, 1, {RPC_data_n8} },                        // response returns 1 boolean
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r8} } },   // to call API, pass in 2 args

  { "LLDP_GetLocalSystemData", LLDP_GetLocalSystemData_TargetOP, (API_Func_fp_t)LLDP_MGR_GetLocalSystemData, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                                                     // request provides 1 arg
    { 4 + sizeof(SES_LLDP_localSystemData_t), 1, {RPC_data_bv} },                 // local system data returned in response, result code conveys p/f
    { 4 + sizeof(SES_LLDP_localSystemData_t), 2, {RPC_data_n32, RPC_data_rv} } }, // to call API, pass in 2 arg

  { "LLDP_GetRemoteStatistics", LLDP_GetRemoteStatistics_TargetOP, (API_Func_fp_t)LLDP_MGR_GetRemoteStatistics, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_brv} },                 // request provides 1 arg
    { RPC_VAR, 1, {RPC_data_bv} },                  // remote statistics returned in response, result code conveys p/f
    { RPC_NA,  1, {RPC_data_brv} } },               // to call API, pass in 1 arg

  { "LLDP_GetTxStatistics", LLDP_GetTxStatistics_TargetOP, (API_Func_fp_t)LLDP_MGR_GetTxStatistics, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                                                  // request provides 1 arg
    { 4 + sizeof(SES_LLDP_txStatistics_t), 1, {RPC_data_bv} },                 // port tx statistics returned in response, result code conveys p/f
    { 4 + sizeof(SES_LLDP_txStatistics_t), 2, {RPC_data_n32, RPC_data_rv} } }, // to call API, pass in 2 args

  { "LLDP_GetRxStatistics", LLDP_GetRxStatistics_TargetOP, (API_Func_fp_t)LLDP_MGR_GetRxStatistics, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                                                  // request provides 1 arg
    { 4 + sizeof(SES_LLDP_rxStatistics_t), 1, {RPC_data_bv} },                 // port rx statistics returned in response, result code conveys p/f
    { 4 + sizeof(SES_LLDP_rxStatistics_t), 2, {RPC_data_n32, RPC_data_rv} } }, // to call API, pass in 2 args

  { "LLDP_GetPortMac", LLDP_GetPortMac_TargetOP, (API_Func_fp_t)LLDP_MGR_GetPortMac, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 6, 1, {RPC_data_mac} },                       // response returns 1 MAC addr
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rmac} } }, // to call API, pass in 2 args

  { "LLDP_SetPortMac", LLDP_SetPortMac_TargetOP, (API_Func_fp_t)LLDP_MGR_SetPortMac, RPC_data_n32,
    { 10, 2, {RPC_data_n32, RPC_data_mac} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_mac} } },  // to call API, pass in 2 args

  { "LLDP_SetXmitPriority", LLDP_SetXmitPriority_TargetOP, (API_Func_fp_t)LLDP_MGR_SetXmitPriority, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                 // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } }, // to call API, pass in 2 args

  { "LLDP_GetXmitPriority", LLDP_GetXmitPriority_TargetOP, (API_Func_fp_t)LLDP_MGR_GetXmitPriority, RPC_data_n32,
    { 4, 1, {RPC_data_n32}},        // request provides 1 args
    { 0, 0, {RPC_data_notUsed} },   // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32}} }, // to call API, pass in 1 args

  { "LLDP_ClearRemoteStatistics", LLDP_ClrRemoteStatistics_TargetOP, (API_Func_fp_t)LLDP_MGR_ClearRemoteStatistics, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },   // request provides no args
    { 0, 0, {RPC_data_notUsed} },   // empty response
    { RPC_NA, 0, {RPC_data_notUsed} }// to call API, no args needed
  },

  { "LLDP_ClearTxStatistics", LLDP_ClrTxStatistics_TargetOP, (API_Func_fp_t)LLDP_MGR_ClearTxStatistics, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },   // empty response
    { RPC_NA, 1, {RPC_data_n32} }   // to call API, pass in 1 arg
  },

  { "LLDP_ClearRxStatistics", LLDP_ClrRxStatistics_TargetOP, (API_Func_fp_t)LLDP_MGR_ClearRxStatistics, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },   // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} }   // to call API, pass in 1 arg
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES TSN descriptor set structure
RPC_API_setDescriptor_t SES_lldp_descData_g = {
  1,    // majorVersion
  0,    // minorVersion

  SES_Lldp_SmpMsgCallback,             // call back function pointer
  (SMP_service_t)SES_lldpServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Lldp_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Lldp_WhatDataArray,
    NULL  // end of list
  }
};