/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

// FRAME_API source file,
// contains side specific SMP Message Callback functions for FRAME_API
//
// This file is used on the server and the client

#include <stddef.h>

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccFrameApiCommon.h"

#ifndef SERVER_SIDE

#include "../h_stock/ccRpcClientProcess.h"

//----------------------------------------------------------
// Client side API implementation, particular to this API Set
int32_t CCFrameApiSmpMsgCallback(ccID_t ccId,
                                   uint8_t function,
                                   uint16_t size,
                                   void *data_p)
{
  int32_t rv = RPC_ERROR;
  /* eliminate warnings for unused parameters */
  (void)ccId;
  (void)size;
 
  uint8_t* i_p = (uint8_t*)data_p;    // point to received message at sequence number
  uint32_t sequenceNumber = Pull32(&i_p);   // extract sequence number
  int32_t resultCode = (int32_t)Pull32(&i_p);        // extract result code
  int32_t reservedWord = (int32_t)Pull32(&i_p);      // extract reserved word
  uint8_t targetOp = (uint8_t)Pull32(&i_p);         // extract target op
  uint16_t outParameterSize = (uint16_t)Pull32(&i_p); // extract parameter size (may be zero)
                                      // i_p now points to the outParameterData but this
                                      // is only valid if outParameterSize is non-zero
  uint8_t* outParameterData_p = NULL;
  if (outParameterSize) {
    outParameterData_p = (uint8_t*)i_p;
    if (targetOp == CCTxTimestampCallback_TargetOp) {
      rv = CCTxTimestampCallback(targetOp, outParameterSize, outParameterData_p);
    } else if (targetOp == CCRxTimestampCallback_TargetOp) {
      rv = CCRxTimestampCallback(targetOp, outParameterSize, outParameterData_p);
    }
  }

  // valid responses have the MSB set in the function code
  if (function & 0x0080) {
    // go unpack the response and provide it to the caller
    rv = CCRpcProcessResponse(CC_frameApiServiceCode,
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

int32_t CCFrameApiSmpMsgCallback(ccID_t ccId,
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
  rv = CCRpcProcessRequest(CC_frameApiServiceCode,
                          function,
                          sequenceNumber,
                          targetOp,
                          inParameterSize,
                          inParameterData_p);


  return rv;
}
#endif
