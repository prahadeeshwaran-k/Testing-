/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */
#ifndef CC_SMP_STACK_H_
#define CC_SMP_STACK_H_

#include <stdint.h>
#include <string.h>

#include "../h/ccInterfaceManagement.h"
#include "ccSmpServices.h"

#define SMP_MAX_TLV_LENGTH             (1536) /* enable sending Ethernet
                                                 frames over SPI */

#define CC_PLACEHOLDER_DEVICE_ID      (0)

typedef enum {
  SMP_bestEffort,
  SMP_urgent
} SMP_messageUrgency_t;

typedef enum {
  SMP_interfaceRemoteStatsResponse = 0,
  SMP_interfaceRemoteStatsRequest,
  SMP_interfaceForwardMessageRequest,
  SMP_interfaceFunctionCount                  /* always last in list */
} SMP_serviceMsgFunctions_t;

typedef enum {
  SMP_msgHdrVersionBoot,
  SMP_msgHdrVersion1
} SMP_msgHdrVersion_t;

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
 * ccId      -- id of ses device
 * function   -- sub-function requested
 * size       -- size of data (bytes) provided for function
 * data_p     -- pointer to parameter data for application
 *
 * return  SMP_OK  on success
 *         SMP_FUNCTION_ERROR   on unsupported function
 *         SMP_ERR_BAD_PARAM    on error in parameter data or size
 */
typedef int32_t (*SMP_ServiceHandler_t)(ccID_t ccId,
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
int32_t CCSmpInit(void);

/**
 * Receive and process SMP message.  Should be called after message is
 * determined not to be an Ethernet frame via the fork.
 *
 * ccId   -- ID of target SES device
 * size    -- Payload size of the SMP message
 * data_p  -- Pointer to first byte of payload data
 *
 * return  SMP_OK on success
 *         SMP_ERR_BAD_PARAM  null pointer, length out of range
 *         SMP_ERR_NOT_INITIALIZED  messaging not initialized
 */
int32_t CCSmpReceiveMessage(ccID_t ccId,
                           int32_t size,
                           void *data_p);

/**
 * Send a Message
 *
 * ccId          -- ID of target SES device
 * msgHdrVersion  -- Message header version to use
 * service        -- SMP service code to be addressed on receiver
 * function       -- SMP function code to process the data
 * length         -- length in bytes of the data field
 * urgency        -- urgency with which to send the message
 * data_p         -- pointer to the data to be sent
 *                   note: pointer not checked if length == 0
 * moreToFollow -- if 0, message will be sent on this call, else following
 *                 message will be concatenated with the current one.
 *
 * return  SMP_OK on success
 *         SMP_ERR_BAD_PARAM  null pointer, length out of range
 *         SMP_ERR_NOT_INITIALIZED  messaging not initialized
 */
int32_t CCSmpSendMessage(ccID_t ccId,
                        SMP_msgHdrVersion_t msgHdrVersion,
                        SMP_service_t service,
                        uint8_t function,
                        uint16_t length,
                        SMP_messageUrgency_t urgency,
                        void *data_p,
                        int32_t moreTofollow);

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
int32_t CCSmpRegisterService(SMP_service_t service,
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
int32_t CCSmpMsgGetStats(SMP_msgStatistics_t *statsOut, int32_t clear);

/**
 * Send request to remote partner for current stats/info
 *
 * ccId          -- ID of target SES device
 * msgHdrVersion  -- Message header version to use
 *
 * return   serial number of current remote statistics
 *          starts at zero and increments
 */
int32_t CCSmpRequestRemoteStats(ccID_t ccId,
                               SMP_msgHdrVersion_t msgHdrVersion);

/**
 * get most recently received copy of remote stats/info
 *
 * statsOut  pointer to location to copy statistics to
 *
 * return  SMP_ERROR if no valid stats available
 *         serial number of remote statistics
 *         (same value as returned by CCSmpRequestRemoteStats()
 */
int32_t CCSmpGetRemoteStats(SMP_msgStatistics_t *statsOut);

/**
 * Forward an encapsulated SMP message
 *
 * size     Size in bytes of the entire message or set of messages
 *
 * data_p   Pointer to message contents
 *
 * return   CC_PORT_OK on success
 *          CC_PORT_INVALID_PARAM on invalid parameter
 *          CC_PORT_SEND_ERROR on failure to send
 *          CC_PORT_NOT_INITIALIZED called before initialization
 */
int CC_PORT_ForwardMessage(int size, void *data_p);

#endif /* SMP_STACK_H */