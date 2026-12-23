/*
 *  Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc.
 *  and its licensors.
 *
 */

#ifndef __RPC_DATA_TYPES_H__
#define __RPC_DATA_TYPES_H__

#include <stdint.h>

// Create types and enums to facilitate the data driven API descriptors
//
//   This file is used on the client and the server

/*
 * Data Marshalling Processing Notes:
 *
 * Legend:
 *     'REQ list' refers to requestDataDesc array
 *     'RES list' refers to responseDataDesc array
 *     'API list' refers to apiDataDesc array
 *
 * 1) API list total length (quantity) may or may not match REQ list total length
 *      REQ list can have data or pads, can not have pointers, that is an error
 *      RES list can have data or pads, can not have pointers, that is an error
 *      API list can have data or pointers, can not have pads, that is an error
 * 2) All REQ items must be represented in API list as data values (not pointers)
 *      this means the following things:
 *        1) the REQ quantity minus the number of pads must equal the API
 *           quantity minus the number of pointers, if not that is an error
 *        2) The data types in both lists (for each matching item) must be the same
 *        3) The order of value items in the REQ list must match the order of value
 *           items (skipping pointer items) in the API list
 *        4) pointer items in the API list will be inserted into the API call
 *           stack in the order as defined by the API list but the REQ data item
 *           list order will be followed first (see #3 below)
 * 3) As API arguments are assembled REQ list pads are ignored and API list
 *      pointers are inserted. Otherwise the order of REQ list data determines
 *      the order the data is passed to API.
 * 4) RES list items are either pads or they must correlate to API pointer list
 *      items, this means the RES quantity (muis any pads present) should exactly
 *      equal the number of pointer items in the API list
 */


//------------------------------------------------------------------------------

/* This is the max number of args to any one API call and the max number of
 * data items for request and response messages. */
#define RPC_MAX_ARGS                (32)

#define RPC_MAX_WHATSTR_LENGTH      (40)
#define RPC_MAX_WHOSTR_LENGTH       (20)
#define RPC_MAX_WHERESTR_LENGTH     (20)

#define RPC_NA                      (0)
#define RPC_VAR                     (-1)

//------------------------------------------------------------------------------
typedef enum {
  // These are the valid data types we can marshall
  // These enums are intended to relay the following information:
  //    data type and size in bits/bytes
  //    pad placement to keep SMP messages in a fixed and predictable alignment
  //    inform regarding parameters into or returned values from API calls
  //    inform regarding API value return method, pointer or direct

  // request/response data marshalling enums:
  // in other words: 'THIS IS WHAT I AM GIVING YOU'
  //    used by client to create the RPC request message data and
  //    used by server to process the RPC request message data and
  //    used by server to create the RPC response message data and
  //    used by client to process the RPC response message data
  RPC_data_mac,  // 6 byte long mac address
  RPC_data_n8,   // byte
  RPC_data_n16,  // short
  RPC_data_n32,  // long
  RPC_data_n64,  // long long
  RPC_data_p8,   // pad (byte)
  RPC_data_p16,  // pad (short)
  RPC_data_bv,   // byte array -- length conveyed as first 32 bit word
                 // of message, remainder is actual array data

  // These data types can be used in the REQ and API list and signal to the
  // server that there's data in the request to be passed as an argument, by
  // reference, to the API (same as e.g. the RPC_data_mac and RPC_data_b* types
  // above) and also that there's data being returned by the API using this same
  // argument (same as the RPC_data_r* types below)
  RPC_data_brv,  // same data format as RPC_data_bv

  // TODO: add data array enums to accommodate flash read/write blocks...
  // ...
  // API call data marshalling enums:
  // (unless otherwise noted API call requires indicated pointer):
  // in other words: 'THIS IS HOW YOU GIVE INFORMATION BACK TO ME'
  //             used only by server side preparing args for the API call.
  RPC_data_r8,   // byte*
  RPC_data_r16,  // short*
  RPC_data_r32,  // long*
  RPC_data_rmac, // pointer to a 6 byte long mac address
  RPC_data_r64,  // long long*
  RPC_data_rv,   // byte array -- request/response data specifies
                 // length as first 32 bit word of message,
                 // remainder is actual array data
  // TODO: add data array enums to accommodate flash read/write blocks...
  RPC_data_notUsed,  // to represent when data entry is not used

} RPC_dataTypeEnum_t;

//------------------------------------------------------------------------------
typedef struct {
  int32_t size;     // total size in bytes (does include pad bytes)
  int32_t quantity; // number of items expected in the marshalling descriptor array
  RPC_dataTypeEnum_t dataType[RPC_MAX_ARGS]; // marshalling descriptor array
} RPC_dataMarshallDesc_t;

//------------------------------------------------------------------------------
// Use this typedef to access API function
typedef int32_t (*API_Func_fp_t)();

//------------------------------------------------------------------------------
typedef struct RPC_whatData_t {
  char whatStr[RPC_MAX_WHATSTR_LENGTH]; // matches the "what" string from command line
  int32_t targetOp;                  // target operation enum,
  API_Func_fp_t API_Func_fp;         // pointer to API function
  RPC_dataTypeEnum_t retValDesc;     // data type of return code

  // these are the data marshalling descriptors
  RPC_dataMarshallDesc_t requestDataDesc;  // used by client to create the request and
                                           // used by server to process the request
                                           // pad types are allowed here
                                           // pointer types are not allowed here
  RPC_dataMarshallDesc_t responseDataDesc; // used by server to create the response and
                                           // used by client to process the response
                                           // pad types are allowed here
                                           // pointer types are not allowed here
  RPC_dataMarshallDesc_t apiDataDesc;      // used by server to call the API
                                           // pad types are not allowed here
                                           // pointer types present here must exacly
                                           // coorespond to the response data types
} RPC_whatData_t;

//------------------------------------------------------------------------------
typedef struct {
  char whoStr[RPC_MAX_WHOSTR_LENGTH]; // matches the "who" string from command line
  int32_t targetId;                   // target id enum
  const RPC_whatData_t* whatData_p;   // pointer to an array of whatData_t structs
} RPC_whoData_t;

//------------------------------------------------------------------------------
typedef struct {
  char whereStr[RPC_MAX_WHERESTR_LENGTH]; // matches "where" string from command line
  int32_t serviceCode;                 // target service enum
  RPC_whoData_t* whoData_p;            // pointer to an array of who data structs
} RPC_whereData_t;

#endif  // __RPC_DATA_TYPES_H__
