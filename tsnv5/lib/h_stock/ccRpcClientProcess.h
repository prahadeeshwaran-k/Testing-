/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#ifndef CCRPC_CLIENT_PROCESS_H
#define CCRPC_CLIENT_PROCESS_H

#include <stdint.h>

#include "../h/ccInterfaceManagement.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "ccSmpStackApi.h"

// RPC Proxy, Client side header file
//
//   This file is only used on the client
//------------------------------------------------------------------------------
typedef int* RPC_sem_t;

/* The SMP TLV payload contains three 32-bit RPC header fields and the arguments. */
#define RPC_REQUEST_HEADER_SIZE        (3 * sizeof(uint32_t))
#define RPC_MAX_REQUEST_PARAMETER_SIZE (SMP_MAX_TLV_LENGTH - RPC_REQUEST_HEADER_SIZE)

// Define API call back function signature
typedef void (RPC_cbFunc_t)(int retVal,
                            int reservedWord,
                            void* responseDataDescriptor_p);
typedef RPC_cbFunc_t (*RPC_cbFunc_tp);

//------------------------------------------------------------------------------
// structure to coorelate API parmeters to response data
typedef struct {
  uint32_t sequenceNumber;         // unique sequence nnumber used by request message
  int32_t valid;                       // marks this entry as 'used'
  void* argStore_p[RPC_MAX_ARGS];  // place to save pointers to returned data
  int32_t numArgs;                     // how many things are saved in the argStore?
  int32_t proxyIndex;                  // index into what data array
  const RPC_whatData_t* whatDataEntry_p; // pointer to what data item
  RPC_cbFunc_tp callback_fp;       // function to call when response received
  RPC_sem_t semaphore;             // semaphore to use for blocking call
  int32_t* retVal_p;                   // place to store API return value
  int32_t timerVal;
} RPC_responseDataDescriptor_t;

//------------------------------------------------------------------------------
// Client side initialization
int32_t CCRpcClientInit(void);

//------------------------------------------------------------------------------
// retrieve a buffer from the pool provided by this library
void *CCRpcGetReqBuf(void);

//------------------------------------------------------------------------------
// return a buffer to the pool provided by this library
int32_t CCRpcReturnReqBuf(uint8_t *buf_p);

//------------------------------------------------------------------------------
// Retrieve a semaphore from the pool
RPC_sem_t CCRpcReservePoolSem(void);

//------------------------------------------------------------------------------
// Return a semaphore from the pool
int32_t CCRpcReturnPoolSem(RPC_sem_t sem);

// Discard a blocking request's pending response before returning its semaphore.
void CCRpcCancelPendingResponse(RPC_sem_t sem);

//------------------------------------------------------------------------------
// final stage code to create and send SMP Request Message to Server
// NOTE: Will release the buffer referenced by requestData_p
int32_t CCRpcSendRequest(ccID_t ccId,
                        uint8_t serviceCode,
                        uint8_t targetId,
                        uint32_t targetOp,
                        uint32_t sequenceNumber,
                        int32_t inParameterSize,
                        uint8_t *requestData_p);

//------------------------------------------------------------------------------
// process response messages
int32_t CCRpcProcessResponse(uint8_t serviceCode,
                            uint8_t targetId,
                            uint8_t targetOp,
                            int32_t sequenceNumber,
                            int32_t resultCode,
                            int32_t reservedWord,
                            int32_t responseSize,
                            uint8_t* responseData_p);
//------------------------------------------------------------------------------
// common sequence number source for all RPC calls
int CCRpcGetUniqueSequenceNumber(void);

//------------------------------------------------------------------------------
// helper functions to manage the response data array:
RPC_responseDataDescriptor_t* CCRpcResponseDataStoreFindFirstFree(void);
RPC_responseDataDescriptor_t* CCRpcResponseDataStoreFind(uint32_t sequenceNumber);

#endif  // __RPC_CLIENT_PROCESS_H__

