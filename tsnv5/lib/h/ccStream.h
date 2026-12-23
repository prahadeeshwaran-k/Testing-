/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

 /* Exclusionary ifdef */
#ifndef CC_STREAM_H
#define CC_STREAM_H

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>

#include "ccInterfaceManagement.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
// ----------------------------------------------------------------------------
/* Macros go here*/
#define CC_STRM_MAC_ADDR_BYTES    (6)

// ----------------------------------------------------------------------------
/* Enumerations go here*/

/** @brief This enumeration is used in defining the sequence management
 * type, that needs to be applied on a matching stream
 * CCStreamDynTblSequenceGeneration: Use this if you need to generate sequence
 * numbers for the matching stream. Please note, in order to insert this sequence
 * number on the egressing frame, an entry in the Tx transform table for the
 * respective outbound port must be added. This option is also used for an FRER talker
 * CCStreamDynTblIndividualRecovery: Use this if you need to perform individual
 * recovery function on the receiving port. i.e. on an FRER listener
 * */
typedef enum {
  CCStreamDynTblSequenceGeneration,    /**< Sequence generation algorithm */
  CCStreamDynTblIndividualRecovery,    /**< Individual recovery function(IRF) */
  CCStreamDynTblNoSequenceOp,          /**< No operation */
  CCStreamDynTblLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} CC_streamDynTblSeqMgmt_t;

// ----------------------------------------------------------------------------
/* Typedefs go here*/

/** @brief This type is used to hold the indices of stream filter, sequence
 * generator and Tx transform.
 * strmFilterIndex: This is the index of the stream filter that has to applied
 * on a matching stream at the Rx port. Use CCPSFPGetStreamFilterIndex API
 * to get available index and then use CCPSFPSetStreamGateActive API to apply
 * the desired filter for this entry. Valid values are 0-255
 * sgaIrfIndex: This is the index of the sequence generator of the Rx port. A
 * unique sequence number is generated everytime a matching stream/frame is
 * received on this Rx port. Use CCGetSeqGenAlgIndex API to get the available
 * sequence generators index for the Rx port. Valid values are 0-255. Note that
 * sgaIrf value must be set to CCStreamDynTblSequenceGeneration for this
 * operation.
 * txXformIndex: Use CCGetTxTransformIndex API to get the index for egress
 * port/s. And then use CCTxPortSetTxXformEntry API to apply the desired
 * transform configuration. Valid values are 0-255
 * Refer respective API description for more details
 * Note: If the respective operation is not needed, use CCIGNOREFIELD */
typedef struct {
  int16_t strmFilterIndex; /**< Stream filter index */
  int16_t sgaIrfIndex;     /**< Sequence generator index */
  int16_t txXformIndex;    /**< Transmit transform filter index */
} CC_indices_t;

/** @brief This type is used in defining the stream information */
typedef struct {
  uint8_t macAddr[CC_STRM_MAC_ADDR_BYTES]; /**< MAC address */
  uint16_t vid;                             /**< VLAN ID */
  bool srcEnable;                           /**< Source or destination entry */
  uint8_t pad;                              /**< Reserved */
} CC_macVlan_t;

/** @brief This type is used to pass the stream information and indices of
 *          stream filter, tx transform filter and sequence generator */
typedef struct {
  CC_macVlan_t macVlan;  /**< Stream information */
  CC_indices_t indices;  /**< Indices required for operations on a stream */
} CC_streamEntry_t;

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
 * @brief         Add an entry into stream lookup table
 *
 * @param [in]    stream_p: Pointer to stream information i.e. MAC address,
 *                          VLAN ID, indices of tables and filters used for
 *                          performing operations on a matching stream
 * @param [in]    portMap: Set of ports (7:0) to forward a matching frame
 *                         Bits 6 and 7 are reserved.
 * @param [in]    sgaIrf: Set stream to use SGA, IRF, or none
 * @param [out]   sltIndex_p: Pointer to the index of stream lookup table entry
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 */
int32_t CCAddStream(CC_streamEntry_t *stream_p,
                      uint8_t portMap,
                      CC_streamDynTblSeqMgmt_t sgaIrf,
                      uint16_t *sltIndex_p);

/**
 * @brief         Remove an entry from stream lookup table
 *
 * @param [in]    sltIndex: Index of stream lookup table entry
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 */
int32_t CCRemoveStream(uint16_t sltIndex);

/**
 * @brief         Add a stream block to the stream lookup table
 *
 * @param [in]    baseMacAddr_p: Pointer to base MAC address assigned to block
 * @param [in]    vlanID: VLAN ID assigned to block
 * @param [in]    vlanMatch: True for exact VLAN match or false to wildcard VLAN
 * @param [in]    sourceEntry: Source entry
 * @param [out]   block_p: Return block number out of 16 stream blocks
 *
 * @return                 Status
 *  - #CCOK              success
 *  - #CCPARAMERROR     invalid parameter passed in
 *  - #CCERROR           failure
 */
