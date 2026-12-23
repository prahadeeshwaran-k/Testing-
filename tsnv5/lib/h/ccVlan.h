/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_VLAN_H_
#define CC_VLAN_H_

// Includes *******************************************************************
#include "ccSwitch.h"
#include "ccInterfaceManagement.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define CC_RXPORT_USE_ANY_SLOT      (0x1000)
/* Size of the VLAN ID buffer supplied to CCGetVlanForwardingList. */
#define CC_VLAN_FORWARDING_LIST_BYTES 128u

// ----------------------------------------------------------------------------
/* Typedefs go here*/
// ----------------------------------------------------------------------------
/* Enumerations go here*/

/** @brief This type is used to identify the per-mac/per-vlan operation mode */
typedef enum {
  CC_vlanNoLearn_NoForward = 0,      /**< Learning and forwarding are disabled */
  CC_vlanNoLearn_Forward = 1,        /**< Forward without learning */
  CC_vlanLearn_NoForward = 2,        /**< Learning without forwarding */
  CC_vlanLearn_Forward = 3,          /**< Learning and forwarding are enabled */
  CC_vlanModeLastEntry = 0x7FFFFFFF, /**< Entry is only used to ensure 4Byte size */
} CC_vlanMode_t;

/** @brief This type is used for identify the type of port for VLAN */
typedef enum {
  CC_vlanNotMember = 0,                 /**< Port is not member of any VLAN */
  CC_vlanAccess = 1,                    /**< Port is Access member of VLAN */
  CC_vlanTrunk = 2,                     /**< Port is Trunk member of VLAN(s) */
  CC_vlanPortTypeLastEntry= 0x7FFFFFFF, /**< Entry is only used to ensure 4Byte size */
} CC_vlanPortType_t;

/** @brief This type is used to hold VLAN configured event information */
typedef struct {
  CC_mac_t mac;                      /**< Port for which VLAN is configured */
  bool allConfiguredVlans;            /**< If true, the mode shall be applied for\n
    all previously configured VLANs on the port and vlanIdStart, vlanIdEnd shall be ignored */
  uint16_t vlanIdStart;               /**< First value of VLAN range */
  uint16_t vlanIdEnd;                 /**< Last value of VLAN range */
  CC_vlanMode_t mode;                /**< VLAN mode */
} CC_vlanConfigEventInfo_t;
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
 * @brief Set PCP map for receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] rxPcpMap_p: 8 byte array holds the PCP map
 *                       - index is inbound PCP value
 *                       - value at index is outbound PCP value
 *                       - For each inbound packet the PCP value is replaced
 *                         with corresponding mapped PCP value
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCSetVlanRxPcpMap(CC_mac_t mac,
                            uint8_t* rxPcpMap_p);

/**
 * @brief Get PCP map for receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] rxPcpMap_p: 8 byte array holds the PCP map
 *                       - index is inbound PCP value
 *                       - value at index is outbound PCP value
 *                       - For each inbound packet the PCP value is replaced
 *                         with corresponding mapped PCP value
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanRxPcpMap(CC_mac_t mac,
                            uint8_t* rxPcpMap_p);

/**
 * @brief Set PCP map for a specific PCP value on a mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] origninalPcp: target PCP value to be replaced
 * @param [in] newPcp: new PCP value to replace with
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCSetVlanSingleRxPcpMap(CC_mac_t mac,
                                  uint8_t origninalPcp,
                                  uint8_t newPcp);

/**
 * @brief Disable PCP remapping on a mac
 *
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *
 */
int32_t CCDisableVlanRxPcpRemap(CC_mac_t mac);

/**
 * @brief Enable PCP remapping on a mac
 *
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *
 */
int32_t CCEnableVlanRxPcpRemap(CC_mac_t mac);

