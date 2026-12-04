/*
*  Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __SES_PREEMPTION_COMMON_H__
#define __SES_PREEMPTION_COMMON_H__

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
#define SES_preemptionServiceCode   SMP_serviceSesPreemption
                                  // TODO: need to define a set of these in smp-stk header
                                  // need one for each API Set
                                  // See JIRA issue DET-160
//------------------------------------------------------------------------------
//   the API Set descriptor data
extern RPC_API_setDescriptor_t  SES_preemption_descData_g; // this is used at initialization time
                                                    // to register the side specific SMP callback
                                                    // on the server it also registers the API descriptor data
//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_Preemption_SmpMsgCallback(sesID_t sesId,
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
#define SES_Preemption_TargetID                       ((int32_t)0)

// set of Family OP codes
typedef enum {
  PREEMPT_SetSupport_TargetOP,
  PREEMPT_SetIgnorePeer_TargetOP,
  PREEMPT_SetMinFragmentSize_TargetOP,
  PREEMPT_SetVerifyPeriod_TargetOP,
  PREEMPT_SetVerifyDisable_TargetOP,
  PREEMPT_SetExpressQueueMask_TargetOP,
  PREEMPT_GetSupport_TargetOP,
  PREEMPT_GetIgnorePeer_TargetOP,
  PREEMPT_GetMinFragmentSize_TargetOP,
  PREEMPT_GetVerifyPeriod_TargetOP,
  PREEMPT_GetVerifyDisable_TargetOP,
  PREEMPT_GetExpressQueueMask_TargetOP,
  PREEMPT_GetActive_TargetOP,
  PREEMPT_GetVerifyStatus_TargetOP,
  PREEMPT_GetPeerEnable_TargetOP,
  PREEMPT_GetPeerSupported_TargetOP,
  PREEMPT_GetPeerActive_TargetOP,
  PREEMPT_ProcessSettings_TargetOP,
  PREEMPT_GetState_TargetOP,
  PREEMPT_GetConfig_TargetOP,
  PREEMPT_SetConfig_TargetOP,
  PREEMPT_SyncAECTLV_TargetOP,
  PREEMPT_GetStats_TargetOP,
  PREEMPT_ClrStats_TargetOP
}SES_preemptionTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Preemption_WhatDataArray[];

#endif   // __SES_PREEMPTION_COMMON_H__

