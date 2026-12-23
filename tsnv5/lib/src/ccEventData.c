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
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccEvent.h"
#include "../h_stock/ccEventCommon.h"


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
const RPC_whatData_t CC_Event_WhatDataArray[] = {

 {"CC_SubscribeEvent", CC_SubscribeEvent_TargetOP_1, (API_Func_fp_t)ETH_SubscribeEvent, RPC_data_n32,
  {4 + 4 + sizeof(CC_eventCallback_tp), 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
 },

 {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES Event descriptor set structure
RPC_API_setDescriptor_t g_ccEventDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCEventSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_eventServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_Event_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_Event_WhatDataArray,
    NULL  // end of list
  }
};
