/*
*  Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

/* Exclusionary ifdef */
#ifndef __SES_FRER_API_COMMON_H__
#define __SES_FRER_API_COMMON_H__

#include <stdint.h>

#include "RPC_defines.h"
// This file declares FRER specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define SES_frerServiceCode   SMP_serviceSesFrer

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  SES_frer_descData_g;

//---------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t SES_Frer_SmpMsgCallback(sesID_t sesId,
                                uint8_t function,
                                uint16_t size,
                                void *data_p);

// defines specific to the individual functions within this API Set
#define SES_Frer_TargetID                         ((int32_t) 0)

// set of Family OP codes
typedef enum {
  SES_TxPortSetTxXformEntry_TargetOP_1,
  SES_TxPortGetTxXformEntry_TargetOP_1,
  SES_GetTxTransformIndex_TargetOP_1,
  SES_ReturnTxTransformIndex_TargetOP_1,
  SES_GetSeqGenAlgIndex_TargetOP_1,
  SES_ReturnSeqGenAlgIndex_TargetOP_1,
  SES_ConfigureTalkerProxyForStream_TargetOP,
  SES_RemoveTalkerProxyForStream_TargetOP,
  SES_ConfigureListenerProxyForStream_TargetOP,
  SES_RemoveListenerProxyForStream_TargetOP,
  SES_ConfigureRelaySystemForStream_TargetOP,
  SES_RemoveRelaySystemForStream_TargetOP,
  SES_GetSequenceRecoveryStatistics_TargetOP,
  SES_GetFullSequenceRecoveryStatistics_TargetOP,
} SES_frerTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t SES_Frer_WhatDataArray[];

#endif   // __SES_FRER_API_COMMON_H__
