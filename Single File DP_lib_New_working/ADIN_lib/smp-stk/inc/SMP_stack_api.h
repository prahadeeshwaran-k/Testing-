/*
 * Copyright (c) 2019 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */
#ifndef SMP_STACK_H
#define SMP_STACK_H

#include <stdint.h>
#include <string.h>

#include "SES_interface_management.h"
#include "SES_message_element.h"

#include "SMP_services.h"

#define SES_PLACEHOLDER_DEVICE_ID      (0)

typedef enum {
  SMP_bestEffort,
  SMP_urgent
} SMP_messageUrgency_t;

typedef enum {
  SMP_interfaceRemoteStatsResponse = 0,
  SMP_interfaceRemoteStatsRequest,
  SMP_interfaceForwardMessageRequest,
  SMP_interfaceErrorMessageResponse,
  SMP_interfaceFunctionCount                  /* always last in list */
} SMP_serviceMsgFunctions_t;

typedef enum {
  SMP_msgHdrVersionBoot,
  SMP_msgHdrVersion1
} SMP_msgHdrVersion_t;

/* SMP boot version message header */
typedef struct {
  uint16_t messageSize;
} SMP_messageHeaderBoot_t;

/* SMP version 1 message header */
typedef struct {
  uint16_t subType;
  uint16_t reserved;
  uint16_t messageSize;
} SMP_messageHeaderVersion1_t;

/* statistics kept by the stack
 * Error counters saturate at 0xFF */
typedef struct {
  int versionMajor;
  int versionMinor;
  int messagesSent;
  int messagesReceived;

  uint8_t registeredServices;
  uint8_t initialized;
  uint8_t alreadyInitializedCount;
  uint8_t notInitializedCount;
  uint8_t noCommunicationsCount;
  uint8_t alreadyRegistered;
  uint8_t invalidServiceCalls;
  uint8_t invalidLengthCalls;
  uint8_t applicationErrorCalls;
  uint8_t bufferAllocErrors;

  int fwdMsgReqSucCnt;
  int fwdMsgReqFailCnt;
  int fwdMsgRespSucCnt;
  int fwdMsgRespFailCnt;
} SMP_msgStatistics_t;


/**
 * service handler callback function
 *
 * sesId      -- id of ses device
 * function   -- sub-function requested
 * size       -- size of data (bytes) provided for function
 * data_p     -- pointer to parameter data for application
 *
 * return  SMP_OK  on success
 *         SMP_FUNCTION_ERROR   on unsupported function
 *         SMP_ERR_BAD_PARAM    on error in parameter data or size
 */
typedef int32_t (*SMP_ServiceHandler_t)(sesID_t sesId,
                                        uint8_t function,
                                        uint16_t size,
                                        void *data_p);

/**
 * Initialize the SMP Stack
 *
 * return  SMP_OK                  on success
 *         SMP_ERROR               on failure
 *         SMP_ALREADY_INITIALIZED on repeated calls
 */
int32_t SMP_Init(void);

/**
 * Receive and process SMP message.  Should be called after message is
 * determined not to be an Ethernet frame via the fork.
 *
 * sesId   -- ID of target SES device
 * size    -- Payload size of the SMP message
 * data_p  -- Pointer to first byte of payload data
 *
 * return  SMP_OK on success
 *         SMP_ERR_BAD_PARAM  null pointer, length out of range
 *         SMP_ERR_NOT_INITIALIZED  messaging not initialized
 */
int32_t SMP_ReceiveMessage(sesID_t sesId,
                           int32_t size,
                           void *data_p);

/**
 * Send a Message
 *
 * Use this function to package and send raw data in an SMP message.
 * Use SMP_SendMessageByElements() to send a message specified by a linked
 * SES_messageElement_t list.
 *
 * sesId          -- ID of target SES device
 * msgHdrVersion  -- Message header version to use
 * service        -- SMP service code to be addressed on receiver
 * function       -- SMP function code to process the data
 * length         -- length in bytes of the data field
 * urgency        -- urgency with which to send the message
 * data_p         -- pointer to the data to be sent
 *                   note: pointer not checked if length == 0
 * moreToFollow   -- if 0, message will be sent on this call, else following
 *                   message will be concatenated with the current one.
 *
 * return  SMP_OK on success
 *         SMP_ERR_BAD_PARAM  null data pointer
 *         SMP_ERR_NOT_INITIALIZED  messaging not initialized
 */
