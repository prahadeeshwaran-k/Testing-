/*
 * Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
 */

// API Set descriptor data file for Manager #1 (API 1)
// This file is used on the server and the client

#include <stddef.h>

#include "RPC_data_types.h"
#include "RPC_defines.h"

#include "SES_igmp_common.h"

#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:
#define IGMP_MGR_Enable                      NULL
#define IGMP_MGR_Disable                     NULL
#define IGMP_MGR_SetGroupTimeout             NULL
#define IGMP_MGR_SetRouterTimeout            NULL
#define IGMP_MGR_GetStatus                   NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "IGMP_MGR_interface.h"

#endif

// what data array data for SES IGMP
const RPC_whatData_t SES_Igmp_WhatDataArray[] = {
  {"SES_IgmpEnable", SES_Enable_TargetOP_1, (API_Func_fp_t)IGMP_MGR_Enable, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },      // request provides 0 arguments
    { 0, 0, {RPC_data_notUsed} },      // empty response
    { RPC_NA, 0, {RPC_data_notUsed} }  // api call
  },

  {"SES_IgmpDisable", SES_Disable_TargetOP_1, (API_Func_fp_t)IGMP_MGR_Disable, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },      // request provides 0 arguments
    { 0, 0, {RPC_data_notUsed} },      // empty response
    { RPC_NA, 0, {RPC_data_notUsed} }  // api call
  },

  {"SES_IgmpSetGroupTimeout", SES_GroupTimeout_TargetOP_1, (API_Func_fp_t)IGMP_MGR_SetGroupTimeout, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 argument
    { 0, 0, {RPC_data_notUsed} },   // empty response
    { RPC_NA, 1, {RPC_data_n32} }   // api call
  },

  {"SES_IgmpSetRouterTimeout", SES_RouterTimeout_TargetOP_1, (API_Func_fp_t)IGMP_MGR_SetRouterTimeout, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },       // request provides 1 argument
    { 0, 0, {RPC_data_notUsed} },   // empty response
    { RPC_NA, 1, {RPC_data_n32} }   // api call
  },
 
  {"SES_IgmpGetStatus", SES_GetStatus_TargetOP_1, (API_Func_fp_t)IGMP_MGR_GetStatus, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_brv} }, 
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_brv} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}},// null string terminates the list
};

// SES IGMP descriptor set structure
RPC_API_setDescriptor_t SES_igmp_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_Igmp_SmpMsgCallback,              //call back function pointer
  (SMP_service_t)SES_igmpServiceCode,   //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Igmp_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Igmp_WhatDataArray,
    NULL  // end of list
  }
};
