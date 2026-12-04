/*
 *  Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc.
 *  and its licensors.
 *
 */

#ifndef __SES_MRP_COMMON_H__
#define __SES_MRP_COMMON_H__

#include <stdint.h>

#include "RPC_defines.h"
// API 1 header file, covers Manager #1
//   file declares API 1 specific RPC data such as service/target ID/target
//   OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// defines specific to this API Set
//   the service code:
#define SES_mrpServiceCode   SMP_serviceSesMrp

//------------------------------------------------------------------------------
// the API Set descriptor data
// this is used at initialization time
// to register the side specific SMP callback
// on the server it also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_mrp_descData_g;

//--------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_MRP_SmpMsgCallback(sesID_t sesId,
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
#define SES_MRP_TargetID                              ((int32_t)0)

// set of Family OP codes
typedef enum {
  SES_MrpStart_TargetOP,
  SES_MrpGetInstanceConfig_TargetOP,
  SES_MrpSetInstanceConfig_TargetOP,
  SES_MrpGetRingPortInfo_TargetOP,
  SES_MrpSetRingPorts_TargetOP,
  SES_MrpGetBestManagerInfo_TargetOP,
  SES_MrpGetDomainStatistics_TargetOP,
  SES_MrpGetDomainError_TargetOP,
  SES_MrpClearDomainError_TargetOP,
  SES_MrpResetRoundTripDelays_TargetOP,
  SES_MrpSetXmitPriority_TargetOP,
  SES_MrpGetXmitPriority_TargetOP,
  SES_MrpVerifyEnabled_TargetOP
} SES_mrpTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_MRP_WhatDataArray[];

#endif   // __SES_MRP_COMMON_H__