int32_t SMP_SendMessage(sesID_t sesId,
                        SMP_msgHdrVersion_t msgHdrVersion,
                        SMP_service_t service,
                        uint8_t function,
                        uint16_t length,
                        SMP_messageUrgency_t urgency,
                        void *data_p,
                        int32_t moreToFollow);

/**
 * Send a Message by Elements
 *
 * Use this function to send a message specified by a linked
 * SES_messageElement_t list. Use SMP_SendMessage() to package
 * and send raw data in an SMP message.
 *
 * sesId          -- ID of target SES device
 * msgHdrVersion  -- Message header version to use
 * service        -- SMP service code to be addressed on receiver
 * function       -- SMP function code to process the data
 * urgency        -- urgency with which to send the message
 * dataElements_p -- pointer to message element chain to be sent as payload
 * moreToFollow   -- if 0, message will be sent on this call, else following
 *                   message will be concatenated with the current one.
 *
 * return  SMP_OK on success
 *         SMP_ERR_NOT_INITIALIZED  messaging not initialized
 */
int32_t SMP_SendMessageByElements(sesID_t sesId,
                                  SMP_msgHdrVersion_t msgHdrVersion,
                                  SMP_service_t service,
                                  uint8_t function,
                                  SMP_messageUrgency_t urgency,
                                  SES_messageElement_t *dataElements_p,
                                  int32_t moreToFollow);

/**
 * Register a service for message handling
 *
 * service  -- service number (see smp_services.h)
 * handler  -- handler for supported functions
 *
 * return  SMP_OK  on success
 *         SMP_ERR_ALREADY_REGISTERED if 'service' is already registered
 *         SMP_ERR_BAD_PARAM if 'handler' is null
 *         SMP_ERR_INVALID_SERVICE if 'service' out of range
 *         SMP_ERR_NOT_INITIALIZED if SMP is not initialized
 */
int32_t SMP_RegisterService(SMP_service_t service,
                            SMP_ServiceHandler_t handler);

/**
 * provide runtime statistics
 *
 * statsOut -- pointer to location to copy statistics to
 * clear    -- if non-zero, clear error counters
 *
 * return  SMP_OK    on success
 *         SMP_ERROR on invalid pointer to statsOut
 */
int32_t SMP_MsgGetStats(SMP_msgStatistics_t *statsOut, int32_t clear);

/**
 * Send request to remote partner for current stats/info
 *
 * sesId          -- ID of target SES device
 * msgHdrVersion  -- Message header version to use
 *
 * return   serial number of current remote statistics
 *          starts at zero and increments
 */
int32_t SMP_RequestRemoteStats(sesID_t sesId,
                               SMP_msgHdrVersion_t msgHdrVersion);

/**
 * get most recently received copy of remote stats/info
 *
 * statsOut  pointer to location to copy statistics to
 *
 * return  SMP_ERROR if no valid stats available
 *         serial number of remote statistics
 *         (same value as returned by SMP_RequestRemoteStats()
 */
int32_t SMP_GetRemoteStats(SMP_msgStatistics_t *statsOut);

/**
 * Forward an encapsulated SMP message
 *
 * size     Size in bytes of the entire message or set of messages
 *
 * data_p   Pointer to message contents
 *
 * return   SES_PORT_OK on success
 *          SES_PORT_INVALID_PARAM on invalid parameter
 *          SES_PORT_SEND_ERROR on failure to send
 *          SES_PORT_NOT_INITIALIZED called before initialization
 */
int SES_PORT_ForwardMessage(int size, void *data_p);

#endif /* SMP_STACK_H */