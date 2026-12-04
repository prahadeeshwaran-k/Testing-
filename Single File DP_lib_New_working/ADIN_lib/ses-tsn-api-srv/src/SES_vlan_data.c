/*
*  Copyright (c) 2021 - 2025 Analog Devices, Inc. All Rights Reserved.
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
#include "SES_vlan_common.h"
#include "SES_vlan.h"

#ifndef SERVER_SIDE
  // On the client the RPC layer is not required to call the manager APIs so
  // we do not need to link the ses-proxy-srv to the manager libraries
  // instead we must provide a set of null pointers to allow the 'what data'
  // to be created:
  #define ETH_SetVlanRxPcpMap          NULL
  #define ETH_GetVlanRxPcpMap          NULL
  #define ETH_SetVlanSingleRxPcpMap    NULL
  #define ETH_DisableVlanRxPcpRemap    NULL
  #define ETH_EnableVlanRxPcpRemap     NULL
  #define ETH_GetVlanRxPcpRemapState   NULL
  #define ETH_SetVlanPortRemapState    NULL
  #define ETH_GetVlanPortRemapState    NULL
  #define ETH_GetVlanPortRemapFreeSlot NULL
  #define ETH_AddVlanPortRemapEntry    NULL
  #define ETH_GetVlanPortRemapEntry    NULL
  #define ETH_DeleteVlanPortRemapEntry NULL
  #define ETH_SetVlanMode              NULL
  #define ETH_GetVlanMode              NULL
  #define ETH_SetVlanPortMode          NULL
  #define ETH_GetVlanPortMode          NULL
  #define ETH_SetVlanPortModeAll       NULL
  #define ETH_TransitionVlanPortMode   NULL
  #define ETH_SetVlanPortType          NULL
  #define ETH_ResetVlanPort            NULL
  #define ETH_GetVlanPortType          NULL
  #define ETH_GetVlanForwardingList    NULL
  #define ETH_GetVlanTxFilterIndex     NULL
#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "ETH_ses_interface.h" // notional name -- replace with actual
#endif

// what data array data for SES VLAN
const RPC_whatData_t SES_Vlan_WhatDataArray[] = {
  { "SES_SetVlanRxPcpMap", SES_SetVlanRxPcpMap_TargetOP_1, (API_Func_fp_t)ETH_SetVlanRxPcpMap, RPC_data_n32,
    { 8 + (4 + (sizeof(uint8_t) * SES_VLAN_MAX_PCP_COUNT)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } }, // to call API, pass in 3 args

  { "SES_GetVlanRxPcpMap", SES_GetVlanRxPcpMap_TargetOP_1, (API_Func_fp_t)ETH_GetVlanRxPcpMap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32}},                                 // request provides 2 args
    { 4 + (sizeof(uint8_t) * SES_VLAN_MAX_PCP_COUNT), 1,  {RPC_data_bv}}, // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_rv} } },             // to call API, pass in 3 args

  { "SES_SetVlanSingleRxPcpMap", SES_SetVlanSingleRxPcpMap_TargetOP_1, (API_Func_fp_t)ETH_SetVlanSingleRxPcpMap, RPC_data_n32,
    { 10, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                           // empty response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8} } }, // to call API, pass in 4 args

  { "SES_DisableVlanRxPcpRemap", SES_DisableVlanRxPcpRemap_TargetOP_1, (API_Func_fp_t)ETH_DisableVlanRxPcpRemap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                 // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 2 args

  { "SES_EnableVlanRxPcpRemap", SES_EnableVlanRxPcpRemap_TargetOP_1, (API_Func_fp_t)ETH_EnableVlanRxPcpRemap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                 // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32}} }, // to call API, pass in 2 args

  { "SES_GetVlanRxPcpRemapState", SES_GetVlanRxPcpRemapState_TargetOP_1, (API_Func_fp_t)ETH_GetVlanRxPcpRemapState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8}},                                  // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args

  { "SES_SetVlanPortRemapState", SES_SetVlanPortRemapState_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortRemapState, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                              // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } }, // to call API, pass in 3 args

  { "SES_GetVlanPortRemapState", SES_GetVlanPortRemapState_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortRemapState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                  // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args

  { "SES_GetVlanPortRemapFreeSlot", SES_GetVlanPortRemapFreeSlot_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortRemapFreeSlot, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32}},                      // request provides 2 args
    { 2, 1, {RPC_data_n16} },                                   // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r16} } }, // to call API, pass in 3 args

  { "SES_AddVlanPortRemapEntry", SES_AddVlanPortRemapEntry_TargetOP_1, (API_Func_fp_t)ETH_AddVlanPortRemapEntry, RPC_data_n32,
    { RPC_VAR, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_brv} }, // request provides 5 args
    { 4 + sizeof(uint16_t), 1, {RPC_data_bv}},                                            // response contains 1 arg
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_brv} } }, // to call API, pass in 5 args

  { "SES_GetVlanPortRemapEntry", SES_GetVlanPortRemapEntry_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortRemapEntry, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },                                    // request provides 3 args
    { 4, 2, {RPC_data_n16, RPC_data_n16} },                                                // response contains 2 args
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_r16, RPC_data_r16} } }, // to call API, pass in 5 args

  { "SES_DeleteVlanPortRemapEntry", SES_DeleteVlanPortRemapEntry_TargetOP_1, (API_Func_fp_t)ETH_DeleteVlanPortRemapEntry, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },         // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} }  },  // to call API, pass in 3 args

  { "SES_SetVlanMode", SES_SetVlanMode_TargetOP_1, (API_Func_fp_t)ETH_SetVlanMode, RPC_data_n32,
    { 8, 3, {RPC_data_n32, RPC_data_n16, RPC_data_n16} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_n16} } }, // to call API, pass in 3 args

  { "SES_GetVlanMode", SES_GetVlanMode_TargetOP_1, (API_Func_fp_t)ETH_GetVlanMode, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },                      // request provides 2 args
    { 2, 1, {RPC_data_n16} },                                   // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_r16} } }, // to call API, pass in 3 args

  { "SES_SetVlanPortMode", SES_SetVlanPortMode_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortMode, RPC_data_n32,
    { 14, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                                               // empty response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} } }, // to call API, pass in 4 args

  { "SES_GetVlanPortMode", SES_GetVlanPortMode_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortMode, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },                      // request provides 3 args
    { 4, 1, {RPC_data_n32} },                                                // response contains 1 arg
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_r32}} }, // to call API, pass in 4 args

  { "SES_SetVlanPortModeAll", SES_SetVlanPortModeAll_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortModeAll, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32}} },  // to call API, pass in 3 args

  { "SES_TransitionVlanPortMode", SES_TransitionVlanPortMode_TargetOP_1, (API_Func_fp_t)ETH_TransitionVlanPortMode, RPC_data_n32,
    { 14, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} },        // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                               // empty response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} } },  // to call API, pass in 4 args

  { "SES_SetVlanPortType", SES_SetVlanPortType_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortType, RPC_data_n32,
    { 16, 6, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n32} },       // request provides 6 args
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response
    { RPC_NA, 6, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n32}} }, // to call API, pass in 6 args

  { "SES_ResetVlanPort", SES_ResetVlanPort_TargetOP_1, (API_Func_fp_t)ETH_ResetVlanPort, RPC_data_n32,
    { 8, 2,{ RPC_data_n32, RPC_data_n32 } },        // request provides 2 args
    { 0, 0,{ RPC_data_notUsed } },                  // empty response
    { RPC_NA, 2,{ RPC_data_n32, RPC_data_n32 } } }, // to call API, pass in 2 args

  { "SES_GetVlanPortType", SES_GetVlanPortType_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortType, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },       // request provides 2 args
    { sizeof(SES_vlanPortType_t), 1, {RPC_data_n32} }, // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 3 args

  { "SES_GetVlanForwardingList", SES_GetVlanForwardingList_TargetOP_1, (API_Func_fp_t)ETH_GetVlanForwardingList, RPC_data_n32,
    { 8, 2, { RPC_data_n32, RPC_data_n32 } },       // request provides 2 args
    { RPC_VAR, 2, { RPC_data_bv, RPC_data_n16 } }, // response contains 2 arg
    { RPC_NA, 4, { RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_r16 } } }, // to call API, pass in 4 args

  { "SES_GetVlanTxFilterIndex", SES_GetVlanTxFilterIndex_TargetOP_1, (API_Func_fp_t)ETH_GetVlanTxFilterIndex, RPC_data_n32,
    { 4, 1, {RPC_data_n32} }, // request provides 1 args
    { 6, 3, {RPC_data_n16, RPC_data_n16, RPC_data_n16} }, // response contains 3 arg
    { RPC_NA, 4, {RPC_data_n32, RPC_data_r16, RPC_data_r16, RPC_data_r16} } }, // to call API, pass in 4 args

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES VLAN descriptor set structure
RPC_API_setDescriptor_t SES_vlan_descData_g = {
  1,    // majorVersion
  0,    // minorVersion

  SES_Vlan_SmpMsgCallback,             // call back function pointer
  (SMP_service_t)SES_vlanServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Vlan_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Vlan_WhatDataArray,
    NULL  // end of list
  }
};
