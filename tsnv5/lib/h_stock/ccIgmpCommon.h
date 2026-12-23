/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

/* Exclusionary ifdef */
#ifndef __SES_IGMP_COMMON_H__
#define __SES_IGMP_COMMON_H__

#include "../h_stock/ccRpcDefines.h"
#include "../h/ccInterfaceManagement.h"

// This file declares IGMP specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define CC_IGMP_SERVICE_CODE   SMP_serviceSesIgmp
// defines specific to the individual functions within this API Set
#define CC_IGMP_TARGET_ID                         ((int32_t) 0)

// set of Family OP codes
typedef enum {
  CC_Enable_TargetOP_1,
  CC_Disable_TargetOP_1,
  CC_GroupTimeout_TargetOP_1,
  CC_RouterTimeout_TargetOP_1,
  CC_GetStatus_TargetOP_1
} CC_igmpTargetOpCodes_t;

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t g_ccIgmpDescData;

// the what data pointers for API Family within this API Set
extern const RPC_whatData_t CCIgmpWhatDataArray[];

//---------------------------------------------------------------
// The function prototype for the SMP callback for this API Set
int32_t CCIgmpSmpMsgCallback(
    ccID_t ccId,
    uint8_t function,
    uint16_t size,
    void *data_p);

#endif   // __SES_IGMP_COMMON_H__
