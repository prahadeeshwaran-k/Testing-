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
#include <time.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccVlanCommon.h"
#include "../h/ccVlan.h"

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
const RPC_whatData_t CC_Vlan_WhatDataArray[] = {
  { "CC_SetVlanRxPcpMap", CC_SetVlanRxPcpMap_TargetOP_1, (API_Func_fp_t)ETH_SetVlanRxPcpMap, RPC_data_n32,
    { 8 + (4 + (sizeof(uint8_t) * CC_VLAN_MAX_PCP_COUNT)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } }, // to call API, pass in 3 args

  { "CC_GetVlanRxPcpMap", CC_GetVlanRxPcpMap_TargetOP_1, (API_Func_fp_t)ETH_GetVlanRxPcpMap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32}},                                 // request provides 2 args
    { 4 + (sizeof(uint8_t) * CC_VLAN_MAX_PCP_COUNT), 1,  {RPC_data_bv}}, // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_rv} } },             // to call API, pass in 3 args

  { "CC_SetVlanSingleRxPcpMap", CC_SetVlanSingleRxPcpMap_TargetOP_1, (API_Func_fp_t)ETH_SetVlanSingleRxPcpMap, RPC_data_n32,
    { 10, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                           // empty response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8} } }, // to call API, pass in 4 args

  { "CC_DisableVlanRxPcpRemap", CC_DisableVlanRxPcpRemap_TargetOP_1, (API_Func_fp_t)ETH_DisableVlanRxPcpRemap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                 // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 2 args

  { "CC_EnableVlanRxPcpRemap", CC_EnableVlanRxPcpRemap_TargetOP_1, (API_Func_fp_t)ETH_EnableVlanRxPcpRemap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },        // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                 // empty response
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32}} }, // to call API, pass in 2 args

  { "CC_GetVlanRxPcpRemapState", CC_GetVlanRxPcpRemapState_TargetOP_1, (API_Func_fp_t)ETH_GetVlanRxPcpRemapState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8}},                                  // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args

  { "CC_SetVlanPortRemapState", CC_SetVlanPortRemapState_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortRemapState, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                              // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } }, // to call API, pass in 3 args

  { "CC_GetVlanPortRemapState", CC_GetVlanPortRemapState_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortRemapState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                  // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args

  { "CC_GetVlanPortRemapFreeSlot", CC_GetVlanPortRemapFreeSlot_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortRemapFreeSlot, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32}},                      // request provides 2 args
    { 2, 1, {RPC_data_n16} },                                   // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r16} } }, // to call API, pass in 3 args

  { "CC_AddVlanPortRemapEntry", CC_AddVlanPortRemapEntry_TargetOP_1, (API_Func_fp_t)ETH_AddVlanPortRemapEntry, RPC_data_n32,
    { 12 + (4 + sizeof(uint16_t)), 5, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_brv} }, // request provides 5 args
    { 4 + sizeof(uint16_t), 1, {RPC_data_bv}},                                            // response contains 1 arg
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_brv} } }, // to call API, pass in 5 args

  { "CC_GetVlanPortRemapEntry", CC_GetVlanPortRemapEntry_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortRemapEntry, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },                                    // request provides 3 args
    { 4, 2, {RPC_data_n16, RPC_data_n16} },                                                // response contains 2 args
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_r16, RPC_data_r16} } }, // to call API, pass in 5 args

  { "CC_DeleteVlanPortRemapEntry", CC_DeleteVlanPortRemapEntry_TargetOP_1, (API_Func_fp_t)ETH_DeleteVlanPortRemapEntry, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },         // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} }  },  // to call API, pass in 3 args

  { "CC_SetVlanMode", CC_SetVlanMode_TargetOP_1, (API_Func_fp_t)ETH_SetVlanMode, RPC_data_n32,
    { 8, 3, {RPC_data_n32, RPC_data_n16, RPC_data_n16} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_n16} } }, // to call API, pass in 3 args

  { "CC_GetVlanMode", CC_GetVlanMode_TargetOP_1, (API_Func_fp_t)ETH_GetVlanMode, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },                      // request provides 2 args
    { 2, 1, {RPC_data_n16} },                                   // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_r16} } }, // to call API, pass in 3 args

  { "CC_SetVlanPortMode", CC_SetVlanPortMode_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortMode, RPC_data_n32,
    { 14, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                                               // empty response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} } }, // to call API, pass in 4 args

  { "CC_GetVlanPortMode", CC_GetVlanPortMode_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortMode, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },                      // request provides 3 args
    { 4, 1, {RPC_data_n32} },                                                // response contains 1 arg
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_r32}} }, // to call API, pass in 4 args

  { "CC_SetVlanPortModeAll", CC_SetVlanPortModeAll_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortModeAll, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32}} },  // to call API, pass in 3 args

  { "CC_TransitionVlanPortMode", CC_TransitionVlanPortMode_TargetOP_1, (API_Func_fp_t)ETH_TransitionVlanPortMode, RPC_data_n32,
    { 14, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} },        // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                               // empty response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n32} } },  // to call API, pass in 4 args

  { "CC_SetVlanPortType", CC_SetVlanPortType_TargetOP_1, (API_Func_fp_t)ETH_SetVlanPortType, RPC_data_n32,
    { 16, 6, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n32} },       // request provides 6 args
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response
    { RPC_NA, 6, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n32}} }, // to call API, pass in 6 args

  { "CC_ResetVlanPort", CC_ResetVlanPort_TargetOP_1, (API_Func_fp_t)ETH_ResetVlanPort, RPC_data_n32,
    { 8, 2,{ RPC_data_n32, RPC_data_n32 } },        // request provides 2 args
    { 0, 0,{ RPC_data_notUsed } },                  // empty response
    { RPC_NA, 2,{ RPC_data_n32, RPC_data_n32 } } }, // to call API, pass in 2 args

  { "CC_GetVlanPortType", CC_GetVlanPortType_TargetOP_1, (API_Func_fp_t)ETH_GetVlanPortType, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },       // request provides 2 args
    { sizeof(CC_vlanPortType_t), 1, {RPC_data_n32} }, // response contains 1 arg
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 3 args

  { "CC_GetVlanForwardingList", CC_GetVlanForwardingList_TargetOP_1, (API_Func_fp_t)ETH_GetVlanForwardingList, RPC_data_n32,
    { 8, 2, { RPC_data_n32, RPC_data_n32 } },       // request provides 2 args
    { RPC_VAR, 2, { RPC_data_bv, RPC_data_n16 } }, // response contains 2 arg
    { RPC_NA, 4, { RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_r16 } } }, // to call API, pass in 4 args

  { "CC_GetVlanTxFilterIndex", CC_GetVlanTxFilterIndex_TargetOP_1, (API_Func_fp_t)ETH_GetVlanTxFilterIndex, RPC_data_n32,
    { 4, 1, {RPC_data_n32} }, // request provides 1 args
    { 6, 3, {RPC_data_n16, RPC_data_n16, RPC_data_n16} }, // response contains 3 arg
    { RPC_NA, 4, {RPC_data_n32, RPC_data_r16, RPC_data_r16, RPC_data_r16} } }, // to call API, pass in 4 args

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES VLAN descriptor set structure
RPC_API_setDescriptor_t g_ccVlanDescData = {
  1,    // majorVersion
  0,    // minorVersion

  CCVlanSmpMsgCallback,             // call back function pointer
  (SMP_service_t)CC_vlanServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_Vlan_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_Vlan_WhatDataArray,
    NULL  // end of list
  }
};
