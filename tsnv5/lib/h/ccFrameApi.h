/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef _CC_L2_API_H
#define _CC_L2_API_H

// Includes *******************************************************************
#include <stdint.h>

#include "ccInterfaceManagement.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/** Maximum number of matches supported */
#define CC_MATCH_COUNT          (3)

/** Internal control signals - Do not call API with this value  */
#define CC_REMOTE_CALLBACK      (0xFFFFFFFF)
#define CC_REMOTE_FORWARD       (0xFFFFFFF0)

/** Max frame length
  * This is used as a check in the API only as a means to check the transmit
  * size prior to sending to SES.  Adjust to desired value.
  */
#define CC_L2_MAX_FRAME_LENGTH  (1522)

/** Attribute mask values */
#define CC_REQUEST_PORT_ATTRIBUTE                 (0x00000001)
#define CC_REQUEST_FREERUN_TIMESTAMP_ATTRIBUTE    (0x00000002)
#define CC_REQUEST_SYNTONIZED_TIMESTAMP_ATTRIBUTE (0x00000004)

/** Transmit controls */
#define CC_NO_TRANSFORM         (0xFF)
#define CC_USE_FORWARDING_TABLE (0x00)

// ----------------------------------------------------------------------------

/** @enum CC_frameType_t
 * @brief Enumeration names for the various frame types supported by SES.  The
 * values used in this enumeration are a subset of the values for consolidated
 * switch management (i.e. with fido5000).
 */
typedef enum {
  CC_standardFrame,

  CC_timestampFrameSync = 3,
  CC_timestampFramePdelayReq,
  CC_timestampFramePdelayResp,
  CC_lldpFrame,

  // Required END entry
  CC_frameLastEntry = 0x7FFFFFFF,  // entry is only used to ensure 4Byte size
                                     // sizing of enumeration
} CC_frameType_t;

/** @struct CC_frameAttributes_t
 *  @brief The structure returns the attribute data associated with a
 *  transmitted or received frame.  Driver allocates memory for this structure
 *  from the heap and will release it when the callback returns.
 *  @var CC_frameAttributes_t::attributeMask
 *  A set bit in the mask indicates the value in the structure is valid.  Note,
 *  timestamp source (Syntonized or Freerun) on receive of frame is unknown.  Both
 *  attributes are marked as valid.
 *  @var CC_frameAttributes_t::port
 *  Indicates the port the frame was transmitted on or received from.
 *  @var CC_frameAttributes_t::timestamp
 *  For a received frame this is the ingress timestamp, for a transmitted frame
 *  this is the egress timestamp.
 */
typedef struct {
  uint32_t attributeMask;
  uint32_t port;
  CC_timeSpec_t timestamp;
} CC_frameAttributes_t;

/** @brief match data type for extended filtering of received frames */
typedef struct {
  /**< Number of data bytes to match */
  uint8_t length;
  /**< Pointer to the list of data used for matching against the received frame */
  const uint8_t *data_p;
  /**< Pointer to the list of masks corresponding to each data byte */
  const uint8_t *mask_p;
  /**< Number of bytes past ethertype to start the match, offset is not from SOF */
  uint16_t offset;
} CC_matchData_t;

/** L2 API callback function signatures */
/** @typedef CC_txCallback_t
 *  @brief Callback function signature provided to driver when requesting
 *  attribute from SES.
 *  @param[in] cbParam_p
 *  Callback function parameter.
 *  @param[in] frameAttributes_p
 *  Data for requested attributes associated with the frame.
 */
typedef void (CC_txCallback_t)(void *cbParam_p, CC_frameAttributes_t *frameAttributes_p);
typedef CC_txCallback_t (*CC_txCallback_tp);

/** @typedef CC_rxCallback_t
 *  @brief Callback function signature provided to driver when requesting
 *  frames and attributes from the stack processor or SES.
 *  @param[in] frameLength
 *  The number of bytes in the frame.
 *  @param[in] frame_p
 *  Pointer to the frame data.  Driver allocates memory for this structure from
 *  the heap and will release it when the callback returns.
 *  @param[in] frameAttributes_p
 *  Data for requested attributes associated with the frame.
 */
typedef void (CC_rxCallback_t)(int32_t frameLength,
                                uint8_t *frame_p,
                                CC_frameAttributes_t *frameAttributes_p);
typedef CC_rxCallback_t (*CC_rxCallback_tp);

