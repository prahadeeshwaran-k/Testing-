/*
*  Copyright (c) 2020 - 2026 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

// RPC Proxy, Client side implementation file
//   contains code to send a request message and process/unpack a response message
//
//   This file is only used on the client

#include <stdint.h>
#include <string.h>
#include <endian.h>

#include "SES_message_element.h"

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_macros.h"
#include "RPC_client_process.h"

//------------------------------------------------------------------------------
#define RPC_MAX_RESPONSES             (8)
#define RPC_MAX_REQUEST_DATA_SIZE     (1536)
#define RPC_NUM_REQ_BUFFERS           (8)
#define RPC_NUM_POOL_SEMS             (8)

#define RPC_TIMEOUT_MS                (SES_PORT_BLOCK_TIMEOUT + (SES_PORT_BLOCK_TIMEOUT>>1))

//------------------------------------------------------------------------------
// Globals

SES_bufStatistics_t SES_RPC_buff_g = {0};
static RPC_sem_t RPC_buff_stat_protection_g = NULL;

// structure to coorelate API parameters to response data, indexed by sequence number
static RPC_responseDataDescriptor_t responseDataStore_g[RPC_MAX_RESPONSES] = {0};

// this is the buffer the proxy uses to send the request
static RPC_sem_t RPC_responseRentrantProtection_g = NULL;
static RPC_sem_t RPC_seqNoProtection_g = NULL;
static RPC_sem_t RPC_reqBufferProtection_g = NULL;

// request buffer pool and tracking variable
static uint32_t RPC_availableReqBuffers_g = ((1 << RPC_NUM_REQ_BUFFERS) - 1);
static uint8_t *RPC_requestBuffers_g[RPC_NUM_REQ_BUFFERS];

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
//------------------------------------------------------------------------------
/* Client side initialization */
int32_t RPC_ClientInit(void)
{
  int32_t idx, result;

  // Create global semaphore for response
  RPC_responseRentrantProtection_g = SES_PORT_CreateSemaphore(1, 1);
  if (RPC_responseRentrantProtection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_seqNoProtection_g = SES_PORT_CreateSemaphore(1, 1);
  if (RPC_seqNoProtection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_reqBufferProtection_g = SES_PORT_CreateSemaphore(1, 1);
  if (RPC_reqBufferProtection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_buff_stat_protection_g = SES_PORT_CreateSemaphore(1, 1);
  if (RPC_buff_stat_protection_g == NULL) {
    return RPC_ERROR;
  }

  RPC_semPoolCount_g = SES_PORT_CreateSemaphore(RPC_NUM_POOL_SEMS, RPC_NUM_POOL_SEMS);
  if (RPC_semPoolCount_g == NULL) {
    return RPC_ERROR;
  }

  RPC_semPoolProtection_g = SES_PORT_CreateSemaphore(1, 1);
  if (RPC_semPoolProtection_g == NULL) {
    return RPC_ERROR;
  }

  // Initialize semaphores in pool as unsignaled
  for (idx = 0; idx < RPC_NUM_POOL_SEMS; idx++) {
    RPC_semPool_g[idx] = SES_PORT_CreateSemaphore(0, 1);
    if (RPC_semPool_g[idx] == NULL) {
      return RPC_ERROR;
    }
  }

  // Populate the request buffer pool
  for (idx = 0; idx < RPC_NUM_REQ_BUFFERS; idx++) {
    result = SES_PORT_Malloc((void **)&RPC_requestBuffers_g[idx],
                             RPC_MAX_REQUEST_DATA_SIZE);
    if (result != SES_PORT_OK)
      return RPC_ERROR;
  }

  // Check size of request buffer pool tracking variable against pool size
  if (RPC_NUM_REQ_BUFFERS > (sizeof(RPC_availableReqBuffers_g) * 8))
    return RPC_ERROR;

  // Check size of semaphore pool tracking variable against pool size
  if (RPC_NUM_POOL_SEMS > (sizeof(RPC_freePoolSems_g) * 8))
    return RPC_ERROR;

  return RPC_OK;
}

void *RPC_GetReqBuf(void)
{
  uint8_t *buf_p = NULL;
  int idx;

  SES_PORT_WaitSemaphore(RPC_reqBufferProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);

  for (idx = 0; idx < RPC_NUM_REQ_BUFFERS; idx++) {
    if ((1 << idx) & RPC_availableReqBuffers_g) {
      RPC_availableReqBuffers_g &= ~(1 << idx);
      buf_p = RPC_requestBuffers_g[idx];
      break;
    }
  }

  SES_PORT_SignalSemaphore(RPC_reqBufferProtection_g);

  SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
  SES_RPC_buff_g.rpcRequestBufCount = RPC_NUM_REQ_BUFFERS;
  if (buf_p != NULL) {
 
    SES_RPC_buff_g.usedRpcRequestBufs++;
    if (SES_RPC_buff_g.usedRpcRequestBufs > SES_RPC_buff_g.maxUsedRpcRequestBufs) {
      SES_RPC_buff_g.maxUsedRpcRequestBufs = SES_RPC_buff_g.usedRpcRequestBufs;
    } 
  } 
  else {
    SES_RPC_buff_g.rpcRequestBufOverflowCount++;
  }

  SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);

  return buf_p;
}

int32_t SES_PORT_GetBufferStatistics(SES_bufStatistics_t* RPC_buff_stat_p) 
{
  if (RPC_buff_stat_p == NULL) {
    return RPC_PARAM_ERROR;
  }

  SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
  
  RPC_buff_stat_p->usedRpcRequestBufs = SES_RPC_buff_g.usedRpcRequestBufs;
  RPC_buff_stat_p->maxUsedRpcRequestBufs = SES_RPC_buff_g.maxUsedRpcRequestBufs;
  RPC_buff_stat_p->rpcRequestBufCount = SES_RPC_buff_g.rpcRequestBufCount;
  RPC_buff_stat_p->rpcRequestBufOverflowCount = SES_RPC_buff_g.rpcRequestBufOverflowCount;

  RPC_buff_stat_p->usedRpcResponseDescriptors = SES_RPC_buff_g.usedRpcResponseDescriptors;
  RPC_buff_stat_p->maxUsedRpcResponseDescriptors = SES_RPC_buff_g.maxUsedRpcResponseDescriptors;
  RPC_buff_stat_p->rpcResponseDescriptorsCount = SES_RPC_buff_g.rpcResponseDescriptorsCount;
  RPC_buff_stat_p->rpcResponseDescriptorsOverflowCount = SES_RPC_buff_g.rpcResponseDescriptorsOverflowCount;
  RPC_buff_stat_p->rpcResponseDescriptorsTimoutCollected = SES_RPC_buff_g.rpcResponseDescriptorsTimoutCollected;

  SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);
  return RPC_OK;
}


int32_t RPC_ReturnReqBuf(uint8_t *buf_p) 
{
  int32_t idx, rv = RPC_BAD_REQ_BUF;
  bool buff_free = false;

  SES_PORT_WaitSemaphore(RPC_reqBufferProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);

  for (idx = 0; idx < RPC_NUM_REQ_BUFFERS; idx++) {
    // Ensure this buffer was actually used from this pool
    if (buf_p == RPC_requestBuffers_g[idx]) {
      if (!((1 << idx) & RPC_availableReqBuffers_g)) {
        RPC_availableReqBuffers_g |= (1 << idx);
        buff_free = true;
        rv = RPC_OK;
        break;
      } 
      else {
        rv = RPC_ALREADY_RETURNED;
        break;
      }
    }
  }

  SES_PORT_SignalSemaphore(RPC_reqBufferProtection_g);

  SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
  if (buff_free) {
    SES_RPC_buff_g.usedRpcRequestBufs--;
  } 
  SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);

  return rv;
}