int32_t CCAddStreamBlock(uint8_t *baseMacAddr_p,
                           uint16_t vlanID,
                           bool vlanMatch,
                           bool sourceEntry,
                           uint8_t *block_p);

/**
 * @brief         Remove a stream block from the stream lookup table
 *
 * @param [in]    block: One of 16 blocks in stream lookup table
 *
 * @return                Status
 * - #CCOK              success
 * - #CCPARAMERROR     invalid parameter passed in
 * - #CCERROR           failure
 */
int32_t CCRemoveStreamBlock(uint8_t block);

/**
 * @brief         Acquire the status of a block in stream lookup table
 *
 * @param [in]    block: One of 16 blocks in stream lookup table
 * @param [out]   active_p: Pointer to status of a block, either active or not
 * @param [out]   baseMacAddr_p: Pointer to base MAC address assigned to block
 * @param [out]   vid_p: VLAN ID assigned to block
 * @param [out]   streamCtr_p: Total count of streams in block
 * @param [out]   dftIdx_p: Index of base stream in dynamic forwarding table
 *                          In PRP mode, this index is not available
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 */
int32_t CCReadStreamBlock(uint8_t block,
                            uint8_t *active_p,
                            uint8_t *baseMacAddr_p,
                            uint16_t *vid_p,
                            uint16_t *streamCtr_p,
                            uint8_t *dftIdx_p);

/**
 * @brief         Read stream information from stream lookup table
 *
 * @param [in]    sltIndex: Index of entry in the stream lookup table
 * @param [out]   streamOverride_p: Pointer to value of stream/source override
 *                                  if set, current return information (*portMap_p) overrides
 *                                  destination return information
 * @param [out]   portMap_p: Pointer to set of ports [7:0] to which matching
 *                           frames are forwarded to. Bits 6:7 are reserved
 * @param [out]   sendToAE_p: Pointer to value, if set, the matching frames will
 *                            be forwarded to the Assist Engine
 * @param [out]   cutThrough_p: Pointer to value of cut-through, if set the
 *                              frame is treated as cutThrough on receiving
 *                              port (and transmit port if all other conditions
 *                              are met). Else, the frame is treated as
 *                              store and forward
 * @param [out]   sequenceMgmt_p: Pointer to value of sequence management
 *                                for this stream
 * @param [out]   vlanOverride_p: Pointer to state of vlanOverride for stream
 * @param [out]   rxSequenceSet_p: Pointer to index of FRER sequence operation on
 *                                 receive port, associated with matching frame
 * @param [out]   rxSequenceSetValid_p: Pointer to value, if set, enables the
 *                                      FRER sequence operation on receive port
 * @param [out]   transmitFilter_p: Pointer to value of transmit transform entry,
 *                                  associated with this stream
 * @param [out]   transmitFilterValid_p: Pointer to value, if set, enables the
 *                                       transmit transform operation
 * @param [out]   receiveFilter_p: Pointer to receive filter entry, associated
 *                                 with matching frames.
 * @param [out]   receiveFilterValid_p: Pointer to value, if set, enables the
 *                                      receive filter operation
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 */
int32_t CCReadStreamSlt(uint16_t sltIndex,
                          int *streamOverride_p,
                          uint8_t *portMap_p,
                          int *sendToAE_p,
                          int *cutThrough_p,
                          CC_streamDynTblSeqMgmt_t *sequenceMgmt_p,
                          int *vlanOverride_p,
                          int *rxSequenceSet_p,
                          int *rxSequenceSetValid_p,
                          int *transmitFilter_p,
                          int *transmitFilterValid_p,
                          int *receiveFilter_p,
                          int *receiveFilterValid_p);

/**
 * @brief         Add an entry into stream lookup table
 *
 * @param [in]    ccId: ID of target SES device
 * @param [in]    stream_p: Pointer to stream information i.e. MAC address,
 *                          VLAN ID, indices of tables and filters used for
 *                          performing operations on a matching stream
 * @param [in]    portMap: Set of ports (7:0) to forward a matching frame
 *                         Bits 6 and 7 are reserved.
 * @param [in]    sgaIrf: Set stream to use SGA, IRF, or none
 * @param [out]   sltIndex_p: Pointer to the index of stream lookup table entry
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 */
int32_t CCMxAddStream(ccID_t ccId,
                         CC_streamEntry_t *stream_p,
                         uint8_t portMap,
                         CC_streamDynTblSeqMgmt_t sgaIrf,
                         uint16_t *sltIndex_p);

/**
 * @brief         Remove an entry from stream lookup table
 *
 * @param [in]    ccId: ID of target SES device
 * @param [in]    sltIndex: Index of stream lookup table entry
 *
 * @return                  Status
 *   - #CCOK              success
 *   - #CCPARAMERROR     invalid parameter passed in
 *   - #CCERROR           failure
 */
