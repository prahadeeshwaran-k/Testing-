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
#include "../h/ccSendList.h"
#include "../h_stock/ccSendListCommon.h"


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
const RPC_whatData_t CCSendListWhatDataArray[] = {

  { "CCSendListCreate", CC_SendListCreate_TargetOP, (API_Func_fp_t)ETH_SendListCreate, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "CCSublistCreate", CC_SublistCreate_TargetOP, (API_Func_fp_t)ETH_SublistCreate, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "CCRegisterFrame", CC_RegisterFrame_TargetOP, (API_Func_fp_t)ETH_RegisterFrame, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 4, 1, {RPC_data_n32} },
  { RPC_NA, 5, {RPC_data_n32, RPC_data_r32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "CCAddFrame", CC_AddFrameToSublist_TargetOP, (API_Func_fp_t)ETH_AddFrameToSublist, RPC_data_n32,
  { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },

  { "CCSendListStart", CC_SendListStart_TargetOP, (API_Func_fp_t)ETH_SendListStart, RPC_data_n32,
  { RPC_VAR, 2, {RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} }
  },

  { "CCSendListUpdateFrame", CC_UpdateRegisteredFrame_TargetOP, (API_Func_fp_t)ETH_UpdateRegisteredFrame, RPC_data_n32,
  { RPC_VAR, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },

  { "CCSendListStopFrame", CC_StopRegisteredFrame_TargetOP, (API_Func_fp_t)ETH_StopRegisteredFrame, RPC_data_n32,
  { RPC_VAR, 2, {RPC_data_n32, RPC_data_n32} },
  { 0, 0, {RPC_data_notUsed} },
  { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES FRAME_API descriptor set structure
RPC_API_setDescriptor_t g_ccSendListDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCSendListSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_SEND_LIST_SERVICE_CODE, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_SEND_LIST_TARGET_ID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CCSendListWhatDataArray,
    NULL  // end of list
  }
};
