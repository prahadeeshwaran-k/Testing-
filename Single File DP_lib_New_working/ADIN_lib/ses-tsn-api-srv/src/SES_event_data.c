/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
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
#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_event.h"
#include "SES_event_common.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_SubscribeEvent NULL


#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES EVENT
const RPC_whatData_t SES_Event_WhatDataArray[] = {

 {"SES_SubscribeEvent", SES_SubscribeEvent_TargetOP_1, (API_Func_fp_t)ETH_SubscribeEvent, RPC_data_n32,
  {4 + 4 + sizeof(SES_eventCallback_tp), 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
 },

 {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES Event descriptor set structure
RPC_API_setDescriptor_t SES_event_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_Event_SmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_eventServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Event_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Event_WhatDataArray,
    NULL  // end of list
  }
};