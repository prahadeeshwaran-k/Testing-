/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"

#include "SES_lldp_common.h"
#include "SES_preemption_common.h"
#include "SES_switch_common.h"
#include "SES_switch_time_common.h"
#include "SES_time_synchronization_common.h"
#include "SES_scheduled_traffic_common.h"
#include "SES_vlan_common.h"
#include "SES_frame_api_common.h"
#include "SES_event_common.h"
#include "SES_stream_common.h"
#include "SES_logical_mac_common.h"
#include "SES_prp_hsr_common.h"
#include "SES_psfp_common.h"
#include "SES_sendlist_common.h"
#include "SES_mrp_common.h"
#include "SES_frer_common.h"
#include "SES_igmp_common.h"
#include "SES_mstp_common.h"

// End Includes ***************************************************************

// Global Variables (externs, globals, static globals) ************************
// ----------------------------------------------------------------------------
// list of supported API Sets in this version of the ses-proxy-srv
RPC_API_setDescriptor_t* RPC_supportedApiSets_g[] = {
  &SES_preemption_descData_g,
  &SES_switch_descData_g,
  &SES_SwitchTime_descData_g,
  &SES_timeSync_descData_g,
  &SES_scheduled_traffic_descData_g,
  &SES_vlan_descData_g,
  &SES_frame_api_descData_g,
  &SES_event_descData_g,
  &SES_stream_descData_g,
  &SES_logicalMac_descData_g,
  &SES_lldp_descData_g,
  &SES_prpHsr_descData_g,
  &SES_psfp_descData_g,
  &SES_sendList_descData_g,
  &SES_mrp_descData_g,
  &SES_frer_descData_g,
  &SES_igmp_descData_g,
  &SES_mstp_descData_g,
  // add more API Set dsescriptors here....
  // (these come from API Set source files)

  NULL, // null pointer to mark the end
};

// ----------------------------------------------------------------------------
// End Global Variables *******************************************************