RPC_sem_t RPC_ReservePoolSem(void) {
  RPC_sem_t sem = NULL;
  int32_t idx;

  // Wait if semaphore pool is empty
  SES_PORT_WaitSemaphore(RPC_semPoolCount_g, SES_PORT_INFINITE_TIMEOUT);

  // Protection for the semaphore table
  SES_PORT_WaitSemaphore(RPC_semPoolProtection_g, SES_PORT_INFINITE_TIMEOUT);

  // Linear search for available semaphores
  for (idx = 0; idx < RPC_NUM_POOL_SEMS; idx++) {
    if ((1 << idx) & RPC_freePoolSems_g) {
      RPC_freePoolSems_g &= ~(1 << idx);
      sem = RPC_semPool_g[idx];
      /* Initialize the semaphore in unsignaled state -
        Do not wait timeout - decrement the semaphore
        count if unsignaled, return immediately if signaled. */
      SES_PORT_WaitSemaphore(RPC_semPool_g[idx], 0);
      break;
    }
  }

  SES_PORT_SignalSemaphore(RPC_semPoolProtection_g);

  return sem;
}

int32_t RPC_ReturnPoolSem(RPC_sem_t sem) {
  int32_t idx, rv = RPC_ERROR;

  // Protection for the semaphore table
  SES_PORT_WaitSemaphore(RPC_semPoolProtection_g, SES_PORT_INFINITE_TIMEOUT);

  for (idx = 0; idx < RPC_NUM_POOL_SEMS; idx++) {
    // Ensure this semaphore was actually allocated from the pool
    if (sem == RPC_semPool_g[idx]) {
      if ((1 << idx) & RPC_freePoolSems_g) {
        rv = RPC_SEM_ALREADY_RETURNED;
        break;
      } else {
        // Return semaphore to pool in unsignaled state
        SES_PORT_WaitSemaphore(RPC_semPool_g[idx], 0);
        // Increment the count semaphore
        SES_PORT_SignalSemaphore(RPC_semPoolCount_g);
        RPC_freePoolSems_g |= (1 << idx);
        rv = RPC_OK;
        break;
      }
    }
  }

  SES_PORT_SignalSemaphore(RPC_semPoolProtection_g);

  return rv;
}

