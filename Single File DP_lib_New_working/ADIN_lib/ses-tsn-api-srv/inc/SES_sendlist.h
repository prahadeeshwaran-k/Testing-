/*
* Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc. and
* its licensors.
*/

/* Exclusionary ifdef */
#ifndef SES_SENDLIST_H_
#define SES_SENDLIST_H_

// Includes *******************************************************************
#include <stdint.h>
#include "SES_interface_management.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define SES_MAX_SUBLIST          (32) /**< Maximum number of sublists in send list */
#define SES_MAX_SUBLIST_ENTRIES  (8)  /**< Maximum number of sublist frame entries */
#define SES_MAX_FRAME_ID         (16) /**< Maximum number of registered frames */

// ----------------------------------------------------------------------------
/* Enumerations go here*/

// ----------------------------------------------------------------------------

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
 *
 * @brief     Create send list
 *
 * @param[in]   sublistCount: number of sublists (1 - 32)
 * @param[in]   repeatPeriod_ns:  period between repeats of full
 *                                send list (nanosecond lsb, 32 us - 100 msec)
 * @param[in]   lpbkPort: port to use for loopback functionality
 *
 * @return                          Status
 *   - #SES_OK                      success
 *   - #SES_PARAM_ERROR             if arguments are invalid
 *   - #SES_ERROR                   failure
 *   - #SES_ERROR_MSTP_ENABLED      MSTP is enabled on loopbackport, disable MSTP on port before calling create sendlist
 *
 */
int32_t SES_SendListCreate(int32_t sublistCount,
                           uint32_t repeatPeriod_ns,
                           int32_t lpbkPort);

/**
 *
 * @brief       Create a sublist for the sendlist
 *
 * @param[in]   sublistIdx: index (0 to sublistCount-1)) used to identify the
 *                          list
 * @param[in]   listLength: number of frames (max) in the sublist
 * @param[in]   startOffset_ns: offset in nanoseconds from the beginning of a
 *                              send list period
 *
 * @return                               Status
 *   - #SES_PARAM_ERROR                  invalid parameter passed in
 *   - #SES_ERROR                        failure
 *   - #SES_SEND_LIST_NOT_CREATED        Create sendlist before creating sublist
 *
 */
int32_t SES_SublistCreate(int32_t sublistIdx,
                          int32_t listLength,
                          uint32_t startOffset_ns);

/**
 *
 * @brief       Register a frame for use in the send list
 *
 * @param[out]  frameID_p:  pointer for number from 0-MAX_FRAME_ID, each frame
 *                          will have a unique ID
 * @param[in]   frameSize:  number of bytes in the ethernet frame, including all
 *                          headers
 *                          if FCS is included, it is included in the length,
 *                          otherwise not.
 * @param[in]   generateFCS: set to 0 if the FCS is included in the frame written
 *                           by host, 1 if the SES should generate the FCS on the
 *                           transmitted frame
 * @param[in]   xmitPriority:  indicate which transmit priority/queue (0-7) to
 *                             insert the frame into on egress port(s).
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_RegisterFrame(int32_t* frameID_p,
                          int32_t frameSize,
                          int32_t generateFCS,
                          int32_t xmitPriority);

/**
 *
 * @brief       Add a registered frame to a sublist
 *
 * @param[in]   frameID:  same ID used when frame was registered
 * @param[in]   sublist:  number of the sublist to add the frame to
 * @param[in]   sublistIndex:  index into the sublist at which to insert the
 *                             frame (sublistIndex 5 == 6th frame in the list)
 *
 * @note  frame must be registered prior to being added to a sublist
 *
 * @return                            Status
 *   - #SES_OK                        success
 *   - #SES_PARAM_ERROR               invalid parameter passed in
 *   - #SES_ERROR                     failure
 *   - #SES_SUBLIST_NOT_CREATED       Sublist not created
 *
 */
int32_t SES_AddFrameToSublist(int32_t frameID,
                              int32_t sublist,
                              int32_t sublistIndex);

