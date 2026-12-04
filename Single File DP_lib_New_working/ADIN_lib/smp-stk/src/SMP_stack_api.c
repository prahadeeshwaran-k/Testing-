/*
 * Copyright (c) 2019 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <endian.h>
#include "SMP_debug.h"
#include "SMP_eth_fork.h"
#include "SMP_stack_api.h"

#include "SES_ROUTE_library.h"


#define LEGACY_REMOTE_STATS_SIZE              (0x1c)

/*  -------------  TLV Format  ----------------
 * the messaging managed by this stack is based on
 * Type-Length-Value sub-messages
 *   Type:  16-bits
 *         upper 8 bits are the SMP service
 *         lower 8 bits are the SMP function
 *   Length: 16-bits
 *         length of the following data
 *         (does not include size of type/length fields)
 */
typedef struct {
  uint8_t service;
  uint8_t function;
  uint16_t length;
} SMP_tlvHeader_t;

static SMP_msgStatistics_t SMP_msgStats_g;
static SMP_msgStatistics_t SMP_remoteStats_g;
static int32_t SMP_remoteStatRxCount_g = 0;
static int32_t SMP_remoteStatTxCount_g = 0;
#ifndef SERVER_SIDE
static int32_t SMP_rvsMacLookupFlrCnt_g = 0;
#endif
static int32_t SMP_inititialized_g = 0;

/* the following table provides handlers for received messages.
 * Each table entry is a pointer to a handler function for the service
 * corresponding to the index number.
 */
static SMP_ServiceHandler_t SMP_serviceTable_g[SMP_MAX_SERVICE + 1];


/**
 * Callback for incoming messages
 */
int32_t SMP_ReceiveMessage(sesID_t sesId,
                           int32_t size,
                           void *data_p)
{
  uint8_t *uint8_p;
  int32_t response;
  uint16_t length;

  SMP_tlvHeader_t *tlvHeader_p;

  /* uint8_p becomes the working pointer as we move through the messages */
  uint8_p = data_p;

  do {
    tlvHeader_p = (SMP_tlvHeader_t *)uint8_p;

    /* Processing is complete if the service code says it's the last one */
    if (tlvHeader_p->service == SMP_serviceEndMsgSet)
      break;

    /* Compensate the remaining size by the length the TLV header */
    size = size - sizeof(SMP_tlvHeader_t);

    length = le16toh(tlvHeader_p->length);

    /* validate length (checks for erroneous length and for negative size) */
    if (length > size) {
      /* length error, log it and bail */
      if(SMP_msgStats_g.invalidLengthCalls < 0xff)
        SMP_msgStats_g.invalidLengthCalls++;
      return SMP_ERROR;
    }

    SMP_msgStats_g.messagesReceived++;

    response = SMP_serviceTable_g[tlvHeader_p->service](sesId,
                                                        tlvHeader_p->function,
                                                        length,
                                                        uint8_p + sizeof(SMP_tlvHeader_t));
    if (response != SMP_OK){
      if(SMP_msgStats_g.applicationErrorCalls < 0xff)
        SMP_msgStats_g.applicationErrorCalls++;
    }

    /* Compensate the remaining size by the length of this TLV */
    size = size - length;

    // Point at the next TLV
    uint8_p += sizeof(SMP_tlvHeader_t) + length;
  } while (size > 0);

  return SMP_OK;
}

/**
 *  handler for uninstalled service accesses
 */
static int32_t SMP_invalidServiceHandler(sesID_t sesId,
                                         uint8_t function,
                                         uint16_t size,
                                         void *data_p)
{
  /* eliminate warnings for unused parameters */
  (void)sesId;
  (void)function;
  (void)size;
  (void)data_p;

  if (SMP_msgStats_g.invalidServiceCalls < 0xFF)
    SMP_msgStats_g.invalidServiceCalls++;

  return SMP_FUNCTION_ERROR;
}

/**
 *  handle requests to the messaging service
 */
