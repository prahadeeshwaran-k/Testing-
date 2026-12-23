/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#ifndef CC_VLAN_COMMON_H
#define CC_VLAN_COMMON_H

#include <stdint.h>

#include "ccRpcDefines.h"
// API 1 header file, covers Manager #1
//   file declares API 1 specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// Defines service code specific to this API Set
#define CC_vlanServiceCode   SMP_serviceSesVlan

#define CC_VLAN_MAX_PCP_COUNT (8)

//------------------------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  g_ccVlanDescData;

//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t CCVlanSmpMsgCallback(ccID_t ccId,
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
#define CC_Vlan_TargetID                            ((int32_t)0)

// set of Family OP codes
enum {
  CC_SetVlanRxPcpMap_TargetOP_1,
  CC_GetVlanRxPcpMap_TargetOP_1,
  CC_SetVlanSingleRxPcpMap_TargetOP_1,
  CC_DisableVlanRxPcpRemap_TargetOP_1,
  CC_EnableVlanRxPcpRemap_TargetOP_1,
  CC_GetVlanRxPcpRemapState_TargetOP_1,
  CC_SetVlanPortRemapState_TargetOP_1,
  CC_GetVlanPortRemapState_TargetOP_1,
  CC_GetVlanPortRemapFreeSlot_TargetOP_1,
  CC_AddVlanPortRemapEntry_TargetOP_1,
  CC_GetVlanPortRemapEntry_TargetOP_1,
  CC_DeleteVlanPortRemapEntry_TargetOP_1,
  CC_SetVlanMode_TargetOP_1,
  CC_GetVlanMode_TargetOP_1,
  CC_SetVlanPortMode_TargetOP_1,
  CC_GetVlanPortMode_TargetOP_1,
  CC_SetVlanPortModeAll_TargetOP_1,
  CC_TransitionVlanPortMode_TargetOP_1,
  CC_SetVlanPortType_TargetOP_1,
  CC_ResetVlanPort_TargetOP_1,
  CC_GetVlanPortType_TargetOP_1,
  CC_GetVlanForwardingList_TargetOP_1,
  CC_GetVlanTxFilterIndex_TargetOP_1
};

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CC_Vlan_WhatDataArray[];

#endif   // __CC_VLAN_COMMON_H__

