/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#ifndef __SES_PSFP_COMMON_H__
#define __SES_PSFP_COMMON_H__

#include <stdint.h>

// PSFP RPC header file
//   file declares PSFP specific RPC data such as service/target
//   ID/target OP codes, 'what' data struct externs, etc.
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// Defines service code specific to this API Set
#define CC_PSFP_SERVICE_CODE   SMP_serviceSesPsfp



//------------------------------------------------------------------------------
// The API Set descriptor data
// this is used at initialization time to register the side specific
// SMP callback on the server. It also registers the API descriptor data
extern RPC_API_setDescriptor_t g_ccPsfpDescData;

//------------------------------------------------------------------------------
//   the function prototype for the SMP callback for this API Set
int32_t CCPsfpSmpMsgCallback(ccID_t ccId,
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
#define CC_PSFP_TARGET_ID                            ((int32_t)0)

// set of Family OP codes
enum {
  CCPSFPGetStatsTargetOP_1,
  CCPSFPGetStreamFilterIndexTargetOP_1,
  CCPSFPReturnStreamFilterIndexTargetOP_1,
  CCPSFPSetStreamFilterActiveTargetOP_1,
  CCPSFPRemoveStreamFilterTargetOP_1,
  CCPSFPGetStreamFilterStatusTargetOP_1,
  CCPSFPGetStreamGateIndexTargetOP_1,
  CCPSFPReturnStreamGateIndexTargetOP_1,
  CCPSFPSetStreamGateActiveTargetOP_1,
  CCPSFPRemoveStreamGateTargetOP_1,
  CCPSFPGetStreamGateStatusTargetOP_1,
  CCPSFPGetStreamGateOperationalTargetOP_1,
  CCPSFPGetFlowMeterIndexTargetOP_1,
  CCPSFPReturnFlowMeterIndexTargetOP_1,
  CCPSFPSetFlowMeterActiveTargetOP_1,
  CCPSFPRemoveFlowMeterTargetOP_1,
  CCPSFPGetFlowMeterStatusTargetOP_1,
  CCPSFPSetFlowMeterWaitTimeTargetOP_1,
  CCPSFPDisableFlowMeterTargetOP_1,
  CCPSFPEnableFlowMeterTargetOP_1
};

//   the what data pointers for API Family within this API Set
extern const RPC_whatData_t CCPsfpWhatDataArray[];

#endif
