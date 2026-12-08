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
#include "SES_port_api.h"
#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_stream.h"
#include "SES_stream_common.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_AddStream         NULL
#define ETH_RemoveStream      NULL
#define ETH_AddStreamBlock    NULL
#define ETH_RemoveStreamBlock NULL
#define ETH_ReadStreamBlock   NULL
#define ETH_ReadStreamSlt     NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_ses_interface.h"

#endif

// what data array data for SES STREAM
const RPC_whatData_t SES_Stream_WhatDataArray[] = {

  {"SES_AddStream", SES_AddStream_TargetOP_1, (API_Func_fp_t)ETH_AddStream, RPC_data_n32,
    {RPC_VAR, 4, {RPC_data_n32, RPC_data_bv, RPC_data_n8, RPC_data_n32} },
    {2, 1, {RPC_data_n16}},
    {RPC_NA, 5, {RPC_data_n32, RPC_data_bv, RPC_data_n8, RPC_data_n32, RPC_data_r16} }
  },

  {"SES_RemoveStream", SES_RemoveStream_TargetOP_1, (API_Func_fp_t)ETH_RemoveStream, RPC_data_n32,
    {4 + 2, 2, {RPC_data_n32, RPC_data_n16} },
    {0, 0, {RPC_data_notUsed} },
    {RPC_NA, 2, {RPC_data_n32, RPC_data_n16} }
  },

  {"SES_AddStreamBlock", SES_AddStreamBlock_TargetOP_1, (API_Func_fp_t)ETH_AddStreamBlock, RPC_data_n32,
    {4 + 6 + 2 + 1 + 1, 5, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n8, RPC_data_n8} },
    {1, 1, {RPC_data_n8} },
    {RPC_NA, 6, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_r8} }
  },

  {"SES_RemoveStreamBlock", SES_RemoveStreamBlock_TargetOP_1, (API_Func_fp_t)ETH_RemoveStreamBlock, RPC_data_n32,
    {4 + 1, 2, {RPC_data_n32, RPC_data_n8} },
    {0, 0, {RPC_data_notUsed} },
    {RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },

  {"SES_ReadStreamBlock", SES_ReadStreamBlock_TargetOP_1, (API_Func_fp_t)ETH_ReadStreamBlock, RPC_data_n32,
    {RPC_VAR, 3, {RPC_data_n32, RPC_data_n8, RPC_data_brv} },
    {RPC_VAR, 5, {RPC_data_n8, RPC_data_bv, RPC_data_n16, RPC_data_n16, RPC_data_n8} },
    {RPC_NA, 7, {RPC_data_n32, RPC_data_n8, RPC_data_r8, RPC_data_brv, RPC_data_r16, RPC_data_r16, RPC_data_r8} }
  },

  {"SES_ReadStreamSlt", SES_ReadStreamSlt_TargetOP_1, (API_Func_fp_t)ETH_ReadStreamSlt, RPC_data_n32,
    {4 + 2, 2, {RPC_data_n32, RPC_data_n16} },
    {4 + 1 + 4 + 4 + 4 + 4 + 4 + 4 + 4 + 4 + 4 + 4, 12, {RPC_data_n32, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    {RPC_NA, 14, {RPC_data_n32, RPC_data_n16, RPC_data_r32, RPC_data_r8, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32}}
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES STREAM descriptor set structure
RPC_API_setDescriptor_t SES_stream_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_Stream_SmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_streamServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Stream_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Stream_WhatDataArray,
    NULL  // end of list
  }
};
