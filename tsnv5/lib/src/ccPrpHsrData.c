/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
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
#include "../h/ccPrpHsr.h"
#include "../h_stock/ccPrpHsrCommon.h"


#ifndef SERVER_SIDE
// On the client the RPC layer is not required to call the manager APIs so
// we do not need to link the ses-proxy-srv to the manager libraries
// instead we must provide a set of null pointers to allow the 'what data'
// to be created:
#define REDU_MGR_Start                      NULL
#define REDU_MGR_SetLreMacAddress           NULL
#define REDU_MGR_SetLrePortAdminStateA      NULL
#define REDU_MGR_SetLrePortAdminStateB      NULL
#define REDU_MGR_SetLreDuplicateDiscard     NULL
#define REDU_MGR_SetLreTransparentReception NULL
#define REDU_MGR_SetLreEvaluateSupervision  NULL
#define REDU_MGR_SetLreNodesTableClear      NULL
#define REDU_MGR_SetLreProxyNodeTableClear  NULL
#define REDU_MGR_SetLreDupListResideMaxTime NULL
#define REDU_MGR_AddVlanSupervisionFrame    NULL
#define REDU_MGR_GetLreStatus               NULL
#define REDU_MGR_GetLreStatistics           NULL
#define REDU_MGR_GetLreNodesEntry           NULL
#define REDU_MGR_VerifyReduExecuting        NULL
#define REDU_MGR_SetCutThroughForward       NULL
#define REDU_MGR_GetCutThroughForward       NULL
#define REDU_MGR_GetLreProxyNodeEntry       NULL
#define REDU_MGR_LreXmitFrame               NULL
#define REDU_MGR_SetSupMacAddress           NULL
#define REDU_MGR_GetSupMacAddress           NULL
#define REDU_MGR_SetLreHsrMode              NULL
#define REDU_MGR_SetHsrVlanId               NULL
#define REDU_MGR_GetHsrVlanId               NULL
#define REDU_MGR_ClearLreStatistics         NULL

#define ETH_GetDuplicateMode                NULL

#else
// On the server we do need to call the manager APIs so we need to consume
// the manager's header files and link in the manager libraries. Here we
// need to be able to reference the actual manager functions --  NULL
// pointers will not suffice:

#include "REDU_MGR_interface.h"
#include "ETH_ses_interface.h"

#endif

