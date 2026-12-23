/*
 *  Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc.
 *  and its licensors.
 *
 */

// API Set descriptor data file for Manager #1 (API 1)
//
//   This file is used on the server and the client

#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "SES_switch.h"
#include "SES_switch_common.h"

#ifndef SERVER_SIDE
  // On the client the RPC layer is not required to call the manager APIs so
  // we do not need to link the ses-proxy-srv to the manager libraries
  // instead we must provide a set of null pointers to allow the 'what data'
  // to be created:
  #define ETH_Init                          NULL
  #define ETH_HwInit                        NULL
  #define ETH_Start                         NULL
  #define ETH_GetLinkState                  NULL
  #define ETH_GetMacAddress                 NULL
  #define ETH_SetMacAddress                 NULL
  #define ETH_GetPhyConfig                  NULL
  #define ETH_GetLinkPartnerAutoNegStatus   NULL
  #define ETH_SetPhyConfig                  NULL
  #define ETH_GetFirmwareInfo               NULL
  #define ETH_GetStatistics                 NULL
  #define ETH_ClearStatistics               NULL
  #define ETH_GetPhyDelays                  NULL
  #define ETH_GetInterfaces                 NULL
  #define ETH_AddStaticTableEntry           NULL
  #define ETH_RmStaticTableEntry            NULL
  #define ETH_SetDynamicTableAgePeriod      NULL
  #define ETH_FlushDynamicTable             NULL
  #define ETH_SystemReset                   NULL
  #define ETH_SetPhyState                   NULL
  #define ETH_GetPhyState                   NULL
  #define ETH_GetPortMediaInterface         NULL
  #define ETH_InitializePorts               NULL
  #define ETH_ReadPhyReg                    NULL
  #define ETH_WritePhyReg                   NULL
  #define ETH_MdioSetClockSpeed             NULL
  #define ETH_GetDynamicTableAgePeriod      NULL
  #define ETH_GetDynTblEntryUsage           NULL
  #define ETH_GetLearnMode                  NULL
  #define ETH_SetGpioDirection              NULL
  #define ETH_SetGpioOut                    NULL
  #define ETH_GetGpioTimerConfig            NULL
  #define ETH_SetGpioTimerConfig            NULL
  #define ETH_AddStaticTableEntryEx         NULL
  #define ETH_ReadStaticTableEntry          NULL
  #define ETH_RmStaticTableEntryByIndex     NULL
  #define ETH_ReadDynamicTable              NULL
  #define ETH_FlushDynamicTableEx           NULL
  #define ETH_SetExtendedLookupEntryPortMap NULL
  #define ETH_GetExtendedLookupEntryPortMap NULL
  #define ETH_SetExtLookupRule              NULL
  #define ETH_InstallExtLookupEntry         NULL
  #define ETH_RemoveExtLookupRule           NULL
  #define ETH_UninstallExtLookupEntry       NULL
  #define ETH_GetMtuSize                    NULL
  #define ETH_SetMtuSize                    NULL
  #define ETH_SetStoreAndForwardMask        NULL
  #define ETH_GetStoreAndForwardMask        NULL
  #define ETH_SetRxPortMinFrameLength       NULL
  #define ETH_GetUnicastMissReturn          NULL
  #define ETH_SetUnicastMissReturn          NULL
  #define ETH_GetMulticastMissReturn        NULL
  #define ETH_SetMulticastMissReturn        NULL
  #define ETH_SetPortTimer                  NULL
  #define ETH_Set1588Timer                  NULL
  #define ETH_GetGpioDriveStrength          NULL
  #define ETH_SetGpioDriveStrength          NULL
  #define ETH_SetRxDelay                    NULL
  #define ETH_SetTxDelay                    NULL
  #define ETH_GetRxDelay                    NULL
  #define ETH_GetTxDelay                    NULL
  #define ETH_SetRxPortLookupMode           NULL
  #define ETH_GetRxPortLookupMode           NULL
  #define ETH_SetCutThroughMinByteCount     NULL
  #define ETH_GetCutThroughMinByteCount     NULL
  #define ETH_CheckSecurityVersion          NULL
  #define ETH_UpdateSecurityVersion         NULL
  #define ETH_GetExtendedStatistics         NULL
  #define ETH_ClearExtendedStatistics       NULL
  #define ETH_SetBufferUsageNotificationLimit NULL
  #define ETH_GetSoftwareInterfaceStatistics  NULL
