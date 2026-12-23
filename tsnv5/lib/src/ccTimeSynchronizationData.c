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

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccTimeSynchronization.h"
#include "../h_stock/ccTimeSynchronizationCommon.h"


#ifndef SERVER_SIDE
  // On the client the RPC layer is not required to call the manager APIs so
  // we do not need to link the ses-proxy-srv to the manager libraries
  // instead we must provide a set of null pointers to allow the 'what data'
  // to be created:

  #define TS_Start                                   NULL
  #define TS_GetPortRole                             NULL
  #define TS_GetIsPeerTimeAware                      NULL
  #define TS_GetNumTimeAwarePeers                    NULL
  #define TS_SetMsgIntervals                         NULL
  #define TS_GetMsgIntervals                         NULL
  #define TS_SetPhyDelay                             NULL
  #define TS_GetPeerDelayEnforcement                 NULL
  #define TS_SetPeerDelayEnforcement                 NULL
  #define TS_SetClockPriority                        NULL
  #define TS_SetXmitPriority                         NULL
  #define TS_GetXmitPriority                         NULL
  #define TS_GetEtherType                            NULL
  #define TS_GetLocalClockInfo                       NULL
  #define TS_GetGrandMasterClockInfo                 NULL
  #define TS_GetLinkState                            NULL
  #define TS_GetLinkDelay                            NULL
  #define TS_GetNeighborInfo                         NULL
  #define TS_InitCmlds                               NULL
  #define TS_CreatePtpInstance                       NULL
  #define TS_DeletePtpInstance                       NULL
  #define TS_GetNumberPtpInstances                   NULL
  #define TS_GetPtpInstanceIndexes                   NULL
  #define TS_GetNumberLinkPorts                      NULL
  #define TS_SetDefaultDs                            NULL
  #define TS_GetDefaultDs                            NULL
  #define TS_GetCurrentDs                            NULL
  #define TS_GetParentDs                             NULL
  #define TS_GetTimePropertiesDs                     NULL
  #define TS_SetPathTraceDs                          NULL
  #define TS_GetPathTraceDs                          NULL
  #define TS_SetPortDs                               NULL
  #define TS_GetPortDs                               NULL
  #define TS_SetTimestampCorrectionPortDs            NULL
  #define TS_GetTimestampCorrectionPortDs            NULL
  #define TS_GetDescriptionPortDs                    NULL
  #define TS_GetPortStatisticsDs                     NULL
  #define TS_SetExternalPortConfigPortDs             NULL
  #define TS_GetExternalPortConfigPortDs             NULL
  #define TS_GetCommonServicesPortDs                 NULL
  #define TS_GetCmldsDefaultDs                       NULL
  #define TS_SetCmldsLinkPortDs                      NULL
  #define TS_GetCmldsLinkPortDs                      NULL
  #define TS_GetCmldsLinkPortStatisticsDs            NULL
  #define TS_SetCmldsAsymmetryMeasurementModeDs      NULL
  #define TS_GetCmldsAsymmetryMeasurementModeDs      NULL

#else
  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "TS_manager.h"
#endif

