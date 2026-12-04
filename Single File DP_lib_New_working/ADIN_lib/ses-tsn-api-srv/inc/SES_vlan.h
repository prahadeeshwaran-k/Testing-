/*
 * Copyright (c) 2021 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_VLAN_H_
#define SES_VLAN_H_

// Includes *******************************************************************
#include "SES_switch.h"
#include "SES_interface_management.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define SES_RXPORT_USE_ANY_SLOT      (0x1000)

// ----------------------------------------------------------------------------
/* Typedefs go here*/
// ----------------------------------------------------------------------------
/* Enumerations go here*/

/** @brief This type is used to identify the per-mac/per-vlan operation mode */
typedef enum {
  SES_vlanNoLearn_NoForward = 0,      /**< Learning and forwarding are disabled */
  SES_vlanNoLearn_Forward = 1,        /**< Forward without learning */
  SES_vlanLearn_NoForward = 2,        /**< Learning without forwarding */
  SES_vlanLearn_Forward = 3,          /**< Learning and forwarding are enabled */
  SES_vlanModeLastEntry = 0x7FFFFFFF, /**< Entry is only used to ensure 4Byte size */
} SES_vlanMode_t;

/** @brief This type is used for identify the type of port for VLAN */
typedef enum {
  SES_vlanNotMember = 0,                 /**< Port is not member of any VLAN */
  SES_vlanAccess = 1,                    /**< Port is Access member of VLAN */
  SES_vlanTrunk = 2,                     /**< Port is Trunk member of VLAN(s) */
  SES_vlanPortTypeLastEntry= 0x7FFFFFFF, /**< Entry is only used to ensure 4Byte size */
} SES_vlanPortType_t;