int32_t RPC_GetReqBufAndRespDataStore(uint32_t *sequenceNumber_p,
                                      uint8_t **reqBuf_pp,
                                      RPC_responseDataDescriptor_t **respDesc_pp)
{
  if ((sequenceNumber_p == NULL) ||
      (reqBuf_pp == NULL) ||
      (respDesc_pp == NULL)) {
    return RPC_PARAM_ERROR;
  }

  *reqBuf_pp = RPC_GetReqBuf();
  if (*reqBuf_pp == NULL) {
    *respDesc_pp = NULL;
    return RPC_NO_REQ_BUFFERS;
  }

  *respDesc_pp  = RPC_ResponseDataStoreFindFirstFree();
  if (*respDesc_pp == NULL) {
    RPC_ReturnReqBuf(*reqBuf_pp);
    *reqBuf_pp = NULL;
    return RPC_NO_RES_DATASTORE;
  }

  *sequenceNumber_p = RPC_GetUniqueSequenceNumber();

  return RPC_OK;
}

void RPC_SetDataStoreCommonFields(RPC_responseDataDescriptor_t *dataStore_p,
                                  uint32_t sequenceNumber,
                                  const RPC_whatData_t* whatDataEntry_p,
                                  RPC_cbFunc_tp callback_fp,
                                  RPC_sem_t semaphore,
                                  int32_t *retVal_p)
{
  dataStore_p->sequenceNumber = sequenceNumber;
  dataStore_p->timerVal = RPC_TIMEOUT_MS;
  dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
  dataStore_p->whatDataEntry_p = whatDataEntry_p;
  dataStore_p->callback_fp = callback_fp;
  dataStore_p->semaphore = semaphore;
  dataStore_p->retVal_p = retVal_p;
}

//------------------------------------------------------------------------------
/* client side proxy timer tick function, should be called called periodically
   at once every timerTicks ms */
