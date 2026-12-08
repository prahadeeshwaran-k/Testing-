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
#include "SES_sendlist.h"
#include "SES_sendlist_common.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_SendListCreate NULL
#define ETH_SublistCreate NULL
#define ETH_RegisterFrame NULL
#define ETH_AddFrameToSublist NULL
#define ETH_SendListStart NULL
#define ETH_UpdateRegisteredFrame NULL
#define ETH_StopRegisteredFrame NULL


#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES FRAME_API
const RPC_whatData_t SES_SendList_WhatDataArray[] = {

  { "SES_SendListCreate", SES_SendListCreate_TargetOP, (API_Func_fp_t)ETH_SendListCreate, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "SES_SublistCreate", SES_SublistCreate_TargetOP, (API_Func_fp_t)ETH_SublistCreate, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "SES_RegisterFrame", SES_RegisterFrame_TargetOP, (API_Func_fp_t)ETH_RegisterFrame, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 4, 1, {RPC_data_n32} },
  { RPC_NA, 5, {RPC_data_n32, RPC_data_r32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "SES_AddFrame", SES_AddFrameToSublist_TargetOP, (API_Func_fp_t)ETH_AddFrameToSublist, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "SES_SendListStart", SES_SendListStart_TargetOP, (API_Func_fp_t)ETH_SendListStart, RPC_data_n32,
  { RPC_VAR, 2, {RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} }
  },

  { "SES_SendListUpdateFrame", SES_UpdateRegisteredFrame_TargetOP, (API_Func_fp_t)ETH_UpdateRegisteredFrame, RPC_data_n32,
  { RPC_VAR, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },

  { "SES_SendListStopFrame", SES_StopRegisteredFrame_TargetOP, (API_Func_fp_t)ETH_StopRegisteredFrame, RPC_data_n32,
  { RPC_VAR, 2, {RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES FRAME_API descriptor set structure
RPC_API_setDescriptor_t SES_sendList_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_SendList_SmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_sendListServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_SendList_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_SendList_WhatDataArray,
    NULL  // end of list
  }
};
