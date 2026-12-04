/*
* Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc.
* and its licensors.
*/

/* Exclusionary ifdef */
#ifndef _SES_FRER_H_
#define _SES_FRER_H_

#include "SES_switch.h"
// Includes *******************************************************************

#include "SES_interface_management.h"

#include "TSN_ieee802_dot1cb_frer.h"
#include "TSN_ieee802_dot1cb_stream.h"
// End Includes ***************************************************************
// Macros, typedefs, enums ****************************************************
/* Macros */

/* RPC_MAX_BA_LENGTH is dependent on the values from ses-proxy-srv */
// this is the largest byte array argument allowed
#define RPC_MAX_BA_LENGTH             (512)

#define SES_FRER_NUM_MAX_STATS_PARAM     ((RPC_MAX_BA_LENGTH - sizeof(uint32_t)) / sizeof (TSN_frerPerPortPerStreamLessStatistics_t))
// Max extra statas that can be fit
// ----------------------------------------------------------------------------
/* Enumerations go here*/

/** @brief This type is used in defining the dynamic table VLAN tag operation */
typedef enum {
  SES_dynamicTblVlanInsertTag,   /**< insert vlan tag*/
  SES_dynamicTblVlanReplaceTag,  /**< replace vlan tag*/
  SES_dynamicTblVlanRemoveTag,   /**< remove vlan tag */
  SES_dynamicTblVlanNoTagOp,     /**< no vlan tag operation */
  SES_dynamicTblVlanTagLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} SES_dynTblVlanTagOp_t;

/** @brief This type is used in defining the TX transform entry tag operation */
typedef enum {
  SES_insertPrpTag,
  SES_removePrpTag,
  SES_insertHsrTag,
  SES_removeHsrTag,
  SES_insertCbTag,
  SES_removeCbTag,
  SES_removePrpAndInsertHsrTag,
  SES_removeHsrAndInsertPrpTag,
  SES_noTagOperation,
  SES_tagOpLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} SES_tagOperation_t;

