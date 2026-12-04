/*
*  Copyright (c) 2021 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __SES_VLAN_COMMON_H__
#define __SES_VLAN_COMMON_H__

#include <stdint.h>

#include "RPC_defines.h"
// API 1 header file, covers Manager #1
//   file declares API 1 specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// Defines service code specific to this API Set
#define SES_vlanServiceCode   SMP_serviceSesVlan

#define SES_VLAN_MAX_PCP_COUNT (8)

//------------------------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_vlan_descData_g;

//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_Vlan_SmpMsgCallback(sesID_t sesId,
                                uint8_t function,
                                uint16_t size,
                                void *data_p);
// Note regarding SMP callback function implementation:
//   on each side (client/server) there is only one functional SMP callback
//   per API Set (SMP service code) but there will be two different
//   implementations, (both will be contained within the ses-proxy-srv)
//   each will have the same name but will serve different purposes.
//   The server's will receive request messages and will call the proxied
//   API function, the client's will receive the response message generated
//   after the API call has been completed. The functions will share this
//   prototype. This way the side specific function pointer can be placed
//   into the API descriptor's initialization data structure at compile time.

/////////////////////////////////////////////
// defines specific to the individual functions within this API Set
#define SES_Vlan_TargetID                            ((int32_t)0)

// set of Family OP codes
enum {
  SES_SetVlanRxPcpMap_TargetOP_1,
  SES_GetVlanRxPcpMap_TargetOP_1,
  SES_SetVlanSingleRxPcpMap_TargetOP_1,
  SES_DisableVlanRxPcpRemap_TargetOP_1,
  SES_EnableVlanRxPcpRemap_TargetOP_1,
  SES_GetVlanRxPcpRemapState_TargetOP_1,
  SES_SetVlanPortRemapState_TargetOP_1,
  SES_GetVlanPortRemapState_TargetOP_1,
  SES_GetVlanPortRemapFreeSlot_TargetOP_1,
  SES_AddVlanPortRemapEntry_TargetOP_1,
  SES_GetVlanPortRemapEntry_TargetOP_1,
  SES_DeleteVlanPortRemapEntry_TargetOP_1,
  SES_SetVlanMode_TargetOP_1,
  SES_GetVlanMode_TargetOP_1,
  SES_SetVlanPortMode_TargetOP_1,
  SES_GetVlanPortMode_TargetOP_1,
  SES_SetVlanPortModeAll_TargetOP_1,
  SES_TransitionVlanPortMode_TargetOP_1,
  SES_SetVlanPortType_TargetOP_1,
  SES_ResetVlanPort_TargetOP_1,
  SES_GetVlanPortType_TargetOP_1,
  SES_GetVlanForwardingList_TargetOP_1,
  SES_GetVlanTxFilterIndex_TargetOP_1
};

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Vlan_WhatDataArray[];

#endif   // __SES_VLAN_COMMON_H__

