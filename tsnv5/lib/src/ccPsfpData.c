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

#include <stddef.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h/ccPsfp.h"
#include "../h_stock/ccPsfpCommon.h"

#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:

#define ETH_GetPsfpStatsWrapper                  NULL
#define ETH_GetStreamFilterIndex                 NULL
#define ETH_ReturnStreamFilterIndex              NULL
#define ETH_SetStreamFilterActive                NULL
#define ETH_RemoveStreamFilter                   NULL
#define ETH_GetStreamFilterStatus                NULL
#define ETH_GetStreamGateIndex                   NULL
#define ETH_ReturnStreamGateIndex                NULL
#define ETH_SetStreamGateActive                  NULL
#define ETH_RemoveStreamGate                     NULL
#define ETH_GetStreamGateStatusWrapper           NULL
#define ETH_GetStreamGateOperational             NULL
#define ETH_GetFlowMeterStatusWrapper            NULL
#define ETH_GetFlowMeterIndex                    NULL
#define ETH_ReturnFlowMeterIndex                 NULL
#define ETH_SetFlowMeterActive                   NULL
#define ETH_RemoveFlowMeter                      NULL
#define ETH_SetFlowMeterWaitTime                 NULL
#define ETH_DisableFlowMeter                     NULL
#define ETH_EnableFlowMeter                      NULL

#else

  // On the server we do need to call the manager APIs so we need to consume
  // the manager's header files and link in the manager libraries. Here we
  // need to be able to reference the actual manager functions --  NULL
  // pointers will not suffice:
  #include "ETH_ses_interface.h"

int32_t ETH_GetPsfpStatsWrapper(
    uint32_t interfaceHandle,
    ETH_mac_t mac,
    ETH_psfpStatsFilterSdu_t *destFilterSdu_p,
    ETH_psfpStatsGate_t *destGate_p,
    ETH_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p)
{
  ETH_psfpStatsFilterSdu_t dest1 = { 0 };
  ETH_psfpStatsGate_t dest2 = { 0 };
  ETH_psfpStatsFilterMatchMeter_t dest3 = { 0 };

  *destFilterSdu_p = dest1;
  *destGate_p = dest2;
  *destFilterMatchMeter_p = dest3;
  return ETH_GetPsfpStats(interfaceHandle, mac, destFilterSdu_p, destGate_p, destFilterMatchMeter_p);
}

int32_t ETH_GetStreamGateStatusWrapper(
    uint32_t interfaceHandle,
    ETH_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    ETH_streamGateStatus_t *dest_p)
{
  ETH_streamGateStatus_t dest = {0};
  *dest_p = dest;
  return ETH_GetStreamGateStatus(interfaceHandle,
                                 mac,
                                 streamGateInstanceTable_p,
                                 dest_p);
}

int32_t ETH_GetFlowMeterStatusWrapper(
    uint32_t interfaceHandle,
    ETH_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    ETH_flowMeterStatus_t *dest_p)
{
  ETH_flowMeterStatus_t dest = {0};
  *dest_p = dest;
  return ETH_GetFlowMeterStatus(interfaceHandle,
                                mac,
                                flowMeterInstanceTable_p,
                                dest_p);
}

#endif

