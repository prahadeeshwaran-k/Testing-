/*
 * Copyright (c) 2022 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

#ifndef __SES_FRAME_API_COMMON_H__
#define __SES_FRAME_API_COMMON_H__

#include <stdint.h>

#include "RPC_defines.h"
// This file declares FRAME_API specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define SES_frameApiServiceCode SMP_serviceSesFrameApi

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_frame_api_descData_g;

//---------------------------------------------------------------
// the function prototype for the SMP callback for this API Set
int32_t SES_FrameApiSmpMsgCallback(sesID_t sesId,
                                   uint8_t function,
                                   uint16_t size,
                                   void *data_p);

int32_t SES_TxTimestampCallback(sesID_t sesId,
                                uint32_t operation,
                                uint32_t outputSize,
                                uint8_t *data_p);

int32_t SES_RxTimestampCallback(sesID_t sesId,
                                uint32_t operation,
                                uint32_t outputSize,
                                uint8_t *data_p);

// Note regarding SMP callback function implementation:
// on each side (client/server) there is only one functional SMP callback
// per API Set (SMP service code) but there will be two different
// implementations, (both will be contained within the ses-proxy-srv)
// each will have the same name but will serve different purposes.
// The server's will receive request messages and will call the proxied
// API function, the client's will receive the response message generated
// after the API call has been completed. The functions will share this
// prototype. This way the side specific function pointer can be placed
// into the API descriptor's initialization data structure at compile time.

// defines specific to the individual functions within this API set
#define SES_FrameApi_TargetID ((int32_t)0)

// set of Family OP codes
typedef enum{
  SES_XmitFrame_TargetOP_1,
  SES_RxSesFramesByMac_TargetOP_1,
  SES_RxSesFramesByEtype_TargetOP_1,
  SES_RxSesFramesByEtypeOnly_TargetOP_1,
  SES_TxTimestampCallback_TargetOp,
  SES_RxTimestampCallback_TargetOp,
  SES_SetCollectorQueuePriority_TargetOp,
  SES_GetCollectorQueuePriority_TargetOp,
}SES_frameApiTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_FrameApi_WhatDataArray[];

#endif
