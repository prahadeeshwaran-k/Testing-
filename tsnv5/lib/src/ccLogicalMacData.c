/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

//   This file is used on the server and the client

#include <stddef.h>

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccLogicalMac.h"
#include "../h_stock/ccLogicalMacCommon.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_AddLogicalMac            NULL
#define ETH_DeleteLogicalMac         NULL
#define ETH_ConfigureLogicalMacFrame NULL
#define ETH_ApplyForwardMask         NULL
#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES LogicalMac
const RPC_whatData_t CC_LogicalMac_WhatDataArray[] = {

  {"CC_AddLogicalMac", CC_AddLogicalMac_TargetOP_1, (API_Func_fp_t)ETH_AddLogicalMac, RPC_data_n32,
    { RPC_VAR, 2,{ RPC_data_n32, RPC_data_bv } },
    { RPC_VAR, 1,{ RPC_data_bv } },// response returns 1 struct, size varies
    { RPC_NA, 3,{ RPC_data_n32, RPC_data_bv, RPC_data_rv } }
  },

  {"CC_DeleteLogicalMac", CC_DeleteLogicalMac_TargetOP_1, (API_Func_fp_t)ETH_DeleteLogicalMac, RPC_data_n32,
    {11, 3, {RPC_data_n32, RPC_data_n8, RPC_data_mac} },
    { 0, 0, {RPC_data_notUsed} },
    {RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_mac} }
  },

  { "CC_ConfigureLogicalMacFrame", CC_ConfigureLogicalMacFrame_TargetOP_1, (API_Func_fp_t)ETH_ConfigureLogicalMacFrame, RPC_data_n32,
    { 15, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n8} }
  },

  { "CC_ApplyForwardMask", CC_ApplyForwardMask_TargetOP_1, (API_Func_fp_t)ETH_ApplyForwardMask, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES LogicalMac descriptor set structure
RPC_API_setDescriptor_t g_ccLogicalMacDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCLogicalMacSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_logicalMacServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_LogicalMac_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_LogicalMac_WhatDataArray,
    NULL  // end of list
  }
};
