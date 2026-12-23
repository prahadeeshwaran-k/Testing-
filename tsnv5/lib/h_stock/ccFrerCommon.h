/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

/* Exclusionary ifdef */
#ifndef CC_FRER_COMMON_H
#define CC_FRER_COMMON_H

#include <stdint.h>

#include "ccRpcDefines.h"
// This file declares FRER specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define CC_frerServiceCode   SMP_serviceSesFrer

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t  g_ccFrerDescData;

//---------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t CCFrerSmpMsgCallback(ccID_t ccId,
                                uint8_t function,
                                uint16_t size,
                                void *data_p);

// defines specific to the individual functions within this API Set
#define CC_Frer_TargetID                         ((int32_t) 0)

// set of Family OP codes
typedef enum {
  CC_TxPortSetTxXformEntry_TargetOP_1,
  CC_TxPortGetTxXformEntry_TargetOP_1,
  CC_GetTxTransformIndex_TargetOP_1,
  CC_ReturnTxTransformIndex_TargetOP_1,
  CC_GetSeqGenAlgIndex_TargetOP_1,
  CC_ReturnSeqGenAlgIndex_TargetOP_1,
  CC_ConfigureTalkerProxyForStream_TargetOP,
  CC_RemoveTalkerProxyForStream_TargetOP,
  CC_ConfigureListenerProxyForStream_TargetOP,
  CC_RemoveListenerProxyForStream_TargetOP,
  CC_ConfigureRelaySystemForStream_TargetOP,
  CC_RemoveRelaySystemForStream_TargetOP,
  CC_GetSequenceRecoveryStatistics_TargetOP,
} CC_frerTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CC_Frer_WhatDataArray[];

#endif /* CC_FRER_COMMON_H */
