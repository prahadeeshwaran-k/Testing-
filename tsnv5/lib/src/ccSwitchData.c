/*
 *  Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 *  This software is proprietary and confidential to Clearcom
 *  and its licensors.
 *
 */

// API Set descriptor data file for Manager #1 (API 1)
//
//   This file is used on the server and the client

#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "../h/ccSwitch.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccSwitchCommon.h"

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
#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "ETH_interface.h" // notional name -- replace with actual
  #include "ETH_ses_interface.h"
#endif

#ifndef CC_PORT_COUNT
#define CC_PORT_COUNT   (6)
#endif

// what data array data for CC Switch
const RPC_whatData_t CC_Switch_WhatDataArray[] = {
  {"CC_GetLinkState", CCGetLinkState_TargetOP_1, (API_Func_fp_t)ETH_GetLinkState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },         // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },  // to call API, pass in 2 args

  { "CC_GetMacAddress", CCGetMacAddress_TargetOP_1, (API_Func_fp_t)ETH_GetMacAddress, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                      // request provides 3 args
    { RPC_VAR, 1, {RPC_data_bv} },                                              // response will have n 6-byte arrays
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } },   // to call API, pass in 4 args

  {"CC_SetMacAddress", CCSetMacAddress_TargetOP_1, (API_Func_fp_t)ETH_SetMacAddress, RPC_data_n32,
    { 14, 3, {RPC_data_n32, RPC_data_n32, RPC_data_mac} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_mac} } },  // to call API, pass in 3 args

  { "CC_GetPhyConfig", CCGetPhyConfig_TargetOP_1, (API_Func_fp_t)ETH_GetPhyConfig, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                    // request provides 3 args
    { 4 + sizeof(CC_phyConfig_t), 1, {RPC_data_bv} },                        // response will have 1 variable byte array
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 4 args

  {"CC_GetLinkPartnerAutoNegStatus", CCGetLinkPartnerAutoNegStatus_TargetOP_1, (API_Func_fp_t)ETH_GetLinkPartnerAutoNegStatus, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                    // response will have 1 byte value
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args

  {"CC_SetPhyConfig", CCSetPhyConfig_TargetOP_1, (API_Func_fp_t)ETH_SetPhyConfig, RPC_data_n32,
    { 8 + (4 + sizeof(CC_phyConfig_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },  // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                                         // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                            // to call API, pass in 3 args

  {"CC_GetStatistics", CCGetStatistics_TargetOP_1, (API_Func_fp_t)ETH_GetStatistics, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                    // request provides 3 args
    { 4 + sizeof(CC_statistic_t), 1, {RPC_data_bv} },                        // response will have 1 int value
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 4 args

  { "CC_ClearStatistics", CCClearStatistics_TargetOP_1, (API_Func_fp_t)ETH_ClearStatistics, RPC_data_n32,
    { 8 + (4 + sizeof(CC_statistic_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },  // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                         // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                           // to call API, pass in 3 args

  {"CC_GetPhyDelays", CCGetPhyDelays_TargetOP_1, (API_Func_fp_t)ETH_GetPhyDelays, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                    // request provides 2 args
    { 4, 2, {RPC_data_n16, RPC_data_n16} },                                    // response will have 2 values in pointers
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_r16, RPC_data_r16} } }, // to call API, pass in 4 args

  { "CC_GetInterfaces", CCGetInterfaces_TargetOP_1, (API_Func_fp_t)ETH_GetInterfaces, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                                                       // request provides 1 arg
    { 4 + sizeof(CC_interfaceDescriptor_t)*CC_MAX_INTERFACES, 1, {RPC_data_bv} }, // response will have 1 variable byte array
    { RPC_NA, 2, {RPC_data_rv, RPC_data_n32} } },                                   // to call API, pass in 2 args

  { "CC_AddStaticTableEntry", CCAddStaticTableEntry_TargetOP_1, (API_Func_fp_t)ETH_AddStaticTableEntry, RPC_data_n32,
    { 13, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n8} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                             // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n8} } }, // to call API, pass in 4 args

  { "CC_RmStaticTableEntry", CCRmStaticTableEntry_TargetOP_1, (API_Func_fp_t)ETH_RmStaticTableEntry, RPC_data_n32,
    { 16, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n32} },            // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                                   // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_mac, RPC_data_n16, RPC_data_n32} } },      // to call API, pass in 4 args

  { "CC_SetDynamicTableAgePeriod", CCSetDynamicTblAgeOutPeriod_TargetOP_1, (API_Func_fp_t)ETH_SetDynamicTableAgePeriod, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },         // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                   // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },  // to call API, pass in 2 args

  { "CC_FlushDynamicTable", CCFlushDynamicTable_TargetOP_1, (API_Func_fp_t)ETH_FlushDynamicTable, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },         // request provides 1 arg
    { 0, 0, {RPC_data_notUsed} },     // empty response, result code conveys p/f
    { RPC_NA, 1, {RPC_data_n32} } },  // to call API, pass in 1 args

  { "CC_SystemReset", CCSystemReset_TargetOP_1, (API_Func_fp_t)ETH_SystemReset, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },                  // request provides no args
    { 0, 0, {RPC_data_notUsed} },// empty response, result code conveys p/f
    { RPC_NA, 0, {RPC_data_notUsed} } },           // to call API, pass in no args

  { "CC_SetPhyState", CCSetPhyState_TargetOP_1, (API_Func_fp_t)ETH_SetPhyState, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  {"CC_GetPhyState", CCGetPhyState_TargetOP_1, (API_Func_fp_t)ETH_GetPhyState, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                      // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                    // response will have 1 values in pointers
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 3 args

  {"CC_GetPortMediaInterface", CCGetPortMediaInterface_TargetOP_1, (API_Func_fp_t)ETH_GetPortMediaInterface, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                    // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                                  // response will have 1 values in pointers
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } },               // to call API, pass in 3 args

  {"CC_InitializePorts", CC_PortInitialize_TargetOP_1, (API_Func_fp_t)ETH_InitializePorts, RPC_data_n32,
    { 8 + (4 + (sizeof(CC_portInit_t)*CC_PORT_COUNT)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                                        // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                                          // to call API, pass in 3 args

  {"CC_ReadPhyReg", CCReadPhyReg_TargetOP_1, (API_Func_fp_t)ETH_ReadPhyReg, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                     // request provides 3 args
    { 2, 1, {RPC_data_n16} },                                                  // response will have 1 value in pointer
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r16} } }, // to call API, pass in 4 args

  {"CC_WritePhyReg", CCWritePhyReg_TargetOP_1, (API_Func_fp_t)ETH_WritePhyReg, RPC_data_n32,
    { 14, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                              // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n16} } }, // to call API, pass in 4 args

  { "CC_GetDynamicTableAgePeriod", CC_GetDynamicTableEntry_TargetOP_1, (API_Func_fp_t)ETH_GetDynamicTableAgePeriod, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 4, 1, {RPC_data_n32} },                       // response will have 1 value in pointer
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32} } },  // to call API, pass in 2 arg

  { "CC_GetDynTblEntryUsage", CCGetDynTblEntryUsage_TargetOP_1, (API_Func_fp_t)ETH_GetDynTblEntryUsage, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 2, 1, {RPC_data_n16} },                       // response will have 1 value in pointer
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r16} } },  // to call API, pass in 2 arg

  { "CC_GetLearnMode", CCGetLearnMode_TargetOP_1, (API_Func_fp_t)ETH_GetLearnMode, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },                       // request provides 1 arg
    { 4, 1, {RPC_data_n32} },                       // response will have 1 value in pointer
    { RPC_NA, 2, {RPC_data_n32, RPC_data_r32} } },  // to call API, pass in 2 arg

  { "CC_GetFirmwareInfo", CCGetFirmwareInfo_TargetOP_1, (API_Func_fp_t)ETH_GetFirmwareInfo, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },               	  // request provides 2 args
    { 4 + sizeof(CC_appInfo_t), 1, {RPC_data_bv} },            // response will have 1 variable byte array
    { RPC_NA, 3, {RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 3 args

  {"CC_SetGpioDirection", CCSetGpioDirection_TargetOP_1, (API_Func_fp_t)ETH_SetGpioDirection, RPC_data_n32,
    { 8 + (4 + (sizeof(CC_gpioConfig_t))), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                             // to call API, pass in 3 args

  {"CC_SetGpioOut", CCSetGpioOut_TargetOP_1, (API_Func_fp_t)ETH_SetGpioOut, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  { "CC_GetGpioTimerConfig", CCGetGpioTimerConfig_TargetOP_1, (API_Func_fp_t)ETH_GetGpioTimerConfig, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                    // request provides 3 args
    { 4 + sizeof(CC_gpioTimerConfig_t), 1, {RPC_data_bv} },                  // response will have 1 variable byte array
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_n32} } }, // to call API, pass in 4 args

  { "CC_SetGpioTimerConfig", CCSetGpioTimerConfig_TargetOP_1, (API_Func_fp_t)ETH_SetGpioTimerConfig, RPC_data_n32,
    { 8 + (4 + (sizeof(CC_gpioTimerConfig_t))), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                                  // to call API, pass in 3 args

  { "CC_AddStaticTableEntryEx", CCAddStaticTableEntryEx_TargetOP_1, (API_Func_fp_t)ETH_AddStaticTableEntryEx, RPC_data_n32,
    {51, 21, {RPC_data_n32, RPC_data_n8, RPC_data_mac, RPC_data_mac, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 21 args
    { 4, 1, {RPC_data_n32} },                                                                            // response will have 1 values in pointers
    { RPC_NA, 22, {RPC_data_n32, RPC_data_n8, RPC_data_mac, RPC_data_mac, RPC_data_n16, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 22 args

  { "CC_ReadStaticTableEntry", CCReadStaticTableEntry_TargetOP_1, (API_Func_fp_t)ETH_ReadStaticTableEntry, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 73, 19, {RPC_data_mac, RPC_data_mac, RPC_data_n16, RPC_data_n16, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n8, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },                        // response will have 19 values in pointers
    { RPC_NA, 21, {RPC_data_n32, RPC_data_n32, RPC_data_rmac, RPC_data_rmac, RPC_data_r16, RPC_data_r16, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r8, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32, RPC_data_r32} } }, // to call API, pass in 21 args

  { "CC_RmStaticTableEntryByIndex", CCRmStaticTableEntryByIndex_TargetOP_1, (API_Func_fp_t)ETH_RmStaticTableEntryByIndex, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },           // request provides 2 arg
    { 0, 0, {RPC_data_notUsed} },                     // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },    // to call API, pass in 2 args

  { "CC_ReadDynamicTable", CCReadDynamicTable_TargetOP_1, (API_Func_fp_t)ETH_ReadDynamicTable, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },         // request provides 3 arg
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_n16} },           // response will have 2 args
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_r16} } },  // to call API, pass in 5 args

  { "CC_FlushDynamicTableEx", CCFlushDynamicTableEx_TargetOP_1, (API_Func_fp_t)ETH_FlushDynamicTableEx, RPC_data_n32,
    { 9, 5, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n16} },         // request provides 5 arg
    { 0, 0, {RPC_data_notUsed} },                                                                             // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n16} } },  // to call API, pass in 5 args

  { "CC_SetExtendedLookupEntryPortMap", CCSetExtendedLookupEntryPortMap_TargetOP_1, (API_Func_fp_t)ETH_SetExtendedLookupEntryPortMap, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } },

  { "CC_SetExtLookupRule", CCSetExtLookupRule_TargetOP_1, (API_Func_fp_t)ETH_SetExtLookupRule, RPC_data_n32,
    { RPC_VAR, 5, {RPC_data_n32, RPC_data_n16, RPC_data_bv, RPC_data_bv, RPC_data_n32} },   // request provides 5 arg
    { 0, 0, {RPC_data_notUsed} },                                                                              // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n16, RPC_data_bv, RPC_data_bv, RPC_data_n32} } },  // to call API, pass in 5 args

  { "CC_InstallExtLookupEntry", CCInstallExtLookupEntry_TargetOP_1, (API_Func_fp_t)ETH_InstallExtLookupEntry, RPC_data_n32,
    { RPC_VAR, 18, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 4, 1, {RPC_data_n32} },
    { RPC_NA, 19, {RPC_data_n32, RPC_data_n16, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_bv, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32} } },

  { "CC_UninstallExtLookupEntry", CCUninstallExtLookupEntry_TargetOP_1, (API_Func_fp_t)ETH_UninstallExtLookupEntry, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                       // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n32} } },                // to call API, pass in 2 args

  { "CC_RemoveExtLookupRule", CCRemoveExtLookupRule_TargetOP_1, (API_Func_fp_t)ETH_RemoveExtLookupRule, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },                       // request provides 2 args
    { 0, 0, {RPC_data_notUsed} },                                 // empty response, result code conveys p/f
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n16} } },                // to call API, pass in 2 args

  { "CC_GetMtuSize", CCGetMtuSize_TargetOP_1, (API_Func_fp_t)ETH_GetMtuSize, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                       // request provides 2 args
    { 2, 1, {RPC_data_n16} },                                     // response will have 1 2-byte
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32,  RPC_data_r16} } }, // to call API, pass in 3 args

  { "CC_SetMtuSize", CCSetMtuSize_TargetOP_1, (API_Func_fp_t)ETH_SetMtuSize, RPC_data_n32,
    { 10, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                   // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n16} } }, // to call API, pass in 3 args

  { "CC_SetStoreAndForwardMask", CCSetStoreAndForwardMask_TargetOP_1, (API_Func_fp_t)ETH_SetStoreAndForwardMask, RPC_data_n32,
    { 8 + (4 + sizeof(CC_queueFrameSwitching_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }, // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                                                  // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} } },                                    // to call API, pass in 3 args

  { "CC_GetStoreAndForwardMask", CCGetStoreAndForwardMask_TargetOP_1, (API_Func_fp_t)ETH_GetStoreAndForwardMask, RPC_data_n32,
    { 8 , 2, {RPC_data_n32, RPC_data_n32} },                      // request provides 2 args
    { 4 + sizeof(CC_queueFrameSwitching_t), 1, {RPC_data_bv} },  // response will have 1 variable byte array
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_rv} } },   // to call API, pass in 3 args

  {"CC_SetRxPortMinFrameLength", CCSetRxPortMinFrameLength_TargetOP_1, (API_Func_fp_t)ETH_SetRxPortMinFrameLength, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                                // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  { "CC_GetUnicastMissReturn", CCGetUnicastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_GetUnicastMissReturn, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                                                 // request provides 2 args
    { 8, 7, {RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },  // response will have 7 args 7-byte
    { RPC_NA, 9, {RPC_data_n32, RPC_data_n32, RPC_data_r16, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8} } }, // to call API, pass in 9 args

  { "CC_SetUnicastMissReturn", CCSetUnicastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_SetUnicastMissReturn, RPC_data_n32,
    { 16, 9, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },// request provides 9 args
    { 0, 0, {RPC_data_notUsed} },  // empty response, result code conveys p/f
    { RPC_NA, 9, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} } },// to call API, pass in 9 args

  { "CC_GetMulticastMissReturn", CCGetMulticastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_GetMulticastMissReturn, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                                                                 // request provides 2 args
    { 8, 7, {RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },  // response will have 7 args 7-byte
    { RPC_NA, 9, {RPC_data_n32, RPC_data_n32, RPC_data_r16, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8, RPC_data_r8} } },  // to call API, pass in 9 args

  { "CC_SetMulticastMissReturn", CCSetMulticastMissReturn_TargetOP_1, (API_Func_fp_t)ETH_SetMulticastMissReturn, RPC_data_n32,
    { 16, 9,{ RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8} },// request provides 9 args
    { 0, 0, {RPC_data_notUsed} },  // empty response, result code conveys p/f
    { RPC_NA, 9, {RPC_data_n32, RPC_data_n32, RPC_data_n16, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8, RPC_data_n8 }} },// to call API, pass in 9 args

  { "CC_SetPortTimer", CCSetPortTimer_TargetOP_1, (API_Func_fp_t)ETH_SetPortTimer, RPC_data_n32,
    { 20, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },      // request provides 5args
    { 0, 0, {RPC_data_notUsed} },                                                           // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} } },// to call API, pass in 5 args

  { "CC_Set1588Timer", CC_Set1588Timer_TargetOP_1, (API_Func_fp_t)ETH_Set1588Timer, RPC_data_n32,
    { 17, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n8} },      // request provides 5 args
    { 0, 0, {RPC_data_notUsed} },                                             // empty response, result code conveys p/f
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n8 } } },// to call API, pass in 5 args

  { "CC_GetGpioDriveStrength", CCGetGpioDriveStrength_TargetOP_1, (API_Func_fp_t)ETH_GetGpioDriveStrength, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },                     // request provides 3 args
    { 4, 1, {RPC_data_n32} },                                                  // response will have 1 4-byte
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_r32} } }, // to call API, pass in 4 args

  { "CC_SetGpioDriveStrength", CCSetGpioDriveStrength_TargetOP_1, (API_Func_fp_t)ETH_SetGpioDriveStrength, RPC_data_n32,
    { 16, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 4 args
    { 0, 0, {RPC_data_notUsed} },                                              // empty response, result code conveys p/f
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 4 args

  { "CC_SetRxDelay", CCSetRxDelay_TargetOP_1, (API_Func_fp_t)ETH_SetRxDelay, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },      // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                              // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } },// to call API, pass in 3 args

  { "CC_SetTxDelay", CCSetTxDelay_TargetOP_1, (API_Func_fp_t)ETH_SetTxDelay, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },       // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} } }, // to call API, pass in 3 args

  { "CC_GetRxDelay", CCGetRxDelay_TargetOP_1, (API_Func_fp_t)ETH_GetRxDelay, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32}},                     // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                  // response will have 1 value in pointer
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32}} },// to call API, pass in 3 args

  { "CC_GetTxDelay", CCGetTxDelay_TargetOP_1, (API_Func_fp_t)ETH_GetTxDelay, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 4, 1, {RPC_data_n32} },                                  // response will have 1 value in pointer
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} } },// to call API, pass in 3 args

  {"CC_SetRxPortLookupMode", CCSetRxPortLookupMode_TargetOP_1, (API_Func_fp_t)ETH_SetRxPortLookupMode, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                               // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } }, // to call API, pass in 3 args

  {"CC_GetRxPortLookupMode", CCGetRxPortLookupMode_TargetOP_1, (API_Func_fp_t)ETH_GetRxPortLookupMode, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                    // response will have 1 variable of size 1 byte
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } }, // to call API, pass in 3 args
  
  {"CC_SetCutThroughMinByteCount", CCSetCutThroughMinByteCount_TargetOP_1, (API_Func_fp_t)ETH_SetCutThroughMinByteCount, RPC_data_n32,
    { 9, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} },        // request provides 3 args
    { 0, 0, {RPC_data_notUsed} },                              // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n8} } },  // to call API, pass in 3 args

  {"CC_GetCutThroughMinByteCount", CCGetCutThroughMinByteCount_TargetOP_1, (API_Func_fp_t)ETH_GetCutThroughMinByteCount, RPC_data_n32,
    { 8, 2, {RPC_data_n32, RPC_data_n32} },                    // request provides 2 args
    { 1, 1, {RPC_data_n8} },                                   // response will have 1 variable of size 1 byte
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r8} } },// to call API, pass in 3 args
    
  {"CC_CheckSecurityVersion", CC_ChkSecurityVersion_TargetOP_1, (API_Func_fp_t)ETH_CheckSecurityVersion, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },         // request provides 0 arguments
    { 0, 0, {RPC_data_notUsed} },         // empty response
    { RPC_NA, 0, {RPC_data_notUsed} } },  // API call

  {"CC_UpdateSecurityVersion", CC_UpdSecurityVersion_TargetOP_1, (API_Func_fp_t)ETH_UpdateSecurityVersion, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },         // request provides 0 arguments
    { 0, 0, {RPC_data_notUsed} },         // empty response
    { RPC_NA, 0, {RPC_data_notUsed} } },  // API call