/**
 * @brief Get PCP remapping state of a mac
 *
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Holds remap state (1 Enabled, 0 Disabled)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanRxPcpRemapState(CC_mac_t mac,
                                   uint8_t* remapState_p);

/**
 * @brief Enable/Disable remapping of VLAN ID at a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] remapState: enable/disable remapping
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCSetVlanPortRemapState(CC_mac_t mac,
                                  uint8_t remapState);

/**
 * @brief Get VLAN remapping state on a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Enabled/Disabled state of remapping
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanPortRemapState(CC_mac_t mac,
                                  uint8_t* remapState_p);

/**
 * @brief Get next open VLAN remap slot for a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [out] slot_p: First available slot number(0-15)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanPortRemapFreeSlot(CC_mac_t mac,
                                     uint16_t* slot_p);

/**
 * @brief Add new remapping entry for a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] origVID: VID in incoming frame (to be replaced)
 * @param [in] newVID: VID to insert in forwarded frame
 * @param [in,out] slot_p: Slot in table to use for adding the mapping
 *                 entry (0-15). Value CC_RXPORT_USE_ANY_SLOT will result in
 *                 using next available slot. The used slot number is filled.
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCAddVlanPortRemapEntry(CC_mac_t mac,
                                  uint16_t origVID,
                                  uint16_t newVID,
                                  uint16_t* slot_p);

/**
 * @brief Get remapping entry for a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] slot: Slot in table to read the entry from.
 * @param [out] origVID_p: VID in incoming frame (to be replaced)
 * @param [out] newVID_p: VID to insert in forwarded frame
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanPortRemapEntry(CC_mac_t mac,
                                  uint16_t slot,
                                  uint16_t* origVID_p,
                                  uint16_t* newVID_p);

/**
 * @brief Delete existing remapping entry for a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] slot: Slot in table to read the entry from.
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCDeleteVlanPortRemapEntry(CC_mac_t mac,
                                     uint16_t slot);

/**
 * @brief Set VLAN operating mode for all ports.
 * Default mode for VLANs (0, 4095) is Learn and Forward all the other VLANs are No Learn and No Forward by default
 *
 * @note  Use VLAN ID 4095 to indicate no VLAN Identifier is associated
 *        with entry (Untagged frame). A maximum of 64 VLANs can be configured on
 *        the switch
 * @note Setting a non-zero map to any VLAN, adds it to the configured VLAN list
 * @note Setting a zero map to any VLAN, removes the existing VLAN entry from the
 *       configured VLAN list
 *
 * @param [in] VID: VLAN ID to operate on
 * @param [in] map: operating mode map for all ports
 *              12 bits of the 16 bit map are used.
 *              Reserved|port 5|port 4|port 3|port 2|port 1|port 0|
 *              | 0000  |  00  |  00  |  00  |  00  |  00  |  00  |
 *              For each port one of the following four values are possible
 *              00 vlanNoLearn_NoForward
 *              01 vlanNoLearn_Forward
 *              10 vlanLearn_NoForward
 *              11 vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *   - #CC_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t CCSetVlanMode(uint16_t VID, uint16_t map);

/**
 * @brief Get VLAN operating mode for all ports
 *
 * @param [in] VID: VLAN ID to act on
 * @param [out] map_p: operating mode map for all ports
 *              12 bits of the 16 bit map are used.
 *              Reserved|port 5|port 4|port 3|port 2|port 1|port 0|
 *              | 0000  |  00  |  00  |  00  |  00  |  00  |  00  |
 *              For each port one of the following four values are possible
 *              00 vlanNoLearn_NoForward
 *              01 vlanNoLearn_Forward
 *              10 vlanLearn_NoForward
 *              11 vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanMode(uint16_t VID, uint16_t* map_p);

/**
 * @brief Set VLAN operating mode for specific port
 *
 * @note  Use VLAN ID 4095 to indicate no VLAN Identifier is associated
 *        with entry (Untagged frame). A maximum of 64 VLANs can be configured on
 *        the switch
 * @note Setting any mode apart from vlanNoLearn_NoForward to any port/VLAN, adds
 *       it to the configured VLAN list
 * @note Setting any port/VLAN to vlanNoLearn_NoForward removes it from the
 *       configured VLAN list, if the VLAN is not active on any other port
 *
 * @param [in] mac: MAC to act on
 * @param [in] VID: VLAN ID to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *   - #CC_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t CCSetVlanPortMode(CC_mac_t mac,
                            uint16_t VID,
                            CC_vlanMode_t mode);

/**
 * @brief Get VLAN operating mode for specific port
 *
 * @param [in] mac: MAC to act on
 * @param [in] VID: VLAN ID to act on
 * @param [out] mode_p: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanPortMode(CC_mac_t mac,
                            uint16_t VID,
                            CC_vlanMode_t* mode_p);

/**
 * @brief Set VLAN operating mode for specific port for all configured VLANs
 *
 * @note Setting all the ports to vlanNoLearn_NoForward using this API doesn't
 *       remove it from the configured VLANs list
 *
 * @param [in] mac: MAC to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCSetVlanPortModeAll(CC_mac_t mac, CC_vlanMode_t mode);

/**
 * @brief Transition operating VLAN mode for a configured VLAN
 *
 * @note Do not use this API to configure a VLAN.
 *       This API is used by Redundancy/Spanning tree protocols to
 *       transition a VLAN configured on a port through various states such as
 *       discarding, learning, forwarding as determined by operation of protocol
 *
 * @param [in] mac: MAC to act on
 * @param [in] VID: VLAN ID to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK              on success
 *   - #CC_ERROR           on failure
 *   - #CC_PARAM_ERROR     if arguments are invalid
 *
 */
