/*
 * Copyright (c) 2022 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

// FRAME_API source file,
// contains side specific SMP Message Callback functions for FRAME_API
//
// This file is used on the server and the client

#include <stddef.h>
#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"
#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_macros.h"
#include "SES_frame_api_common.h"

#ifndef SERVER_SIDE

#include "RPC_client_process.h"

//----------------------------------------------------------
// Client side API implementation, particular to this API Set
int32_t SES_FrameApiSmpMsgCallback(sesID_t sesId,
                                   uint8_t function,
                                   uint16_t size,
                                   void *data_p)
{
  int32_t rv = RPC_ERROR;
  /* eliminate warnings for unused parameters */
  (void)size;
 
  uint8_t* i_p = (uint8_t*)data_p;    // point to received message at sequence number
  uint32_t sequenceNumber = Pull32(&i_p);   // extract sequence number
  int32_t resultCode = (int32_t)Pull32(&i_p);        // extract result code
  int32_t reservedWord = (int32_t)Pull32(&i_p);      // extract reserved word
  uint32_t targetOp = Pull32(&i_p);         // extract target op
  uint32_t outParameterSize = Pull32(&i_p); // extract parameter size (may be zero)
                                      // i_p now points to the outParameterData but this
                                      // is only valid if outParameterSize is non-zero
  uint8_t* outParameterData_p = NULL;
  if (outParameterSize) {
    outParameterData_p = (uint8_t*)i_p;
    if (targetOp == SES_TxTimestampCallback_TargetOp) {
      rv = SES_TxTimestampCallback(sesId, targetOp, outParameterSize, outParameterData_p);
    } else if (targetOp == SES_RxTimestampCallback_TargetOp) {
      rv = SES_RxTimestampCallback(sesId, targetOp, outParameterSize, outParameterData_p);
    }
  }

  // valid responses have the MSB set in the function code
  if (function & 0x0080) {
    // go unpack the response and provide it to the caller
    rv = RPC_ProcessResponse(SES_frameApiServiceCode,
                             function,
                             targetOp,
                             sequenceNumber,
                             resultCode,
                             reservedWord,
                             outParameterSize,
                             outParameterData_p);
  }

  return rv;
}
#else

#include "RPC_server_process.h"

int32_t SES_FrameApiSmpMsgCallback(sesID_t sesId,
                                   uint8_t function,
                                   uint16_t size,
                                   void *data_p)
{
  int32_t rv = RPC_ERROR;

  int32_t* i_p = (int32_t*)data_p;    // point to received message at sequence number
  uint32_t sequenceNumber = *i_p++;   // extract sequence number
  uint32_t targetOp        = *i_p++;  // extract target op
  uint32_t inParameterSize = *i_p++;  // extract parameter size
  // i_p now points to the inParameterData:
  uint8_t* inParameterData_p = (uint8_t*)i_p;

  // go unpack the response and provide it to the caller
  rv = RPC_ProcessRequest(SES_frameApiServiceCode,
                          function,
                          sequenceNumber,
                          targetOp,
                          inParameterSize,
                          inParameterData_p);


  return rv;
}
#endif
