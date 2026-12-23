/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"

#include "../h_stock/ccLldpCommon.h"
#include "../h_stock/ccPreemptionCommon.h"
#include "../h_stock/ccSwitchCommon.h"
#include "../h_stock/ccSwitchTimeCommon.h"
#include "../h_stock/ccTimeSynchronizationCommon.h"
#include "../h_stock/ccScheduledTrafficCommon.h"
#include "../h_stock/ccVlanCommon.h"
#include "../h_stock/ccFrameApiCommon.h"
#include "../h_stock/ccEventCommon.h"
#include "../h_stock/ccStreamCommon.h"
#include "../h_stock/ccLogicalMacCommon.h"
#include "../h_stock/ccPrpHsrCommon.h"
#include "../h_stock/ccPsfpCommon.h"
#include "../h_stock/ccSendListCommon.h"
#include "../h_stock/ccMrpCommon.h"
#include "../h_stock/ccFrerCommon.h"
#include "../h_stock/ccIgmpCommon.h"
#include "../h_stock/ccMstpCommon.h"

// End Includes ***************************************************************

// Global Variables (externs, globals, static globals) ************************
// ----------------------------------------------------------------------------
// list of supported API Sets in this version of the ses-proxy-srv
RPC_API_setDescriptor_t* RPC_supportedApiSets_g[] = {
  &g_ccPreemptionDescData,
  &g_ccSwitchDescData,
  &g_ccSwitchTimeDescData,
  &g_ccTimeSyncDescData,
  &g_ccScheduledTrafficDescData,
  &g_ccVlanDescData,
  &g_ccFrameApiDescData,
  &g_ccEventDescData,
  &g_ccStreamDescData,
  &g_ccLogicalMacDescData,
  &g_ccLldpDescData,
  &g_ccPrpHsrDescData,
  &g_ccPsfpDescData,
  &g_ccSendListDescData,
  &g_ccMrpDescData,
  &g_ccFrerDescData,
  &g_ccIgmpDescData,
  &g_ccMstpDescData,
  // add more API Set dsescriptors here....
  // (these come from API Set source files)

  NULL, // null pointer to mark the end
};

// ----------------------------------------------------------------------------
// End Global Variables *******************************************************
