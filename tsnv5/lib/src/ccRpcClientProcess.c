/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

// RPC Proxy, Client side implementation file
//   contains code to send a request message and process/unpack a response message
//
//   This file is only used on the client

#include <stdint.h>
#include <string.h>

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccRpcClientProcess.h"

//------------------------------------------------------------------------------
#define RPC_MAX_RESPONSES             (8)
#define RPC_NUM_REQ_BUFFERS           (8)
#define RPC_NUM_POOL_SEMS             (8)

#define RPC_TIMEOUT_MS                (CC_PORT_BLOCK_TIMEOUT + (CC_PORT_BLOCK_TIMEOUT>>1))

//------------------------------------------------------------------------------
// Globals
// structure to coorelate API parameters to response data, indexed by sequence number
static RPC_responseDataDescriptor_t responseDataStore_g[RPC_MAX_RESPONSES] = {0};

// this is the buffer the proxy uses to send the request
static RPC_sem_t RPC_responseRentrantProtection_g = NULL;
static RPC_sem_t RPC_seqNoProtection_g = NULL;
static RPC_sem_t RPC_reqBufferProtection_g = NULL;

// request buffer pool and tracking variable
static uint32_t RPC_freeReqBuffers_g = ((1 << RPC_NUM_REQ_BUFFERS) - 1);
static uint8_t RPC_requestBuffers_g[RPC_NUM_REQ_BUFFERS][SMP_MAX_TLV_LENGTH];

// semaphore pool variables
static RPC_sem_t RPC_semPool_g[RPC_NUM_POOL_SEMS];
static RPC_sem_t RPC_semPoolProtection_g = NULL;
static RPC_sem_t RPC_semPoolCount_g = NULL;
static uint32_t RPC_freePoolSems_g = ((1 << RPC_NUM_POOL_SEMS) - 1);

//------------------------------------------------------------------------------
/* Helper function to unpack response data */
static int32_t UnpackResponse(
    const RPC_whatData_t* whatData_p,
    uint16_t size,
    void *data_p,
    RPC_responseDataDescriptor_t* dataStore_p);
