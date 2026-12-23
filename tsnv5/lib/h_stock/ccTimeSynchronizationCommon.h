/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#ifndef __CC_TIME_SYNC_COMMON_H__
#define __CC_TIME_SYNC_COMMON_H__

#include <stdint.h>

// API 1 header file, covers Manager #1
//   file declares time sync specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// defines specific to this API Set
//   the service code:
#define CC_timeSyncServiceCode   SMP_serviceSesTimeSync
                                  // TODO: need to define a set of these in smp-stk header
                                  // need one for each API Set
                                  // See JIRA issue DET-160
//------------------------------------------------------------------------------
//   the API Set descriptor data
extern RPC_API_setDescriptor_t  g_ccTimeSyncDescData; // this is used at initialization time
                                                  // to register the side specific SMP callback
                                                  // on the server it also registers the API descriptor data
//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t CCTimeSyncSmpMsgCallback(ccID_t ccId,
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
#define CC_TimeSync_TargetID                           ((int32_t)0)

// set of Family OP codes
typedef enum {
  CC_PtpStart_TargetOP_1,
  CC_PtpInitCmlds_TargetOP_1,
  CC_PtpCreatePtpInstance_TargetOP_1,
  CC_PtpDeletePtpInstance_TargetOP_1,
  CC_PtpGetNumberPtpInstances_TargetOP_1,
  CC_PtpGetPtpInstanceIndexes_TargetOP_1,
  CC_PtpGetNumberLinkPorts_TargetOP_1,
  CC_PtpSetDefaultDs_TargetOP_1,
  CC_PtpGetDefaultDs_TargetOP_1,
  CC_PtpGetCurrentDs_TargetOP_1,
  CC_PtpGetParentDs_TargetOP_1,
  CC_PtpGetTimePropertiesDs_TargetOP_1,
  CC_PtpSetPathTraceDs_TargetOP_1,
  CC_PtpGetPathTraceDs_TargetOP_1,
  CC_PtpSetPortDs_TargetOP_1,
  CC_PtpGetPortDs_TargetOP_1,
  CC_PtpSetTimestampCorrectionPortDs_TargetOP_1,
  CC_PtpGetTimestampCorrectionPortDs_TargetOP_1,
  CC_PtpGetDescriptionPortDs_TargetOP_1,
  CC_PtpGetPortStatisticsDs_TargetOP_1,
  CC_PtpSetExternalPortConfigPortDs_TargetOP_1,
  CC_PtpGetExternalPortConfigPortDs_TargetOP_1,
  CC_PtpGetCommonServicesPortDs_TargetOP_1,
  CC_PtpGetCmldsDefaultDs_TargetOP_1,
  CC_PtpSetCmldsLinkPortDs_TargetOP_1,
  CC_PtpGetCmldsLinkPortDs_TargetOP_1,
  CC_PtpGetCmldsLinkPortStatisticsDs_TargetOP_1,
  CC_PtpSetCmldsAsymmetryMeasurementModeDs_TargetOP_1,
  CC_PtpGetCmldsAsymmetryMeasurementModeDs_TargetOP_1,
  CC_PtpSetXmitPriority_TargetOP_1,
  CC_PtpGetXmitPriority_TargetOP_1,
} CC_ptpTargetOpCodes_t;


//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CC_TimeSync_WhatDataArray[];

#endif   // __CC_TIME_SYNC_COMMON_H__