/** @struct CC_xmitData_t
 *  @brief SES specific parameters controlling the transmit functionality.
 *  @var CC_xmitData_t::generateFcs
 *  A value of "1" will cause SES to generate FCS for frame at the transmit port.
 *  A value of "0" indicates FCS is part of the frame data passed into the
 *  function.
 *  @var CC_xmitData_t::xmitPriority
 *  Transmit queue (0-7), applies to all ports.  Timestamp and LLDP frames have
 *  priority "7".
 *  @var CC_xmitData_t::egressPortMap
 *  A value of CC_USE_FORWARDING_TABLE will allow SES dynamic table to
 *  determine outbound ports.  Otherwise treated as a bit mask indicating
 *  outbound ports.  A "1" in bit "0" indicates transmission on port "0".
 *  @var CC_xmitData_t::transformId
 *  Transmit stream to apply (0-255). A value of CC_NO_TRANSFORM will apply no
 *  outbound transform at the transmit port.
 *  @var CC_xmitData_t::attributeRequest
 *  Mask value indicating the requested attribute(s) associated with
 *  transmission of the frame.  Attribute values are returned by the callback
 *  function parameter.  Attribute data is only valid for timestamp frames.
 */
typedef struct {
  uint8_t generateFcs;
  uint8_t xmitPriority;
  uint8_t egressPortMap;
  uint8_t transformId;
  uint32_t attributeRequest;
} CC_xmitData_t;

/** @struct CC_transmitFrameData_t
 *  @brief General data required for frame transmission
 *  @var CC_transmitFrameData_t::frameType
 *  Used to indicate the type of frame for transmit and associate a timestamp
 *  control.
 *  @var CC_transmitFrameData_t::data_p
 *  Frame data to be transmitted
 *  @var CC_transmitFrameData_t::byteCount
 *  The number of bytes in frame to be transmitted.  When sending the frame to
 *  SES the local hardware interface (ETH or SPI) must support a transaction
 *  size of the frame byteCount plus the control data in CC_transmitFrameData_t.
 *  Simillarly, if the Ethernet based SES host ports must be set to accept
 *  frames of the desired length.  See CCSetMtuSize.
 *  @var CC_transmitFrameData_t::cb_p
 *  The function that is called when the frame egresses the SES.  When the driver
 *  call returns the frame is enqueued for transmit but may not have exited SES.
 *  Memory for the frame can be released upon return of the driver call.
 *  @var CC_transmitFrameData_t::ses
 *  SES specific transmission controls
 */
typedef struct {
  CC_frameType_t frameType;
  uint32_t pad;
  void *data_p;
  int32_t byteCount;
  CC_txCallback_tp cb_p;
  void *cbParam_p;
  CC_xmitData_t ses;
} CC_transmitFrameData_t;

// ----------------------------------------------------------------------------
/* Enumerations go here*/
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
 * @brief Transmit a layer 2 frame through the SES
 *
 * NOTE:
 * If an egress timestamp is requested for a frame but that frame is dropped by
 * hardware, for whatever reason, the transmit callback will be invoked with a
 * cleared 'attributeMask' in the 'frameAttributes'. This is to give the user a
 * chance to e.g. free the memory for the callback argument if it was allocated
 * from heap.
 *
 * @param [in] txData_p -- pointer to frame and associated control data
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCXmitFrame(CC_transmitFrameData_t* txData_p);