int SES_PORT_HandleTimeout(uint32_t timerTicks)
{
  int i;
  uint8_t datastore_free = 0;


  // Take response semaphore
  SES_PORT_WaitSemaphore(RPC_responseRentrantProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);

  for (i = 0; i < RPC_MAX_RESPONSES; i++) {
    if (responseDataStore_g[i].valid == 1) {
      if (responseDataStore_g[i].timerVal > timerTicks) {
        // decrement remaining time as long as it hasn't expired
        responseDataStore_g[i].timerVal -= timerTicks;
      }
      else {
          // if it has expired, make the entry available again
          responseDataStore_g[i].valid = 0;
          responseDataStore_g[i].reservedForUse = 0;
          datastore_free++;

          //Protecting the data store descriptor stat global
          SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
          SES_RPC_buff_g.rpcResponseDescriptorsTimoutCollected++;
          SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);
      }
    }
    else {
      datastore_free++;
    }
  }
  SES_PORT_SignalSemaphore(RPC_responseRentrantProtection_g);

  if (datastore_free) {
      //Protecting the data store descriptor stat global
      SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
      SES_RPC_buff_g.usedRpcResponseDescriptors = RPC_MAX_RESPONSES - datastore_free;
      SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);
  }
  return RPC_OK;
}

//------------------------------------------------------------------------------
// common sequence number source for all RPC calls
uint32_t RPC_GetUniqueSequenceNumber(void)
{
  static uint32_t sequenceNumber = 0;
  uint32_t localSequenceNumber = 0;

  SES_PORT_WaitSemaphore(RPC_seqNoProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);
  localSequenceNumber = ++sequenceNumber;
  SES_PORT_SignalSemaphore(RPC_seqNoProtection_g);

  return localSequenceNumber;
}

//------------------------------------------------------------------------------
// final stage code to create and send SMP Request Message to Server
int32_t RPC_SendRequest(sesID_t sesId,
                        uint8_t serviceCode,
                        uint8_t targetId,
                        int32_t targetOp,
                        uint32_t sequenceNumber,
                        int32_t inParameterSize,
                        uint8_t *requestData_p)
{
  int32_t rv;
  SES_messageElement_t rpcReqDataElement;

  // Create the request data element
  rpcReqDataElement.length = inParameterSize;
  rpcReqDataElement.data_p = requestData_p;
  rpcReqDataElement.next_p = NULL;

  // Send the request
  rv = RPC_SendRequestByElements(sesId,
                                 serviceCode,
                                 targetId,
                                 targetOp,
                                 sequenceNumber,
                                 &rpcReqDataElement);

  rv |= RPC_ReturnReqBuf(requestData_p);

  return rv;
}

//------------------------------------------------------------------------------
static void RPC_ResponseDataStoreFindAndSetValid(uint32_t sequenceNumber)
{
  SES_PORT_WaitSemaphore(RPC_responseRentrantProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);
  for (int i = 0; i < RPC_MAX_RESPONSES; i++) {
    if ((responseDataStore_g[i].valid == 0) &&
        (responseDataStore_g[i].reservedForUse == 1) &&
        (responseDataStore_g[i].sequenceNumber == sequenceNumber)) {
      responseDataStore_g[i].valid = 1;
    }
  }
  SES_PORT_SignalSemaphore(RPC_responseRentrantProtection_g);
}

// final stage code to create and send SMP Request Message to Server by Elements
int32_t RPC_SendRequestByElements(sesID_t sesId,
                                  uint8_t serviceCode,
                                  uint8_t targetId,
                                  int32_t targetOp,
                                  uint32_t sequenceNumber,
                                  SES_messageElement_t *requestDataElements_p)
{
  RPC_reqHeader_t reqHeader;
  SES_messageElement_t rpcHeaderElement;

  // Fill in the request header
  reqHeader.sequenceNumber = htole32(sequenceNumber);
  reqHeader.targetOp = htole32((uint32_t)targetOp);
  reqHeader.inParameterSize = htole32((uint32_t)SES_GetElementChainLength(requestDataElements_p));

  // Attach the request header element to the chain
  rpcHeaderElement.length = sizeof(RPC_reqHeader_t);
  rpcHeaderElement.data_p = (uint8_t *)&reqHeader;
  rpcHeaderElement.next_p = requestDataElements_p;

  RPC_ResponseDataStoreFindAndSetValid(sequenceNumber);

  // Send the request via SMP
  return SMP_SendMessageByElements(sesId,
                                   SMP_msgHdrVersion1,
                                   (SMP_service_t)serviceCode,
                                   targetId,
                                   SMP_bestEffort,
                                   &rpcHeaderElement,
                                   0);
}

