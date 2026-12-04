/*
*  Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __RPC_CLIENT_PROCESS_H__
#define __RPC_CLIENT_PROCESS_H__

#include <stdint.h>

#include "SES_interface_management.h"
#include "SES_message_element.h"

#include "RPC_data_types.h"


// RPC Proxy, Client side header file
//
//   This file is only used on the client
//------------------------------------------------------------------------------
typedef int* RPC_sem_t;

// Define API call back function signature
typedef void (RPC_cbFunc_t)(int retVal,
                            int reservedWord,
                            void* responseDataDescriptor_p);
typedef RPC_cbFunc_t (*RPC_cbFunc_tp);

//------------------------------------------------------------------------------
// structure to coorelate API parmeters to response data
typedef struct {
  uint32_t sequenceNumber;                // unique sequence number used by request message
  int32_t valid;                          // marks this entry as 'used'. Set when all the data store
                                          // fields have been populated and the entry is ready for use.
  int32_t reservedForUse;                 // marks this as 'reserved' - used to prevent race condition
                                          // between request and timeout handling. Set when
                                          // datastore is reserved.
  void* argStore_p[RPC_MAX_ARGS];         // place to save pointers to returned data
  int32_t numArgs;                        // how many things are saved in the argStore?
  int32_t proxyIndex;                     // index into what data array
  const RPC_whatData_t* whatDataEntry_p;  // pointer to what data item
  RPC_cbFunc_tp callback_fp;              // function to call when response received
  RPC_sem_t semaphore;                    // semaphore to use for blocking call
  int32_t* retVal_p;                      // place to store API return value
  int32_t timerVal;                       // TTL - used to track response timeout
} RPC_responseDataDescriptor_t;

//------------------------------------------------------------------------------
// Client side initialization
int32_t RPC_ClientInit(void);

//------------------------------------------------------------------------------
// retrieve a buffer from the pool provided by this library
void *RPC_GetReqBuf(void);

//------------------------------------------------------------------------------
// return a buffer to the pool provided by this library
int32_t RPC_ReturnReqBuf(uint8_t *buf_p);

//------------------------------------------------------------------------------
// Retrieve a semaphore from the pool
RPC_sem_t RPC_ReservePoolSem(void);

//------------------------------------------------------------------------------
// Return a semaphore from the pool
int32_t RPC_ReturnPoolSem(RPC_sem_t sem);

//------------------------------------------------------------------------------
// final stage code to create and send SMP Request Message to Server
//
// Use this function to package and send raw RPC request data. Use
// RPC_SendRequestByElements() to send an RPC request with the data specified
// by a linked SES_messageElement_t list.
//
// NOTE: This function Will release the buffer referenced by requestData_p.
int32_t RPC_SendRequest(sesID_t sesId,
                        uint8_t serviceCode,
                        uint8_t targetId,
                        int32_t targetOp,
                        uint32_t sequenceNumber,
                        int32_t inParameterSize,
                        uint8_t *requestData_p);

//------------------------------------------------------------------------------
// final stage code to create and send SMP Request Message to Server by Elements
//
// Use this function to send an RPC request with the data specified by a linked
// SES_messageElement_t list. Use RPC_SendRequestByElements() to package and
// send raw RPC request data.
//
// NOTE: This function will NOT release any pool buffers that might be pointed
// to by message element descriptors; that's the caller's responsibility.
int32_t RPC_SendRequestByElements(sesID_t sesId,
                                  uint8_t serviceCode,
                                  uint8_t targetId,
                                  int32_t targetOp,
                                  uint32_t sequenceNumber,
                                  SES_messageElement_t *requestDataElements_p);

//------------------------------------------------------------------------------
// process response messages
int32_t RPC_ProcessResponse(uint8_t serviceCode,
                            uint8_t targetId,
                            uint32_t targetOp,
                            uint32_t sequenceNumber,
                            int32_t resultCode,
                            int32_t reservedWord,
                            uint32_t responseSize,
                            uint8_t* responseData_p);
//------------------------------------------------------------------------------
// common sequence number source for all RPC calls
uint32_t RPC_GetUniqueSequenceNumber(void);

//------------------------------------------------------------------------------

// Utility function to allocate both a request buffer and response datastore entry
int32_t RPC_GetReqBufAndRespDataStore(uint32_t *sequenceNumber_p,
                                      uint8_t **reqBuf_pp,
                                      RPC_responseDataDescriptor_t **respDesc_pp);
//------------------------------------------------------------------------------
// helper functions to manage the response data array:
RPC_responseDataDescriptor_t* RPC_ResponseDataStoreFindFirstFree(void);

//------------------------------------------------------------------------------
// Utility function to set common fields in response data store
void RPC_SetDataStoreCommonFields(RPC_responseDataDescriptor_t* dataStore_p,
                                  uint32_t sequenceNumber,
                                  const RPC_whatData_t* whatDataEntry_p,
                                  RPC_cbFunc_tp callback_fp,
                                  RPC_sem_t semaphore,
                                  int32_t* retVal_p);

#endif  // __RPC_CLIENT_PROCESS_H__