/** @brief This type is used to hold VLAN configured event information */
typedef struct {
  SES_mac_t mac;                      /**< Port for which VLAN is configured */
  bool allConfiguredVlans;            /**< If true, the mode shall be applied for\n
    all previously configured VLANs on the port and vlanIdStart, vlanIdEnd shall be ignored */
  uint16_t vlanIdStart;               /**< First value of VLAN range */
  uint16_t vlanIdEnd;                 /**< Last value of VLAN range */
  SES_vlanMode_t mode;                /**< VLAN mode */
} SES_vlanConfigEventInfo_t;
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_SetVlanRxPcpMap(SES_mac_t mac,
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanRxPcpMap(SES_mac_t mac,
                            uint8_t* rxPcpMap_p);

/**
 * @brief Set PCP map for a specific PCP value on a mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] origninalPcp: target PCP value to be replaced
 * @param [in] newPcp: new PCP value to replace with
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_SetVlanSingleRxPcpMap(SES_mac_t mac,
                                  uint8_t origninalPcp,
                                  uint8_t newPcp);

/**
 * @brief Disable PCP remapping on a mac
 *
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *
 */
int32_t SES_DisableVlanRxPcpRemap(SES_mac_t mac);

/**
 * @brief Enable PCP remapping on a mac
 *
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *
 */
int32_t SES_EnableVlanRxPcpRemap(SES_mac_t mac);

/**
 * @brief Get PCP remapping state of a mac
 *
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Holds remap state (1 Enabled, 0 Disabled)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanRxPcpRemapState(SES_mac_t mac,
                                   uint8_t* remapState_p);

/**
 * @brief Enable/Disable remapping of VLAN ID at a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] remapState: enable/disable remapping
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_SetVlanPortRemapState(SES_mac_t mac,
                                  uint8_t remapState);

/**
 * @brief Get VLAN remapping state on a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Enabled/Disabled state of remapping
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanPortRemapState(SES_mac_t mac,
                                  uint8_t* remapState_p);

/**
 * @brief Get next open VLAN remap slot for a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [out] slot_p: First available slot number(0-15)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanPortRemapFreeSlot(SES_mac_t mac,
                                     uint16_t* slot_p);

/**
 * @brief Add new remapping entry for a receive mac
 *
 * @param [in] mac: MAC to act on
 * @param [in] origVID: VID in incoming frame (to be replaced)
 * @param [in] newVID: VID to insert in forwarded frame
 * @param [in,out] slot_p: Slot in table to use for adding the mapping
 *                 entry (0-15). Value SES_RXPORT_USE_ANY_SLOT will result in
 *                 using next available slot. The used slot number is filled.
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_AddVlanPortRemapEntry(SES_mac_t mac,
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanPortRemapEntry(SES_mac_t mac,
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_DeleteVlanPortRemapEntry(SES_mac_t mac,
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *   - #SES_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t SES_SetVlanMode(uint16_t VID, uint16_t map);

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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanMode(uint16_t VID, uint16_t* map_p);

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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *   - #SES_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t SES_SetVlanPortMode(SES_mac_t mac,
                            uint16_t VID,
                            SES_vlanMode_t mode);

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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanPortMode(SES_mac_t mac,
                            uint16_t VID,
                            SES_vlanMode_t* mode_p);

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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_SetVlanPortModeAll(SES_mac_t mac, SES_vlanMode_t mode);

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
 *   - #SES_OK              on success
 *   - #SES_ERROR           on failure
 *   - #SES_PARAM_ERROR     if arguments are invalid
 *
 */
int32_t SES_TransitionVlanPortMode(SES_mac_t mac,
                                   uint16_t VID,
                                   SES_vlanMode_t mode);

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
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*
*/
int32_t SES_SetVlanPortType(SES_mac_t mac,
                            uint16_t vid_start,
                            uint16_t vid_end,
                            uint8_t vlanHeaderPcp,
                            SES_vlanPortType_t type);

/**
* @brief Remove all existing VLAN entries for specific port except 0 and 4095
*
* @param [in] mac: MAC to act on
*
* @return
*   - #SES_OK on success
*
*/
int32_t SES_ResetVlanPort(SES_mac_t mac);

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
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*
*/
int32_t SES_GetVlanPortType(SES_mac_t mac, SES_vlanPortType_t *type_p);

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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetVlanForwardingList(SES_mac_t mac,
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
 * @return  SES_OK on success
 * @return  SES_ERROR on failure
 * @return  SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_GetVlanTxFilterIndex(int16_t *addRedundancyTagAndVlanIdx_p,
                                 int16_t *removeRedundancyTagAndVlanIdx_p,
                                 int16_t *vlanOnlyIdx_p);

/**
 * @brief Set PCP map for receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] rxPcpMap_p: 8 byte array holds the PCP map
 *                       - index is inbound PCP value
 *                       - value at index is outbound PCP value
 *                       - For each inbound packet the PCP value is replaced
 *                         with corresponding mapped PCP value
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_SetVlanRxPcpMap(sesID_t sesId,
                               SES_mac_t mac,
                               uint8_t* rxPcpMap_p);

/**
 * @brief Get PCP map for receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] rxPcpMap_p: 8 byte array holds the PCP map
 *                       - index is inbound PCP value
 *                       - value at index is outbound PCP value
 *                       - For each inbound packet the PCP value is replaced
 *                         with corresponding mapped PCP value
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanRxPcpMap(sesID_t sesId,
                               SES_mac_t mac,
                               uint8_t* rxPcpMap_p);
/**
 * @brief Set PCP map for a specific PCP value on a port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] origninalPcp: target PCP value to be replaced
 * @param [in] newPcp: new PCP value to replace with
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_SetVlanSingleRxPcpMap(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint8_t origninalPcp,
                                     uint8_t newPcp);

/**
 * @brief Disable PCP remapping on a port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *
 */
int32_t SES_MX_DisableVlanRxPcpRemap(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Enable PCP remapping on a port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *
 */
int32_t SES_MX_EnableVlanRxPcpRemap(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get PCP remapping state of a port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Holds remap state (1 Enabled, 0 Disabled)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanRxPcpRemapState(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint8_t* remapState_p);

/**
 * @brief Enable/Disable remapping of VLAN ID at a receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] remapState: enable/disable remapping
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_SetVlanPortRemapState(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint8_t remapState);

/**
 * @brief Get VLAN remapping state on a receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [out] remapState_p: Enabled/Disabled state of remapping
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanPortRemapState(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint8_t* remapState_p);

/**
 * @brief Get next open VLAN remap slot for a receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [out] slot_p: First available slot number(0-15)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanPortRemapFreeSlot(sesID_t sesId,
                                        SES_mac_t mac,
                                        uint16_t* slot_p);

/**
 * @brief Add new remapping entry for a receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] origVID: VID in incoming frame (to be replaced)
 * @param [in] newVID: VID to insert in forwarded frame
 * @param [in,out] slot_p: Slot in table to use for adding the mapping
 *                 entry (0-15). Value SES_RXPORT_USE_ANY_SLOT will result in
 *                 using next available slot. The used slot number is filled.
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_AddVlanPortRemapEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint16_t origVID,
                                     uint16_t newVID,
                                     uint16_t* slot_p);

/**
 * @brief Get remapping entry for a receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] slot: Slot in table to read the entry from.
 * @param [out] origVID_p: VID in incoming frame (to be replaced)
 * @param [out] newVID_p: VID to insert in forwarded frame
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanPortRemapEntry(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint16_t slot,
                                     uint16_t* origVID_p,
                                     uint16_t* newVID_p);

/**
 * @brief Delete existing remapping entry for a receive port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] slot: Slot in table to read the entry from.
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_DeleteVlanPortRemapEntry(sesID_t sesId,
                                        SES_mac_t mac,
                                        uint16_t slot);

/**
 * @brief Set VLAN operating mode for all ports.
 * Default mode is No Learn and No Forward.
 *
 * @note  Use VLAN ID 4095 to indicate no VLAN Identifier is associated
 * with entry (Untagged frame)
 *
 * @param [in] sesId: ID of target SES device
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *   - #SES_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t SES_MX_SetVlanMode(sesID_t sesId, uint16_t VID, uint16_t map);

/**
 * @brief Get VLAN operating mode for all ports
 *
 * @param [in] sesId: ID of target SES device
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanMode(sesID_t sesId, uint16_t VID, uint16_t* map_p);

/**
 * @brief Set VLAN operating mode for specific port
 *
 * @param [in] sesId: ID of target SES device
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *   - #SES_VLAN_CONFIG_NOT_ALLOWED if trying to configure on access/trunk
 *         Reset access/trunk configuration to use this function
 */
int32_t SES_MX_SetVlanPortMode(sesID_t sesId,
                               SES_mac_t mac,
                               uint16_t VID,
                               SES_vlanMode_t mode);

/**
 * @brief Get VLAN operating mode for specific port
 *
 * @param [in] sesId: ID of target SES device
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanPortMode(sesID_t sesId,
                               SES_mac_t mac,
                               uint16_t VID,
                               SES_vlanMode_t* mode_p);

/**
 * @brief Set VLAN operating mode for specific port for all possible 4095 VLANs
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: MAC to act on
 * @param [in] mode: operating mode for the port
 *               For mode following four values are possible
 *               00(0) vlanNoLearn_NoForward
 *               01(1) vlanNoLearn_Forward
 *               10(2) vlanLearn_NoForward
 *               11(3) vlanLearn_Forward
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_SetVlanPortModeAll(sesID_t sesId,
                                  SES_mac_t mac,
                                  SES_vlanMode_t mode);

/**
 * @brief Transition operating VLAN mode for a configured VLAN
 *
 * @note Do not use this API to configure a VLAN.
 *       This API is used by Redundancy/Spanning tree protocols to
 *       transition a VLAN configured on a port through various states such as
 *       discarding, learning, forwarding as determined by operation of protocol
 *
 * @param [in] sesId: ID of target SES device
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
 *   - #SES_OK              on success
 *   - #SES_ERROR           on failure
 *   - #SES_PARAM_ERROR     if arguments are invalid
 *
 */
int32_t SES_MX_TransitionVlanPortMode(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint16_t VID,
                                      SES_vlanMode_t mode);

/**
* @brief Set VLAN type for specific port
*
* @note In PRP mode, if both PRP LAN ports are configured as access,
*       it must be configured with same VLAN ID. Additionally,
*       both PRP LAN ports must be of same type. One PRP LAN port as access and
*       the other PRP LAN port as trunk is not allowed.
*
* @param [in] sesId: ID of target SES device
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
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*
*/
int32_t SES_MX_SetVlanPortType(sesID_t sesId,
                               SES_mac_t mac,
                               uint16_t vid_start,
                               uint16_t vid_end,
                               uint8_t vlanHeaderPcp,
                               SES_vlanPortType_t type);

/**
* @brief Remove all existing VLAN entries for specific port except 0 and 4095
*
* @param [in] sesId: ID of target SES device
* @param [in] port: port number to act on
*
* @return
*   - #SES_OK on success
*/
int32_t SES_MX_ResetVlanPort(sesID_t sesId, SES_mac_t mac);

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
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*
*/
int32_t SES_MX_GetVlanPortType(sesID_t sesId,
                               SES_mac_t mac,
                               SES_vlanPortType_t *type_p);

/**
 * @brief Retrieves the list of VLANs that are being forwarded on a specific port
 *
 * @note This function populates the provided buffer with the VLAN IDs that are being
 * forwarded on the specified port. It also sets the count of VLANs in the provided
 * count pointer.
 *
 * @param [in] sesId:       ID of the target SES device
 * @param [in] mac:         mac to act on
 * @param [out] vidList_p:  pointer to a buffer to store the list of VLANs being forwarded
 * @param [out] vidCount_p: pointer to the count of VLANs being forwarded on the port
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetVlanForwardingList(sesID_t sesId,
                                     SES_mac_t mac,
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
 * @param [in] sesId: ID of the target SES device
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
 * @return  SES_OK on success
 * @return  SES_ERROR on failure
 * @return  SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_GetVlanTxFilterIndex(sesID_t sesId,
                                    int16_t *addRedundancyTagAndVlanIdx_p,
                                    int16_t *removeRedundancyTagAndVlanIdx_p,
                                    int16_t *vlanOnlyIdx_p);

// End Functions **************************************************************

#endif /* SES_VLAN_H_ */
