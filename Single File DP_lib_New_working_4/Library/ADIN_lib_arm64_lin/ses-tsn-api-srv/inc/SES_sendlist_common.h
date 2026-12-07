/*
*  Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __SES_SENDLIST_COMMON_H__
#define __SES_SENDLIST_COMMON_H__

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
#define SES_sendListServiceCode   SMP_serviceSesSendList

//------------------------------------------------------------------------------
// the API Set descriptor data
// this is used at initialization time
// to register the side specific SMP callback
// on the server it also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_sendList_descData_g;

//--------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_SendList_SmpMsgCallback(sesID_t sesId,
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
#define SES_SendList_TargetID                         ((int32_t)0)

// set of Family OP codes
typedef enum {
  SES_SendListCreate_TargetOP,
  SES_SublistCreate_TargetOP,
  SES_RegisterFrame_TargetOP,
  SES_AddFrameToSublist_TargetOP,
  SES_SendListStart_TargetOP,
  SES_UpdateRegisteredFrame_TargetOP,
  SES_StopRegisteredFrame_TargetOP
}SES_sendListTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_SendList_WhatDataArray[];

#endif   // __SES_SENDLIST_COMMON_H__