{ "CC_GetExtendedStatistics", CCGetExtendedStatistics_TargetOP_1, (API_Func_fp_t)ETH_GetExtendedStatistics, RPC_data_n32,
    { 8 , 2, {RPC_data_n32, RPC_data_n32} },                     // request provides 2 args
    { 4 + sizeof(CC_extendedStatistics_t), 1, {RPC_data_bv} },  // response will have 1 variable byte array
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_rv} } },  // to call API, pass in 3 args

{ "CC_ClearExtendedStatistics", CCClearExtendedStatistics_TargetOP_1, (API_Func_fp_t)ETH_ClearExtendedStatistics, RPC_data_n32,
    { 8 + (4 + sizeof(CC_extendedStatistics_t)), 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv } },   // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                                                                    // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv } } },                                     // to call API, pass in 3 args

{ "CC_SetBufferUsageNotificationLimit", CCSetBufferUsageNotificationLimit_TargetOP_1, (API_Func_fp_t)ETH_SetBufferUsageNotificationLimit, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32 } },        // request provides 3 arg
    { 0, 0, {RPC_data_notUsed} },                                  // empty response, result code conveys p/f
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32 } } },  // to call API, pass in 3 args

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// CC switch descriptor set structure
RPC_API_setDescriptor_t g_ccSwitchDescData = {
  1,    // majorVersion
  0,    // minorVersion

  CCSwitchSmpMsgCallback,             // call back function pointer
  (SMP_service_t)CC_switchServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_Switch_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_Switch_WhatDataArray,
    NULL  // end of list
  }
};