int32_t CCTransitionVlanPortMode(CC_mac_t mac,
                                   uint16_t VID,
                                   CC_vlanMode_t mode);

/**
* @brief Set VLAN type for specific port
* @note In PRP mode, if both PRP LAN ports are configured as access,
*       it must be configured with same VLAN ID. Additionally,
*       both PRP LAN ports must be of same type. One PRP LAN port as access and
*       the other PRP LAN port as trunk is not allowed.
*
* @param [in] mac: MAC to act on
* @param [in] vid_start: first value of vlan range
* @param [in] vid_end: last value of vlan range
* @param [in] vlanHeaderPcp: VLAN priority for an Access port
* @param [in] type: type for port
*               For type following values are possible
*               0 NotMember
*               1 Access
*               2 Trunk
*
*
* @return
*   - #CC_OK on success
*   - #CC_ERROR on failure
*   - #CC_PARAM_ERROR if arguments are invalid
*
*/
int32_t CCSetVlanPortType(CC_mac_t mac,
                            uint16_t vid_start,
                            uint16_t vid_end,
                            uint8_t vlanHeaderPcp,
                            CC_vlanPortType_t type);

/**
* @brief Remove all existing VLAN entries for specific port except 0 and 4095
*
* @param [in] mac: MAC to act on
*
* @return
*   - #CC_OK on success
*
*/
int32_t CCResetVlanPort(CC_mac_t mac);

/**
* @brief Get VLAN type for specific port
*
* @param [in]  port: port number to act on
* @param [out] type_p: vlan type for port
*               For type following values are possible
*               0 NotMember
*               1 Access
*               2 Trunk
* @return
*   - #CC_OK on success
*   - #CC_ERROR on failure
*   - #CC_PARAM_ERROR if arguments are invalid
*
*/
int32_t CCGetVlanPortType(CC_mac_t mac, CC_vlanPortType_t *type_p);

