/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

#ifndef __SES_EVENT_COMMON_H__
#define __SES_EVENT_COMMON_H__

#include <stdint.h>

#include "RPC_defines.h"
// This file declares EVENT specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define SES_eventServiceCode SMP_serviceSesEvent

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_event_descData_g;

//---------------------------------------------------------------
// the function prototype for the SMP         callback for this API Set
int32_t SES_Event_SmpMsgCallback(sesID_t sesId,
                                 uint8_t function,
                                 uint16_t size,
                                 void *data_p);

int SES_EventCallback(sesID_t sesId,
                      uint8_t function,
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
#define SES_Event_TargetID ((int32_t)0)

// set of Family OP codes
typedef enum{
  SES_SubscribeEvent_TargetOP_1,
  SES_EventCallback_TargetOP,
}SES_eventTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Event_WhatDataArray[];

#endif
