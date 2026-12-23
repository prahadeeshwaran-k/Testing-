/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

#ifndef CC_FRAME_API_COMMON_H
#define CC_FRAME_API_COMMON_H

#include <stdint.h>

#include "ccRpcDefines.h"
// This file declares FRAME_API specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define CC_frameApiServiceCode SMP_serviceSesFrameApi

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  g_ccFrameApiDescData;

//---------------------------------------------------------------
// the function prototype for the SMP callback for this API Set
int32_t CCFrameApiSmpMsgCallback(ccID_t ccId,
                                   uint8_t function,
                                   uint16_t size,
                                   void *data_p);

int CCTxTimestampCallback(uint8_t function,
                            uint16_t size,
                            void *data_p);

int CCRxTimestampCallback(uint8_t function,
                            uint16_t size,
                            void *data_p);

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
#define CC_FrameApi_TargetID ((int32_t)0)

// set of Family OP codes
typedef enum{
  CC_XmitFrame_TargetOP_1,
  CC_RxSesFramesByMac_TargetOP_1,
  CC_RxSesFramesByEtype_TargetOP_1,
  CC_RxSesFramesByEtypeOnly_TargetOP_1,
  CCTxTimestampCallback_TargetOp,
  CCRxTimestampCallback_TargetOp,
}CC_frameApiTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CC_FrameApi_WhatDataArray[];

#endif
