/*
*  Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __SES_LLDP_COMMON_H__
#define __SES_LLDP_COMMON_H__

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
#define SES_lldpServiceCode   SMP_serviceSesLldp

//------------------------------------------------------------------------------
//   the API Set descriptor data
extern RPC_API_setDescriptor_t  SES_lldp_descData_g; // this is used at initialization time
                                                     // to register the side specific SMP callback
                                                     // on the server it also registers the API descriptor data
//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_Lldp_SmpMsgCallback(sesID_t sesId,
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
#define SES_Lldp_TargetID                         ((int32_t)0)

// set of Family OP codes
typedef enum {
  LLDP_Init_TargetOP,
  LLDP_Start_TargetOP,
  LLDP_SendNow_TargetOP,
  LLDP_GetActivePeerIds_TargetOP,
  LLDP_GetAdminConfig_TargetOP,
  LLDP_SetAdminConfig_TargetOP,
  LLDP_UpdateTxTlv_TargetOP,
  LLDP_RemoveTxTlv_TargetOP,
  LLDP_QueryTxTlv_TargetOP,
  LLDP_QueryRxTlv_TargetOP,
  LLDP_TxEnable_TargetOP,
  LLDP_TxEnabled_TargetOP,
  LLDP_RxEnable_TargetOP,
  LLDP_RxEnabled_TargetOP,
  LLDP_GetLocalSystemData_TargetOP,
  LLDP_GetRemoteStatistics_TargetOP,
  LLDP_GetTxStatistics_TargetOP,
  LLDP_GetRxStatistics_TargetOP,
  LLDP_GetPortMac_TargetOP,
  LLDP_SetPortMac_TargetOP,
  LLDP_SetXmitPriority_TargetOP,
  LLDP_GetXmitPriority_TargetOP,
  LLDP_ClrRemoteStatistics_TargetOP,
  LLDP_ClrTxStatistics_TargetOP,
  LLDP_ClrRxStatistics_TargetOP
}SES_lldpTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Lldp_WhatDataArray[];

#endif   // __SES_LLDP_COMMON_H__

