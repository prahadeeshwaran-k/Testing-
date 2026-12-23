/*
* Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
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
#include "RPC_macros.h"
#include "RPC_defines.h"
#include "SES_frer.h"
#include "SES_frer_common.h"

#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:
#define ETH_SetTxXformEntry               NULL
#define ETH_GetTxXformEntry               NULL
#define ETH_GetTxTransformIndex           NULL
#define ETH_ReturnTxTransformIndex        NULL
#define ETH_GetSeqGenAlgIndex             NULL
#define ETH_ReturnSeqGenAlgIdx            NULL

#define ETH_FrerConfigureTalkerProxyForStream         NULL
#define ETH_FrerRemoveTalkerProxyForStream            NULL
#define ETH_FrerConfigureListenerProxyForStream       NULL
#define ETH_FrerRemoveListenerProxyForStream          NULL
#define ETH_FrerConfigureRelaySystemForStream         NULL
#define ETH_FrerRemoveRelaySystemForStream            NULL
#define ETH_FrerGetSequenceRecoveryStatistics         NULL
#define ETH_FrerGetFullSequenceRecoveryStatistics     NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES FRAME_API
const RPC_whatData_t SES_Frer_WhatDataArray[] = {

  { "SES_TxPortSetTxXformEntry", SES_TxPortSetTxXformEntry_TargetOP_1, (API_Func_fp_t)ETH_SetTxXformEntry, RPC_data_n32,
    { 78, 19, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n64, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32} }, // request provides 19 args
    { 0, 0 , {RPC_data_notUsed} },  // empty response, result code conveys p/f
    { RPC_NA, 19, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n64, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32} } },// to call API, pass in 19 args

  { "SES_TxPortGetTxXformEntry", SES_TxPortGetTxXformEntry_TargetOP_1, (API_Func_fp_t)ETH_GetTxXformEntry, RPC_data_n32,
    { 12, 3,{ RPC_data_n32, RPC_data_n32, RPC_data_n32 } }, // request provides 3 args
    { 66, 16 ,{ RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n64, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32 } },  // response has 16 args
    { RPC_NA, 19,{ RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r64, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r16, RPC_data_r32, RPC_data_r32, RPC_data_r32 } } },// to call API, pass in 19 args
  
  { "SES_GetTxTransformIndex", SES_GetTxTransformIndex_TargetOP_1, (API_Func_fp_t)ETH_GetTxTransformIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },         // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },  // to call API, pass in 2 args

  { "SES_ReturnTxTransformIndex", SES_ReturnTxTransformIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnTxTransformIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },         // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} } }, // to call API, pass in 3 args

  { "SES_GetSeqGenAlgIndex", SES_GetSeqGenAlgIndex_TargetOP_1, (API_Func_fp_t)ETH_GetSeqGenAlgIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },         // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },  // to call API, pass in 2 args

  { "SES_ReturnSeqGenAlgIndex", SES_ReturnSeqGenAlgIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnSeqGenAlgIdx, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },         // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} } },  // to call API, pass in 3 args
  {"SES_FrerConfigureTalkerProxyForStream", SES_ConfigureTalkerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerConfigureTalkerProxyForStream, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} },  // request provides 4 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                               // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} }   // to call API, pass in 4 args
  },

  {"SES_FrerRemoveTalkerProxyForStream", SES_RemoveTalkerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerRemoveTalkerProxyForStream, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                  // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"SES_FrerConfigureListenerProxyForStream", SES_ConfigureListenerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerConfigureListenerProxyForStream, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} },  // request provides 4 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                               // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} }   // to call API, pass in 4 args
  },

  {"SES_FrerRemoveListenerProxyForStream", SES_RemoveListenerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerRemoveListenerProxyForStream, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                  // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"SES_FrerConfigureRelaySystemForStream", SES_ConfigureRelaySystemForStream_TargetOP, (API_Func_fp_t)ETH_FrerConfigureRelaySystemForStream, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} },  // request provides 4 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                               // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} }   // to call API, pass in 4 args
  },

  {"SES_FrerRemoveRelaySystemForStream", SES_RemoveRelaySystemForStream_TargetOP, (API_Func_fp_t)ETH_FrerRemoveRelaySystemForStream, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                  // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"SES_FrerGetSequenceRecoveryStatistics", SES_GetSequenceRecoveryStatistics_TargetOP, (API_Func_fp_t)ETH_FrerGetSequenceRecoveryStatistics, RPC_data_n32,
    { RPC_VAR, 6, {RPC_data_n32, RPC_data_n8, RPC_data_n16, RPC_data_bv, RPC_data_brv, RPC_data_n8} },  // request provides 6 args (port and srfindexes are not returned)
    { RPC_VAR, 1, {RPC_data_bv} },                 // SES_frerPerPortPerStreamStatistics_t returned in response, result code conveys p/f
    { RPC_NA,  6, {RPC_data_n32, RPC_data_n8, RPC_data_n16, RPC_data_bv, RPC_data_brv, RPC_data_n8} }   // to call API, pass in 6 args
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES FRAME_API descriptor set structure
RPC_API_setDescriptor_t SES_frer_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_Frer_SmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_frerServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Frer_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Frer_WhatDataArray,
    NULL  // end of list
  }
};
