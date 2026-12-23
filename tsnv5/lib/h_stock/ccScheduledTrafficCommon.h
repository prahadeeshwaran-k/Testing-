/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

#ifndef __SES_SCHEDULED_TRAFFIC_COMMON_H__
#define __SES_SCHEDULED_TRAFFIC_COMMON_H__

#include <stdint.h>

#include "../h_stock/ccRpcDefines.h"
// This file declares SCHEDULED_TRAFFIC specific RPC data such as service/target
// ID/target OP codes, 'what' data struct externs, etc.
// This file is used on the client and the server

//---------------------------------------------------------------
// Defines service code specific to this API set
#define CC_SCHEDULED_TRAFFIC_SERVICE_CODE SMP_serviceSesScheduledTraffic

//---------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t g_ccScheduledTrafficDescData;

//---------------------------------------------------------------
// the function prototype for the SMP callback for this API Set
int32_t CCScheduledTrafficSmpMsgCallback(ccID_t ccId,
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
#define CC_SCHEDULED_TRAFFIC_TARGET_ID ((int32_t)0)

// set of Family OP codes
typedef enum{
  CC_QbvGetGateParameters_TargetOP_1,
  CC_QbvSetTrafficClassMap_TargetOP_1,
  CC_QbvSetQueueMaxSduTable_TargetOP_1,
  CC_QbvSetGateParameters_TargetOP_1,
  CC_QbvGetTrafficClassMap_TargetOP_1,
  CC_QbvGetQueueMaxSduTable_TargetOP_1,
  CC_QbvGetStats_TargetOP_1,
  CC_QbvGetGateOperational_TargetOP_1,
  CC_QbvClearStats_TargetOP_1,
}CC_scheduledTrafficTargetOpCodes_t;

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CCScheduledTrafficWhatDataArray[];

#endif
