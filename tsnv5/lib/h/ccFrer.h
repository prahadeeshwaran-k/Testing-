/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

/* Exclusionary ifdef */
#ifndef CC_FRER_H
#define CC_FRER_H

// Includes *******************************************************************
#include "ccSwitch.h"
#include "ccInterfaceManagement.h"
#include "tsnIEEE802Dot1cbFrer.h"
#include "tsnIEEE802Dot1cbStream.h"

// End Includes ***************************************************************
// Macros, typedefs, enums ****************************************************
// ----------------------------------------------------------------------------
/* Enumerations go here*/

/** @brief This type is used in defining the dynamic table VLAN tag operation */
typedef enum {
  CC_dynamicTblVlanInsertTag,   /**< insert vlan tag*/
  CC_dynamicTblVlanReplaceTag,  /**< replace vlan tag*/
  CC_dynamicTblVlanRemoveTag,   /**< remove vlan tag */
  CC_dynamicTblVlanNoTagOp,     /**< no vlan tag operation */
  CC_dynamicTblVlanTagLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} CC_dynTblVlanTagOp_t;

/** @brief This type is used in defining the TX transform entry tag operation */
typedef enum {
  CC_insertPrpTag,
  CC_removePrpTag,
  CC_insertHsrTag,
  CC_removeHsrTag,
  CC_insertCbTag,
  CC_removeCbTag,
  CC_removePrpAndInsertHsrTag,
  CC_removeHsrAndInsertPrpTag,
  CC_noTagOperation,
  CC_tagOpLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} CC_tagOperation_t;