//------------------------------------------------------------------------------
// helper functions to manage the response data array:
RPC_responseDataDescriptor_t* RPC_ResponseDataStoreFindFirstFree()
{
  int i;
  RPC_responseDataDescriptor_t* ret_datadescriptor = NULL;
  uint8_t datastore_usedcount = 0;
  bool first_found = false;

  SES_PORT_WaitSemaphore(RPC_responseRentrantProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);
  for (i = 0; i < RPC_MAX_RESPONSES; i++) {
    if ((responseDataStore_g[i].reservedForUse == 0) && (first_found == false)) {
      memset(&responseDataStore_g[i], 0, sizeof(RPC_responseDataDescriptor_t));
      ret_datadescriptor = &responseDataStore_g[i];
      datastore_usedcount++;
      responseDataStore_g[i].reservedForUse = 1;
      first_found = true;
    }
    else if (responseDataStore_g[i].reservedForUse == 1) {
      datastore_usedcount++;
    }
  }
  SES_PORT_SignalSemaphore(RPC_responseRentrantProtection_g);

  SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
  SES_RPC_buff_g.rpcResponseDescriptorsCount = RPC_MAX_RESPONSES;
  SES_RPC_buff_g.usedRpcResponseDescriptors = datastore_usedcount;
  
  if (SES_RPC_buff_g.usedRpcResponseDescriptors > SES_RPC_buff_g.maxUsedRpcResponseDescriptors) {
    SES_RPC_buff_g.maxUsedRpcResponseDescriptors = SES_RPC_buff_g.usedRpcResponseDescriptors;
  }
  if (ret_datadescriptor == NULL) {
    SES_RPC_buff_g.rpcResponseDescriptorsOverflowCount++;
  }
  SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);
  return ret_datadescriptor;
}

//------------------------------------------------------------------------------
/* Not thread safe should be protected by the caller */
static RPC_responseDataDescriptor_t* RPC_ResponseDataStoreFind(uint32_t sequenceNumber)
{
  int i;
  for (i = 0; i < RPC_MAX_RESPONSES; i++) {
    if ((responseDataStore_g[i].valid == 1) &&
      (responseDataStore_g[i].sequenceNumber == sequenceNumber)) {
      return &responseDataStore_g[i];
    }
  }
  return NULL;
}

//------------------------------------------------------------------------------
int32_t RPC_ProcessResponse(
    uint8_t serviceCode,
    uint8_t targetId,
    uint32_t targetOp,
    uint32_t sequenceNumber,
    int32_t resultCode,
    int32_t reservedWord,
    uint32_t responseSize,
    uint8_t* responseData_p)
{
  int32_t rv = RPC_OK;
  RPC_responseDataDescriptor_t* dataStore_p;
  const RPC_whatData_t* whatDataEntry_p;
  /* eliminate warnings for unused parameters */
  (void)serviceCode;
  (void)targetId;
  (void)targetOp;

  SES_PORT_WaitSemaphore(RPC_responseRentrantProtection_g,
                         SES_PORT_INFINITE_TIMEOUT);

  dataStore_p = RPC_ResponseDataStoreFind(sequenceNumber);
  if (dataStore_p == NULL) {
    rv = RPC_ERROR;
   	SES_PORT_SignalSemaphore(RPC_responseRentrantProtection_g);
  } else {

    // and close out this data store entry
    dataStore_p->valid = 0;

    // Stop the timer for this sequence number
    dataStore_p->timerVal = 0;

    whatDataEntry_p = dataStore_p->whatDataEntry_p;


    // unpack response and store the data
    rv = UnpackResponse(whatDataEntry_p,
                        (uint16_t)responseSize,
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
      SES_PORT_SignalSemaphore(dataStore_p->semaphore);

    // Allow the DS to be reservedForUse by another request
    dataStore_p->reservedForUse = 0;

    SES_PORT_SignalSemaphore(RPC_responseRentrantProtection_g);

    SES_PORT_WaitSemaphore(RPC_buff_stat_protection_g, SES_PORT_INFINITE_TIMEOUT);
    SES_RPC_buff_g.usedRpcResponseDescriptors--;
    SES_PORT_SignalSemaphore(RPC_buff_stat_protection_g);


  }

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