// what data array data for SES Per Stream Filtering and Policing
const RPC_whatData_t CCPsfpWhatDataArray[] = {
  { "CCPSFPGetStats", CCPSFPGetStatsTargetOP_1, (API_Func_fp_t)ETH_GetPsfpStatsWrapper, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_n32} },                                          //request provides 2 arg
    { RPC_VAR, 3, {RPC_data_bv, RPC_data_bv, RPC_data_bv} },                               //response
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_rv, RPC_data_rv} }     //pass in arg to call API
  },
  { "CCPSFPGetStreamFilterIndex", CCPSFPGetStreamFilterIndexTargetOP_1, (API_Func_fp_t)ETH_GetStreamFilterIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },
  { "CCPSFPReturnStreamFilterIndex", CCPSFPReturnStreamFilterIndexTargetOP_1, (API_Func_fp_t)ETH_ReturnStreamFilterIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} }
  },
  { "CCPSFPSetStreamFilterActive", CCPSFPSetStreamFilterActiveTargetOP_1, (API_Func_fp_t)ETH_SetStreamFilterActive, RPC_data_n32,
    { RPC_VAR, 5, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "CCPSFPRemoveStreamFilter", CCPSFPRemoveStreamFilterTargetOP_1, (API_Func_fp_t)ETH_RemoveStreamFilter, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "CCPSFPGetStreamFilterStatus", CCPSFPGetStreamFilterStatusTargetOP_1, (API_Func_fp_t)ETH_GetStreamFilterStatus, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} }
  },
  { "CCPSFPGetStreamGateIndex", CCPSFPGetStreamGateIndexTargetOP_1, (API_Func_fp_t)ETH_GetStreamGateIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },
  { "CCPSFPReturnStreamGateIndex", CCPSFPReturnStreamGateIndexTargetOP_1, (API_Func_fp_t)ETH_ReturnStreamGateIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} }
  },
  { "CCPSFPSetStreamGateActive", CCPSFPSetStreamGateActiveTargetOP_1, (API_Func_fp_t)ETH_SetStreamGateActive, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "CCPSFPRemoveStreamGate", CCPSFPRemoveStreamGateTargetOP_1, (API_Func_fp_t)ETH_RemoveStreamGate, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "CCPSFPGetStreamGateStatus", CCPSFPGetStreamGateStatusTargetOP_1, (API_Func_fp_t)ETH_GetStreamGateStatusWrapper, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_rv} }
  },
  { "CCPSFPGetStreamGateOperational", CCPSFPGetStreamGateOperationalTargetOP_1, (API_Func_fp_t)ETH_GetStreamGateOperational, RPC_data_n32,
    { RPC_VAR, 3,{ RPC_data_n32, RPC_data_n32, RPC_data_n32 } },
    { RPC_VAR, 1,{ RPC_data_bv } },
    { RPC_NA, 4,{ RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_rv } }
  },
  { "CCPSFPGetFlowMeterIndex", CCPSFPGetFlowMeterIndexTargetOP_1, (API_Func_fp_t)ETH_GetFlowMeterIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },
  { "CCPSFPReturnFlowMeterIndex", CCPSFPReturnFlowMeterIndexTargetOP_1, (API_Func_fp_t)ETH_ReturnFlowMeterIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} }
  },
  { "CCPSFPSetFlowMeterActive", CCPSFPSetFlowMeterActiveTargetOP_1, (API_Func_fp_t)ETH_SetFlowMeterActive, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "CCPSFPRemoveFlowMeter", CCPSFPRemoveFlowMeterTargetOP_1, (API_Func_fp_t)ETH_RemoveFlowMeter, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "CCPSFPGetFlowMeterStatus", CCPSFPGetFlowMeterStatusTargetOP_1, (API_Func_fp_t)ETH_GetFlowMeterStatusWrapper, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} }
  },
  { "CCPSFPSetFlowMeterWaitTime", CCPSFPSetFlowMeterWaitTimeTargetOP_1, (API_Func_fp_t)ETH_SetFlowMeterWaitTime, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "CCPSFPDisableFlowMeter", CCPSFPDisableFlowMeterTargetOP_1, (API_Func_fp_t)ETH_DisableFlowMeter, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "CCPSFPEnableFlowMeter", CCPSFPEnableFlowMeterTargetOP_1, (API_Func_fp_t)ETH_EnableFlowMeter, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES psfp descriptor set structure
RPC_API_setDescriptor_t g_ccPsfpDescData = {
  1,    // majorVersion
  0,    // minorVersion

  CCPsfpSmpMsgCallback,             // call back function pointer
  (SMP_service_t)CC_PSFP_SERVICE_CODE, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_PSFP_TARGET_ID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CCPsfpWhatDataArray,
    NULL  // end of list
  }
};