/**
 * @brief Retrieves the list of VLANs that are being forwarded on a specific port
 *
 * @note This function populates the provided buffer with the VLAN IDs that are being
 * forwarded on the specified port. It also sets the count of VLANs in the provided
 * count pointer.
 *
 * @param [in] mac:         mac to act on
 * @param [out] vidList_p:  pointer to a buffer to store the list of VLANs being forwarded
 * @param [out] vidCount_p: pointer to the count of VLANs being forwarded on the port
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCGetVlanForwardingList(CC_mac_t mac,
                                  uint16_t *vidList_p,
                                  uint16_t *vidCount_p);

/**
 * @brief Retrieve the VLAN TX filter for a given interface.
 * 
 * @note The TX filter index can be used on any port
 * 
 * @note This can be used for interoperation of access/trunk ports with
 *       any protocol (CB/HSR/MRP/PRP etc)
 *
 * @param[out] addRedundancyTagAndVlanIdx_p: Pointer to a variable where the
 *                                           filter index for adding redundancy
 *                                           tag (CB, HSR, MRP, PRP) and
 *                                           VLAN operations will be stored.
 * @param[out] removeRedundancyTagAndVlanIdx_p: Pointer to a variable where the
 *                                              filter index for removing
 *                                              redundancy tag (CB, HSR, MRP, PRP)
 *                                              and VLAN operations will be stored.
 * @param[out] vlanOnlyIdx_p: Pointer to a variable where the filter index for
 *                            VLAN operations only will be stored.
 *
 * @return  CC_OK on success
 * @return  CC_ERROR on failure
 * @return  CC_PARAM_ERROR if arguments are invalid
 */
int32_t CCGetVlanTxFilterIndex(int16_t *addRedundancyTagAndVlanIdx_p,
                                 int16_t *removeRedundancyTagAndVlanIdx_p,
                                 int16_t *vlanOnlyIdx_p);

/**
 * @brief Set PCP map for receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] rxPcpMap_p: 8 byte array holds the PCP map
 *                       - index is inbound PCP value
 *                       - value at index is outbound PCP value
 *                       - For each inbound packet the PCP value is replaced
 *                         with corresponding mapped PCP value
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxSetVlanRxPcpMap(ccID_t ccId,
                               CC_mac_t mac,
                               uint8_t* rxPcpMap_p);

/**
 * @brief Get PCP map for receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] rxPcpMap_p: 8 byte array holds the PCP map
 *                       - index is inbound PCP value
 *                       - value at index is outbound PCP value
 *                       - For each inbound packet the PCP value is replaced
 *                         with corresponding mapped PCP value
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanRxPcpMap(ccID_t ccId,
                               CC_mac_t mac,
                               uint8_t* rxPcpMap_p);
/**
 * @brief Set PCP map for a specific PCP value on a port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] origninalPcp: target PCP value to be replaced
 * @param [in] newPcp: new PCP value to replace with
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxSetVlanSingleRxPcpMap(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint8_t origninalPcp,
                                     uint8_t newPcp);

/**
 * @brief Disable PCP remapping on a port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *
 */
int32_t CCMxDisableVlanRxPcpRemap(ccID_t ccId, CC_mac_t mac);

/**
 * @brief Enable PCP remapping on a port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *
 */
int32_t CCMxEnableVlanRxPcpRemap(ccID_t ccId, CC_mac_t mac);

