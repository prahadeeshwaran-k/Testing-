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

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccFrameApi.h"
#include "../h_stock/ccFrameApiCommon.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_XmitFrameWrapper NULL
#define ETH_RxSesFramesByMac NULL
#define ETH_RxSesFramesByEtypeWrapper NULL
#define ETH_RxSesFramesByEtypeOnly NULL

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
                                             ETH_rxCallback_tp callback_p)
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
                                callback_p);
}

#endif

// what data array data for SES FRAME_API
const RPC_whatData_t CC_FrameApi_WhatDataArray[] = {

 {"CC_XmitFrameWrapper", CC_XmitFrame_TargetOP_1, (API_Func_fp_t)ETH_XmitFrameWrapper, RPC_data_n32,
  {RPC_VAR, 3, {RPC_data_n32, RPC_data_bv, RPC_data_bv} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 3, {RPC_data_n32, RPC_data_bv, RPC_data_bv} }
 },

 {"CC_RxSesFramesByMac", CC_RxSesFramesByMac_TargetOP_1, (API_Func_fp_t)ETH_RxSesFramesByMac, RPC_data_n32,
  {4 + RPC_MAC_LENGTH + 4 + sizeof(CC_rxCallback_tp), 4, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n32, RPC_data_n32} }
 },

 {"CC_RxSesFramesByEtypeWrapper", CC_RxSesFramesByEtype_TargetOP_1, (API_Func_fp_t)ETH_RxSesFramesByEtypeWrapper, RPC_data_n32,
  {RPC_VAR, 7, {RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_bv, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 7, {RPC_data_n32, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_bv, RPC_data_n32, RPC_data_n32} }
 },

 {"CC_RxSesFramesByEtypeOnly", CC_RxSesFramesByEtypeOnly_TargetOP_1, (API_Func_fp_t)ETH_RxSesFramesByEtypeOnly, RPC_data_n32,
  {10 + sizeof(CC_rxCallback_tp), 4, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32} },
  {0, 0, {RPC_data_notUsed} },
  {RPC_NA, 4, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_n32} }
 },

 {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES FRAME_API descriptor set structure
RPC_API_setDescriptor_t g_ccFrameApiDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCFrameApiSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_frameApiServiceCode, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_FrameApi_TargetID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_FrameApi_WhatDataArray,
    NULL  // end of list
  }
};