/** @brief This type is used in defining the TX transform entry time-related operation*/
typedef enum {
  CC_replaceCorrectionField,
  CC_insertEgressTime,
  CC_replaceCorrAndUpdateUdpChkSum,
  CC_noTimeOperation,
  CC_timeOpLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} CC_timestampOperation_t;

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
 * @param[in]   destAddress: destination address to install
 * @param[in]   destAddrSwapEn: 0 -> don't mod destination addr, else replace it
 * @param[in]   vlanPCP: PCP for inserted/modified VLAN tag (0-7)
 * @param[in]   vlanDEI: 0 -> not drop-elegible, else drop-elegible
 * @param[in]   vlanID: VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[in]   vlanOperation: VLAN mod/insert/remove operation
 * @param[in]   srcAddrReplace: source address replacement flag
 * @param[in]   portIdReplace: port ID replacement flag
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCTxPortSetTxXformEntry(CC_mac_t mac,
                                  int entry,
                                  int timeSize,
                                  int timeOffset,
                                  int timeSourceFree,
                                  int peerDelaySelect,
                                  CC_timestampOperation_t timeOperation,
                                  int srfIndex,
                                  int srfEnable,
                                  CC_tagOperation_t tagOperation,
                                  uint64_t destAddress,
                                  int destAddrSwapEn,
                                  int vlanPcp,
                                  int vlanDei,
                                  uint16_t vlanId,
                                  CC_dynTblVlanTagOp_t vlanOperation,
                                  int srcAddrReplace,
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
 * @param[out]  destAddress_p: pointer to store destination address
 * @param[out]  destAddrSwapEn_p: pointer to store destination address
 *                                modification flag (0 -> don't mod, else replace)
 * @param[out]  vlanPCP_p: pointer to store PCP for inserted/modified VLAN tag (0-7)
 * @param[out]  vlanDEI_p: pointer to store drop-eligibility flag
 *                        (0 -> not drop-eligible, else drop-eligible)
 * @param[out]  vlanID_p: pointer to store VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[out]  vlanOperation_p: pointer to store VLAN operation (mod/insert/remove)
 * @param[out]  srcAddrReplace_p: pointer to store source address replacement flag
 * @param[out]  portIdReplace_p: pointer to store port ID replacement flag
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCTxPortGetTxXformEntry(CC_mac_t mac,
                                  int entry,
                                  int *timeSize_p,
                                  int *timeOffset_p,
                                  int *timeSourceFree_p,
                                  int *peerDelaySelect_p,
                                  CC_timestampOperation_t *timeOperation_p,
                                  int *srfIndex_p,
                                  int *srfEnable_p,
                                  CC_tagOperation_t *tagOperation_p,
                                  uint64_t *destAddress_p,
                                  int *destAddrSwapEn_p,
                                  int *vlanPCP_p,
                                  int *vlanDEI_p,
                                  uint16_t *vlanID_p,
                                  CC_dynTblVlanTagOp_t *vlanOperation_p,
                                  int *srcAddrReplace_p,
                                  int *portIdReplace_p);

/**
 *
 * @brief       Get available transmit transform index
 *
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #Tx transform index (0-255) for the requested port(s)
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetTxTransformIndex(uint8_t portMap);


/**
 *
 * @brief       Release hardware and index for transmit transform
 *
 * @param[in]   idx: index of tx transform table to be released
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCReturnTxTransformIndex(uint8_t idx, uint8_t portMap);

/**
 * 
 * @brief       Get available sequence generator algorithm (SGA) index
 *
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 * 
 * @return
 *   - #SGA index (0-255) for the requested port(s)
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetSeqGenAlgIndex(uint8_t portMap);

/**
 * 
 * @brief       Return sequence generator algorithm (SGA) index
 *
 * @param[in]   idx: SGA index to be freed
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCReturnSeqGenAlgIndex(uint8_t idx, uint8_t portMap);

/**
 *
 * @brief       Configure an entry in the transmit transform table
 *
 * @param[in]   ccId: ID of target SES device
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
 * @param[in]   destAddress: destination address to install
 * @param[in]   destAddrSwapEn: 0 -> don't mod destination addr, else replace it
 * @param[in]   vlanPCP: PCP for inserted/modified VLAN tag (0-7)
 * @param[in]   vlanDEI: 0 -> not drop-elegible, else drop-elegible
 * @param[in]   vlanID: VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[in]   vlanOperation: VLAN mod/insert/remove operation
 * @param[in]   srcAddrReplace: source address replacement flag
 * @param[in]   portIdReplace: port ID replacement flag
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxTxPortSetTxXformEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     int entry,
                                     int timeSize,
                                     int timeOffset,
                                     int timeSourceFree,
                                     int peerDelaySelect,
                                     CC_timestampOperation_t timeOperation,
                                     int srfIndex,
                                     int srfEnable,
                                     CC_tagOperation_t tagOperation,
                                     uint64_t destAddress,
                                     int destAddrSwapEn,
                                     int vlanPcp,
                                     int vlanDei,
                                     uint16_t vlanId,
                                     CC_dynTblVlanTagOp_t vlanOperation,
                                     int srcAddrReplace,
                                     int portIdReplace);

/**
 *
 * @brief       Retrieve an entry from the transmit transform table
 *
 * @param[in]   ccId: ID of target SES device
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
 * @param[out]  destAddress_p: pointer to store destination address
 * @param[out]  destAddrSwapEn_p: pointer to store destination address
 *                                modification flag (0 -> don't mod, else replace)
 * @param[out]  vlanPCP_p: pointer to store PCP for inserted/modified VLAN tag (0-7)
 * @param[out]  vlanDEI_p: pointer to store drop-eligibility flag
 *                        (0 -> not drop-eligible, else drop-eligible)
 * @param[out]  vlanID_p: pointer to store VLAN ID for inserted/modified tag (0-0xFFF)
 * @param[out]  vlanOperation_p: pointer to store VLAN operation (mod/insert/remove)
 * @param[out]  srcAddrReplace_p: pointer to store source address replacement flag
 * @param[out]  portIdReplace_p: pointer to store port ID replacement flag
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxTxPortGetTxXformEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     int entry,
                                     int *timeSize_p,
                                     int *timeOffset_p,
                                     int *timeSourceFree_p,
                                     int *peerDelaySelect_p,
                                     CC_timestampOperation_t *timeOperation_p,
                                     int *srfIndex_p,
                                     int *srfEnable_p,
                                     CC_tagOperation_t *tagOperation_p,
                                     uint64_t *destAddress_p,
                                     int *destAddrSwapEn_p,
                                     int *vlanPCP_p,
                                     int *vlanDEI_p,
                                     uint16_t *vlanID_p,
                                     CC_dynTblVlanTagOp_t *vlanOperation_p,
                                     int *srcAddrReplace_p,
                                     int *portIdReplace_p);
/**
 *
 * @brief       Get available HW Tx Transform index per port
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #Tx transform index (0-255) for the requested port(s)
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetTxTransformIndex(ccID_t ccId, uint8_t portMap);

/**
 *
 * @brief       Free HW Tx Transform index per port
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   idx: index of tx transform table to be released
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxReturnTxTransformIndex(ccID_t ccId, uint8_t idx, uint8_t portMap);

/**
 * 
 * @brief       Get available sequence generator algorithm (SGA) index
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 * 
 * @return
 *   - #SGA index (0-255) for the requested port(s)
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetSeqGenAlgIndex(ccID_t ccId, uint8_t portMap);

/**
 * 
 * @brief       Return sequence generator algorithm (SGA) index
 *
 * @param[in]   ccId: ID of target SES device
 * @param[in]   idx: SGA index to be freed
 * @param[in]   portMap: portMap for intended ports(bit 0 --> port 0)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxReturnSeqGenAlgIndex(ccID_t ccId, uint8_t idx, uint8_t portMap);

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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerConfigureTalkerProxyForStream(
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerRemoveTalkerProxyForStream(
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerConfigureListenerProxyForStream(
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerRemoveListenerProxyForStream(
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerConfigureRelaySystemForStream(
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerRemoveRelaySystemForStream(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Get FRER sequence recovery statistics for a port per stream
 *
 * @param [in/out]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                       to hold the statistics for a port per stream
 *
 * @return
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCFrerGetSequenceRecoveryStatistics(
    TSN_ieee802Dot1cbFrer_t *frerParameters_p);

// Multi-SES function versions

/**
 * @brief   Configure a proxy for an FRER unaware talker for a stream
 *
 * @param [in]   ccId:                        ID of target SES device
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerConfigureTalkerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a proxy for an FRER unaware talker for a stream
 *
 * @param [in]   ccId:              ID of target SES device
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerRemoveTalkerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Configure a proxy for an FRER unaware listener for a stream
 *
 * @param [in]   ccId:                        ID of target SES device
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerConfigureListenerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a proxy for an FRER unaware listener for a stream
 *
 * @param [in]   ccId:              ID of target SES device
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 * @return
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerRemoveListenerProxyForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Configure a relay system for a stream
 *
 * @param [in]   ccId:                        ID of target SES device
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
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerConfigureRelaySystemForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p,
    TSN_ieee802Dot1cbMaskAndMatch_t *maskAndMatchParameters_p);

/**
 * @brief   Remove a relay system for a stream
 *
 * @param [in]   ccId:              ID of target SES device
 *
 * @param [in]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                   for FRER configuration removal
 *
 * @param [in]   streamParameters_p: Pointer to a TSN_ieee802Dot1cbStream_t structure
 *                                   for stream removal
 *
 * @return
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerRemoveRelaySystemForStream(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p,
    TSN_ieee802Dot1cbStream_t *streamParameters_p);

/**
 * @brief   Get FRER sequence recovery statistics for a port per stream
 *
 * @param [in]   ccId:                  ID of target SES device
 *
 * @param [in/out]   frerParameters_p:   Pointer to a TSN_ieee802Dot1cbFrer_t structure
 *                                       to hold the statistics for a port per stream
 *
 * @return
 *   - #CC_OK            on success
 *   - #CC_ERROR         on failure
 *   - #CC_PARAM_ERROR   on invalid argument
 *
 */
int32_t CCMxFrerGetSequenceRecoveryStatistics(
    ccID_t ccId,
    TSN_ieee802Dot1cbFrer_t *frerParameters_p);

// End Functions *************************************************************

#endif /* CC_FRER_H */