/**
 * @brief Get PCP remapping state of a port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Holds remap state (1 Enabled, 0 Disabled)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanRxPcpRemapState(ccID_t ccId,
                                      CC_mac_t mac,
                                      uint8_t* remapState_p);

/**
 * @brief Enable/Disable remapping of VLAN ID at a receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] remapState: enable/disable remapping
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxSetVlanPortRemapState(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint8_t remapState);

/**
 * @brief Get VLAN remapping state on a receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Enabled/Disabled state of remapping
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanPortRemapState(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint8_t* remapState_p);

/**
 * @brief Get next open VLAN remap slot for a receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [out] slot_p: First available slot number(0-15)
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanPortRemapFreeSlot(ccID_t ccId,
                                        CC_mac_t mac,
                                        uint16_t* slot_p);

/**
 * @brief Add new remapping entry for a receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] origVID: VID in incoming frame (to be replaced)
 * @param [in] newVID: VID to insert in forwarded frame
 * @param [in,out] slot_p: Slot in table to use for adding the mapping
 *                 entry (0-15). Value CC_RXPORT_USE_ANY_SLOT will result in
 *                 using next available slot. The used slot number is filled.
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxAddVlanPortRemapEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint16_t origVID,
                                     uint16_t newVID,
                                     uint16_t* slot_p);

/**
 * @brief Get remapping entry for a receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] slot: Slot in table to read the entry from.
 * @param [out] origVID_p: VID in incoming frame (to be replaced)
 * @param [out] newVID_p: VID to insert in forwarded frame
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanPortRemapEntry(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint16_t slot,
                                     uint16_t* origVID_p,
                                     uint16_t* newVID_p);

/**
 * @brief Delete existing remapping entry for a receive port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] slot: Slot in table to read the entry from.
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxDeleteVlanPortRemapEntry(ccID_t ccId,
                                        CC_mac_t mac,
                                        uint16_t slot);

/**
 * @brief Set VLAN operating mode for all ports.
 * Default mode is No Learn and No Forward.
 *
 * @note  Use VLAN ID 4095 to indicate no VLAN Identifier is associated
 * with entry (Untagged frame)
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] VID: VLAN ID to operate on
 * @param [in] map: operating mode map for all ports
 *              12 bits of the 16 bit map are used.
 *              Reserved|port 5|port 4|port 3|port 2|port 1|port 0|
 *              | 0000  |  00  |  00  |  00  |  00  |  00  |  00  |
 *              For each port one of the following four values are possible
 *              00 vlanNoLearn_NoForward
 *              01 vlanNoLearn_Forward
 *              10 vlanLearn_NoForward
 *              11 vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *   - #CC_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t CCMxSetVlanMode(ccID_t ccId, uint16_t VID, uint16_t map);

/**
 * @brief Get VLAN operating mode for all ports
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] VID: VLAN ID to act on
 * @param [out] map_p: operating mode map for all ports
 *              12 bits of the 16 bit map are used.
 *              Reserved|port 5|port 4|port 3|port 2|port 1|port 0|
 *              | 0000  |  00  |  00  |  00  |  00  |  00  |  00  |
 *              For each port one of the following four values are possible
 *              00 vlanNoLearn_NoForward
 *              01 vlanNoLearn_Forward
 *              10 vlanLearn_NoForward
 *              11 vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanMode(ccID_t ccId, uint16_t VID, uint16_t* map_p);

/**
 * @brief Set VLAN operating mode for specific port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] VID: VLAN ID to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *   - #CC_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t CCMxSetVlanPortMode(ccID_t ccId,
                               CC_mac_t mac,
                               uint16_t VID,
                               CC_vlanMode_t mode);

/**
 * @brief Get VLAN operating mode for specific port
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] VID: VLAN ID to act on
 * @param [out] mode_p: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanPortMode(ccID_t ccId,
                               CC_mac_t mac,
                               uint16_t VID,
                               CC_vlanMode_t* mode_p);

/**
 * @brief Set VLAN operating mode for specific port for all possible 4095 VLANs
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxSetVlanPortModeAll(ccID_t ccId,
                                  CC_mac_t mac,
                                  CC_vlanMode_t mode);

/**
 * @brief Transition operating VLAN mode for a configured VLAN
 *
 * @note Do not use this API to configure a VLAN.
 *       This API is used by Redundancy/Spanning tree protocols to
 *       transition a VLAN configured on a port through various states such as
 *       discarding, learning, forwarding as determined by operation of protocol
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] VID: VLAN ID to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #CC_OK              on success
 *   - #CC_ERROR           on failure
 *   - #CC_PARAM_ERROR     if arguments are invalid
 *
 */
int32_t CCMxTransitionVlanPortMode(ccID_t ccId,
                                      CC_mac_t mac,
                                      uint16_t VID,
                                      CC_vlanMode_t mode);

