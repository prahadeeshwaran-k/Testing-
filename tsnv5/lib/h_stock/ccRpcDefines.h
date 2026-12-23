/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#ifndef CCRPC_DEFINES_H
#define CCRPC_DEFINES_H

#include <stdint.h>
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"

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

// limits for data structure array definitions
#define RPC_MAX_TOTAL_SERVICES          (24)
#define RPC_MAX_INTERFACES_PER_SERVICE  (2)

// 'END' marker -- various uses
#define RPC_END_FLAG                    (-1)

//------------------------------------------------------------------------------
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
int CCRpcInitApiSets(void);

#endif   // __RPC_DEFINES_H__
