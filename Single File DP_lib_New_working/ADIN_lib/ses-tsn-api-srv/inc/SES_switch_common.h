/*
*  Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __SES_SWITCH_COMMON_H__
#define __SES_SWITCH_COMMON_H__

#include <stdint.h>

#include "RPC_defines.h"
// API 1 header file, covers Manager #1
//   file declares API 1 specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// defines specific to this API Set
//   the service code:
#define SES_switchServiceCode   SMP_serviceSesSWITCH
// TODO: need to define a set of these in smp-stk header
// need one for each API Set
// See JIRA issue DET-160
//------------------------------------------------------------------------------
//   the API Set descriptor data
extern RPC_API_setDescriptor_t  SES_switch_descData_g; // this is used at initialization time
// to register the side specific SMP callback
// on the server it also registers the API descriptor data
//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_Switch_SmpMsgCallback(sesID_t sesId,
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
#define SES_Switch_TargetID                            ((int32_t)0)

// set of Family OP codes
typedef enum {
  SES_GetLinkState_TargetOP_1,
  SES_GetMacAddress_TargetOP_1,
  SES_SetMacAddress_TargetOP_1,
  SES_GetPhyConfig_TargetOP_1,
  SES_GetLinkPartnerAutoNegStatus_TargetOP_1,
  SES_SetPhyConfig_TargetOP_1,
  SES_GetStatistics_TargetOP_1,
  SES_ClearStatistics_TargetOP_1,
  SES_GetPhyDelays_TargetOP_1,
  SES_GetInterfaces_TargetOP_1,
  SES_AddStaticTableEntry_TargetOP_1,
  SES_RmStaticTableEntry_TargetOP_1,
  SES_SetDynamicTblAgeOutPeriod_TargetOP_1,
  SES_FlushDynamicTable_TargetOP_1,
  SES_SystemReset_TargetOP_1,
  SES_SetPhyState_TargetOP_1,
  SES_GetPhyState_TargetOP_1,
  SES_GetPortMediaInterface_TargetOP_1,
  SES_PortInitialize_TargetOP_1,
  SES_ReadPhyReg_TargetOP_1,
  SES_WritePhyReg_TargetOP_1,
  SES_GetDynamicTableEntry_TargetOP_1,
  SES_GetDynTblEntryUsage_TargetOP_1,
  SES_GetLearnMode_TargetOP_1,
  SES_GetFirmwareInfo_TargetOP_1,
  SES_SetGpioDirection_TargetOP_1,
  SES_SetGpioOut_TargetOP_1,
  SES_GetGpioTimerConfig_TargetOP_1,
  SES_SetGpioTimerConfig_TargetOP_1,
  SES_AddStaticTableEntryEx_TargetOP_1,
  SES_ReadStaticTableEntry_TargetOP_1,
  SES_RmStaticTableEntryByIndex_TargetOP_1,
  SES_ReadDynamicTable_TargetOP_1,
  SES_FlushDynamicTableEx_TargetOP_1,
  SES_SetExtendedLookupEntryPortMap_TargetOP_1,
  SES_GetExtendedLookupEntryPortMap_TargetOP_1,
  SES_SetExtLookupRule_TargetOP_1,
  SES_InstallExtLookupEntry_TargetOP_1,
  SES_UninstallExtLookupEntry_TargetOP_1,
  SES_RemoveExtLookupRule_TargetOP_1,
  SES_GetMtuSize_TargetOP_1,
  SES_SetMtuSize_TargetOP_1,
  SES_SetStoreAndForwardMask_TargetOP_1,
  SES_GetStoreAndForwardMask_TargetOP_1,
  SES_SetRxPortMinFrameLength_TargetOP_1,
  SES_GetUnicastMissReturn_TargetOP_1,
  SES_SetUnicastMissReturn_TargetOP_1,
  SES_GetMulticastMissReturn_TargetOP_1,
  SES_SetMulticastMissReturn_TargetOP_1,
  SES_SetPortTimer_TargetOP_1,
  SES_Set1588Timer_TargetOP_1,
  SES_GetGpioDriveStrength_TargetOP_1,
  SES_SetGpioDriveStrength_TargetOP_1,
  SES_SetRxDelay_TargetOP_1,
  SES_SetTxDelay_TargetOP_1,
  SES_GetRxDelay_TargetOP_1,
  SES_GetTxDelay_TargetOP_1,
  SES_SetRxPortLookupMode_TargetOP_1,
  SES_GetRxPortLookupMode_TargetOP_1,
  SES_SetCutThroughMinByteCount_TargetOP_1,
  SES_GetCutThroughMinByteCount_TargetOP_1,
  SES_ChkSecurityVersion_TargetOP_1,
  SES_UpdSecurityVersion_TargetOP_1,
  SES_GetExtendedStatistics_TargetOP_1,
  SES_ClearExtendedStatistics_TargetOP_1,
  SES_SetBufferUsageNotificationLimit_TargetOP_1,
  SES_MdioSetClockSpeed_TargetOP_1,
  SES_GetSoftwareInterfaceStatistics_TargetOP_1,
} SES_switchTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Switch_WhatDataArray[];

#endif   // __SES_SWITCH_COMMON_H__

