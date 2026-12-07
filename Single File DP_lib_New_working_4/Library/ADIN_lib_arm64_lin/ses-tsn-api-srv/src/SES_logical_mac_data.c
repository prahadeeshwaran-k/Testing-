/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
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
#include "SES_logical_mac.h"
#include "SES_logical_mac_common.h"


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
const RPC_whatData_t SES_LogicalMac_WhatDataArray[] = {

  {"SES_AddLogicalMac", SES_AddLogicalMac_TargetOP_1, (API_Func_fp_t)ETH_AddLogicalMac, RPC_data_n32,
    { RPC_VAR, 2,{ RPC_data_n32, RPC_data_bv } },
    { RPC_VAR, 1,{ RPC_data_bv } },// response returns 1 struct, size varies
    { RPC_NA, 3,{ RPC_data_n32, RPC_data_bv, RPC_data_rv } }
  },

  {"SES_DeleteLogicalMac", SES_DeleteLogicalMac_TargetOP_1, (API_Func_fp_t)ETH_DeleteLogicalMac, RPC_data_n32,
    {11, 3, {RPC_data_n32, RPC_data_n8, RPC_data_mac} },
    { 0, 0, {RPC_data_notUsed} },
    {RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_mac} }
  },

  { "SES_ConfigureLogicalMacFrame", SES_ConfigureLogicalMacFrame_TargetOP_1, (API_Func_fp_t)ETH_ConfigureLogicalMacFrame, RPC_data_n32,
    { 15, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n8} }
  },

  { "SES_ApplyForwardMask", SES_ApplyForwardMask_TargetOP_1, (API_Func_fp_t)ETH_ApplyForwardMask, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES LogicalMac descriptor set structure
RPC_API_setDescriptor_t SES_logicalMac_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_LogicalMac_SmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_logicalMacServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_LogicalMac_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_LogicalMac_WhatDataArray,
    NULL  // end of list
  }
};