/** @brief This type is used in defining the TX transform entry time-related operation*/
typedef enum {
  SES_replaceCorrectionField,
  SES_insertEgressTime,
  SES_replaceCorrAndUpdateUdpChkSum,
  SES_insertEgressTimeAndUpdateUdpChkSum,
  SES_noTimeOperation,
  SES_timeOpLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_timestampOperation_t;
// ----------------------------------------------------------------------------
/* Structures go here*/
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
 * @brief       Configure an entry in the transmit transform table
 *
 * @param[in]   mac: MAC to act on
 * @param[in]   entry: table entry to write (0-255)
 * @param[in]   timeSize: size of time field to operate on (0-7 bytes)
 * @param[in]   timeOffset: offset into the message of time field (0-255 bytes)
 * @param[in]   timeSourceFree: 0 -> use syntonized clock, else use free-running
 * @param[in]   peerDelaySelect: select peer delay register for transform
 * @param[in]   timeOperation: time-related transform to perform
 * @param[in]   srfIndex: sequence recovery function index for transform
 * @param[in]   srfEnable: sequence recovery function enable
 * @param[in]   tagOperation: tag function to perform
 * @param[in]   macAddress: MAC address to install. If macAddrSwapEn is 0,
 *                          macAddress parameter is ignored. If macAddrSwapEn
 *                          is 1,source MAC address or destination MAC address
 *                          will be replaced depending on the value of
 *                          srcAddrReplace flag. If srcAddrReplace is 1,source
 *                          MAC address will be replaced, else destination MAC
 *                          address will be replaced.
 * @param[in]   macAddrSwapEn: macAddrSwapEn must be enabled to
 *                             replace either source or destination macAddress
 * @param[in]   vlanPCP: PCP for inserted/modified VLAN tag (0-7)
 * @param[in]   vlanDEI: 0 -> not drop-elegible, else drop-elegible
 * @param[in]   vlanID: VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[in]   vlanOperation: VLAN mod/insert/remove operation
 * @param[in]   srcAddrReplace: source address replacement flag
 * @param[in]   portIdReplace: port ID replacement flag
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_TxPortSetTxXformEntry(SES_mac_t mac,
                                  uint32_t entry,
                                  uint32_t timeSize,
                                  uint32_t timeOffset,
                                  uint32_t timeSourceFree,
                                  uint32_t peerDelaySelect,
                                  SES_timestampOperation_t timeOperation,
                                  uint32_t srfIndex,
                                  uint32_t srfEnable,
                                  SES_tagOperation_t tagOperation,
                                  uint64_t macAddress,
                                  uint32_t macAddrSwapEn,
                                  int vlanPcp,
                                  int vlanDei,
                                  uint16_t vlanId,
                                  SES_dynTblVlanTagOp_t vlanOperation,
                                  uint32_t srcAddrReplace,
                                  int portIdReplace);

/**
 *
 * @brief       Retrieve an entry from the transmit transform table
 *
 * @param[in]   mac: MAC to act on
 * @param[in]   entry: table entry to read (0-255)
 * @param[out]  timeSize_p: pointer to store size of time field (0-7 bytes)
 * @param[out]  timeOffset_p: pointer to store offset into the message of time
 *                            field (0-255 bytes)
 * @param[out]  timeSourceFree_p: pointer to store time source
 *                               (0 -> syntonized clock, else free-running)
 * @param[out]  peerDelaySelect_p: pointer to store selected peer delay register
 *                                 for transform
 * @param[out]  timeOperation_p: pointer to store time-related transform
 *                               operation
 * @param[out]  srfIndex_p: pointer to store sequence recovery function index
 *                          for transform
 * @param[out]  srfEnable_p: pointer to store sequence recovery function enable
 * @param[out]  tagOperation_p: pointer to store tag function operation
 * @param[out]  macAddress_p: pointer to store destination or source macaddress
 *                            depending on macAddrSwapEn_p and srcAddrReplace_p
 * @param[out]  macAddrSwapEn_p: pointer to store destination or source
 *                               macaddress modification flag (0 -> don't
 *                               modify, else replace)
 * @param[out]  vlanPCP_p: pointer to store PCP for inserted/modified VLAN tag (0-7)
 * @param[out]  vlanDEI_p: pointer to store drop-eligibility flag
 *                        (0 -> not drop-eligible, else drop-eligible)
 * @param[out]  vlanID_p: pointer to store VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[out]  vlanOperation_p: pointer to store VLAN operation (mod/insert/remove)
 * @param[out]  srcAddrReplace_p: pointer to store source address replacement flag
 * @param[out]  portIdReplace_p: pointer to store port ID replacement flag
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_TxPortGetTxXformEntry(SES_mac_t mac,
                                  int entry,
                                  uint32_t *timeSize_p,
                                  uint32_t *timeOffset_p,
                                  uint32_t *timeSourceFree_p,
                                  uint32_t *peerDelaySelect_p,
                                  SES_timestampOperation_t *timeOperation_p,
                                  uint32_t *srfIndex_p,
                                  uint32_t *srfEnable_p,
                                  SES_tagOperation_t *tagOperation_p,
                                  uint64_t *macAddress_p,
                                  uint32_t *macAddrSwapEn_p,
                                  int *vlanPCP_p,
                                  int *vlanDEI_p,
                                  uint16_t *vlanID_p,
                                  SES_dynTblVlanTagOp_t *vlanOperation_p,
                                  uint32_t *srcAddrReplace_p,
                                  int *portIdReplace_p);

/**
 *
 * @brief       Get available transmit transform index
 *
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #Tx transform index (0-255) for the requested port(s)
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetTxTransformIndex(uint8_t portMap);


/**
 *
 * @brief       Release hardware and index for transmit transform
 *
 * @param[in]   idx: index of tx transform table to be released
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_ReturnTxTransformIndex(uint8_t idx, uint8_t portMap);

/**
 * 
 * @brief       Get available sequence generator algorithm (SGA) index
 *
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 * 
 * @return
 *   - #SGA index (0-255) for the requested port(s)
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetSeqGenAlgIndex(uint8_t portMap);

/**
 * 
 * @brief       Return sequence generator algorithm (SGA) index
 *
 * @param[in]   idx: SGA index to be freed
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_ReturnSeqGenAlgIndex(uint8_t idx, uint8_t portMap);

/**
 *
 * @brief       Configure an entry in the transmit transform table
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC to act on
 * @param[in]   entry: table entry to write (0-255)
 * @param[in]   timeSize: size of time field to operate on (0-7 bytes)
 * @param[in]   timeOffset: offset into the message of time field (0-255 bytes)
 * @param[in]   timeSourceFree: 0 -> use syntonized clock, else use free-running
 * @param[in]   peerDelaySelect: select peer delay register for transform
 * @param[in]   timeOperation: time-related transform to perform
 * @param[in]   srfIndex: sequence recovery function index for transform
 * @param[in]   srfEnable: sequence recovery function enable
 * @param[in]   tagOperation: tag function to perform
 * @param[in]   macAddress: MAC address to install. If macAddrSwapEn is 0,
 *                          macAddress parameter is ignored. If macAddrSwapEn
 *                          is 1,source MAC address or destination MAC address
 *                          will be replaced depending on the value of
 *                          srcAddrReplace flag. If srcAddrReplace is 1,source
 *                          MAC address will be replaced, else destination MAC
 *                          address will be replaced.
 * @param[in]   macAddrSwapEn: macAddrSwapEn must be enabled to
 *                             replace either source or destination macAddress
 * @param[in]   vlanPCP: PCP for inserted/modified VLAN tag (0-7)
 * @param[in]   vlanDEI: 0 -> not drop-elegible, else drop-elegible
 * @param[in]   vlanID: VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[in]   vlanOperation: VLAN mod/insert/remove operation
 * @param[in]   srcAddrReplace: source address replacement flag
 * @param[in]   portIdReplace: port ID replacement flag
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_TxPortSetTxXformEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint32_t entry,
                                     uint32_t timeSize,
                                     uint32_t timeOffset,
                                     uint32_t timeSourceFree,
                                     uint32_t peerDelaySelect,
                                     SES_timestampOperation_t timeOperation,
                                     uint32_t srfIndex,
                                     uint32_t srfEnable,
                                     SES_tagOperation_t tagOperation,
                                     uint64_t macAddress,
                                     uint32_t macAddrSwapEn,
                                     int vlanPcp,
                                     int vlanDei,
                                     uint16_t vlanId,
                                     SES_dynTblVlanTagOp_t vlanOperation,
                                     uint32_t srcAddrReplace,
                                     int portIdReplace);

/**
 *
 * @brief       Retrieve an entry from the transmit transform table
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC to act on
 * @param[in]   entry: table entry to read (0-255)
 * @param[out]  timeSize_p: pointer to store size of time field (0-7 bytes)
 * @param[out]  timeOffset_p: pointer to store offset into the message of time
 *                            field (0-255 bytes)
 * @param[out]  timeSourceFree_p: pointer to store time source
 *                               (0 -> syntonized clock, else free-running)
 * @param[out]  peerDelaySelect_p: pointer to store selected peer delay register
 *                                 for transform
 * @param[out]  timeOperation_p: pointer to store time-related transform
 *                               operation
 * @param[out]  srfIndex_p: pointer to store sequence recovery function index
 *                          for transform
 * @param[out]  srfEnable_p: pointer to store sequence recovery function enable
 * @param[out]  tagOperation_p: pointer to store tag function operation
 * @param[out]  macAddress_p: pointer to store destination or source macaddress
 *                            depending on macAddrSwapEn_p and srcAddrReplace_p
 * @param[out]  macAddrSwapEn_p: pointer to store destination or source
 *                               macaddress modification flag (0 -> don't
 *                               modify, else replace)
 * @param[out]  vlanPCP_p: pointer to store PCP for inserted/modified VLAN tag (0-7)
 * @param[out]  vlanDEI_p: pointer to store drop-eligibility flag
 *                        (0 -> not drop-eligible, else drop-eligible)
 * @param[out]  vlanID_p: pointer to store VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[out]  vlanOperation_p: pointer to store VLAN operation (mod/insert/remove)
 * @param[out]  srcAddrReplace_p: pointer to store source address replacement flag
 * @param[out]  portIdReplace_p: pointer to store port ID replacement flag
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_TxPortGetTxXformEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     int entry,
                                     uint32_t *timeSize_p,
                                     uint32_t *timeOffset_p,
                                     uint32_t *timeSourceFree_p,
                                     uint32_t *peerDelaySelect_p,
                                     SES_timestampOperation_t *timeOperation_p,
                                     uint32_t *srfIndex_p,
                                     uint32_t *srfEnable_p,
                                     SES_tagOperation_t *tagOperation_p,
                                     uint64_t *macAddress_p,
                                     uint32_t *macAddrSwapEn_p,
                                     int *vlanPCP_p,
                                     int *vlanDEI_p,
                                     uint16_t *vlanID_p,
                                     SES_dynTblVlanTagOp_t *vlanOperation_p,
                                     uint32_t *srcAddrReplace_p,
                                     int *portIdReplace_p);
/**
 *
 * @brief       Get available HW Tx Transform index per port
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #Tx transform index (0-255) for the requested port(s)
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetTxTransformIndex(sesID_t sesId, uint8_t portMap);

/**
 *
 * @brief       Free HW Tx Transform index per port
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   idx: index of tx transform table to be released
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_ReturnTxTransformIndex(sesID_t sesId, uint8_t idx, uint8_t portMap);

/**
 * 
 * @brief       Get available sequence generator algorithm (SGA) index
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 * 
 * @return
 *   - #SGA index (0-255) for the requested port(s)
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetSeqGenAlgIndex(sesID_t sesId, uint8_t portMap);

/**
 * 
 * @brief       Return sequence generator algorithm (SGA) index
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   idx: SGA index to be freed
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_ReturnSeqGenAlgIndex(sesID_t sesId, uint8_t idx, uint8_t portMap);

/** @brief   Configure a proxy for an FRER unaware talker for a stream.
 *
 * @param [in/out]   frerParameters_p:         Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                             for FRER configuration. The HW table indices will 
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in/out]   streamParameters_p:       Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                             for stream configuration. The HW table indices will
*                                              be returned to the user if the configuration is sucessful.
 *
 * @param [in]   maskAndMatchParameters_p:     Pointer to a TSN_ieee802Dot1cbMaskAndMatch_t structure
 *                                             for mask-and-match stream identification.
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerConfigureTalkerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a proxy for an FRER unaware talker for a stream
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerRemoveTalkerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Configure a proxy for an FRER unaware listener for a stream
 *
 * @param [in/out]   frerParameters_p:         Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                             for FRER configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in/out]   streamParameters_p:       Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                             for stream configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in]   maskAndMatchParameters_p:     Pointer to a TSN_ieee802Dot1cbMaskAndMatch_t structure
 *                                             for mask-and-match stream identification.
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerConfigureListenerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a proxy for an FRER unaware listener for a stream
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerRemoveListenerProxyForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Configure a relay system for a stream
 *
 * @param [in/out]   frerParameters_p:         Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                             for FRER configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in/out]   streamParameters_p:       Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                             for stream configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in]   maskAndMatchParameters_p:     Pointer to a TSN_ieee802Dot1cbMaskAndMatch_t structure
 *                                             for mask-and-match stream identification.
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerConfigureRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a relay system for a stream
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerRemoveRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Get number FRER of passed and discarded packets for a port based on
 *          provided SRF indexes.
 *
 * @param [in]   port:                  Port for which to get the statistics
 *
 * @param [in]   requestNumIndexes:     requestedSrfIndexes_p array size
 *
 * @param [in]   requestedSrfIndexes_p: Statistics requested for SRF indexes in array
 *
 * @param [out]  statisticsResponse_p:  Pointer to TSN_frerPerPortPerStreamLessStatistics_t or
 *                                      TSN_frerPerPortPerStreamFullStatistics_t to contain
 *                                      the returned passed and discarded counters or
 *                                      the extended statistics for the requested indexes
 *
 * @param [in]  extendedStatistics      If true, request extended statistics instead of passed
 *                                      and discarded statistics
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_FrerGetSequenceRecoveryStatistics(
    SES_mac_t port,
    uint16_t requestNumIndexes,
    uint8_t *requestSrfIndexes_p,
    void *statisticsResponse_p,
    bool extendedStatistics);

// Multi-SES function versions

/**
 * @brief   Configure a proxy for an FRER unaware talker for a stream
 *
 * @param [in]   sesId:                        ID of target SES device
 *
 * @param [in/out]   frerParameters_p:         Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                             for FRER configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in/out]   streamParameters_p:       Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                             for stream configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in]   maskAndMatchParameters_p:     Pointer to a TSN_ieee802Dot1cbMaskAndMatch_t structure
 *                                             for mask-and-match stream identification.
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerConfigureTalkerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a proxy for an FRER unaware talker for a stream
 *
 * @param [in]   sesId:              ID of target SES device
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerRemoveTalkerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Configure a proxy for an FRER unaware listener for a stream
 *
 * @param [in]   sesId:                        ID of target SES device
 *
 * @param [in/out]   frerParameters_p:         Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                             for FRER configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in/out]   streamParameters_p:       Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                             for stream configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in]   maskAndMatchParameters_p:     Pointer to a TSN_ieee802Dot1cbMaskAndMatch_t structure
 *                                             for mask-and-match stream identification.
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerConfigureListenerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a proxy for an FRER unaware listener for a stream
 *
 * @param [in]   sesId:              ID of target SES device
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerRemoveListenerProxyForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Configure a relay system for a stream
 *
 * @param [in]   sesId:                        ID of target SES device
 *
 * @param [in/out]   frerParameters_p:         Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                             for FRER configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in/out]   streamParameters_p:       Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                             for stream configuration. The HW table indices will
 *                                             be returned to the user if the configuration is sucessful.
 *
 * @param [in]   maskAndMatchParameters_p:     Pointer to a TSN_ieee802Dot1cbMaskAndMatch_t structure
 *                                             for mask-and-match stream identification.
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerConfigureRelaySystemForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a relay system for a stream
 *
 * @param [in]   sesId:              ID of target SES device
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerRemoveRelaySystemForStream(
    sesID_t sesId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);


 /**
 * @brief   Get number FRER of passed and discarded packets for a port based on
 *          provided SRF indexes.
 *
 * @param [in]   sesId:                  ID of target SES device

 * @param [in]   port:                  Port for which to get the statistics
 *
 * @param [in]   requestNumIndexes:     SRF indexes array size
 *
 * @param [in]   requestedSrfIndexes_p: Array of sequence recovery indexes to
 *                                      get the statistics for
 *
 * @param [out]  statisticsResponse_p:  Pointer to TSN_frerPerPortPerStreamLessStatistics_t or
 *                                      TSN_frerPerPortPerStreamFullStatistics_t to contain
 *                                      the returned passed and discarded counters or
 *                                      the extended statistics for the requested indexes
 * 
 * @param [in]  extendedStatistics      If true, request extended statistics instead of passed
 *                                      and discarded statistics
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   on invalid argument
 *
 */
int32_t SES_MX_FrerGetSequenceRecoveryStatistics(
    sesID_t sesId,
    SES_mac_t port,
    uint16_t requestNumIndexes,
    uint8_t *requestSrfIndexes_p,
    void *statisticsResponse_p,
    bool extendedStatistics);
// End Functions *************************************************************

#endif /* _SES_FRER_H_ */
