/*
*  Copyright (c) 2021 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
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
#include "RPC_defines.h"
#include "SES_psfp.h"
#include "SES_psfp_common.h"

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
const RPC_whatData_t SES_Psfp_WhatDataArray[] = {
  { "SES_PSFP_GetStats", SES_PSFP_GetStats_TargetOP_1, (API_Func_fp_t)ETH_GetPsfpStatsWrapper, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_n32} },                                          //request provides 2 arg
    { RPC_VAR, 3, {RPC_data_bv, RPC_data_bv, RPC_data_bv} },                               //response
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_rv, RPC_data_rv, RPC_data_rv} }     //pass in arg to call API
  },
  { "SES_PSFP_GetStreamFilterIndex", SES_PSFP_GetStreamFilterIndex_TargetOP_1, (API_Func_fp_t)ETH_GetStreamFilterIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },
  { "SES_PSFP_ReturnStreamFilterIndex", SES_PSFP_ReturnStreamFilterIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnStreamFilterIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} }
  },
  { "SES_PSFP_SetStreamFilterActive", SES_PSFP_SetStreamFilterActive_TargetOP_1, (API_Func_fp_t)ETH_SetStreamFilterActive, RPC_data_n32,
    { RPC_VAR, 5, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 5, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "SES_PSFP_RemoveStreamFilter", SES_PSFP_RemoveStreamFilter_TargetOP_1, (API_Func_fp_t)ETH_RemoveStreamFilter, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "SES_PSFP_GetStreamFilterStatus", SES_PSFP_GetStreamFilterStatus_TargetOP_1, (API_Func_fp_t)ETH_GetStreamFilterStatus, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} }
  },
  { "SES_PSFP_GetStreamGateIndex", SES_PSFP_GetStreamGateIndex_TargetOP_1, (API_Func_fp_t)ETH_GetStreamGateIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },
  { "SES_PSFP_ReturnStreamGateIndex", SES_PSFP_ReturnStreamGateIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnStreamGateIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} }
  },
  { "SES_PSFP_SetStreamGateActive", SES_PSFP_SetStreamGateActive_TargetOP_1, (API_Func_fp_t)ETH_SetStreamGateActive, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "SES_PSFP_RemoveStreamGate", SES_PSFP_RemoveStreamGate_TargetOP_1, (API_Func_fp_t)ETH_RemoveStreamGate, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "SES_PSFP_GetStreamGateStatus", SES_PSFP_GetStreamGateStatus_TargetOP_1, (API_Func_fp_t)ETH_GetStreamGateStatusWrapper, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_rv} }
  },
  { "SES_PSFP_GetStreamGateOperational", SES_PSFP_GetStreamGateOperational_TargetOP_1, (API_Func_fp_t)ETH_GetStreamGateOperational, RPC_data_n32,
    { RPC_VAR, 3,{ RPC_data_n32, RPC_data_n32, RPC_data_n32 } },
    { RPC_VAR, 1,{ RPC_data_bv } },
    { RPC_NA, 4,{ RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_rv } }
  },
  { "SES_PSFP_GetFlowMeterIndex", SES_PSFP_GetFlowMeterIndex_TargetOP_1, (API_Func_fp_t)ETH_GetFlowMeterIndex, RPC_data_n32,
    { 5, 2, {RPC_data_n32, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_n8} }
  },
  { "SES_PSFP_ReturnFlowMeterIndex", SES_PSFP_ReturnFlowMeterIndex_TargetOP_1, (API_Func_fp_t)ETH_ReturnFlowMeterIndex, RPC_data_n32,
    { 6, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n8, RPC_data_n8} }
  },
  { "SES_PSFP_SetFlowMeterActive", SES_PSFP_SetFlowMeterActive_TargetOP_1, (API_Func_fp_t)ETH_SetFlowMeterActive, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "SES_PSFP_RemoveFlowMeter", SES_PSFP_RemoveFlowMeter_TargetOP_1, (API_Func_fp_t)ETH_RemoveFlowMeter, RPC_data_n32,
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { 12, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "SES_PSFP_GetFlowMeterStatus", SES_PSFP_GetFlowMeterStatus_TargetOP_1, (API_Func_fp_t)ETH_GetFlowMeterStatusWrapper, RPC_data_n32,
    { RPC_VAR, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 4, {RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_brv} }
  },
  { "SES_PSFP_SetFlowMeterWaitTime", SES_PSFP_SetFlowMeterWaitTime_TargetOP_1, (API_Func_fp_t)ETH_SetFlowMeterWaitTime, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_n32} }
  },
  { "SES_PSFP_DisableFlowMeter", SES_PSFP_DisableFlowMeter_TargetOP_1, (API_Func_fp_t)ETH_DisableFlowMeter, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },
  { "SES_PSFP_EnableFlowMeter", SES_PSFP_EnableFlowMeter_TargetOP_1, (API_Func_fp_t)ETH_EnableFlowMeter, RPC_data_n32,
    { RPC_VAR, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_bv} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}  // null string terminates the list
};

// SES psfp descriptor set structure
RPC_API_setDescriptor_t SES_psfp_descData_g = {
  1,    // majorVersion
  0,    // minorVersion

  SES_Psfp_SmpMsgCallback,             // call back function pointer
  (SMP_service_t)SES_psfpServiceCode, // SMP service code for this API Set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    SES_Psfp_TargetID,
    RPC_END_FLAG  // end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    SES_Psfp_WhatDataArray,
    NULL  // end of list
  }
};
