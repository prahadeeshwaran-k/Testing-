/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include "../h_stock/ccSmpDebug.h"
#include "../h_stock/ccSmpEthFork.h"
#include "../h_stock/ccSmpStackApi.h"

#include "../h_stock/ccRouteLibrary.h"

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
#define SMP_HEADER_OVERHEAD                   (4)
#define SMP_MAC_LENGTH                        (6)

#define LEGACY_REMOTE_STATS_SIZE              (0x1c)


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
int32_t CCSmpReceiveMessage(ccID_t ccId,
                           int32_t size,
                           void *data_p)
{
  uint8_t service;
  uint8_t function;
  uint16_t length;
  uint8_t *uint8_p;
  int32_t response;

  /* uint8_p becomes the working pointer as we move through the messages */
  uint8_p = data_p;

  do {
    service = uint8_p[0];
    function = uint8_p[1];
    if (service == SMP_serviceEndMsgSet)
      break;

    length = (uint16_t)(uint8_p[2] + (uint8_p[3] << 8));

    size = size - SMP_HEADER_OVERHEAD;

    /* validate length (checks for erroneous length and for negative size) */
    if (length > size) {
      /* length error, bail */
      return CC_PORT_ERROR;
    }

    SMP_msgStats_g.messagesReceived++;

    if (length <= SMP_MAX_TLV_LENGTH) {
      response = SMP_serviceTable_g[service](ccId,
                                             function,
                                             length,
                                             &uint8_p[SMP_HEADER_OVERHEAD]);
      if (response != SMP_OK){
        if(SMP_msgStats_g.applicationErrorCalls < 0xff)
          SMP_msgStats_g.applicationErrorCalls++;
      }
    } else {
      if (SMP_msgStats_g.invalidLengthCalls < 0xff)
        SMP_msgStats_g.invalidLengthCalls++;
    }

    // Compensate the remaining size by the length of this TLV
    size = size - length;

    // Point at the next TLV
    uint8_p = &uint8_p[length + SMP_HEADER_OVERHEAD];
  } while (size > 0);

  return CC_PORT_OK;
}

/**
 *  handler for uninstalled service accesses
 */
static int32_t SMP_invalidServiceHandler(ccID_t ccId,
                                         uint8_t function,
                                         uint16_t size,
                                         void *data_p)
{
  /* eliminate warnings for unused parameters */
  (void)ccId;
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
static int32_t SMP_messagingServiceHandler(ccID_t ccId,
                                           uint8_t function,
                                           uint16_t size,
                                           void *data_p)
{
  int32_t result = SMP_OK;
  /* eliminate warnings for unused parameters */
  (void)ccId;
#ifndef SERVER_SIDE
  ccID_t srcSesId;
#endif

  switch (function) {
    case SMP_interfaceRemoteStatsRequest:
      // received a request for our stats -- so send 'em
      CCSmpSendMessage(CC_PLACEHOLDER_DEVICE_ID,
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
      result = CC_PORT_ForwardMessage(size, data_p);
      if (result == CC_PORT_OK) {
        SMP_msgStats_g.fwdMsgReqSucCnt++;
      } else {
        SMP_msgStats_g.fwdMsgReqFailCnt++;
      }
#else
      if(CCRouteReverseMacLookup((uint8_t*)data_p + 6, &srcSesId) == CC_ROUTE_OK) 
      {
        result = CCSmpForkReceiveMessage(srcSesId,
                                        CC_PORT_ethInterface,
                                        size,
                                        data_p,
                                        -1,
                                        0,
                                        NULL);
        if (result == SMP_OK) 
        {
          SMP_msgStats_g.fwdMsgRespSucCnt++;
        } 
        else 
        {
          SMP_msgStats_g.fwdMsgRespFailCnt++;
        }
      } 
      else 
      {
        SMP_rvsMacLookupFlrCnt_g++;
        result = SMP_ERROR;
      }
#endif
      break;

    default:
      result = SMP_FUNCTION_ERROR;
      break;
  }

  return result;
}

/**
 *  Initialize the SMP Stack
 */
int32_t CCSmpInit(void)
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
 *  Send a Message
 *
 * This routine is thread-agnostic. Management of multi-threaded access is
 * a deferred to the SMP_hostSendMsg() function and the buffer allocation
 * function.
 */
int32_t CCSmpSendMessage(ccID_t ccId,
                        SMP_msgHdrVersion_t msgHdrVersion,
                        SMP_service_t service,
                        uint8_t function,
                        uint16_t length,
                        SMP_messageUrgency_t urgency,
                        void *data_p,
                        int32_t moreToFollow)
{
  int32_t rv;
  uint8_t *buffer_p;
  uint16_t var;
  int32_t response;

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

  if (length > SMP_MAX_TLV_LENGTH)
    return SMP_ERR_BAD_PARAM;

  if (length > 0)
    if (data_p == NULL)
      return SMP_ERR_BAD_PARAM;

  /* buffer size includes data plus header plus end of message ID (1 byte) */
  response = CCPortMalloc((void **)&buffer_p,
                             length + SMP_HEADER_OVERHEAD + 1);

  if (response != 0) {
    if (SMP_msgStats_g.bufferAllocErrors < 0xFF)
      SMP_msgStats_g.bufferAllocErrors++;
    return SMP_ERROR;
  }

  buffer_p[0] = (uint8_t)service;
  buffer_p[1] = function;
  var = _SWAP16(length);
  memcpy(&buffer_p[2], &var, sizeof(length));
  memcpy(&buffer_p[SMP_HEADER_OVERHEAD], data_p, length);

  /* add an end of message command */
  buffer_p[SMP_HEADER_OVERHEAD + length] = SMP_serviceEndMsgSet;
  length++;

  /* Send the message and release the buffer after it egresses */
  rv = CCRouteSendMessage(ccId,
                             msgHdrVersion,
                             length + SMP_HEADER_OVERHEAD,
                             (void**)&buffer_p);
  if (rv == SMP_OK) {
    SMP_msgStats_g.messagesSent++;
  } else {
    // Release the buffer ourselves on any send error
    CCPortFree(buffer_p);
  }

  SMP_remoteStatTxCount_g++;
  return rv;
}

/**
 *  Register a service for message handling
 */
int32_t CCSmpRegisterService(SMP_service_t service,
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
int32_t CCSmpMsgGetStats(SMP_msgStatistics_t *statsOut_p, int32_t clear)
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
int32_t CCSmpRequestRemoteStats(ccID_t ccId,
                               SMP_msgHdrVersion_t msgHdrVersion)
{
  CCSmpSendMessage(ccId,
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
int32_t CCSmpGetRemoteStats(SMP_msgStatistics_t *statsOut_p)
{
  memcpy(statsOut_p, &SMP_remoteStats_g, sizeof(SMP_msgStatistics_t));

  return SMP_remoteStatRxCount_g;
}