/**
 *
 * @brief       Start send list
 *
 * @param[in]   startTime:  working clock time at which to begin operation
 *                          (start 0th base period).
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SendListStart(uint32_t startTime);

/**
 *
 * @brief       Update frame in send list
 *
 * @param[in]   frameID:  same ID used when frame was registered
 * @param[in]   frameEnable:  Enable or disable frame transmission -
 *                            0 = disable : 1 = enable
 * @param[in]   frameSize:  number of bytes in the ethernet frame
 * @param[in]   frameData_p:  pointer to frame data to be sent to SES
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_UpdateRegisteredFrame(int32_t frameID,
                                  int32_t frameEnable,
                                  int32_t frameSize,
                                  uint8_t *frameData_p);

/**
*
* @brief       Stop transmiting registered frame
*
* @param[in]   frameID:  same ID used when frame was registered
*
* @return                  Status
*   - #SES_OK              success
*   - #SES_PARAM_ERROR     invalid parameter passed in
*   - #SES_ERROR           failure
*
*/
int32_t SES_StopRegisteredFrame(int32_t frameID);

/**
 *
 * @brief     Create send list
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   sublistCount: number of sublists (1 - 32)
 * @param[in]   repeatPeriod_ns:  period between repeats of full
 *                                send list (nanosecond lsb, 32 us - 100 msec)
 * @param[in]   lpbkPort: port to use for loopback functionality
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     if arguments are invalid
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SendListCreate(sesID_t sesId,
                              int32_t sublistCount,
                              uint32_t repeatPeriod_ns,
                              int32_t lpbkPort);

/**
 *
 * @brief       Create a sublist for the sendlist
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   sublistIdx: index (0 to sublistCount-1)) used to identify the
 *               list
 * @param[in]   listLength: number of frames (max) in the sublist
 * @param[in]   startOffset_ns: offset in nanoseconds from the beginning of a
 *              send list period
 *
 * @return                  Status
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_PARAM_ERROR     if arguments are invalid
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SublistCreate(sesID_t sesId,
                             int32_t sublistIdx,
                             int32_t listLength,
                             uint32_t startOffset_ns);

/**
 *
 * @brief       Register a frame for use in the send list
 *
 * @param[in]   sesId: ID of target SES device
 * @param[out]  frameID_p:  pointer for number from 0-MAX_FRAME_ID, each frame
 *                          will have a unique ID
 * @param[in]   frameSize:  number of bytes in the ethernet frame, including all
 *                          headers
 *                          if FCS is included, it is included in the length,
 *                          otherwise not.
 * @param[in]   generateFCS: set to 0 if the FCS is included in the frame written
 *                           by host, 1 if the SES should generate the FCS on the
 *                           transmitted frame
 * @param[in]   xmitPriority:  indicate which transmit priority/queue (0-7) to
 *                             insert the frame into on egress port(s).
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_RegisterFrame(sesID_t sesId,
                             int32_t* frameID_p,
                             int32_t frameSize,
                             int32_t generateFCS,
                             int32_t xmitPriority);

/**
 *
 * @brief       Add a registered frame to a sublist
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   frameID:  same ID used when frame was registered
 * @param[in]   sublist:  number of the sublist to add the frame to
 * @param[in]   sublistIndex:  index into the sublist at which to insert the frame
 *                             (sublistIndex 5 == 6th frame in the list)
 *
 * @note  frame must be registered prior to being added to a sublist
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_AddFrameToSublist(sesID_t sesId,
                                 int32_t frameID,
                                 int32_t sublist,
                                 int32_t sublistIndex);

/**
 *
 * @brief       Start send list
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   startTime:  working clock time at which to begin operation
 *                          (start 0th base period).
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SendListStart(sesID_t sesId, uint32_t startTime);

/**
 *
 * @brief       Update frame in send list
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   frameID:  same ID used when frame was registered
 * @param[in]   frameEnable:  Enable or disable frame transmission -
 *                            0 = disable : 1 = enable
 * @param[in]   frameSize:  umber of bytes in the ethernet frame
 * @param[in]   frameData_p:  pointer to frame data to be sent to SES
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_UpdateRegisteredFrame(sesID_t sesId,
                                     int32_t frameID,
                                     int32_t frameEnable,
                                     int32_t frameSize,
                                     uint8_t *frameData_p);

/**
*
* @brief       Stop transmiting registered frame
*
* @param[in]   sesId: ID of target SES device
* @param[in]   frameID:  same ID used when frame was registered
*
* @return                  Status
*   - #SES_OK              success
*   - #SES_PARAM_ERROR     invalid parameter passed in
*   - #SES_ERROR           failure
*
*/
int32_t SES_MX_StopRegisteredFrame(sesID_t sesId, int32_t frameID);

// End Functions **************************************************************

#endif /* SES_SENDLIST_H_ */