static RPC_responseDataDescriptor_t* FindResponseLocked(uint32_t sequenceNumber);
//------------------------------------------------------------------------------
/* Client side initialization */
int32_t CCRpcClientInit(void)
{
  int32_t idx;

  // Create global semaphore for response
  RPC_responseRentrantProtection_g = CCPortCreateSemaphore(1, 1);
  if (RPC_responseRentrantProtection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_seqNoProtection_g = CCPortCreateSemaphore(1, 1);
  if (RPC_seqNoProtection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_reqBufferProtection_g = CCPortCreateSemaphore(1, 1);
  if (RPC_reqBufferProtection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_semPoolCount_g = CCPortCreateSemaphore(RPC_NUM_POOL_SEMS, RPC_NUM_POOL_SEMS);
  if (RPC_semPoolCount_g == NULL) {
    return RPC_ERROR;
  }

  RPC_semPoolProtection_g = CCPortCreateSemaphore(1, 1);
  if (RPC_semPoolProtection_g == NULL) {
    return RPC_ERROR;
  }

  // Initialize semaphores in pool as unsignaled
  for (idx = 0; idx < RPC_NUM_POOL_SEMS; idx++) {
    RPC_semPool_g[idx] = CCPortCreateSemaphore(0, 1);
    if (RPC_semPool_g[idx] == NULL) {
      return RPC_ERROR;
    }
  }

  // Check that there is enough storage for free buffer management
  if (RPC_NUM_REQ_BUFFERS > (sizeof(RPC_freeReqBuffers_g) * 8))
    return RPC_ERROR;

  // Check size of semaphore pool tracking variable against pool size
  if (RPC_NUM_POOL_SEMS > (sizeof(RPC_freePoolSems_g) * 8))
    return RPC_ERROR;

  return RPC_OK;
}

void *CCRpcGetReqBuf(void) {
  uint8_t *buf_p = NULL;
  int idx;

  CCPortWaitSemaphore(RPC_reqBufferProtection_g,
                         CC_PORT_INFINITE_TIMEOUT);

  for (idx = 0; idx < RPC_NUM_REQ_BUFFERS; idx++) {
    if ((1 << idx) & RPC_freeReqBuffers_g) {
      RPC_freeReqBuffers_g &= ~(1 << idx);
      buf_p = &RPC_requestBuffers_g[idx][RPC_REQUEST_HEADER_SIZE];
      break;
    }
  }

  CCPortSignalSemaphore(RPC_reqBufferProtection_g);

  return buf_p;
}

int32_t CCRpcReturnReqBuf(uint8_t *buf_p) {
  int32_t idx, rv = RPC_BAD_REQ_BUF;

  // Compensate the supplied pointer back to the head
  buf_p -= RPC_REQUEST_HEADER_SIZE;

  CCPortWaitSemaphore(RPC_reqBufferProtection_g,
                         CC_PORT_INFINITE_TIMEOUT);

  for (idx = 0; idx < RPC_NUM_REQ_BUFFERS; idx++) {
    // Ensure this buffer was actually allocated from this pool
    if (buf_p == RPC_requestBuffers_g[idx]) {
      if (!((1 << idx) & RPC_freeReqBuffers_g)) {
        RPC_freeReqBuffers_g |= (1 << idx);
        rv = RPC_OK;
        break;
      } else {
        rv = RPC_ALREADY_RETURNED;
        break;
      }
    }
  }

  CCPortSignalSemaphore(RPC_reqBufferProtection_g);

  return rv;
}

RPC_sem_t CCRpcReservePoolSem(void) {
  RPC_sem_t sem = NULL;
  int32_t idx;

  // Wait if semaphore pool is empty
  CCPortWaitSemaphore(RPC_semPoolCount_g, CC_PORT_INFINITE_TIMEOUT);

  // Protection for the semaphore table
  CCPortWaitSemaphore(RPC_semPoolProtection_g, CC_PORT_INFINITE_TIMEOUT);

  // Linear search for available semaphores
  for (idx = 0; idx < RPC_NUM_POOL_SEMS; idx++) {
    if ((1 << idx) & RPC_freePoolSems_g) {
      RPC_freePoolSems_g &= ~(1 << idx);
      sem = RPC_semPool_g[idx];
      break;
    }
  }

  CCPortSignalSemaphore(RPC_semPoolProtection_g);

  return sem;
}

int32_t CCRpcReturnPoolSem(RPC_sem_t sem) {
  int32_t idx, rv = RPC_ERROR;

  // Protection for the semaphore table
  CCPortWaitSemaphore(RPC_semPoolProtection_g, CC_PORT_INFINITE_TIMEOUT);

  for (idx = 0; idx < RPC_NUM_POOL_SEMS; idx++) {
    // Ensure this semaphore was actually allocated from the pool
    if (sem == RPC_semPool_g[idx]) {
      if ((1 << idx) & RPC_freePoolSems_g) {
        rv = RPC_SEM_ALREADY_RETURNED;
        break;
      } else {
        // Return semaphore to pool in unsignaled state
        CCPortWaitSemaphore(RPC_semPool_g[idx], 0);
        // Increment the count semaphore
        CCPortSignalSemaphore(RPC_semPoolCount_g);
        RPC_freePoolSems_g |= (1 << idx);
        rv = RPC_OK;
        break;
      }
    }
  }

  CCPortSignalSemaphore(RPC_semPoolProtection_g);

  return rv;
}

//------------------------------------------------------------------------------
/* client side proxy timer tick function, should be called called periodically
   at once every timerTicks ms */
int CCRpcHandleTimeout(uint32_t timerTicks)
{
  int i;

  // Take response semaphore
  CCPortWaitSemaphore(RPC_responseRentrantProtection_g,
                         CC_PORT_INFINITE_TIMEOUT);
  for (i = 0; i < RPC_MAX_RESPONSES; i++) {
    if (responseDataStore_g[i].valid == 1) {
      if (responseDataStore_g[i].timerVal <= RPC_TIMEOUT_MS) {
        // inc timer as long as it hasn't expired
        responseDataStore_g[i].timerVal += timerTicks;
      } else {
          // if it has expired, make the entry available again
          responseDataStore_g[i].valid = 0;
      }
    }
  }
  CCPortSignalSemaphore(RPC_responseRentrantProtection_g);

  return RPC_OK;
}

//------------------------------------------------------------------------------
// common sequence number source for all RPC calls
int CCRpcGetUniqueSequenceNumber(void)
{
  static int sequenceNumber = 0;

  CCPortWaitSemaphore(RPC_seqNoProtection_g,
                         CC_PORT_INFINITE_TIMEOUT);
  sequenceNumber++;
  CCPortSignalSemaphore(RPC_seqNoProtection_g);

  return sequenceNumber;
}

//------------------------------------------------------------------------------
// final stage code to create and send SMP Request Message to Server
int32_t CCRpcSendRequest(ccID_t ccId,
                        uint8_t serviceCode,
                        uint8_t targetId,
                        uint32_t targetOp,
                        uint32_t sequenceNumber,
                        int32_t inParameterSize,
                        uint8_t *requestData_p)
{
  int32_t rv = RPC_PARAM_ERROR;
  uint8_t *req_p = requestData_p - RPC_REQUEST_HEADER_SIZE;

  if (inParameterSize >= 0 && (size_t)inParameterSize <= RPC_MAX_REQUEST_PARAMETER_SIZE) {
    uint8_t *header_p = req_p;
    int32_t headerSize = 0;
    Put32(sequenceNumber, &header_p, &headerSize);
    Put32(targetOp, &header_p, &headerSize);
    Put32((uint32_t)inParameterSize, &header_p, &headerSize);

    rv = CCSmpSendMessage(ccId,
                          SMP_msgHdrVersion1,
                          (SMP_service_t)serviceCode,
                          targetId,
                          (uint16_t)(headerSize + inParameterSize),
                          SMP_bestEffort,
                          req_p,
                          0);
  }

  int32_t releaseStatus = CCRpcReturnReqBuf(requestData_p);
  if (rv == RPC_OK)
    return releaseStatus;

  CCPortWaitSemaphore(RPC_responseRentrantProtection_g, CC_PORT_INFINITE_TIMEOUT);
  RPC_responseDataDescriptor_t *dataStore_p = FindResponseLocked(sequenceNumber);
  if (dataStore_p != NULL)
    dataStore_p->valid = 0;
  CCPortSignalSemaphore(RPC_responseRentrantProtection_g);

  return rv;
}

//------------------------------------------------------------------------------
// helper functions to manage the response data array:
RPC_responseDataDescriptor_t* CCRpcResponseDataStoreFindFirstFree()
{
  int i;
  CCPortWaitSemaphore(RPC_responseRentrantProtection_g,
                         CC_PORT_INFINITE_TIMEOUT);
  for (i = 0; i < RPC_MAX_RESPONSES; i++) {
    if (responseDataStore_g[i].valid == 0) {
      memset(&responseDataStore_g[i], 0, sizeof(RPC_responseDataDescriptor_t));
      responseDataStore_g[i].valid = 1;
      CCPortSignalSemaphore(RPC_responseRentrantProtection_g);
      return &responseDataStore_g[i];
    }
  }
  CCPortSignalSemaphore(RPC_responseRentrantProtection_g);
  return NULL;
}

//------------------------------------------------------------------------------
static RPC_responseDataDescriptor_t* FindResponseLocked(uint32_t sequenceNumber)
{
  for (int i = 0; i < RPC_MAX_RESPONSES; i++) {
    if (responseDataStore_g[i].valid && responseDataStore_g[i].sequenceNumber == sequenceNumber) {
      return &responseDataStore_g[i];
    }
  }
  return NULL;
}

RPC_responseDataDescriptor_t* CCRpcResponseDataStoreFind(uint32_t sequenceNumber)
{
  CCPortWaitSemaphore(RPC_responseRentrantProtection_g, CC_PORT_INFINITE_TIMEOUT);
  RPC_responseDataDescriptor_t *dataStore_p = FindResponseLocked(sequenceNumber);
  CCPortSignalSemaphore(RPC_responseRentrantProtection_g);
  return dataStore_p;
}

void CCRpcCancelPendingResponse(RPC_sem_t sem)
{
  CCPortWaitSemaphore(RPC_responseRentrantProtection_g, CC_PORT_INFINITE_TIMEOUT);
  for (int i = 0; i < RPC_MAX_RESPONSES; i++) {
    if (responseDataStore_g[i].valid && responseDataStore_g[i].semaphore == sem) {
      responseDataStore_g[i].valid = 0;
      break;
    }
  }
  CCPortSignalSemaphore(RPC_responseRentrantProtection_g);
}

//------------------------------------------------------------------------------
int32_t CCRpcProcessResponse(
    uint8_t serviceCode,
    uint8_t targetId,
    uint8_t targetOp,
    int32_t sequenceNumber,
    int32_t resultCode,
    int32_t reservedWord,
    int32_t responseSize,
    uint8_t* responseData_p)
{
  int32_t rv = RPC_OK;
  RPC_responseDataDescriptor_t* dataStore_p;
  const RPC_whatData_t* whatDataEntry_p;
  /* eliminate warnings for unused parameters */
  (void)serviceCode;
  (void)targetId;
  (void)targetOp;

  CCPortWaitSemaphore(RPC_responseRentrantProtection_g, CC_PORT_INFINITE_TIMEOUT);
  dataStore_p = FindResponseLocked(sequenceNumber);
  if (dataStore_p == NULL)
    rv = RPC_ERROR;
  else {
    whatDataEntry_p = dataStore_p->whatDataEntry_p;

    // Stop the timer for this sequence number
    dataStore_p->timerVal = RPC_TIMEOUT_MS;

    // unpack response and store the data
    rv = UnpackResponse(whatDataEntry_p,
                        (int16_t)responseSize,
                        responseData_p,
                        dataStore_p);

    // save the return value
    if (dataStore_p->retVal_p)
      *dataStore_p->retVal_p = resultCode;

    // call the callback
    if (dataStore_p->callback_fp)
      dataStore_p->callback_fp(resultCode, reservedWord, dataStore_p);

    // signal the semaphore
    if (dataStore_p->semaphore)
      CCPortSignalSemaphore(dataStore_p->semaphore);

    // and close out this data store entry
    dataStore_p->valid = 0;
  }
  CCPortSignalSemaphore(RPC_responseRentrantProtection_g);

  return rv;
}

//------------------------------------------------------------------------------
static int32_t UnpackResponse(
    const RPC_whatData_t* whatData_p,
    uint16_t size,
    void *data_p,
    RPC_responseDataDescriptor_t* dataStore_p)
{
  int32_t rv = 0;
  int32_t i;
  int32_t index = 0;

  uint8_t* d_p = (uint8_t*)data_p;
  uint8_t b;
  uint16_t s;
  uint32_t l;
  uint64_t ll;
  uint8_t* ba_p;

  // the whatData_p item contains a RPC_dataMarshallDesc_t enumeration array
  // (whatData_p->responseDataDesc) that tells us how to interpret the response data
  // for reference the contents of this struct as as follows:
  //    typedef struct {
  //      int32_t size;     // total size in bytes (does include pad bytes)
  //      int32_t quantity; // number of items expected in the marshalling descriptor array
  //      RPC_dataTypeEnum_t dataType[RPC_MAX_DATA_ITEMS]; // marshalling descriptor array
  //    } RPC_dataMarshallDesc_t;

  if (size > 0) {
    if ((data_p != NULL) && (whatData_p != NULL)) {
      for (i = 0; i<whatData_p->responseDataDesc.quantity; i++) {
        switch (whatData_p->responseDataDesc.dataType[i]) {
        case (RPC_data_mac): // 6 byte mac address
          ba_p = d_p;
          if (dataStore_p->argStore_p[index])
            memcpy(dataStore_p->argStore_p[index], ba_p, 6);
          index++;
          d_p += 6;
          break;
        case (RPC_data_n8):   // byte
          b = *d_p;
          if (dataStore_p->argStore_p[index])
            *(uint8_t*)(dataStore_p->argStore_p[index]) = b;
          index++;
          d_p++;
          break;
        case (RPC_data_n16):  // short
          s = Pull16(&d_p);
          if (dataStore_p->argStore_p[index])
            *(uint16_t*)(dataStore_p->argStore_p[index]) = s;
          index++;
          break;
        case (RPC_data_n32):  // long
          l = Pull32(&d_p);
          if (dataStore_p->argStore_p[index])
            *(uint32_t*)(dataStore_p->argStore_p[index]) = l;
          index++;
          break;
        case (RPC_data_n64):  // long long
          ll = Pull64(&d_p);
          if (dataStore_p->argStore_p[index])
            *(uint64_t*)(dataStore_p->argStore_p[index]) = ll;
          index++;
          break;
        case (RPC_data_p8):   // pad (byte)
          d_p++;
          break;
        case (RPC_data_p16):  // pad (short)
          d_p += 2;
          break;
        case (RPC_data_b128): // 16 byte array (128 bits)
          ba_p = d_p;
          if (dataStore_p->argStore_p[index])
            memcpy(dataStore_p->argStore_p[index], ba_p, 16);
          index++;
          d_p += 16;
          break;
        case (RPC_data_b256): // 32 byte array (256 bits)
          ba_p = d_p;
          if (dataStore_p->argStore_p[index])
            memcpy(dataStore_p->argStore_p[index], ba_p, 32);
          index++;
          d_p += 32;
          break;
        case (RPC_data_bv): // size prefixed variable sized byte array
          l = Pull32(&d_p);
          if (dataStore_p->argStore_p[index])
            memcpy(dataStore_p->argStore_p[index], d_p, l);
          index++;
          d_p += l;
          break;

        default:
          rv = RPC_ERROR;
          break;
        }
      }
    }
  }

  return rv;
}