// what data array data for SES Time Synchronization
const RPC_whatData_t CC_TimeSync_WhatDataArray[] = {
  // CC_PtpStart_TargetOP_1
  { "CC_TS_Start", CC_PtpStart_TargetOP_1, (API_Func_fp_t)TS_Start, RPC_data_n32,
    { 0, 0,{ RPC_data_notUsed } },
    { 0, 0,{ RPC_data_notUsed } },
    { RPC_NA, 0,{ RPC_data_notUsed } } },

  // CC_PtpInitCmlds_TargetOP_1
  { "CC_TS_InitCmlds", CC_PtpInitCmlds_TargetOP_1, (API_Func_fp_t)TS_InitCmlds, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_bv} } },

  // CC_PtpCreatePtpInstance_TargetOP_1
  { "CC_TS_CreatePtpInstance", CC_PtpCreatePtpInstance_TargetOP_1, (API_Func_fp_t)TS_CreatePtpInstance, RPC_data_n32,
    { RPC_VAR, 5, {RPC_data_n32, RPC_data_n16, RPC_data_bv, RPC_data_p16, RPC_data_bv} },
    { 4, 1, {RPC_data_n32} },
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n16, RPC_data_bv, RPC_data_bv, RPC_data_r32} } },

  // CC_PtpDeletePtpInstance_TargetOP_1
  { "CC_TS_DeletePtpInstance", CC_PtpDeletePtpInstance_TargetOP_1, (API_Func_fp_t)TS_DeletePtpInstance, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA,  1, {RPC_data_n32} } },

  // CC_PtpGetNumberPtpInstances_TargetOP_1
  { "CC_TS_GetNumberPtpInstances", CC_PtpGetNumberPtpInstances_TargetOP_1, (API_Func_fp_t)TS_GetNumberPtpInstances, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { 0, 0, {RPC_data_notUsed} },
    { 0, 0, {RPC_data_notUsed} } },

  // CC_PtpGetPtpInstanceIndexes_TargetOP_1
  { "CC_TS_GetPtpInstanceIndexes", CC_PtpGetPtpInstanceIndexes_TargetOP_1, (API_Func_fp_t)TS_GetPtpInstanceIndexes, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { RPC_VAR, 2, {RPC_data_bv, RPC_data_n32} },
    { RPC_NA, 2, {RPC_data_rv, RPC_data_r32} } },

  // CC_PtpGetNumberLinkPorts_TargetOP_1
  { "CC_TS_GetNumberLinkPorts", CC_PtpGetNumberLinkPorts_TargetOP_1, (API_Func_fp_t)TS_GetNumberLinkPorts, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { 0, 0, {RPC_data_notUsed} },
    { 0, 0, {RPC_data_notUsed} } },

  // CC_PtpSetDefaultDs_TargetOP_1
  { "CC_TS_SetDefaultDs", CC_PtpSetDefaultDs_TargetOP_1, (API_Func_fp_t)TS_SetDefaultDs, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} } },

  // CC_PtpGetDefaultDs_TargetOP_1
  { "CC_TS_GetDefaultDs", CC_PtpGetDefaultDs_TargetOP_1, (API_Func_fp_t)TS_GetDefaultDs, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  // CC_PtpGetCurrentDs_TargetOP_1
  { "CC_TS_GetCurrentDs", CC_PtpGetCurrentDs_TargetOP_1, (API_Func_fp_t)TS_GetCurrentDs, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  // CC_PtpGetParentDs_TargetOP_1
  { "CC_TS_GetParentDs", CC_PtpGetParentDs_TargetOP_1, (API_Func_fp_t)TS_GetParentDs, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  // CC_PtpGetTimePropertiesDs_TargetOP_1
  { "CC_TS_GetTimePropertiesDs", CC_PtpGetTimePropertiesDs_TargetOP_1, (API_Func_fp_t)TS_GetTimePropertiesDs, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  // CC_PtpSetPathTraceDs_TargetOP_1
  { "CC_TS_SetPathTraceDs", CC_PtpSetPathTraceDs_TargetOP_1, (API_Func_fp_t)TS_SetPathTraceDs, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} } },

  // CC_PtpGetPathTraceDs_TargetOP_1
  { "CC_TS_GetPathTraceDs", CC_PtpGetPathTraceDs_TargetOP_1, (API_Func_fp_t)TS_GetPathTraceDs, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} } },

  // CC_PtpSetPortDs_TargetOP_1
  { "CC_TS_SetPortDs", CC_PtpSetPortDs_TargetOP_1, (API_Func_fp_t)TS_SetPortDs, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n16, RPC_data_p16, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_bv} } },

  // CC_PtpGetPortDs_TargetOP_1
  { "CC_TS_GetPortDs", CC_PtpGetPortDs_TargetOP_1, (API_Func_fp_t)TS_GetPortDs, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_rv} } },

  // CC_PtpSetTimestampCorrectionPortDs_TargetOP_1
  { "CC_TS_SetTimestampCorrectionPortDs", CC_PtpSetTimestampCorrectionPortDs_TargetOP_1, (API_Func_fp_t)TS_SetTimestampCorrectionPortDs, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n16, RPC_data_p16, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_bv} } },

  // CC_PtpGetTimestampCorrectionPortDs_TargetOP_1
  { "CC_TS_GetTimestampCorrectionPortDs", CC_PtpGetTimestampCorrectionPortDs_TargetOP_1, (API_Func_fp_t)TS_GetTimestampCorrectionPortDs, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_rv} } },

  // CC_PtpGetDescriptionPortDs_TargetOP_1
  { "CC_TS_GetDescriptionPortDs", CC_PtpGetDescriptionPortDs_TargetOP_1, (API_Func_fp_t)TS_GetDescriptionPortDs, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_rv} } },

  // CC_PtpGetPortStatisticsDs_TargetOP_1
  { "CC_TS_GetPortStatisticsDs", CC_PtpGetPortStatisticsDs_TargetOP_1, (API_Func_fp_t)TS_GetPortStatisticsDs, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_rv} } },

  // CC_PtpSetExternalPortConfigPortDs_TargetOP_1
  { "CC_TS_SetExternalPortConfigPortDs", CC_PtpSetExternalPortConfigPortDs_TargetOP_1, (API_Func_fp_t)TS_SetExternalPortConfigPortDs, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n16, RPC_data_p16, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_bv} } },

  // CC_PtpGetExternalPortConfigPortDs_TargetOP_1
  { "CC_TS_GetExternalPortConfigPortDs", CC_PtpGetExternalPortConfigPortDs_TargetOP_1, (API_Func_fp_t)TS_GetExternalPortConfigPortDs, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_rv} } },

  // CC_PtpGetCommonServicesPortDs_TargetOP_1
  { "CC_TS_GetCommonServicesPortDs", CC_PtpGetCommonServicesPortDs_TargetOP_1, (API_Func_fp_t)TS_GetCommonServicesPortDs, RPC_data_n32,
    { 6, 2, {RPC_data_n32, RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n16, RPC_data_rv} } },

  // CC_PtpGetCmldsDefaultDs_TargetOP_1
  { "CC_TS_GetCmldsDefaultDs", CC_PtpGetCmldsDefaultDs_TargetOP_1, (API_Func_fp_t)TS_GetCmldsDefaultDs, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_rv} } },

  // CC_PtpSetCmldsLinkPortDs_TargetOP_1
  { "CC_TS_SetCmldsLinkPortDs", CC_PtpSetCmldsLinkPortDs_TargetOP_1, (API_Func_fp_t)TS_SetCmldsLinkPortDs, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n16, RPC_data_p16, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n16, RPC_data_bv} } },

  // CC_PtpGetCmldsLinkPortDs_TargetOP_1
  { "CC_TS_GetCmldsLinkPortDs", CC_PtpGetCmldsLinkPortDs_TargetOP_1, (API_Func_fp_t)TS_GetCmldsLinkPortDs, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n16, RPC_data_rv} } },

  // CC_PtpGetCmldsLinkPortStatisticsDs_TargetOP_1
  { "CC_TS_GetCmldsLinkPortStatisticsDs", CC_PtpGetCmldsLinkPortStatisticsDs_TargetOP_1, (API_Func_fp_t)TS_GetCmldsLinkPortStatisticsDs, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n16, RPC_data_rv} } },

  // CC_PtpSetCmldsAsymmetryMeasurementModeDs_TargetOP_1
  { "CC_TS_SetCmldsAsymmetryMeasurementModeDs", CC_PtpSetCmldsAsymmetryMeasurementModeDs_TargetOP_1, (API_Func_fp_t)TS_SetCmldsAsymmetryMeasurementModeDs, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n16, RPC_data_p16, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n16, RPC_data_bv} } },

  // CC_PtpGetCmldsAsymmetryMeasurementModeDs_TargetOP_1
  { "CC_TS_GetCmldsAsymmetryMeasurementModeDs", CC_PtpGetCmldsAsymmetryMeasurementModeDs_TargetOP_1, (API_Func_fp_t)TS_GetCmldsAsymmetryMeasurementModeDs, RPC_data_n32,
    { 2, 1, {RPC_data_n16} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n16, RPC_data_rv} } },

  { "CC_TS_SetXmitPriority", CC_PtpSetXmitPriority_TargetOP_1, (API_Func_fp_t)TS_SetXmitPriority, RPC_data_n32,
    {5, 2, {RPC_data_n32, RPC_data_n8} },
    {0, 0, {RPC_data_notUsed} },
    {RPC_NA, 2, {RPC_data_n32, RPC_data_n8} } },

  { "CC_TS_GetXmitPriority", CC_PtpGetXmitPriority_TargetOP_1, (API_Func_fp_t)TS_GetXmitPriority, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} } },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}} // null string terminates the list
};

// SES time sync descriptor set structure
RPC_API_setDescriptor_t g_ccTimeSyncDescData = {
  1,    // majorVersion
  0,    // minorVersion

  CCTimeSyncSmpMsgCallback,             // call back function pointer
  (SMP_service_t)CC_timeSyncServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_TimeSync_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CC_TimeSync_WhatDataArray,
    NULL  // end of list
  }
};
