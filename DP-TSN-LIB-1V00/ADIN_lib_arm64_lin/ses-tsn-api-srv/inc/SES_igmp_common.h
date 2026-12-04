/*
*  Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

/* Exclusionary ifdef */
#ifndef __SES_IGMP_COMMON_H__
#define __SES_IGMP_COMMON_H__

#include "RPC_defines.h"
#include "SES_interface_management.h"

// This file declares IGMP specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define SES_igmpServiceCode   SMP_serviceSesIgmp
// defines specific to the individual functions within this API Set
#define SES_Igmp_TargetID                         ((int32_t) 0)

// set of Family OP codes
typedef enum {
  SES_Enable_TargetOP_1,
  SES_Disable_TargetOP_1,
  SES_GroupTimeout_TargetOP_1,
  SES_RouterTimeout_TargetOP_1,
  SES_GetStatus_TargetOP_1
} SES_igmpTargetOpCodes_t;

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_igmp_descData_g;

// the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Igmp_WhatDataArray[];

//---------------------------------------------------------------
// The function prototype for the SMP callback for this API Set
int32_t SES_Igmp_SmpMsgCallback(
    sesID_t sesId,
    uint8_t function,
    uint16_t size,
    void *data_p);

#endif   // __SES_IGMP_COMMON_H__