static int32_t SMP_messagingServiceHandler(sesID_t sesId,
                                           uint8_t function,
                                           uint16_t size,
                                           void *data_p)
{
  int32_t result = SMP_OK;
  /* eliminate warnings for unused parameters */
#ifndef SERVER_SIDE
  sesID_t srcSesId;
  SES_PORT_interfaceError_t error;
#endif

  switch (function) {
    case SMP_interfaceRemoteStatsRequest:
      // received a request for our stats -- so send 'em
      SMP_SendMessage(SES_PLACEHOLDER_DEVICE_ID,
                      SMP_msgHdrVersion1,
                      SMP_serviceMessaging,
                      SMP_interfaceRemoteStatsResponse,
                      sizeof(SMP_msgStatistics_t),
                      SMP_bestEffort,
                      &SMP_msgStats_g,
                      0);
      break;

    case SMP_interfaceRemoteStatsResponse:
      // received a response containing the other guy's stats -- so save 'em
      if (size >= sizeof(SMP_msgStatistics_t)){
        memcpy(&SMP_remoteStats_g, data_p, sizeof(SMP_msgStatistics_t));
        SMP_remoteStatRxCount_g++;
      } else if (size == LEGACY_REMOTE_STATS_SIZE) {
        memset(&SMP_remoteStats_g, 0, sizeof(SMP_msgStatistics_t));
        memcpy(&SMP_remoteStats_g, data_p, size);
        SMP_remoteStatRxCount_g++;
      } else {
        result = SMP_ERROR;
      }
      break;

    case SMP_interfaceForwardMessageRequest:
#ifdef SERVER_SIDE
      result = SES_PORT_ForwardMessage(size, data_p);
      if (result == SES_PORT_OK) {
        SMP_msgStats_g.fwdMsgReqSucCnt++;
      } else {
        SMP_msgStats_g.fwdMsgReqFailCnt++;
      }
#else
      if (SES_ROUTE_ReverseMacLookup((uint8_t*)data_p + 6, &srcSesId) ==
          SES_ROUTE_ERROR) {
        SMP_rvsMacLookupFlrCnt_g++;
        srcSesId = SES_MAX_DEVICES;
      }
      result = SMP_ForkReceiveMessage(srcSesId,
                                      SES_PORT_ethInterface,
                                      size,
                                      data_p,
                                      -1,
                                      0,
                                      NULL);
      if (result == SMP_OK) {
        SMP_msgStats_g.fwdMsgRespSucCnt++;
      } else {
        SMP_msgStats_g.fwdMsgRespFailCnt++;
      }
#endif
      break;
#ifndef SERVER_SIDE
    case SMP_interfaceErrorMessageResponse:
        error = *(SES_PORT_interfaceError_t *)data_p;
        SES_ROUTE_HandleError(sesId, error);
      break;
#endif
    default:
      result = SMP_FUNCTION_ERROR;
      break;
  }

  return result;
}

/**
 *  Initialize the SMP Stack
 */
int32_t SMP_Init(void)
{
  int32_t i;

  if (SMP_inititialized_g)
    return SMP_ALREADY_INITIALIZED;

  for (i = 0; i <= SMP_MAX_SERVICE; i++){
    SMP_serviceTable_g[i] = SMP_invalidServiceHandler;
  }

  // now install own handler.
  SMP_serviceTable_g[SMP_serviceMessaging] = SMP_messagingServiceHandler;
  SMP_msgStats_g.registeredServices = 1;

  SMP_msgStats_g.versionMajor = SMP_SERVICE_VERSION_MAJOR;
  SMP_msgStats_g.versionMinor = SMP_SERVICE_VERSION_MINOR;
  SMP_msgStats_g.initialized = 1;

  SMP_inititialized_g = 1;

  return SMP_OK;
}

/**
 *  Send an SMP Message
 */
int32_t SMP_SendMessage(sesID_t sesId,
                        SMP_msgHdrVersion_t msgHdrVersion,
                        SMP_service_t service,
                        uint8_t function,
                        uint16_t length,
                        SMP_messageUrgency_t urgency,
                        void *data_p,
                        int32_t moreToFollow)
{
  SES_messageElement_t payloadElement;
  SES_messageElement_t *element_p;

  if ((length > 0) && (data_p == NULL))
    return SMP_ERR_BAD_PARAM;

  if (length == 0) {
    element_p = NULL;
  } else {
    payloadElement.length = length;
    payloadElement.data_p = data_p;
    payloadElement.next_p = NULL;
    element_p = &payloadElement;
  }

  return SMP_SendMessageByElements(sesId,
                                   msgHdrVersion,
                                   service,
                                   function,
                                   urgency,
                                   element_p,
                                   moreToFollow);
}

/**
 *  Send an SMP Message by Elements
 */
