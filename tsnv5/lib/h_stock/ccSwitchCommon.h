/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#ifndef CC_SWITCH_COMMON_H
#define CC_SWITCH_COMMON_H

#include <stdint.h>

#include "ccRpcDefines.h"
// API 1 header file, covers Manager #1
//   file declares API 1 specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// defines specific to this API Set
//   the service code:
#define CC_switchServiceCode   SMP_serviceSesSWITCH
// TODO: need to define a set of these in smp-stk header
// need one for each API Set
// See JIRA issue DET-160
//------------------------------------------------------------------------------
//   the API Set descriptor data
extern RPC_API_setDescriptor_t  g_ccSwitchDescData; // this is used at initialization time
// to register the side specific SMP callback
// on the server it also registers the API descriptor data
//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t CCSwitchSmpMsgCallback(ccID_t ccId,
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
#define CC_Switch_TargetID                            ((int32_t)0)

// set of Family OP codes
typedef enum {
  CCGetLinkState_TargetOP_1,
  CCGetMacAddress_TargetOP_1,
  CCSetMacAddress_TargetOP_1,
  CCGetPhyConfig_TargetOP_1,
  CCGetLinkPartnerAutoNegStatus_TargetOP_1,
  CCSetPhyConfig_TargetOP_1,
  CCGetStatistics_TargetOP_1,
  CCClearStatistics_TargetOP_1,
  CCGetPhyDelays_TargetOP_1,
  CCGetInterfaces_TargetOP_1,
  CCAddStaticTableEntry_TargetOP_1,
  CCRmStaticTableEntry_TargetOP_1,
  CCSetDynamicTblAgeOutPeriod_TargetOP_1,
  CCFlushDynamicTable_TargetOP_1,
  CCSystemReset_TargetOP_1,
  CCSetPhyState_TargetOP_1,
  CCGetPhyState_TargetOP_1,
  CCGetPortMediaInterface_TargetOP_1,
  CC_PortInitialize_TargetOP_1,
  CCReadPhyReg_TargetOP_1,
  CCWritePhyReg_TargetOP_1,
  CC_GetDynamicTableEntry_TargetOP_1,
  CCGetDynTblEntryUsage_TargetOP_1,
  CCGetLearnMode_TargetOP_1,
  CCGetFirmwareInfo_TargetOP_1,
  CCSetGpioDirection_TargetOP_1,
  CCSetGpioOut_TargetOP_1,
  CCGetGpioTimerConfig_TargetOP_1,
  CCSetGpioTimerConfig_TargetOP_1,
  CCAddStaticTableEntryEx_TargetOP_1,
  CCReadStaticTableEntry_TargetOP_1,
  CCRmStaticTableEntryByIndex_TargetOP_1,
  CCReadDynamicTable_TargetOP_1,
  CCFlushDynamicTableEx_TargetOP_1,
  CCSetExtendedLookupEntryPortMap_TargetOP_1,
  CCSetExtLookupRule_TargetOP_1,
  CCInstallExtLookupEntry_TargetOP_1,
  CCUninstallExtLookupEntry_TargetOP_1,
  CCRemoveExtLookupRule_TargetOP_1,
  CCGetMtuSize_TargetOP_1,
  CCSetMtuSize_TargetOP_1,
  CCSetStoreAndForwardMask_TargetOP_1,
  CCGetStoreAndForwardMask_TargetOP_1,
  CCSetRxPortMinFrameLength_TargetOP_1,
  CCGetUnicastMissReturn_TargetOP_1,
  CCSetUnicastMissReturn_TargetOP_1,
  CCGetMulticastMissReturn_TargetOP_1,
  CCSetMulticastMissReturn_TargetOP_1,
  CCSetPortTimer_TargetOP_1,
  CC_Set1588Timer_TargetOP_1,
  CCGetGpioDriveStrength_TargetOP_1,
  CCSetGpioDriveStrength_TargetOP_1,
  CCSetRxDelay_TargetOP_1,
  CCSetTxDelay_TargetOP_1,
  CCGetRxDelay_TargetOP_1,
  CCGetTxDelay_TargetOP_1,
  CCSetRxPortLookupMode_TargetOP_1,
  CCGetRxPortLookupMode_TargetOP_1,
  CCSetCutThroughMinByteCount_TargetOP_1,
  CCGetCutThroughMinByteCount_TargetOP_1,
  CC_ChkSecurityVersion_TargetOP_1,
  CC_UpdSecurityVersion_TargetOP_1,
  CCGetExtendedStatistics_TargetOP_1,
  CCClearExtendedStatistics_TargetOP_1,
  CCSetBufferUsageNotificationLimit_TargetOP_1,
} CC_switchTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CC_Switch_WhatDataArray[];

#endif   // __CC_SWITCH_COMMON_H__

