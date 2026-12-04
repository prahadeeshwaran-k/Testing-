/*
*  Copyright (c) 2020 - 2026 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __RPC_DEFINES_H__
#define __RPC_DEFINES_H__

#include <stdint.h>
#include "SMP_stack_api.h"
#include "RPC_data_types.h"

// RPC proxy Service header file
//   contains basic RPC typedefs and RPC initialization function prototype
//
//   This file is used on the client and the server

//------------------------------------------------------------------------------
// common error codes:
#define RPC_OK                     ((int32_t)  0)
#define RPC_ERROR                  ((int32_t) -1)
#define RPC_PARAM_ERROR            ((int32_t) -2)
#define RPC_MEMORY_ERROR           ((int32_t) -3)
#define RPC_VERSION_ERROR          ((int32_t) -4)
#define RPC_TIMEOUT                ((int32_t) -5)
#define RPC_UNKNOWN                ((int32_t) -6)

// Request buffer return error codes
#define RPC_BAD_REQ_BUF            ((int32_t) -200)
#define RPC_ALREADY_RETURNED       ((int32_t) -201)
#define RPC_NO_REQ_BUFFERS         ((int32_t) -202)

// RPC Response message error codes:
#define RPC_API_NOT_FOUND          ((int32_t) -203)
#define RPC_API_FAILURE            ((int32_t) -204)
#define RPC_API_SUCCESS            ((int32_t) -205)

// Semaphore pool return error code
#define RPC_SEM_ALREADY_RETURNED   ((int32_t) -206)

// Response data store error codes
#define RPC_NO_RES_DATASTORE       ((int32_t) -207)

// limits for data structure array definitions
#define RPC_MAX_TOTAL_SERVICES          (24)
#define RPC_MAX_INTERFACES_PER_SERVICE  (2)

// 'END' marker -- various uses
#define RPC_END_FLAG                    (-1)

//------------------------------------------------------------------------------

// RPC Request Header data type
typedef struct {
  uint32_t sequenceNumber;
  uint32_t targetOp;
  uint32_t inParameterSize;
} RPC_reqHeader_t;

// RPC Response Header data type
typedef struct {
  uint32_t sequenceNumber;
  int32_t resultCode;
  uint32_t reserved;
  uint32_t targetOp;
  uint32_t outParameterSize;
} RPC_responseHeader_t;

// API Set descriptor data type
typedef struct {
  uint16_t majorVersion;
  uint16_t minorVersion;
  SMP_ServiceHandler_t smpCallbackFunc;

  // SMP service code (only one per Service)
  SMP_service_t apiSetServiceCode;

  // list of target IDs (one for each Interface within said Service)
  // terminate list with RPC_END_FLAG
  int32_t targetIdList[RPC_MAX_INTERFACES_PER_SERVICE];

  // corresponding list of 'what data' array pointers
  //    (each points to an array of 'what data 'structs,
  //     each struct describes one API call
  //     each Interface within a given Service requires
  //     one 'what data' array
  //     terminate list with NULL
  const RPC_whatData_t* whatDataArray_p[RPC_MAX_INTERFACES_PER_SERVICE];
  // NOTE: Quantity of 'targetIdList' items must match quantity
  // of 'whatDataArray_p' items.
} RPC_API_setDescriptor_t;

//------------------------------------------------------------------------------
// API Set initialization function -- applies to both server and client
int RPC_InitApiSets(void);

#endif   // __RPC_DEFINES_H__