// what data array data for SES PRP_HSR
const RPC_whatData_t CCPrpHsrWhatDataArray[] = {
  {"CCHsrStart", CC_HsrStart_TargetOP_1, (API_Func_fp_t)REDU_MGR_Start, RPC_data_n32,
    { 30 + sizeof(MIB_PRP_HSR_lrePorts_t) + sizeof(MIB_PRP_HSR_rbInterlinkPorts_t), // total bytes of request parameters
      7,
      {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_mac, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 7, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_mac, RPC_data_n32} }
  },

  {"CCPrpStart", CC_PrpStart_TargetOP_1, (API_Func_fp_t)REDU_MGR_Start, RPC_data_n32,
    { 30 + sizeof(MIB_PRP_HSR_lrePorts_t) + sizeof(MIB_PRP_HSR_rbInterlinkPorts_t), // total bytes of request parameters
      7,
      {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_mac, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 7, {RPC_data_n32, RPC_data_n32, RPC_data_n32, RPC_data_bv, RPC_data_bv, RPC_data_mac, RPC_data_n32} }
  },

  {"CCSetLreMacAddress", CC_SetLreMacAddress_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreMacAddress, RPC_data_n32,
    { 6, 1, {RPC_data_mac} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_mac} }
  },

  {"CCSetLrePortAdminStateA", CC_SetLrePortAdminStateA_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLrePortAdminStateA, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetLrePortAdminStateB", CC_SetLrePortAdminStateB_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLrePortAdminStateB, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetLreDuplicateDiscard", CC_SetLreDuplicateDiscard_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreDuplicateDiscard, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetLreTransparentReception", CC_SetLreTransparentReception_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreTransparentReception, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetLreEvaluateSupervision", CC_SetLreEvaluateSupervision_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreEvaluateSupervision, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetLreNodesTableClear", CC_SetLreNodesTableClear_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreNodesTableClear, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  { "CCSetLreProxyNodeTableClear", CC_SetLreProxyNodeTableClear_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreProxyNodeTableClear, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetLreDupListResideMaxTime", CC_SetLreDupListResideMaxTime_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreDupListResideMaxTime, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCAddVlanSupervisionFrame", CC_AddVlanSupervisionFrame_TargetOP_1, (API_Func_fp_t)REDU_MGR_AddVlanSupervisionFrame, RPC_data_n32,
    { 6, 4, {RPC_data_n16, RPC_data_n8, RPC_data_n16, RPC_data_n8} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 4, {RPC_data_n16, RPC_data_n8, RPC_data_n16, RPC_data_n8} }
  },

  {"CCGetLreStatus", CC_GetLreStatus_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetLreStatus, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_brv} }
  },

  {"CCGetLreStatistics", CC_GetLreStatistics_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetLreStatistics, RPC_data_n32,
    { RPC_VAR, 1, {RPC_data_brv} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_brv} }
  },

  {"CCGetLreNodesEntry", CC_GetLreNodesEntry_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetLreNodesEntry, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
  },

  { "CCVerifyReduExecuting", CC_VerifyReduExecuting_TargetOP_1, (API_Func_fp_t)REDU_MGR_VerifyReduExecuting, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { RPC_VAR, 1, {RPC_data_n8} },
    { RPC_NA, 1, {RPC_data_r8} }
  },

  {"CCGetHwDuplicateMode", CC_GetHwDuplicateMode_TargetOP_1, (API_Func_fp_t)ETH_GetDuplicateMode, RPC_data_n32,
    { 4 + 4, 2, {RPC_data_n32, RPC_data_n32} },
    { 4, 1, {RPC_data_n32} },
    { RPC_NA, 3, {RPC_data_n32, RPC_data_n32, RPC_data_r32} }
  },

  {"CCSetCutThroughForward", CC_SetCutThroughForward_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetCutThroughForward, RPC_data_n32,
    { 4, 1, {RPC_data_n32, RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32, RPC_data_n32} }
  },

  {"CCGetCutThroughForward", CC_GetCutThroughForward_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetCutThroughForward, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_rv} }
  },

  { "CCGetLreProxyNodeEntry", CC_GetLreProxyNodeEntry_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetLreProxyNodeEntry, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_rv} }
  },

  { "CCLreXmitFrame", CC_LreXmitFrame_TargetOP_1, (API_Func_fp_t)REDU_MGR_LreXmitFrame, RPC_data_n32,
    { RPC_VAR, 2, {RPC_data_n32, RPC_data_bv} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 2, {RPC_data_n32, RPC_data_bv} }
  },

  {"CCSetSupMacAddress", CC_SetSupMacAddress_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetSupMacAddress, RPC_data_n32,
    { 6, 1, {RPC_data_mac} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_mac} }
  },

  {"CCGetSupMacAddress", CC_GetSupMacAddress_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetSupMacAddress, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_rv} }
  },

  {"CCClearLreStatistics", CC_ClearLreStatistics_TargetOP_1, (API_Func_fp_t)REDU_MGR_ClearLreStatistics, RPC_data_n32,
    {0, 0, {RPC_data_notUsed} },
    {0, 0, {RPC_data_notUsed} },
    {RPC_NA, 0, {RPC_data_notUsed} }
  },

  { "CCSetLreHsrMode", CC_SetLreHsrMode_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetLreHsrMode, RPC_data_n32,
    { 4, 1 , {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCSetHsrVlanId", CC_SetHsrVlanId_TargetOP_1, (API_Func_fp_t)REDU_MGR_SetHsrVlanId, RPC_data_n32,
    { 4, 1, {RPC_data_n32} },
    { 0, 0, {RPC_data_notUsed} },
    { RPC_NA, 1, {RPC_data_n32} }
  },

  {"CCGetHsrVlanId", CC_GetHsrVlanId_TargetOP_1, (API_Func_fp_t)REDU_MGR_GetHsrVlanId, RPC_data_n32,
    { 0, 0, {RPC_data_notUsed} },
    { RPC_VAR, 1, {RPC_data_bv} },
    { RPC_NA, 1, {RPC_data_rv} }
  },

  {"", -1, 0, RPC_data_notUsed, {0}, {0}, {0}}// null string terminates the list
};

// SES PRP HSR descriptor set structure
RPC_API_setDescriptor_t g_ccPrpHsrDescData = {
  1,    //majorVersion
  0,    //minorVersion

  CCPrpHsrSmpMsgCallback,      //call back function pointer
  (SMP_service_t)CC_PRP_HSR_SERVICE_CODE, //SMP service code for this API set

  { // target ID array list [MAX_INTERFACES_PER_SERVICE]
    CC_PRP_HSR_TARGET_ID,
    RPC_END_FLAG  //end of list
  },

  { // what Data Array pointer list [MAX_INTERFACES_PER_SERVICE]
    CCPrpHsrWhatDataArray,
    NULL  // end of list
  }
};
