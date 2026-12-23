/*
 * Copyright (c) 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_PORT_MESSAGE_TAP_H_
#define SES_PORT_MESSAGE_TAP_H_

// Includes *******************************************************************
#include <stdint.h>
// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
/* This is the filename and location for storage of the message log if enabled. */
#define SES_PORT_LOG_DIRECTORY       "message_log"
#define SES_CAPTURE_FILE             "message_log/capture.pcap"
// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here*/
// ----------------------------------------------------------------------------
/* Globals go here*/
// ----------------------------------------------------------------------------
/* Static globals go here*/
// End Global Variables *******************************************************

// Functions ******************************************************************

/**
* @brief Record a message in the tap log
*
* @param[in]        pcapFileLocation_p          Path to an existing Pcap file
* @param[in]        size                        Size of sent message
* @param[in]        packetData_p                Raw packet data
*
*
* @return                              Status
*   - #SES_OK                          success
*   - #SES_ERROR                       unable to open file at path, error recording message
*/
int32_t SES_PORT_LogMessage(const char *pcapFileLocation_p,
                            uint32_t size,
                            uint8_t *packetData_p);

/**
* @brief Record a message without ETH header in the tap log
*
* @param[in]        pcapFileLocation_p          Path to an existing Pcap file
* @param[in]        size                        Size of sent message
* @param[in]        packetData_p                Raw packet data
*
*
* @return                              Status
*   - #SES_OK                          success
*   - #SES_ERROR                       unable to open file at path, error recording message, frame size too large
*/
int32_t SES_PORT_LogHeaderlessMessage(const char *pcapFileLocation_p,
                                      uint32_t size,
                                      uint8_t *packetData_p);

/**
* @brief Create a Pcap file for recording messages
*
* @param[in]        pcapFileLocation_p          Path at which the Pcap file will be created
*
*
* @return                              Status
*   - #SES_OK                          success
*   - #SES_PARAM_ERROR                 null pointers for file location or handle
*   - #SES_ERROR                       unable to open file at path
*/
int32_t SES_PORT_CreatePcapFile(const char *pcapFileLocation_p);

/**
* @brief Dlete a Pcap file
*
* @param[in]        pcapFileLocation_p          Path to an existing Pcap file
*
*
* @return                              Status
*   - #SES_OK                          success
*   - #SES_PARAM_ERROR                 null pointers for path
*   - #SES_ERROR                       unable to open file at path
*/
int32_t SES_PORT_DeletePcapFile(const char *pcapFileLocation_p);

// End Functions **************************************************************

#endif /* SES_PORT_MESSAGE_TAP_H_ */