/**
 * @brief Frames with the specified DMAC received at the stack processor will be
 * returned to the callback function.  No attribute data is available for frames
 * received at the stack processor.
 *
 * @param [in] mac_p -- pointer to destination MAC address in frame
 *
 * @param [in] callback_p -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCRxStackProcessorFramesByMac(uint8_t *mac_p,
                                        CC_rxCallback_tp callback_p);

/**
 * @brief Frames with the specified ethertype received at the stack
 * processor will be returned to the callback function.  No attribute data is
 * is available for frames received at the stack processor.
 *
 * @param [in] ethertype -- frame ethertype of interest
 *
 * @param [in] callback_p -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCRxStackProcessorFramesByEtype(uint16_t ethertype,
                                          CC_rxCallback_tp callback_p);

/**
 * @brief Frames with the specified DMAC received at a SES port will be returned
 * to the callback function with the requested attribute data.
 *
 * @param [in] mac_p            -- pointer to destination MAC address in frame
 *
 * @param [in] attributeRequest -- mask indicating attributes associated with
 *                                 frame that should be returned to the user
 *                                 via callback
 *
 * @param [in] callback_p       -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCRxSesFramesByMac(uint8_t* mac_p,
                             uint32_t attributeRequest,
                             CC_rxCallback_tp callback_p);

/**
 * @brief Frames with the specified ethertype and data received at a SES port
 * will be returned to the callback function with the requested attribute data.
 *
 * NOTE : Maximum of 3 distinct matches can be performed apart from the ethertype
 *        using the CC_matchData_t
 *
 * @param [in] ethertype        -- frame ethertype of interest
 *
 * @param [in] ethertypeMask    -- used to identify which bits of the two byte ethertype
 *                                 to use for compare
 *
 * @param [in] matchCount       -- number of matches to be done after ethertype
 *
 * @param [in] matchData_p      -- pointer to the data list to be compared against after matching the
 *                                 ethertype
 *
 * Example 1:  Check for IGMP protocol encapsulated by IPv4 packet. Set ethertype
 *             to 0x0800, ethertype mask to 0xffff to match all bits of ethertype,
 *             the match count is set to 1 as we're only interested in IPv4 protocol
 *             Set matchData_p, data to 0x02 (IGMP protocol), mask to 0xff to match
 *             all bits and offset to 9. If the upper nibble is only desired, then
 *             0xf0 would be used for mask.
 *
 * @param [in] attributeRequest -- mask indicating attributes associated with
 *                                 frame that should be returned to the user
 *                                 via callback
 *
 * @param [in] callback_p       -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCRxSesFramesByEtype(uint16_t ethertype,
                               uint16_t ethertypeMask,
                               uint8_t matchCount,
                               const CC_matchData_t *matchData_p,
                               uint32_t attributeRequest,
                               CC_rxCallback_tp callback_p);

/**
 * @brief Frames with the specified ethertype received at a SES port
 * will be returned to the callback function with the requested attribute data.
 *
 * @param [in] ethertype        -- frame ethertype of interest
 *
 * @param [in] attributeRequest -- mask indicating attributes associated with
 *                                 frame that should be returned to the user
 *                                 via callback
 *
 * @param [in] callback_p       -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCRxSesFramesByEtypeOnly(uint16_t ethertype,
                                   uint32_t attributeRequest,
                                   CC_rxCallback_tp callback_p);

/**
 * @brief Transmit a layer 2 frame through the SES
 *
 * @param [in] ccId    -- ID of target SES device
 *
 * @param [in] txData_p -- pointer to frame and associated control data
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxXmitFrame(ccID_t ccId, CC_transmitFrameData_t* txData_p);


/**
 * @brief Frames with the specified DMAC received at a SES port will be returned
 * to the callback function with the requested attribute data.
 *
 * @param [in] ccId            -- ID of target SES device
 *
 * @param [in] mac_p            -- pointer to destination MAC address in frame
 *
 * @param [in] attributeRequest -- mask indicating attributes associated with
 *                                 frame that should be returned to the user
 *                                 via callback
 *
 * @param [in] callback_p       -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxRxSesFramesByMac(ccID_t ccId,
                                uint8_t* mac_p,
                                uint32_t attributeRequest,
                                CC_rxCallback_tp callback_p);


/**
 * @brief Frames with the specified ethertype and data received at a SES port
 * will be returned to the callback function with the requested attribute data.
 *
 * NOTE : Maximum of 3 distinct matches can be performed apart from the ethertype
 *        using the CC_matchData_t
 *
 * @param [in] ccId            -- ID of target SES device
 *
 * @param [in] ethertype        -- frame ethertype of interest
 *
 * @param [in] ethertypeMask    -- used to identify which bits of the two byte ethertype
 *                                 to use for compare
 *
 * @param [in] matchCount       -- number of matches to be done after ethertype
 *
 * @param [in] matchData_p      -- pointer to the data list to be compared against after matching the
 *                                 ethertype
 *
 * Example 1:  Check for IGMP protocol encapsulated by IPv4 packet. Set ethertype
 *             to 0x0800, ethertype mask to 0xffff to match all bits of ethertype,
 *             the match count is set to 1 as we're only interested in IPv4 protocol
 *             Set matchData_p, data to 0x02 (IGMP protocol), mask to 0xff to match
 *             all bits and offset to 9. If the upper nibble is only desired, then
 *             0xf0 would be used for mask.
 *
 * @param [in] attributeRequest -- mask indicating attributes associated with
 *                                 frame that should be returned to the user
 *                                 via callback
 *
 * @param [in] callback_p       -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxRxSesFramesByEtype(ccID_t ccId,
                                  uint16_t ethertype,
                                  uint16_t ethertypeMask,
                                  uint8_t matchCount,
                                  const CC_matchData_t *matchData_p,
                                  uint32_t attributeRequest,
                                  CC_rxCallback_tp callback_p);

/**
 * @brief Frames with the specified ethertype received at a SES port
 * will be returned to the callback function with the requested attribute data.
 *
 * @param [in] ethertype        -- frame ethertype of interest
 *
 * @param [in] attributeRequest -- mask indicating attributes associated with
 *                                 frame that should be returned to the user
 *                                 via callback
 *
 * @param [in] callback_p       -- function that will be called when frame received
 *
 * @note Do not call any APIs within callback function since callbacks are
 * called from the receive thread. If API function is called, response to API
 * function will be lost since the receive thread is already active.
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_ERROR for failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxRxSesFramesByEtypeOnly(ccID_t ccId,
                                      uint16_t ethertype,
                                      uint32_t attributeRequest,
                                      CC_rxCallback_tp callback_p);

// End Functions *************************************************************

#endif /* _CC_L2_API_H_ */
