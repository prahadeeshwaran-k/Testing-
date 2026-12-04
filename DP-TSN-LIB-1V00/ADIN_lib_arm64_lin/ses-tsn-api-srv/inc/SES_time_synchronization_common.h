/*
*  Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __SES_TIME_SYNC_COMMON_H__
#define __SES_TIME_SYNC_COMMON_H__

#include <stdint.h>
#include "RPC_defines.h"

// API 1 header file, covers Manager #1
//   file declares time sync specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// defines specific to this API Set
//   the service code:
#define SES_timeSyncServiceCode   SMP_serviceSesTimeSync
                                  // TODO: need to define a set of these in smp-stk header
                                  // need one for each API Set
                                  // See JIRA issue DET-160
//------------------------------------------------------------------------------
//   the API Set descriptor data
extern RPC_API_setDescriptor_t  SES_timeSync_descData_g; // this is used at initialization time
                                                  // to register the side specific SMP callback
                                                  // on the server it also registers the API descriptor data
//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_TimeSync_SmpMsgCallback(sesID_t sesId,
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
#define SES_TimeSync_TargetID                           ((int32_t)0)

// set of Family OP codes
typedef enum {
  SES_PtpStart_TargetOP_1,
  SES_PtpInitCmlds_TargetOP_1,
  SES_PtpCreatePtpInstance_TargetOP_1,
  SES_PtpDeletePtpInstance_TargetOP_1,
  SES_PtpGetNumberPtpInstances_TargetOP_1,
  SES_PtpGetPtpInstanceIndexes_TargetOP_1,
  SES_PtpGetNumberLinkPorts_TargetOP_1,
  SES_PtpSetDefaultDs_TargetOP_1,
  SES_PtpGetDefaultDs_TargetOP_1,
  SES_PtpGetCurrentDs_TargetOP_1,
  SES_PtpGetParentDs_TargetOP_1,
  SES_PtpGetTimePropertiesDs_TargetOP_1,
  SES_PtpSetPathTraceDs_TargetOP_1,
  SES_PtpGetPathTraceDs_TargetOP_1,
  SES_PtpSetPortDs_TargetOP_1,
  SES_PtpGetPortDs_TargetOP_1,
  SES_PtpSetTimestampCorrectionPortDs_TargetOP_1,
  SES_PtpGetTimestampCorrectionPortDs_TargetOP_1,
  SES_PtpGetDescriptionPortDs_TargetOP_1,
  SES_PtpGetPortStatisticsDs_TargetOP_1,
  SES_PtpSetExternalPortConfigPortDs_TargetOP_1,
  SES_PtpGetExternalPortConfigPortDs_TargetOP_1,
  SES_PtpGetCommonServicesPortDs_TargetOP_1,
  SES_PtpGetCmldsDefaultDs_TargetOP_1,
  SES_PtpSetCmldsLinkPortDs_TargetOP_1,
  SES_PtpGetCmldsLinkPortDs_TargetOP_1,
  SES_PtpGetCmldsLinkPortStatisticsDs_TargetOP_1,
  SES_PtpSetCmldsAsymmetryMeasurementModeDs_TargetOP_1,
  SES_PtpGetCmldsAsymmetryMeasurementModeDs_TargetOP_1,
  SES_PtpSetXmitPriority_TargetOP_1,
  SES_PtpGetXmitPriority_TargetOP_1,
} SES_ptpTargetOpCodes_t;


//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_TimeSync_WhatDataArray[];

#endif   // __SES_TIME_SYNC_COMMON_H__