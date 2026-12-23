/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

// Switch source file,
//    contains side specific SMP Message Callback functions for Switch
//
//   This file is used on the server and the client

#include <stddef.h>
#include <stdbool.h>

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccSwitchCommon.h"

#ifndef SERVER_SIDE

#include "../h_stock/ccRpcClientProcess.h"

////////////////////////////////////////////////////////////////////////////////
// NOTE: The SMP callback functions could be generalized if the SMP stack
// was to supply it with the SMP Service Code when it was called.
// Or as an ugly hack one could get this info by doing this:
//     uint8_t* byte_p = (uint8_t*)data_p-4;
//     uint8_t serviceCode = *byte_p;
// See JIRA issue DET-161
////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
// Client side API implementation, particular to this API Set
int32_t CCSwitchSmpMsgCallback(ccID_t ccId,
                                  uint8_t function,
                                  uint16_t size,
                                  void *data_p)
{
  int32_t rv = RPC_ERROR;
  /* eliminate warnings for unused parameters */
  (void)ccId;
  (void)size;
  // Buffer "data_p" contents begin after the SMP header as follows:
  //   uint32_t SequenceNumber (correlates request with response)
  //   int32_t ResultCode (rv from API call: success, fail, unknown, etc.)
  //   int32_t ReservedWord (upper half of a 64 bit return code, if any)
  //   uint32_t targetOp (echo from request -- derive from what data)
  //   uint32_t OutParameterSize (returned data size in bytes)
  //   uint8_t OutParameterData[] (returned data if any)

  uint8_t* i_p = (uint8_t*)data_p;    // point to received message at sequence number
  uint32_t sequenceNumber = Pull32(&i_p);   // extract sequence number
  int32_t resultCode = (int32_t)Pull32(&i_p);        // extract result code
  int32_t reservedWord = (int32_t)Pull32(&i_p);      // extract reserved word
  uint8_t targetOp = (uint8_t)Pull32(&i_p);         // extract target op
  uint32_t outParameterSize = Pull32(&i_p); // extract parameter size (may be zero)
  // i_p now points to the outParameterData but this
  // is only valid if outParameterSize is non-zero
  uint8_t* outParameterData_p = NULL;
  if (outParameterSize)
    outParameterData_p = (uint8_t*)i_p;

  // valid responses have the MSB set in the function code
  if (function & 0x080) {
    // go unpack the response and provide it to the caller
    rv = CCRpcProcessResponse(CC_switchServiceCode, function, targetOp,
                             sequenceNumber, resultCode, reservedWord,
                             outParameterSize, outParameterData_p);
  }
  return rv;
}

#else

#include "RPC_server_process.h"

#include "../h_stock/ccRouteLibrary.h"

/* Position of MAC address in RPC response message */
#define CC_RPC_MAC_ADDRESS_OFFSET (8)

/* Position of MAC type(Primary or Port) in RPC response message */
#define CC_RPC_MAC_TYPE_OFFSET    (4)

/* Index value of Primary MAC in RPC response message */
#define CC_RPC_PRIMARY_MAC_IDX    (0)

int32_t CCSwitchSmpMsgCallback(ccID_t ccId,
                                  uint8_t function,
                                  uint16_t size,
                                  void *data_p)
{
  int32_t rv;
  int intfId;

  // Buffer "data_p" contents begin after the SMP header as follows:
  //   uint32_t SequenceNumber (will be echoed back in response)
  //   uint32_t targetOp (indicates what API to call)
  //   uint32_t InParameterSize (in bytes, e.g. for a 2 integer parameter size is 8, could be zero)
  //   uint8_t InParameterData[] (arguments, if any, to pass to API call)

  int32_t* i_p = (int32_t*)data_p;   // point to received message at sequence number
  uint32_t sequenceNumber  = *i_p++; // extract sequence number
  uint32_t targetOp        = *i_p++; // extract target op
  uint32_t inParameterSize = *i_p++; // extract parameter size
  // i_p now points to the inParameterData:
  uint8_t* inParameterData_p = (uint8_t*)i_p;

  // go extract the request data and call the specified API
  rv = CCRpcProcessRequest(CC_switchServiceCode,
                          function,
                          sequenceNumber,
                          targetOp,
                          inParameterSize,
                          inParameterData_p);
  if (rv == RPC_OK) &&
      (targetOp == CCSetMacAddress_TargetOP_1) &&
      (*(inParameterData_p+CC_RPC_MAC_TYPE_OFFSET)== CC_RPC_PRIMARY_MAC_IDX)) {

      inParameterData_p += CC_RPC_MAC_ADDRESS_OFFSET;
      // success --set the destination MAC address

      intfId = CCRouteGetInterfaceFromSesId(CC_PLACEHOLDER_DEVICE_ID);

      // expect param_error for SPI mode for first pass through code
      // since SPI mode has no assigned mac to update
      CCRouteUpdateFilter(intfId,
                             CCRouteGetInterfaceMac(intfId),
                             0, // ethertype
                             CC_PORT_filterOperationRemoveDstMac);

      CCRouteSetInterfaceMac(intfId, inParameterData_p);

      CCRouteUpdateFilter(intfId,
                             inParameterData_p,
                             0, // ethertype
                             CC_PORT_filterOperationAddDstMac);
  }

  return rv;
}
#endif

