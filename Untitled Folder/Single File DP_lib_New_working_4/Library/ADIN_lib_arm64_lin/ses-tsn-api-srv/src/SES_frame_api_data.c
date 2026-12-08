/*
 * Copyright (c) 2022 - 2025 Analog Devices, Inc. All Rights Reserved.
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
#include "SES_frame_api.h"
#include "SES_frame_api_common.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_XmitFrameWrapper NULL
#define ETH_RxSesFramesByMac NULL
#define ETH_RxSesFramesByEtypeWrapper NULL
#define ETH_RxSesFramesByEtypeOnly NULL
#define ETH_SetCollectorQueuePriority NULL
#define ETH_GetCollectorQueuePriority NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "ETH_interface.h"
#include "ETH_ses_interface.h"

static int32_t ETH_XmitFrameWrapper(int32_t interfaceHandle,
                                    ETH_frameData_t *xmitData_p,
                                    uint8_t *frameData_p)
{
  xmitData_p->data_p = frameData_p;
  return ETH_XmitFrame(interfaceHandle, xmitData_p);
}

static int32_t ETH_RxSesFramesByEtypeWrapper(int32_t interfaceHandle,
                                             uint16_t ethertype,
                                             uint16_t ethertypeMask,
                                             uint8_t matchCount,
                                             ETH_matchData_t *matchData_p,
                                             uint32_t attributeRequest,
                                             ETH_rxCallback_tp callback_p,
                                             void *cbParam_p)
{
  int i;
  uint8_t *data_p = (uint8_t *)matchData_p;

  data_p += sizeof(ETH_matchData_t) * matchCount;

  for (i = 0; i < matchCount; i++) {
    matchData_p[i].data_p = data_p; data_p += matchData_p[i].length;
    matchData_p[i].mask_p = data_p; data_p += matchData_p[i].length;
  }

  return ETH_RxSesFramesByEtype(interfaceHandle,
                                ethertype,
                                ethertypeMask,
                                matchCount,
                                matchData_p,
                                attributeRequest,
                                callback_p,
                                cbParam_p);
}

#endif

// what data array data for SES FRAME_API
const RPC_whatData_t SES_FrameApi_WhatDataArray[] = {

 {"SES_XmitFrame", SES_XmitFrame_TargetOP_1, (API_Func_fp_t)ETH_XmitFrameWrapper, RPC_data_n32,
  {RPC_VAR, 3, {RPC_data_n32, RPC_data_bv, RPC_data_bv} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 3, {RPC_data_n32, RPC_data_bv, RPC_data_bv} }
 },

 {"SES_RxSesFramesByMac", SES_RxSesFramesByMac_TargetOP_1, (API_Func_fp_t)ETH_RxSesFramesByMac, RPC_data_n32,
  {4 + RPC_MAC_LENGTH + 4 + sizeof(SES_rxCallback_tp) + sizeof(void *), 5, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 5, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
 },

 {"SES_RxSesFramesByEtype", SES_RxSesFramesByEtype_TargetOP_1, (API_Func_fp_t)ETH_RxSesFramesByEtypeWrapper, RPC_data_n32,
  {RPC_VAR, 8, {RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_bv, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 8, {RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_bv, RPC_data_n32, RPC_data_n32, RPC_data_n32} }
 },

 {"SES_RxSesFramesByEtypeOnly", SES_RxSesFramesByEtypeOnly_TargetOP_1, (API_Func_fp_t)ETH_RxSesFramesByEtypeOnly, RPC_data_n32,
  {10 + sizeof(SES_rxCallback_tp), 4, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 4, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32} }
 },

 {"SES_TxTimestampCallback", SES_TxTimestampCallback_TargetOp, 0, RPC_data_notUsed,
  {0},
  {0},
  {0}},

 {"SES_RxTimestampCallback", SES_RxTimestampCallback_TargetOp, 0, RPC_data_notUsed,
  {0},
  {0},
  {0}},

 {"SES_SetCollectorQueuePriority", SES_SetCollectorQueuePriority_TargetOp, (API_Func_fp_t)ETH_SetCollectorQueuePriority, RPC_data_n32,
  {5, 2, {RPC_data_n32, RPC_data_n8} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
 },

 {"SES_GetCollectorQueuePriority", SES_GetCollectorQueuePriority_TargetOp, (API_Func_fp_t)ETH_GetCollectorQueuePriority, RPC_data_n32,
  {4, 1, {RPC_data_n32} },
  {1, 1, {RPC_data_n8} },
  {RPC_NA, 2, {RPC_data_n32, RPC_data_r8} }
 },

 {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES FRAME_API descriptor set structure
RPC_API_setDescriptor_t SES_frame_api_descData_g = {
  1,    //majorVersion
  0,    //minorVersion

  SES_FrameApiSmpMsgCallback,      //call back function pointer
  (SMP_service_t)SES_frameApiServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_FrameApi_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_FrameApi_WhatDataArray,
    NULL  // end of list
  }
};