int32_t SMP_SendMessageByElements(sesID_t sesId,
                                  SMP_msgHdrVersion_t msgHdrVersion,
                                  SMP_service_t service,
                                  uint8_t function,
                                  SMP_messageUrgency_t urgency,
                                  SES_messageElement_t *dataElements_p,
                                  int32_t moreToFollow)
{
  int32_t rv;
  uint16_t length;
  SMP_tlvHeader_t header;
  uint8_t trailer;        // Just the service part of the SMP TLV header
  SES_messageElement_t headerElement, trailerElement, *lastDataElement_p;

  /********************** NOTE: *****************************
  * this routine currently sends a single TLV at a time.
  * it will make sense to support multiple TLVs in a single frame.
  *
  * the urgency parameter and moreToFollow parameter are intended to
  * facilitate this.
  */
  (void)urgency;
  (void)moreToFollow;

  if (!SMP_inititialized_g)
    return SMP_NOT_INITIALIZED;

  if (dataElements_p == NULL)
    length = 0;
  else
    length = SES_GetElementChainLength(dataElements_p);

  // Fill in the header and trailer
  header.service = service;
  header.function = function;
  header.length = htole16(length);
  trailer = SMP_serviceEndMsgSet;

  // Fill in and attach the header element descriptor
  headerElement.length = sizeof(SMP_tlvHeader_t);
  headerElement.data_p = (uint8_t *)&header;
  headerElement.next_p = dataElements_p;

  // Fill in and attach the trailer element descriptor
  trailerElement.length = sizeof(trailer);
  trailerElement.data_p = &trailer;
  trailerElement.next_p = NULL;
  lastDataElement_p = SES_GetLastChainElement(&headerElement);
  lastDataElement_p->next_p = &trailerElement;

  // Send the message and release the buffer after it egresses
  rv = SES_ROUTE_SendMessage(sesId,
                             msgHdrVersion,
                             &headerElement);
  if (rv == SMP_OK) {
    SMP_msgStats_g.messagesSent++;
  }

  SMP_remoteStatTxCount_g++;

  return rv;
}

/**
 *  Register a service for message handling
 */
int32_t SMP_RegisterService(SMP_service_t service,
                            SMP_ServiceHandler_t handler)
{
  if (!SMP_inititialized_g)
    return SMP_NOT_INITIALIZED;

  if ((int32_t) (service - SMP_MAX_SERVICE) > 0)
    return SMP_ERR_INVALID_SERVICE;

  if (SMP_serviceTable_g[service] != SMP_invalidServiceHandler)
    return SMP_ERR_ALREADY_REGISTERED;

  SMP_serviceTable_g[service] = handler;
  SMP_msgStats_g.registeredServices++;

  return SMP_OK;
}

/**
 *  provide runtime statistics
 */
int32_t SMP_MsgGetStats(SMP_msgStatistics_t *statsOut_p, int32_t clear)
{
  if (statsOut_p == NULL)
    return SMP_ERROR;

  memcpy(statsOut_p, &SMP_msgStats_g, sizeof(SMP_msgStatistics_t));

  if (clear) {
    SMP_msgStats_g.alreadyInitializedCount = 0;
    SMP_msgStats_g.notInitializedCount = 0;
    SMP_msgStats_g.noCommunicationsCount = 0;
    SMP_msgStats_g.alreadyRegistered = 0;
    SMP_msgStats_g.invalidServiceCalls = 0;
    SMP_msgStats_g.invalidLengthCalls = 0;
    SMP_msgStats_g.applicationErrorCalls = 0;
    SMP_msgStats_g.bufferAllocErrors = 0;
  }
  return SMP_OK;
}

/**
 *  send request to remote partner for current stats/info
 */
int32_t SMP_RequestRemoteStats(sesID_t sesId,
                               SMP_msgHdrVersion_t msgHdrVersion)
{
  SMP_SendMessage(sesId,
                  msgHdrVersion,
                  SMP_serviceMessaging,
                  SMP_interfaceRemoteStatsRequest,
                  0,
                  SMP_bestEffort,
                  0,
                  0);

  return SMP_remoteStatRxCount_g;
}

/**
 *  get most current copy of remote stats/info
 */
int32_t SMP_GetRemoteStats(SMP_msgStatistics_t *statsOut_p)
{
  memcpy(statsOut_p, &SMP_remoteStats_g, sizeof(SMP_msgStatistics_t));

  return SMP_remoteStatRxCount_g;
}
