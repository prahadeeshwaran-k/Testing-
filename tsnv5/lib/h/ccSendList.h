/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom and
* its licensors.
*/

/* Exclusionary ifdef */
#ifndef CC_SEND_LIST_H
#define CC_SEND_LIST_H

// Includes *******************************************************************
#include <stdint.h>
#include "ccInterfaceManagement.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define CC_MAX_SUB_LIST          (32) /**< Maximum number of sublists in send list */
#define CC_MAX_SUB_LIST_ENTRIES  (8)  /**< Maximum number of sublist frame entries */
#define CC_MAX_FRAME_ID         (16) /**< Maximum number of registered frames */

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
 *   - #CCOK                      success
 *   - #CCPARAMERROR             if arguments are invalid
 *   - #CCERROR                   failure
 *   - #CCERRORMSTPENABLED      MSTP is enabled on loopbackport, disable MSTP on port before calling create sendlist
 *
 */
int32_t CCSendListCreate(int32_t sublistCount,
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
 *   - #CCPARAMERROR                  invalid parameter passed in
 *   - #CCERROR                        failure
 *   - #CCSENDLISTNOTCREATED        Create sendlist before creating sublist
 *
 */
int32_t CCSublistCreate(int32_t sublistIdx,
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
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCRegisterFrame(int32_t* frameID_p,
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
 *   - #CCOK                        success
 *   - #CCPARAMERROR               invalid parameter passed in
 *   - #CCERROR                     failure
 *   - #CCSUBLISTNOTCREATED       Sublist not created
 *
 */
int32_t CCAddFrameToSublist(int32_t frameID,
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
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCSendListStart(uint32_t startTime);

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
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCUpdateRegisteredFrame(int32_t frameID,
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
*   - #CCOK              success
*   - #CCPARAMERROR     invalid parameter passed in
*   - #CCERROR           failure
*
*/
int32_t CCStopRegisteredFrame(int32_t frameID);

/**
 *
 * @brief     Create send list
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   sublistCount: number of sublists (1 - 32)
 * @param[in]   repeatPeriod_ns:  period between repeats of full
 *                                send list (nanosecond lsb, 32 us - 100 msec)
 * @param[in]   lpbkPort: port to use for loopback functionality
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     if arguments are invalid
 *   - #CCERROR           failure
 *
 */
int32_t CCMxSendListCreate(ccID_t ccId,
                              int32_t sublistCount,
                              uint32_t repeatPeriod_ns,
                              int32_t lpbkPort);

/**
 *
 * @brief       Create a sublist for the sendlist
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   sublistIdx: index (0 to sublistCount-1)) used to identify the
 *               list
 * @param[in]   listLength: number of frames (max) in the sublist
 * @param[in]   startOffset_ns: offset in nanoseconds from the beginning of a
 *              send list period
 *
 * @return                  Status
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCPARAMERROR     if arguments are invalid
 *   - #CCERROR           failure
 *
 */
int32_t CCMxSublistCreate(ccID_t ccId,
                             int32_t sublistIdx,
                             int32_t listLength,
                             uint32_t startOffset_ns);

/**
 *
 * @brief       Register a frame for use in the send list
 *
 * @param[in]   ccId: ID of target SES device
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
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCMxRegisterFrame(ccID_t ccId,
                             int32_t* frameID_p,
                             int32_t frameSize,
                             int32_t generateFCS,
                             int32_t xmitPriority);

/**
 *
 * @brief       Add a registered frame to a sublist
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   frameID:  same ID used when frame was registered
 * @param[in]   sublist:  number of the sublist to add the frame to
 * @param[in]   sublistIndex:  index into the sublist at which to insert the frame
 *                             (sublistIndex 5 == 6th frame in the list)
 *
 * @note  frame must be registered prior to being added to a sublist
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCMxAddFrameToSublist(ccID_t ccId,
                                 int32_t frameID,
                                 int32_t sublist,
                                 int32_t sublistIndex);

/**
 *
 * @brief       Start send list
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   startTime:  working clock time at which to begin operation
 *                          (start 0th base period).
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCMxSendListStart(ccID_t ccId, uint32_t startTime);

/**
 *
 * @brief       Update frame in send list
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   frameID:  same ID used when frame was registered
 * @param[in]   frameEnable:  Enable or disable frame transmission -
 *                            0 = disable : 1 = enable
 * @param[in]   frameSize:  umber of bytes in the ethernet frame
 * @param[in]   frameData_p:  pointer to frame data to be sent to SES
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 *
 */
int32_t CCMxUpdateRegisteredFrame(ccID_t ccId,
                                     int32_t frameID,
                                     int32_t frameEnable,
                                     int32_t frameSize,
                                     uint8_t *frameData_p);

/**
*
* @brief       Stop transmiting registered frame
*
* @param[in]   ccId: ID of target SES device
* @param[in]   frameID:  same ID used when frame was registered
*
* @return                  Status
*   - #CCOK              success
*   - #CCPARAMERROR     invalid parameter passed in
*   - #CCERROR           failure
*
*/
int32_t CCMxStopRegisteredFrame(ccID_t ccId, int32_t frameID);

// End Functions **************************************************************

#endif /* CC_SEND_LIST_H */