#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "ETH_interface.h" // notional name -- replace with actual
  #include "ETH_ses_interface.h"
#endif

#ifndef SES_PORT_COUNT
#define SES_PORT_COUNT   (6)
#endif

// what data array data for SES Switch
const RPC_whatData_t SES_Switch_WhatDataArray[] = {
  {"SES_GetLinkState", SES_GetLinkState_TargetOP_1, (API_Func_fp_t)ETH_GetLinkState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },         // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },  // to call API, pass in 2 args

  { "SES_GetMacAddress", SES_GetMacAddress_TargetOP_1, (API_Func_fp_t)ETH_GetMacAddress, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                      // request provides 3 args
    { RPC_VAR, 1, {RPC_data_bv} },                                              // response will have n 6-byte arrays
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } },   // to call API, pass in 4 args

  {"SES_SetMacAddress", SES_SetMacAddress_TargetOP_1, (API_Func_fp_t)ETH_SetMacAddress, RPC_data_n32,
    { 14, 3, {RPC_data_n32, RPC_data_n32, RPC_data_mac} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_mac} } },  // to call API, pass in 3 args

  { "SES_GetPhyConfig", SES_GetPhyConfig_TargetOP_1, (API_Func_fp_t)ETH_GetPhyConfig, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                    // request provides 3 args
    { 4 + sizeof(SES_phyConfig_t), 1, {RPC_data_bv} },                        // response will have 1 variable byte array
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 4 args

  {"SES_GetLinkPartnerAutoNegStatus", SES_GetLinkPartnerAutoNegStatus_TargetOP_1, (API_Func_fp_t)ETH_GetLinkPartnerAutoNegStatus, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                    // response will have 1 byte value
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args

  {"SES_SetPhyConfig", SES_SetPhyConfig_TargetOP_1, (API_Func_fp_t)ETH_SetPhyConfig, RPC_data_n32,
    { 8 + (4 + sizeof(SES_phyConfig_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },  // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                                         // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                            // to call API, pass in 3 args

  {"SES_GetStatistics", SES_GetStatistics_TargetOP_1, (API_Func_fp_t)ETH_GetStatistics, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                    // request provides 3 args
    { 4 + sizeof(SES_statistic_t), 1, {RPC_data_bv} },                        // response will have 1 int value
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 4 args

  { "SES_ClearStatistics", SES_ClearStatistics_TargetOP_1, (API_Func_fp_t)ETH_ClearStatistics, RPC_data_n32,
    { 8 + (4 + sizeof(SES_statistic_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },  // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                         // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                           // to call API, pass in 3 args

  {"SES_GetPhyDelays", SES_GetPhyDelays_TargetOP_1, (API_Func_fp_t)ETH_GetPhyDelays, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                    // request provides 2 args
    { 4, 2, {RPC_data_n16, RPC_data_n16} },                                    // response will have 2 values in pointers
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_r16, RPC_data_r16} } }, // to call API, pass in 4 args

  { "SES_GetInterfaces", SES_GetInterfaces_TargetOP_1, (API_Func_fp_t)ETH_GetInterfaces, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                                                       // request provides 1 arg
    { 4 + sizeof(SES_interfaceDescriptor_t)*SES_MAX_INTERFACES, 1, {RPC_data_bv} }, // response will have 1 variable byte array
    { RPC_NA, 2, {RPC_data_rv, RPC_data_n32} } },                                   // to call API, pass in 2 args

  { "SES_AddStaticTableEntry", SES_AddStaticTableEntry_TargetOP_1, (API_Func_fp_t)ETH_AddStaticTableEntry, RPC_data_n32,
    { 13, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n8} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                             // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n8} } }, // to call API, pass in 4 args

  { "SES_RmStaticTableEntry", SES_RmStaticTableEntry_TargetOP_1, (API_Func_fp_t)ETH_RmStaticTableEntry, RPC_data_n32,
    { 16, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n32} },            // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                                   // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n32} } },      // to call API, pass in 4 args

  { "SES_SetDynamicTblAgeOutPeriod", SES_SetDynamicTblAgeOutPeriod_TargetOP_1, (API_Func_fp_t)ETH_SetDynamicTableAgePeriod, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },         // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },  // to call API, pass in 2 args

  { "SES_FlushDynamicTable", SES_FlushDynamicTable_TargetOP_1, (API_Func_fp_t)ETH_FlushDynamicTable, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 args

  { "SES_SystemReset", SES_SystemReset_TargetOP_1, (API_Func_fp_t)ETH_SystemReset, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                  // request provides no args
    { 0, 0, {RPC_data_notUsed} },// empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed} } },           // to call API, pass in no args

  { "SES_SetPhyState", SES_SetPhyState_TargetOP_1, (API_Func_fp_t)ETH_SetPhyState, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  {"SES_GetPhyState", SES_GetPhyState_TargetOP_1, (API_Func_fp_t)ETH_GetPhyState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                      // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                    // response will have 1 values in pointers
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 3 args

  {"SES_GetPortMediaInterface", SES_GetPortMediaInterface_TargetOP_1, (API_Func_fp_t)ETH_GetPortMediaInterface, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                    // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                                  // response will have 1 values in pointers
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } },               // to call API, pass in 3 args

  {"SES_InitializePorts", SES_PortInitialize_TargetOP_1, (API_Func_fp_t)ETH_InitializePorts, RPC_data_n32,
    { 8 + (4 + (sizeof(SES_portInit_t)*SES_PORT_COUNT)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                                        // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                                          // to call API, pass in 3 args

  {"SES_ReadPhyReg", SES_ReadPhyReg_TargetOP_1, (API_Func_fp_t)ETH_ReadPhyReg, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                     // request provides 3 args
    { 2, 1, {RPC_data_n16} },                                                  // response will have 1 value in pointer
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r16} } }, // to call API, pass in 4 args

  {"SES_WritePhyReg", SES_WritePhyReg_TargetOP_1, (API_Func_fp_t)ETH_WritePhyReg, RPC_data_n32,
    { 14, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                              // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16} } }, // to call API, pass in 4 args

  { "SES_GetDynamicTblAgeOutPeriod", SES_GetDynamicTableEntry_TargetOP_1, (API_Func_fp_t)ETH_GetDynamicTableAgePeriod, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 4, 1, {RPC_data_n32} },                       // response will have 1 value in pointer
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32} } },  // to call API, pass in 2 arg

  { "SES_GetDynTblEntryUsage", SES_GetDynTblEntryUsage_TargetOP_1, (API_Func_fp_t)ETH_GetDynTblEntryUsage, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 2, 1, {RPC_data_n16} },                       // response will have 1 value in pointer
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r16} } },  // to call API, pass in 2 arg

  { "SES_GetLearnMode", SES_GetLearnMode_TargetOP_1, (API_Func_fp_t)ETH_GetLearnMode, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 4, 1, {RPC_data_n32} },                       // response will have 1 value in pointer
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32} } },  // to call API, pass in 2 arg

  { "SES_GetFirmwareInfo", SES_GetFirmwareInfo_TargetOP_1, (API_Func_fp_t)ETH_GetFirmwareInfo, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },               	  // request provides 2 args
    { 4 + sizeof(SES_appInfo_t), 1, {RPC_data_bv} },            // response will have 1 variable byte array
    { RPC_NA, 3, {RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 3 args

  {"SES_SetGpioDirection", SES_SetGpioDirection_TargetOP_1, (API_Func_fp_t)ETH_SetGpioDirection, RPC_data_n32,
    { 8 + (4 + (sizeof(SES_gpioConfig_t))), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                             // to call API, pass in 3 args

  {"SES_SetGpioOut", SES_SetGpioOut_TargetOP_1, (API_Func_fp_t)ETH_SetGpioOut, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  { "SES_GetGpioTimerConfig", SES_GetGpioTimerConfig_TargetOP_1, (API_Func_fp_t)ETH_GetGpioTimerConfig, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                    // request provides 3 args
    { 4 + sizeof(SES_gpioTimerConfig_t), 1, {RPC_data_bv} },                  // response will have 1 variable byte array
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 4 args

  { "SES_SetGpioTimerConfig", SES_SetGpioTimerConfig_TargetOP_1, (API_Func_fp_t)ETH_SetGpioTimerConfig, RPC_data_n32,
    { 8 + (4 + (sizeof(SES_gpioTimerConfig_t))), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                                  // to call API, pass in 3 args

  { "SES_AddStaticTableEntryEx", SES_AddStaticTableEntryEx_TargetOP_1, (API_Func_fp_t)ETH_AddStaticTableEntryEx, RPC_data_n32,
    {51, 21, {RPC_data_n32, RPC_data_n8, RPC_data_mac, RPC_data_mac, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 21 args
    { 4, 1, {RPC_data_n32} },                                                                            // response will have 1 values in pointers
    { RPC_NA, 22, {RPC_data_n32, RPC_data_n8, RPC_data_mac, RPC_data_mac, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 22 args

  { "SES_ReadStaticTableEntry", SES_ReadStaticTableEntry_TargetOP_1, (API_Func_fp_t)ETH_ReadStaticTableEntry, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 73, 19, {RPC_data_mac, RPC_data_mac, RPC_data_n16, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },                        // response will have 19 values in pointers
    { RPC_NA, 21, {RPC_data_n32, RPC_data_n32, RPC_data_rmac, RPC_data_rmac, RPC_data_r16, RPC_data_r16, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r8, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32} } }, // to call API, pass in 21 args

  { "SES_RmStaticTableEntryByIndex", SES_RmStaticTableEntryByIndex_TargetOP_1, (API_Func_fp_t)ETH_RmStaticTableEntryByIndex, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },           // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },    // to call API, pass in 2 args

  { "SES_ReadDynamicTable", SES_ReadDynamicTable_TargetOP_1, (API_Func_fp_t)ETH_ReadDynamicTable, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },         // request provides 3 arg
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_n16} },           // response will have 2 args
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_r16} } },  // to call API, pass in 5 args

  { "SES_FlushDynamicTableEx", SES_FlushDynamicTableEx_TargetOP_1, (API_Func_fp_t)ETH_FlushDynamicTableEx, RPC_data_n32,
    { 9, 5, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n16} },         // request provides 5 arg
    { 0, 0, {RPC_data_notUsed} },                                                                             // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n16} } },  // to call API, pass in 5 args

  { "SES_SetExtendedLookupEntryPortMap", SES_SetExtendedLookupEntryPortMap_TargetOP_1, (API_Func_fp_t)ETH_SetExtendedLookupEntryPortMap, RPC_data_n32,
    { 10, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8} },       // Request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                            // Empty Response result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8} } }, // to call API, pass in 4 args

  { "SES_GetExtendedLookupEntryPortMap", SES_GetExtendedLookupEntryPortMap_TargetOP_1, (API_Func_fp_t)ETH_GetExtendedLookupEntryPortMap, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} }, // request
    { 2, 2, {RPC_data_n8, RPC_data_n8} }, // response
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_r8, RPC_data_r8} } },

  { "SES_SetExtLookupRule", SES_SetExtLookupRule_TargetOP_1, (API_Func_fp_t)ETH_SetExtLookupRule, RPC_data_n32,
    { RPC_VAR, 5, {RPC_data_n32, RPC_data_n16, RPC_data_bv, RPC_data_bv, RPC_data_n32} },   // request provides 5 arg
    { 0, 0, {RPC_data_notUsed} },                                                                              // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n16, RPC_data_bv, RPC_data_bv, RPC_data_n32} } },  // to call API, pass in 5 args

  { "SES_InstallExtLookupEntry", SES_InstallExtLookupEntry_TargetOP_1, (API_Func_fp_t)ETH_InstallExtLookupEntry, RPC_data_n32,
    { RPC_VAR, 18, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 4, 1, {RPC_data_n32} },
    { RPC_NA, 19, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32} } },

  { "SES_UninstallExtLookupEntry", SES_UninstallExtLookupEntry_TargetOP_1, (API_Func_fp_t)ETH_UninstallExtLookupEntry, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                       // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },                // to call API, pass in 2 args

  { "SES_RemoveExtLookupRule", SES_RemoveExtLookupRule_TargetOP_1, (API_Func_fp_t)ETH_RemoveExtLookupRule, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },                       // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n16} } },                // to call API, pass in 2 args

  { "SES_GetMtuSize", SES_GetMtuSize_TargetOP_1, (API_Func_fp_t)ETH_GetMtuSize, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                       // request provides 2 args
    { 2, 1, {RPC_data_n16} },                                     // response will have 1 2-byte
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32,  RPC_data_r16} } }, // to call API, pass in 3 args

  { "SES_SetMtuSize", SES_SetMtuSize_TargetOP_1, (API_Func_fp_t)ETH_SetMtuSize, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                   // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} } }, // to call API, pass in 3 args

  { "SES_SetStoreAndForwardMask", SES_SetStoreAndForwardMask_TargetOP_1, (API_Func_fp_t)ETH_SetStoreAndForwardMask, RPC_data_n32,
    { 8 + (4 + sizeof(SES_queueFrameSwitching_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                                  // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                                    // to call API, pass in 3 args

  { "SES_GetStoreAndForwardMask", SES_GetStoreAndForwardMask_TargetOP_1, (API_Func_fp_t)ETH_GetStoreAndForwardMask, RPC_data_n32,
    { 8 , 2, {RPC_data_n32, RPC_data_n32} },                      // request provides 2 args
    { 4 + sizeof(SES_queueFrameSwitching_t), 1, {RPC_data_bv} },  // response will have 1 variable byte array
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_rv} } },   // to call API, pass in 3 args

  {"SES_SetRxPortMinFrameLength", SES_SetRxPortMinFrameLength_TargetOP_1, (API_Func_fp_t)ETH_SetRxPortMinFrameLength, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  { "SES_GetUnicastMissReturn", SES_GetUnicastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_GetUnicastMissReturn, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                                                 // request provides 2 args
    { 8, 8, {RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },  // response will have 8 args 8-byte
    { RPC_NA, 10, {RPC_data_n32, RPC_data_n32, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8} } }, // to call API, pass in 10 args

  { "SES_SetUnicastMissReturn", SES_SetUnicastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_SetUnicastMissReturn, RPC_data_n32,
    { 16, 10, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },// request provides 10 args
    { 0, 0, {RPC_data_notUsed} },  // empty response, result code conveys p/f
    { RPC_NA, 10, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} } },// to call API, pass in 10 args

  { "SES_GetMulticastMissReturn", SES_GetMulticastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_GetMulticastMissReturn, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                                                 // request provides 2 args
    { 8, 8, {RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },  // response will have 8 args 8-byte
    { RPC_NA, 10, {RPC_data_n32, RPC_data_n32, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8} } },  // to call API, pass in 10 args

  { "SES_SetMulticastMissReturn", SES_SetMulticastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_SetMulticastMissReturn, RPC_data_n32,
    { 16, 10,{ RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },// request provides 10 args
    { 0, 0, {RPC_data_notUsed} },  // empty response, result code conveys p/f
    { RPC_NA, 10, {RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8 }} },// to call API, pass in 10 args

  { "SES_SetPortTimer", SES_SetPortTimer_TargetOP_1, (API_Func_fp_t)ETH_SetPortTimer, RPC_data_n32,
    { 20, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },      // request provides 5args
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} } },// to call API, pass in 5 args

  { "SES_Set1588Timer", SES_Set1588Timer_TargetOP_1, (API_Func_fp_t)ETH_Set1588Timer, RPC_data_n32,
    { 17, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n8} },      // request provides 5 args
    { 0, 0, {RPC_data_notUsed} },                                             // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n8 } } },// to call API, pass in 5 args

  { "SES_GetGpioDriveStrength", SES_GetGpioDriveStrength_TargetOP_1, (API_Func_fp_t)ETH_GetGpioDriveStrength, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                     // request provides 3 args
    { 4, 1, {RPC_data_n32} },                                                  // response will have 1 4-byte
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 4 args

  { "SES_SetGpioDriveStrength", SES_SetGpioDriveStrength_TargetOP_1, (API_Func_fp_t)ETH_SetGpioDriveStrength, RPC_data_n32,
    { 16, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                              // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 4 args

  { "SES_SetRxDelay", SES_SetRxDelay_TargetOP_1, (API_Func_fp_t)ETH_SetRxDelay, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },      // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                              // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } },// to call API, pass in 3 args

  { "SES_SetTxDelay", SES_SetTxDelay_TargetOP_1, (API_Func_fp_t)ETH_SetTxDelay, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  { "SES_GetRxDelay", SES_GetRxDelay_TargetOP_1, (API_Func_fp_t)ETH_GetRxDelay, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32}},                     // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                  // response will have 1 value in pointer
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32}} },// to call API, pass in 3 args

  { "SES_GetTxDelay", SES_GetTxDelay_TargetOP_1, (API_Func_fp_t)ETH_GetTxDelay, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                  // response will have 1 value in pointer
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } },// to call API, pass in 3 args

  {"SES_SetRxPortLookupMode", SES_SetRxPortLookupMode_TargetOP_1, (API_Func_fp_t)ETH_SetRxPortLookupMode, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } }, // to call API, pass in 3 args

  {"SES_GetRxPortLookupMode", SES_GetRxPortLookupMode_TargetOP_1, (API_Func_fp_t)ETH_GetRxPortLookupMode, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                    // response will have 1 variable of size 1 byte
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args
  
  {"SES_SetCutThroughMinByteCount", SES_SetCutThroughMinByteCount_TargetOP_1, (API_Func_fp_t)ETH_SetCutThroughMinByteCount, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                              // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } },  // to call API, pass in 3 args

  {"SES_GetCutThroughMinByteCount", SES_GetCutThroughMinByteCount_TargetOP_1, (API_Func_fp_t)ETH_GetCutThroughMinByteCount, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                    // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                   // response will have 1 variable of size 1 byte
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } },// to call API, pass in 3 args
    
  {"SES_CheckSecurityVersion", SES_ChkSecurityVersion_TargetOP_1, (API_Func_fp_t)ETH_CheckSecurityVersion, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },         // request provides 0 arguments
    { 0, 0, {RPC_data_notUsed} },         // empty response
    { RPC_NA, 0, {RPC_data_notUsed} } },  // API call

  {"SES_UpdateSecurityVersion", SES_UpdSecurityVersion_TargetOP_1, (API_Func_fp_t)ETH_UpdateSecurityVersion, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },         // request provides 0 arguments
    { 0, 0, {RPC_data_notUsed} },         // empty response
    { RPC_NA, 0, {RPC_data_notUsed} } },  // API call

  { "SES_GetExtendedStatistics", SES_GetExtendedStatistics_TargetOP_1, (API_Func_fp_t)ETH_GetExtendedStatistics, RPC_data_n32,
    { 8 , 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 4 + sizeof(SES_extendedStatistics_t), 1, {RPC_data_bv} },  // response will have 1 variable byte array
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_rv} } },  // to call API, pass in 3 args

  { "SES_ClearExtendedStatistics", SES_ClearExtendedStatistics_TargetOP_1, (API_Func_fp_t)ETH_ClearExtendedStatistics, RPC_data_n32,
    { 8 + (4 + sizeof(SES_extendedStatistics_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv } },   // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                                                                    // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv } } },                                     // to call API, pass in 3 args

  { "SES_SetBufferUsageNotificationLimit", SES_SetBufferUsageNotificationLimit_TargetOP_1, (API_Func_fp_t)ETH_SetBufferUsageNotificationLimit, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32 } },        // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                                  // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32 } } },  // to call API, pass in 3 args

  { "SES_MdioSetClockSpeed", SES_MdioSetClockSpeed_TargetOP_1, (API_Func_fp_t)ETH_MdioSetClockSpeed, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                   // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                             // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },            // to call API, pass in 2 args

  { "SES_GetSoftwareInterfaceStatistics", SES_GetSoftwareInterfaceStatistics_TargetOP_1, (API_Func_fp_t)ETH_GetSoftwareInterfaceStatistics, RPC_data_n32,
    { 8 , 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 4 + sizeof(SES_ethStatistics_t) + 4 + sizeof(SES_spiStatistics_t), 2, {RPC_data_bv, RPC_data_bv} },  // response will have 1 variable byte array
    { RPC_NA, 4, {RPC_data_n32, RPC_data_rv, RPC_data_rv, RPC_data_n32,} } },  // to call API, pass in 4 args

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES switch descriptor set structure
RPC_API_setDescriptor_t SES_switch_descData_g = {
  1,    // majorVersion
  0,    // minorVersion

  SES_Switch_SmpMsgCallback,             // call back function pointer
  (SMP_service_t)SES_switchServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Switch_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Switch_WhatDataArray,
    NULL  // end of list
  }
};
