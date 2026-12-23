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
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccFrer.h"
#include "../h_stock/ccFrerCommon.h"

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

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES FRAME_API
const RPC_whatData_t CC_Frer_WhatDataArray[] = {

  { "CC_TxPortSetTxXformEntry", CC_TxPortSetTxXformEntry_TargetOP_1, (API_Func_fp_t)ETH_SetTxXformEntry, RPC_data_n32,
    { 78, 19, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n64, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32} }, // request provides 19 args
    { 0, 0 , {RPC_data_notUsed} },  // empty response, result code conveys p/f
    { RPC_NA, 19, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n64, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32} } },// to call API, pass in 19 args

  { "CC_TxPortGetTxXformEntry", CC_TxPortGetTxXformEntry_TargetOP_1, (API_Func_fp_t)ETH_GetTxXformEntry, RPC_data_n32,
    { 12, 3,{ RPC_data_n32, RPC_data_n32, RPC_data_n32 } }, // request provides 3 args
    { 66, 16 ,{ RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n64, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32 } },  // response has 16 args
    { RPC_NA, 19,{ RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r64, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r16, RPC_data_r32, RPC_data_r32, RPC_data_r32 } } },// to call API, pass in 19 args
  
  { "CC_GetTxTransformIndex", CC_GetTxTransformIndex_TargetOP_1, (API_Func_fp_t)ETH_GetTxTransformIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },         // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },  // to call API, pass in 2 args

  { "CC_ReturnTxTransformIndex", CC_ReturnTxTransformIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnTxTransformIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },         // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} } }, // to call API, pass in 3 args

  { "CC_GetSeqGenAlgIndex", CC_GetSeqGenAlgIndex_TargetOP_1, (API_Func_fp_t)ETH_GetSeqGenAlgIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },         // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                  // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },  // to call API, pass in 2 args

  { "CC_ReturnSeqGenAlgIndex", CC_ReturnSeqGenAlgIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnSeqGenAlgIdx, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },         // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} } },  // to call API, pass in 3 args
  {"CC_FrerConfigureTalkerProxyForStream", CC_ConfigureTalkerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerConfigureTalkerProxyForStream, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} },  // request provides 4 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                               // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} }   // to call API, pass in 4 args
  },

  {"CC_FrerRemoveTalkerProxyForStream", CC_RemoveTalkerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerRemoveTalkerProxyForStream, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                  // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"CC_FrerConfigureListenerProxyForStream", CC_ConfigureListenerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerConfigureListenerProxyForStream, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} },  // request provides 4 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                               // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} }   // to call API, pass in 4 args
  },

  {"CC_FrerRemoveListenerProxyForStream", CC_RemoveListenerProxyForStream_TargetOP, (API_Func_fp_t)ETH_FrerRemoveListenerProxyForStream, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                  // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"CC_FrerConfigureRelaySystemForStream", CC_ConfigureRelaySystemForStream_TargetOP, (API_Func_fp_t)ETH_FrerConfigureRelaySystemForStream, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} },  // request provides 4 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                               // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  4, {RPC_data_n32, RPC_data_brv, RPC_data_brv, RPC_data_bv} }   // to call API, pass in 4 args
  },

  {"CC_FrerRemoveRelaySystemForStream", CC_RemoveRelaySystemForStream_TargetOP, (API_Func_fp_t)ETH_FrerRemoveRelaySystemForStream, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_bv} },                  // FRER and Stream parameters returned in response, result code conveys p/f
    { RPC_NA,  3, {RPC_data_n32, RPC_data_brv, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"CC_FrerGetSequenceRecoveryStatistics", CC_GetSequenceRecoveryStatistics_TargetOP, (API_Func_fp_t)ETH_FrerGetSequenceRecoveryStatistics, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_brv} },  // request provides 3 args
    { RPC_VAR, 1, {RPC_data_bv} },                 // FRER parameters returned in response, result code conveys p/f
    { RPC_NA,  2, {RPC_data_n32, RPC_data_brv} }   // to call API, pass in 3 args
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES FRAME_API descriptor set structure
RPC_API_setDescriptor_t g_ccFrerDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCFrerSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_frerServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_Frer_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_Frer_WhatDataArray,
    NULL  // end of list
  }
};