/**
* @brief Set VLAN type for specific port
*
* @note In PRP mode, if both PRP LAN ports are configured as access,
*       it must be configured with same VLAN ID. Additionally,
*       both PRP LAN ports must be of same type. One PRP LAN port as access and
*       the other PRP LAN port as trunk is not allowed.
*
* @param [in] ccId: ID of target SES device
* @param [in] port: port number to act on
* @param [in] vid_start: first value of vlan range
* @param [in] vid_end: last value of vlan range
* @param [in] vlanHeaderPcp: VLAN priority for an Access port
* @param [in] type: type for port
*               For type following values are possible
*               0 NotMember
*               1 Access
*               2 Trunk
*
*
* @return
*   - #CC_OK on success
*   - #CC_ERROR on failure
*   - #CC_PARAM_ERROR if arguments are invalid
*
*/
int32_t CCMxSetVlanPortType(ccID_t ccId,
                               CC_mac_t mac,
                               uint16_t vid_start,
                               uint16_t vid_end,
                               uint8_t vlanHeaderPcp,
                               CC_vlanPortType_t type);

/**
* @brief Remove all existing VLAN entries for specific port except 0 and 4095
*
* @param [in] ccId: ID of target SES device
* @param [in] port: port number to act on
*
* @return
*   - #CC_OK on success
*/
int32_t CCMxResetVlanPort(ccID_t ccId, CC_mac_t mac);

/**
* @brief Get VLAN type for specific port
*
* @param [in]  port: port number to act on
* @param [out] type_p: vlan type for port
*               For type following values are possible
*               0 NotMember
*               1 Access
*               2 Trunk
* @return
*   - #CC_OK on success
*   - #CC_ERROR on failure
*   - #CC_PARAM_ERROR if arguments are invalid
*
*/
int32_t CCMxGetVlanPortType(ccID_t ccId,
                               CC_mac_t mac,
                               CC_vlanPortType_t *type_p);

/**
 * @brief Retrieves the list of VLANs that are being forwarded on a specific port
 *
 * @note This function populates the provided buffer with the VLAN IDs that are being
 * forwarded on the specified port. It also sets the count of VLANs in the provided
 * count pointer.
 *
 * @param [in] ccId:       ID of the target SES device
 * @param [in] mac:         mac to act on
 * @param [out] vidList_p:  pointer to a buffer to store the list of VLANs being forwarded
 * @param [out] vidCount_p: pointer to the count of VLANs being forwarded on the port
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 *   - #CC_PARAM_ERROR if arguments are invalid
 *
 */
int32_t CCMxGetVlanForwardingList(ccID_t ccId,
                                     CC_mac_t mac,
                                     uint16_t *vidList_p,
                                     uint16_t *vidCount_p);

/**
 * @brief Retrieve the VLAN TX filter for a given interface.
 * 
 * @note The TX filter index can be used on any port
 * 
 * @note This can be used for interoperation of access/trunk ports with
 *       any protocol (CB/HSR/MRP/PRP etc)
 *
 * @param [in] ccId: ID of the target SES device
 * @param[out] addRedundancyTagAndVlanIdx_p: Pointer to a variable where the
 *                                           filter index for adding redundancy
 *                                           tag (CB, HSR, MRP, PRP) and
 *                                           VLAN operations will be stored.
 * @param[out] removeRedundancyTagAndVlanIdx_p: Pointer to a variable where the
 *                                              filter index for removing
 *                                              redundancy tag (CB, HSR, MRP, PRP)
 *                                              and VLAN operations will be stored.
 * @param[out] vlanOnlyIdx_p: Pointer to a variable where the filter index for
 *                            VLAN operations only will be stored.
 *
 * @return  CC_OK on success
 * @return  CC_ERROR on failure
 * @return  CC_PARAM_ERROR if arguments are invalid
 */
int32_t CCMxGetVlanTxFilterIndex(ccID_t ccId,
                                    int16_t *addRedundancyTagAndVlanIdx_p,
                                    int16_t *removeRedundancyTagAndVlanIdx_p,
                                    int16_t *vlanOnlyIdx_p);

// End Functions **************************************************************

#endif /* CC_VLAN_H_ */