int32_t CCMxRemoveStream(ccID_t ccId, uint16_t sltIndex);

/**
 * @brief         Add a stream block to the stream lookup table
 *
 * @param [in]    ccId: ID of target SES device
 * @param [in]    baseMacAddr_p: Pointer to base MAC address assigned to block
 * @param [in]    vlanID: VLAN ID assigned to block
 * @param [in]    vlanMatch: VLAN match state
 * @param [in]    sourceEntry: Source entry
 * @param [out]   block_p: Return block number out of 16 stream blocks
 *
 * @return                 Status
 *  - #CCOK              success
 *  - #CCPARAMERROR     invalid parameter passed in
 *  - #CCERROR           failure
 */
int32_t CCMxAddStreamBlock(ccID_t ccId,
                              uint8_t *baseMacAddr_p,
                              uint16_t vlanID,
                              bool vlanMatch,
                              bool sourceEntry,
                              uint8_t *block_p);

/**
 * @brief         Remove a stream block from the stream lookup table
 *
 * @param [in]    ccId: ID of target SES device
 * @param [in]    block: One of 16 blocks in stream lookup table
 *
 * @return                Status
 * - #CCOK              success
 * - #CCPARAMERROR     invalid parameter passed in
 * - #CCERROR           failure
 */
int32_t CCMxRemoveStreamBlock(ccID_t ccId, uint8_t block);

/**
 * @brief         Acquire the status of block in stream lookup table
 *
 * @param [in]    ccId: ID of target SES device
 * @param [in]    block: One of 16 blocks in stream lookup table
 * @param [out]   active_p: Pointer to status of a block, either active or not
 * @param [out]   baseMacAddr_p: Pointer to base MAC address assigned to block
 * @param [out]   vid_p: VLAN ID assigned to block
 * @param [out]   streamCtr_p: Total count of streams in block
 * @param [out]   dftIdx_p: Index of base stream in dynamic forwarding table
 *                          In PRP mode, this index is not available
 *
 * @return
 */
int32_t CCMxReadStreamBlock(ccID_t ccId,
                               uint8_t block,
                               uint8_t *active_p,
                               uint8_t *baseMacAddr_p,
                               uint16_t *vid_p,
                               uint16_t *streamCtr_p,
                               uint8_t *dftIdx_p);

/**
 * @brief         Read stream information from stream lookup table
 *
 * @param [in]    ccId: ID of target SES device
 * @param [in]    sltIndex: Index of entry in the stream lookup table
 * @param [out]   streamOverride_p: Pointer to value of stream/source override
 *                                  if set, current return information (*portMap_p) overrides
 *                                  destination return information
 * @param [out]   portMap_p: Pointer to set of ports [7:0] to which matching
 *                           frames are forwarded to. Bits 6:7 are reserved
 * @param [out]   sendToAE_p: Pointer to value, if set, the matching frames will
 *                            be forwarded to the Assist Engine
 * @param [out]   cutThrough_p: Pointer to value of cut-through, if set the
 *                              frame is treated as cutThrough on receiving
 *                              port (and transmit port if all other conditions
 *                              are met). Else, the frame is treated as
 *                              store and forward
 * @param [out]   sequenceMgmt_p: Pointer to value of sequence management
 *                                for this stream
 * @param [out]   vlanOverride_p: Pointer to state of vlanOverride for stream
 * @param [out]   rxSequenceSet_p: Pointer to index of FRER sequence operation on
 *                                 receive port, associated with matching frame
 * @param [out]   rxSequenceSetValid_p: Pointer to value, if set, enables the
 *                                      FRER sequence operation on receive port
 * @param [out]   transmitFilter_p: Pointer to value of transmit transform entry,
 *                                  associated with this stream
 * @param [out]   transmitFilterValid_p: Pointer to value, if set, enables the
 *                                       transmit transform operation
 * @param [out]   receiveFilter_p: Pointer to receive filter entry, associated
 *                                 with matching frames.
 * @param [out]   receiveFilterValid_p: Pointer to value, if set, enables the
 *                                      receive filter operation
 *
 * @return
 */
int32_t CCMxReadStreamSlt(ccID_t ccId,
                             uint16_t sltIndex,
                             int *streamOverride_p,
                             uint8_t *portMap_p,
                             int *sendToAE_p,
                             int *cutThrough_p,
                             CC_streamDynTblSeqMgmt_t *sequenceMgmt_p,
                             int *vlanOverride_p,
                             int *rxSequenceSet_p,
                             int *rxSequenceSetValid_p,
                             int *transmitFilter_p,
                             int *transmitFilterValid_p,
                             int *receiveFilter_p,
                             int *receiveFilterValid_p);

// End Functions **************************************************************

#endif /* CC_STREAM_H */
