/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

/* Exclusionary ifdef */
#ifndef __SES_LLDP_H__
#define __SES_LLDP_H__

// Includes *******************************************************************
#include <stdbool.h>

#include "SES_interface_management.h"
#include "SES_switch.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
// ----------------------------------------------------------------------------
#define SES_LLDP_OUI_LEN              3
#define SES_LLDP_HEADER_LEN           2
#define SES_LLDP_SUBTYPE_LEN          1
#define SES_LLDP_MAC_ADDRESS_LEN      6

#define SES_LLDP_INFO_STR_MAX_LEN     508
#define SES_LLDP_TLV_MAX_LEN          SES_LLDP_HEADER_LEN + \
                                      SES_LLDP_INFO_STR_MAX_LEN

#define SES_LLDP_PORT_DESC_MAX_LEN    64
#define SES_LLDP_SYS_NAME_MAX_LEN     64
#define SES_LLDP_SYS_DESC_MAX_LEN     64
#define SES_LLDP_MAN_ADDR_MAX_LEN     32
#define SES_LLDP_ORG_TLV_MAX_LEN      128
// ----------------------------------------------------------------------------

/**
 * @brief LLDP stack agent status. Used to enable or disable LLDP stack Rx & Tx
 */
typedef enum {
  // Set to follow bit mapping.
  // Bit 0 -> Rx En/Disable
  // Bit 1 -> Tx En/Disable
  SES_LLDP_disabled = 0x00,
  SES_LLDP_enabledRxOnly = 0x01,
  SES_LLDP_enabledTxOnly = 0x02,
  SES_LLDP_enabledRxTx = 0x03,

  SES_LLDP_lastStatus = 0x7FFFFFFF    // Force 4 bytes enum size
} SES_LLDP_adminStatus_t;


/**
 * @brief Unique Peer Identifier -- Used to uniquely identify a peer entry
 * stored in MIB
 */
typedef uint32_t SES_LLDP_uPeerId_t;

/**
 * @brief Structure used to configure the LLDP stack and service.
 * Set via SES_LLDP_SetAdminConfig API.
 */
typedef struct {
  struct {
    SES_LLDP_adminStatus_t adminStatus;
    /**< Admin Status for LLDP Stack
     * Used to enable/disable Rx and/or Tx using enum values given below --
     * LLDP_enabledRxTx      (Default)
     * LLDP_enabledTxOnly
     * LLDP_enabledRxOnly
     * LLDP_disabled
     */
    uint16_t msgFastTx;
    /**< Time interval (in ticks) between transmissions during fast transmission
     * periods
     * 1 ≤ X ≤ 3600 (Default 1)
     */
    uint16_t msgTxInterval;
    /**< Time interval (in ticks) between transmissions during normal transmission
    * periods
    * 1 ≤ X ≤ 3600 (Default 30)
    */
    uint16_t notificationInterval;
    /**< Remote statistics change notification timer interval */
    uint8_t tlvsTxEnable;
    /**< Enable tx for opt tlvs
    * Bit 0 -> Port Description
    * Bit 1 -> System Name
    * Bit 2 -> System Description
    * Bit 3 -> System Capabilities
    */
    uint8_t msgTxHold;
    /**< Used as a multiplier of msgTxInterval to determine the value of txTTL
     * 1 ≤ X ≤ 100 (Default 4)
     */
    bool notificationEnable;
    /**< Remote statistics change notification enable (true = Enable) */
    uint8_t reInitDelay;
    /**< Amount of delay from when adminStatus becomes ‘disabled’ until
     * reinitialization is attempted. Default value is 2 seconds.
    */
    uint8_t txCreditMax;
    /**< Maximum value of txCredit
     * 1 ≤ X ≤ 10 (Default 5)
    */
    uint8_t txFastInit;
    /**< used as the initial value for the txFast variable
     * 1 ≤ X ≤ 8 (Default 4)
    */
    uint8_t peerSupPerPort;
    /**< Number of peers to be supported per port. Default value is 4 */
    bool enableEndLldpduTlv;
    /**< Enable or Disable End of LLDPDU TLV in Tx LLDP frames (true = Enable) */
    uint16_t pad;
  } lldpAdminConfig;
  /**< Structure for LLDP Stack specific configuration */

  uint16_t vlanTagControlInfo;
  /**< VLAN Tag control info
   * User Priority (3bits) + Canonical Format Indicator (1bit) + VLAN ID (12bits)
  */
  bool vlanTagEn;
  /**< Enable/Disable VLAN Tag in outgoing LLDP Ethernet frames. (True = Enable) */
  uint8_t destMacAddr[SES_LLDP_MAC_ADDRESS_LEN];
  /**< destination address for transmit frame */
  uint8_t portId[SES_LLDP_MAC_ADDRESS_LEN];
  /**< System port ID */
  uint8_t portIdLen;
  /**< System port ID length */
  uint8_t portIdSubtype;
  /**< System port ID subtype */
  uint8_t portDesc[SES_LLDP_PORT_DESC_MAX_LEN];
  /**< System port description */
  uint8_t portDescLen;
  /**< System port description length */
  uint16_t pad;
} SES_LLDP_adminConfig_t;

/**
 * @brief Local System Data
*/
typedef struct {
  uint8_t chassisIdLen; /**< Chassis ID length */
  uint8_t chassisId[SES_LLDP_MAC_ADDRESS_LEN]; /**< Chassis ID */
  uint8_t systemNameLen; /**< System Name length */
  uint8_t systemName[SES_LLDP_SYS_NAME_MAX_LEN]; /**< System Name */
  uint8_t systemDescLen; /**< System Description length */
  uint8_t systemDescription[SES_LLDP_SYS_DESC_MAX_LEN]; /**< System Description */
  uint8_t chassisIdSubtype; /**< Chassis ID subtype */
  uint16_t systemCapsSupported; /**< System Capabilities supported */
  uint16_t systemCapsEnabled; /**< System Capabilities enabled */
} SES_LLDP_localSystemData_t;

/**
 * @brief Management Address Tlv
 */
typedef struct {
  uint8_t manAddress[SES_LLDP_MAN_ADDR_MAX_LEN]; /**< Management address */
  uint32_t manAddressLen; /**< Management address length */
  uint16_t addressSubtype; /**< Management address subtype */
  uint8_t ifSubtype; /**< Interface subtype */
  uint8_t pad;
  uint32_t ifId; /**< Interface ID */
} SES_LLDP_manAddrTlv_t;

/**
 * @brief Organizational Tlv
 */
typedef struct {
  uint8_t infoIdentifier[SES_LLDP_OUI_LEN]; /**< Organizationally Unique Identifier (OUI) */
  uint8_t pad8;
  uint32_t infoSubtype; /**< Organizationally defined subtype */
  uint16_t remoteInfoLen; /**< Information string length */
  uint8_t remoteInfo[SES_LLDP_ORG_TLV_MAX_LEN]; /**< Information string */
  uint16_t pad16;
} SES_LLDP_orgDefinedInfo_t;

/**
 * @brief Remote Statistics for LLDP agent
 */
typedef struct {
  uint32_t lastChangeTime; /**< Last change remote statistics (in timeticks) */
  uint32_t remoteInserts; /**< Remote inserts counter */
  uint32_t remoteDeletes; /**< Remote deletes counter */
  uint32_t remoteDrops; /**< Remote drops counter */
  uint32_t remoteAgeouts; /**< Remote ageouts counter */
  uint32_t lastChangeTimestamp; /**< Last change remote statistics timefilter */
  uint32_t notifTimestamp; /**< Notification timer expire timefilter */
} SES_LLDP_remoteStatistics_t;

/**
 * @brief Port transmit statistics
 */
typedef struct {
  uint32_t totalFrames; /**< Total transmitted lldp frames */
  uint32_t totalLengthErrors; /**< Total TLV length errors found while constructing the transmit buffer */
} SES_LLDP_txStatistics_t;

/**
 * @brief Port receive statistics
 */
typedef struct {
  uint32_t totalAgeouts; /**< Total ageouts */
  uint32_t totalDiscardedFrames; /**< Total discarded frames */
  uint32_t errorFrames; /**< Total error frames */
  uint32_t totalFrames; /**< Total received frames */
  uint32_t totalDiscardedTlvs; /**< Total discarded tlvs */
  uint32_t totalUnrecognizedTlvs; /**< Total unrecognized tlvs */
} SES_LLDP_rxStatistics_t;

typedef enum {
  SES_LLDP_endOfLldpduTlvType = 0, /**< End of LLDPDU TLV Type*/
  SES_LLDP_chassisIdTlvType, /**< Chassis ID TLV Type*/
  SES_LLDP_portIdTlvType, /**< Port ID TLV Type*/
  SES_LLDP_ttlTlvType, /**< Time to live (TTL) TLV Type*/
  SES_LLDP_portDescrTlvType, /**< Port Description TLV Type*/
  SES_LLDP_systemNameTlvType, /**< System Name TLV Type*/
  SES_LLDP_systemDescrTlvType, /**< System Description TLV Type*/
  SES_LLDP_systemCapabTlvType, /**< System Capabilities TLV Type*/
  SES_LLDP_mgmtAddrTlvType, /**< Management Address TLV Type*/
  SES_LLDP_orgSpecTlvType = 127, /**< Organization Specific TLV Type*/

  // Always last, forces enumeration size
  SES_LLDP_lastTlvType = 0x7FFFFFFF
} SES_LLDP_tlvType_t;

/**
 * @brief Extra info provided for identifying a management address TLV.
 *
 * @note We support only a single TLV with given Address (length and value) and
 * Subtype in an LLDPDU (in the stack provided)
*/
typedef struct {
  uint8_t length;
  uint8_t subtype;
  uint8_t address[SES_LLDP_INFO_STR_MAX_LEN];
} SES_LLDP_mgmtAddrInfo_t;

/**
 * @brief Extra info provided for identifying a management address TLV.
 *
 * @note We support only a single TLV with given OUI and Subtype in an LLDPDU
 * (in the stack provided)
*/
typedef struct {
  uint8_t oui[SES_LLDP_OUI_LEN];
  uint8_t orgSubtype;
} SES_LLDP_orgSpecInfo_t;

/**
 * @brief Structure to be used for identifying all TLVs
 */
typedef struct {
  SES_LLDP_tlvType_t tlvType; /**< Tlv Type */
  uint8_t infoLen; /**< length of tlvInfo */
  union {
    SES_LLDP_orgSpecInfo_t orgSpecTlvInfo;
    SES_LLDP_mgmtAddrInfo_t mgmtAddressInfo;
  };
  /**< Union of the two permissible tlvInfo structures.
   *    SES_LLDP_orgSpecInfo_t  --  For Organization Specific TLVs
   *    SES_LLDP_mgmtAddrInfo_t --  For Management Address TLVs
  */
} SES_LLDP_tlvIdentifier_t;

/**
 * @brief Events generated by LLDP stack supply information regarding the event
 * via this structure. It contains the port on which the event was raised and
 * the unique peer ID of the neighbor raising the event.
 */
typedef struct {
  SES_mac_t port; /**< Port on which the event was raised */
  SES_LLDP_uPeerId_t peerId /**< Peer ID of the peer raising the event */;
} SES_LLDP_lldpEventInfo_t;

/**
 * @brief LLDP query in structure. Used for input parameters to query functions
 */
typedef struct {
  SES_LLDP_uPeerId_t uPeerId;
  SES_LLDP_tlvIdentifier_t tlvId;
} SES_LLDP_tlvQueryIn_t;

/**
 * @brief LLDP query in structure. Used for output parameters from query functions
 */
#pragma pack(push, 1)
typedef struct {
  uint16_t tlvLen;
  uint8_t tlvData[SES_LLDP_TLV_MAX_LEN];
} SES_LLDP_tlvQueryOut_t;
#pragma pack(pop)

// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************

// End Global Variables *******************************************************

// Functions ******************************************************************

/**
 * @brief Initialize LLDP Service and Stack. This should be called before
 * SES_LLDP_Start()
 *
 * @return
 *  - #SES_OK for success
 *  - #SES_ERROR for failure
 */
int32_t SES_LLDP_Init(void);

/**
 * @brief Start LLDP Service and Stack. This subscribes to all the necessary
 * events, updates mandatory TLVs, and enables LLDP transmit and receive on all
 * the ports by default.
 *
 * @return
 *  - #SES_OK for success
 *  - #SES_ERROR for failure
 */
int32_t SES_LLDP_Start(void);

/**
 * @brief Trigger a (nearly) immediate LLDP transmit on the specified port.
 *
 * @note This will set the TX timer tick to one causing the next tick to trigger
 * the actual frame transmission.
 *
 * @param [in] mac -- Ethernet port to trigger LLDP Tx on
 * @return
 *  - #SES_ERROR -- Error
 *  - #SES_OK -- Successfully queued frame for transmission in next tick.
 */
int32_t SES_LLDP_TxSendNow(SES_mac_t mac);

/**
 * @brief Get a bitmap of the peer IDs of the peers connected to a port.
 *
 * @param [in] mac -- Ethernet port num to query IDs for.
 * @param [out] peerIdMap_p -- Bit-map of the Peer IDs that are active on a given
 * port. The nth bit of the bitmap corresponds to n ID. For ex. If the returned
 * value is 0x000000F8, then the active IDs are 3, 4, 5, 6 & 7.
 * (the bits that are set in the returned value).
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successful operation
 */
int32_t SES_LLDP_GetActivePeerIds(SES_mac_t mac, uint32_t *peerIdMap_p);

/**
 * @brief Return the current LLDP admin configuration for the given port.
 *
 * @param [in] mac -- Ethernet port to return configuration for
 * @param [out] adminConfig_p -- Pointer to empty buffer to return configuration in
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Configuration returned
 */
int32_t SES_LLDP_GetAdminConfig(SES_mac_t mac,
                                SES_LLDP_adminConfig_t* adminConfig_p);

/**
 * @brief Set admin configuration for LLDP Stack for given port.
 *
 * @param [in] mac -- Ethernet port to update configuration for
 * @param [in] adminConfig_p -- Pointer to configuration structure instance
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Stack configuration updated
 */
int32_t SES_LLDP_SetAdminConfig(SES_mac_t mac,
                                SES_LLDP_adminConfig_t *adminConfig_p);

/**
 * @brief Add new or update an existing TLV in the list of TLVs to be
 * transmitted from given port.
 * This API should be called only to add/update optional TLVs. Mandatory TLVs
 * (Chassis ID, Port ID and TxTTL) and EndOfLLDPDU TLV cannot be updated using
 * this API.
 *
 * @param [in] mac -- Ethernet port to add/update TLV for
 * @param [in] tlvId_p -- TLV Identifier (provides all the info necessary to ID a TLV)
 * @param [in] tlvData_p -- Pointer to TLV data buffer (excludes header and tlv extra)
 * @param [in] tlvDataLen -- Length of TLV data buffer
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_ERROR -- Mandatory TLVs not added. Or Buffer length exceeded; too many TLVs
 *  - #SES_OK -- TLV updated successfully
 */
int32_t SES_LLDP_UpdateTxTlv(SES_mac_t mac,
                             SES_LLDP_tlvIdentifier_t *tlvId_p,
                             uint8_t *tlvData_p,
                             uint16_t tlvDataLen);

/**
 * @brief Remove an existing TLV from the list of TLVs to be transmitted for
 * given port.
 *
 * @param [in] mac -- Ethernet port to remove TLV from
 * @param [in] tlvId_p -- TLV Identifier (provides all the info necessary to ID a
 * TLV).
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_LLDP_TLV_NOT_FOUND -- TLV doesn't exist in buffer. Can't remove.
 *  - #SES_OK -- TLV removed successfully
 */
int32_t SES_LLDP_RemoveTxTlv(SES_mac_t mac, SES_LLDP_tlvIdentifier_t *tlvId_p);

/**
 * @brief Query a TLV from the list of TLVs to be transmitted from a given port.
 *
 * @param [in] mac -- Ethernet port to query TLV from
 * @param [in] txTlvQueryIn_p -- Query In parameter. Identifies information to be querried.
 * @param [out] txTlvQueryOut_p -- Query Out parameter. Stores returned data.
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_LLDP_TLV_NOT_FOUND -- TLV doesn't exist in TX buffer.
 *  - #SES_OK -- TLV contents copied successfully
 */
int32_t SES_LLDP_QueryTxTlv(SES_mac_t mac,
                            SES_LLDP_tlvQueryIn_t *txTlvQueryIn_p,
                            SES_LLDP_tlvQueryOut_t *txTlvQueryOut_p);

/**
 * @brief Returns (copies to buffer) the queried RX TLV
 *
 * @param [in] mac -- Port to query from
 * @param [in] rxTlvQueryIn_p -- Query In parameter. Identifies information to be querried.
 * @param [out] rxTlvQueryOut_p -- Query Out parameter. Stores returned data.
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_LLDP_TLV_NOT_FOUND -- TLV doesn't exist in RX buffer.
 *  - #SES_OK -- TLV contents copied successfully
 */
int32_t SES_LLDP_QueryRxTlv(SES_mac_t mac,
                            SES_LLDP_tlvQueryIn_t *rxTlvQueryIn_p,
                            SES_LLDP_tlvQueryOut_t *rxTlvQueryOut_p);

/**
 * @brief Enable or disable LLDP transmit on selected port. Can also be used to
 * set/change LLDP TX interval (while enabling TX only).
 *
 * @param [in] mac -- Selected port
 * @param [in] txInterval -- transmit interval in seconds. Range = [1-3600]
 * @param [in] enable -- (True -> Enable, False -> Disable)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Success
 */
int32_t SES_LLDP_TxEnable(SES_mac_t mac, uint16_t txInterval, bool enable);

/**
 * @brief Check if specified port has LLDP Tx enabled or not
 *
 * @param [in] mac -- Port to query for
 * @param [out] enabled_p -- Pointer to boolean for returning the Tx status (true = enabled)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successfully fetched the status
 */
int32_t SES_LLDP_TxEnabled(SES_mac_t mac, bool *enabled_p);

/**
 * @brief Enable or disable LLDP receive on the selected port
 *
 * @note Rx TLV List for all peers (MIB) wiil be cleared when RX is disabled.
 *
 * @param [in] mac -- Selected port
 * @param [in] enable -- (True -> Enable, False -> Disable)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Success
 */
int32_t SES_LLDP_RxEnable(SES_mac_t mac, bool enable);

/**
 * @brief Check if specified port has LLDP Rx enabled or not
 *
 * @param [in] mac -- Port to query for
 * @param [out] enabled_p -- Pointer to boolean for returning the Rx status (true = enabled)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successfully fetched the status
 */
int32_t SES_LLDP_RxEnabled(SES_mac_t mac, bool *enabled_p);

/**
* @brief Get local system data
*
* @param [in] mac -- Port to query for
* @param [out] localSysData_p -- Pointer to returned local system data buffer
*
* @return
*  - # Less than 0 for Operation failed
*  - #SES_OK for Successfully fetched the status
*/
int32_t SES_LLDP_GetLocalSystemData(SES_mac_t mac,
  SES_LLDP_localSystemData_t* localSysData_p);

/**
* @brief Get remote statistics
*
* @param [out] remoteStats_p -- Pointer to returned remote statistics buffer
*
* @return
*  - # Less than 0 for Operation failed
*  - #SES_OK for Successfully fetched the status
*/
int32_t SES_LLDP_GetRemoteStatistics(SES_LLDP_remoteStatistics_t* remoteStats_p);

/**
* @brief Get port transmit statistics
*
* @param [in] mac -- Port to query for
* @param [out] txStats_p -- Pointer to returned statistics buffer
*
* @return
*  - # Less than 0 for Operation failed
*  - #SES_OK for Successfully fetched the status
*/
int32_t SES_LLDP_GetTxStatistics(SES_mac_t mac,
  SES_LLDP_txStatistics_t* txStats_p);

/**
* @brief Get port receive statistics
*
* @param [in] mac -- Port to query for
* @param [out] rxStats_p -- Pointer to returned statistics buffer
*
* @return
*  - # Less than 0 for Operation failed
*  - #SES_OK for Successfully fetched the status
*/
int32_t SES_LLDP_GetRxStatistics(SES_mac_t mac,
  SES_LLDP_rxStatistics_t* rxStats_p);

/**
 * @brief Get the MAC address currently in use by the stack for the given port.
 *
 * @param [in] mac -- Port to query for
 * @param [out] addrBuf_p -- Pointer to buffer for returning the MAC address
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successfully fetched MAC address
 */
int32_t SES_LLDP_GetPortMac(SES_mac_t mac, uint8_t *addrBuf_p);

/**
 * @brief Override default (fetched from driver) Primary or Port MAC Addresses
 * for LLDP stack. Also changes the source MAC address, PortID and/or ChassisID
 * in the LLDP frames egressing from the given port.
 *
 * @param [in] mac -- Port to override MAC address for
 * @param [in] addrBuf_p -- MAC address to set
 * @return int32_t
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_MEMORY_ERROR -- Out of heap memory
 *  - #SES_ERROR -- Unable to update MAC address
 *  - #SES_OK -- Successfully updated MAC address
 */
int32_t SES_LLDP_SetPortMac(SES_mac_t mac, uint8_t *addrBuf_p);

/**
* @brief  Set the tx priority for LLDP
*
* @param[in] mac              Ethernet port to set tx priority
* @param[in] xmitPriority     Tx priority to be set
*
* @retval int32_t
* - #SES_OK -- Successfully set priority
* - #SES_PARAM_ERROR -- Invalid parameter(s) passed
*/
int32_t SES_LLDP_SetXmitPriority(SES_mac_t mac, uint8_t xmitPriority);

/**
* @brief  Get the tx priority for LLDP
*
* @param[in] mac      Ethernet port to get tx priority
*
* @retval int32_t     
*     - #tx priority     -- Transmit priority
*     - #SES_PARAM_ERROR -- Invalid parameter(s) passed
*/
int32_t SES_LLDP_GetXmitPriority(SES_mac_t mac);

/**
* @brief Clear remote statistics
*
*
* @return
*  - #SES_PARAM_ERROR -- Invalid parameter passed
*  - #SES_ERROR -- Unable to clear statistics
*  - #SES_OK for Successfully cleared the statistics*/
int32_t SES_LLDP_ClearRemoteStatistics(void);

/**
* @brief Clear port transmit statistics
*
* @param [in] mac -- Port to query for
*
** @return
 *  - #SES_PARAM_ERROR -- Invalid parameter passed
 *  - #SES_ERROR -- Unable to clear statistics
 *  - #SES_OK for Successfully cleared the statistics
*/
int32_t SES_LLDP_ClearTxStatistics(SES_mac_t mac);

/**
* @brief Clear port receive statistics
*
* @param [in] mac -- Port to query for
*
* @return
*  - #SES_PARAM_ERROR -- Invalid parameter passed
*  - #SES_ERROR -- Unable to clear statistics
*  - #SES_OK for Successfully cleared the statistics
*/
int32_t SES_LLDP_ClearRxStatistics(SES_mac_t mac);

/**
 * @brief Initialize LLDP Service and Stack
 *
 * @param [in] sesId -- ID of target SES device
 *
 * @return
 *  - #SES_OK for success
 *  - #SES_ERROR for failure
 */
int32_t SES_MX_LLDP_Init(sesID_t sesId);

/**
 * @brief Start LLDP Service and Stack
 *
 * @param [in] sesId -- ID of target SES device
 *
 * @return
 *  - #SES_OK for success
 *  - #SES_ERROR for failure
 */
int32_t SES_MX_LLDP_Start(sesID_t sesId);

/**
 * @brief Trigger a (nearly) immediate LLDP transmit on the specified port.
 *
 * @note This will set the TX timer tick to one causing the next tick to trigger
 * the actual frame transmission.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port to trigger LLDP Tx on
 * @return
 *  - #SES_ERROR -- Error
 *  - #SES_OK -- Successfully queued frame for transmission in next tick.
 */
int32_t SES_MX_LLDP_TxSendNow(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get a bitmap of the peer IDs of the peers connected to a port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port num to query IDs for.
 * @param [out] peerIdMap_p -- Bit-map of the Peer IDs that are active on a given
 * port. The nth bit of the bitmap corresponds to n ID. For ex. If the returned
 * value is 0x000000F8, then the active IDs are 3, 4, 5, 6 & 7.
 * (the bits that are set in the returned value).
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successful operation
 */
int32_t SES_MX_LLDP_GetActivePeerIds(sesID_t sesId,
                                     SES_mac_t mac,
                                     uint32_t* peerIdMap_p);

/**
 * @brief Return the current LLDP admin configuration for the given port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port to return configuration for
 * @param [out] adminConfig_p -- Pointer to empty buffer to return configuration in
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Configuration returned
 */
int32_t SES_MX_LLDP_GetAdminConfig(sesID_t sesId,
                                   SES_mac_t mac,
                                   SES_LLDP_adminConfig_t* adminConfig_p);

/**
 * @brief Set admin configuration for LLDP Stack for given port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port to update configuration for
 * @param [in] adminConfig_p -- Pointer to configuration structure instance
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Stack configuration updated
 */
int32_t SES_MX_LLDP_SetAdminConfig(sesID_t sesId,
                                   SES_mac_t mac,
                                   SES_LLDP_adminConfig_t* adminConfig_p);

/**
 * @brief Add new or update an existing TLV in the list of TLVs to be
 * transmitted from given port.
 * This API should be called only to add/update optional TLVs. Mandatory TLVs
 * (Chassis ID, Port ID and TxTTL) and EndOfLLDPDU TLV cannot be updated using
 * this API.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port to add/update TLV for
 * @param [in] tlvId_p -- TLV Identifier (provides all the info necessary to ID a TLV)
 * @param [in] tlvData_p -- Pointer to TLV data buffer (excludes header and tlv extra)
 * @param [in] tlvDataLen -- Length of TLV data buffer
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_ERROR -- Mandatory TLVs not added. Or Buffer length exceeded; too many TLVs
 *  - #SES_OK -- TLV updated successfully
 */
int32_t SES_MX_LLDP_UpdateTxTlv(sesID_t sesId,
                                SES_mac_t mac,
                                SES_LLDP_tlvIdentifier_t* tlvId_p,
                                uint8_t* tlvData_p,
                                uint16_t tlvDataLen);

/**
 * @brief Remove an existing TLV from the list of TLVs to be transmitted for
 * given port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port to remove TLV from
 * @param [in] tlvId_p -- TLV Identifier (provides all the info necessary to ID a
 * TLV).
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_LLDP_TLV_NOT_FOUND -- TLV doesn't exist in buffer. Can't remove.
 *  - #SES_OK -- TLV removed successfully
 */
int32_t SES_MX_LLDP_RemoveTxTlv(sesID_t sesId,
                                SES_mac_t mac,
                                SES_LLDP_tlvIdentifier_t* tlvId_p);

/**
 * @brief Query a TLV from the list of TLVs to be transmitted from a given port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Ethernet port to query TLV from
 * @param [in] txTlvQueryIn_p -- Query In parameter. Identifies information to be querried.
 * @param [out] txTlvQueryOut_p -- Query Out parameter. Stores returned data.
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_LLDP_TLV_NOT_FOUND -- TLV doesn't exist in TX buffer.
 *  - #SES_OK -- TLV contents copied successfully
 */
int32_t SES_MX_LLDP_QueryTxTlv(sesID_t sesId,
                               SES_mac_t mac,
                               SES_LLDP_tlvQueryIn_t* txTlvQueryIn_p,
                               SES_LLDP_tlvQueryOut_t* txTlvQueryOut_p);

/**
 * @brief Returns (copies to buffer) the queried RX TLV
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query from
 * @param [in] rxTlvQueryIn_p -- Query In parameter. Identifies information to be querried.
 * @param [out] rxTlvQueryOut_p -- Query Out parameter. Stores returned data.
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_LLDP_TLV_NOT_FOUND -- TLV doesn't exist in RX buffer.
 *  - #SES_OK -- TLV contents copied successfully
 */
int32_t SES_MX_LLDP_QueryRxTlv(sesID_t sesId,
                               SES_mac_t mac,
                               SES_LLDP_tlvQueryIn_t* rxTlvQueryIn_p,
                               SES_LLDP_tlvQueryOut_t* rxTlvQueryOut_p);

/**
 * @brief Enable or disable LLDP transmit on selected port. Can also be used to
 * set/change LLDP TX interval (while enabling TX only).
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Selected port
 * @param [in] txInterval -- transmit interval in seconds. Range = [1-3600]
 * @param [in] enable -- (True -> Enable, False -> Disable)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Success
 */
int32_t SES_MX_LLDP_TxEnable(sesID_t sesId,
                             SES_mac_t mac,
                             uint16_t txInterval,
                             bool enable);

/**
 * @brief Check if specified port has LLDP Tx enabled or not
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 * @param [out] enabled_p -- Pointer to boolean for returning the Tx status (true = enabled)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successfully fetched the status
 */
int32_t SES_MX_LLDP_TxEnabled(sesID_t sesId, SES_mac_t mac, bool* enabled_p);

/**
 * @brief Enable or disable LLDP receive on the selected port
 *
 * @note Rx TLV List for all peers (MIB) wiil be cleared when RX is disabled.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Selected port
 * @param [in] enable -- (True -> Enable, False -> Disable)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Success
 */
int32_t SES_MX_LLDP_RxEnable(sesID_t sesId, SES_mac_t mac, bool enable);

/**
 * @brief Check if specified port has LLDP Rx enabled or not
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 * @param [out] enabled_p -- Pointer to boolean for returning the Rx status (true = enabled)
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successfully fetched the status
 */
int32_t SES_MX_LLDP_RxEnabled(sesID_t sesId, SES_mac_t mac, bool* enabled_p);

/**
 * @brief Get local system data
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 * @param [out] localSysData_p -- Pointer to returned local system data buffer
 *
 * @return
 *  - # Less than 0 for Operation failed
 *  - #SES_OK for Successfully fetched the status
 */
int32_t SES_MX_LLDP_GetLocalSystemData(
    sesID_t sesId,
    SES_mac_t mac,
    SES_LLDP_localSystemData_t* localSysData_p);
/**
 * @brief Get remote statistics
 *
 * @param [in] sesId -- ID of target SES device
 * @param [out] remoteStats_p -- Pointer to returned remote statistics buffer
 *
 * @return
 *  - # Less than 0 for Operation failed
 *  - #SES_OK for Successfully fetched the status
 */
int32_t SES_MX_LLDP_GetRemoteStatistics(
    sesID_t sesId,
    SES_LLDP_remoteStatistics_t* remoteStats_p);

/**
 * @brief Get port transmit statistics
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 * @param [out] txStats_p -- Pointer to returned statistics buffer
 *
 * @return
 *  - # Less than 0 for Operation failed
 *  - #SES_OK for Successfully fetched the status
 */
int32_t SES_MX_LLDP_GetTxStatistics(sesID_t sesId,
                                    SES_mac_t mac,
                                    SES_LLDP_txStatistics_t* txStats_p);

/**
 * @brief Get port receive statistics
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 * @param [out] rxStats_p -- Pointer to returned statistics buffer
 *
 * @return
 *  - # Less than 0 for Operation failed
 *  - #SES_OK for Successfully fetched the status
 */
int32_t SES_MX_LLDP_GetRxStatistics(sesID_t sesId,
                                    SES_mac_t mac,
                                    SES_LLDP_rxStatistics_t* rxStats_p);

/**
 * @brief Get the MAC address currently in use by the stack for the given port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 * @param [out] addrBuf_p -- Pointer to buffer for returning the MAC address
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_OK -- Successfully fetched MAC address
 */
int32_t SES_MX_LLDP_GetPortMac(sesID_t sesId, SES_mac_t mac, uint8_t *addrBuf_p);

/**
 * @brief Override default (fetched from driver) Primary or Port MAC Addresses
 * for LLDP stack. Also changes the source MAC address, PortID and/or ChassisID
 * in the LLDP frames egressing from the given port.
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to override MAC address for
 * @param [in] addrBuf_p -- MAC address to set
 * @return int32_t
 *  - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 *  - #SES_MEMORY_ERROR -- Out of heap memory
 *  - #SES_ERROR -- Unable to update MAC address
 *  - #SES_OK -- Successfully updated MAC address
 */
int32_t SES_MX_LLDP_SetPortMac(sesID_t sesId, SES_mac_t mac, uint8_t *addrBuf_p);

/**
* @brief  Set the tx priority for LLDP
*
* @param [in] sesId -- ID of target SES device
* @param [in] mac              Ethernet port to set tx priority
* @param [in] xmitPriority     Tx priority to be set
*
* @retval int32_t
* - #SES_OK -- Successfully set priority
* - #SES_PARAM_ERROR -- Invalid parameter(s) passed
*/
int32_t SES_MX_LLDP_SetXmitPriority(sesID_t sesId, 
                                    SES_mac_t mac,
                                    uint8_t xmitPriority);

/**
* @brief  Get the tx priority for LLDP
*
* @param [in] sesId -- ID of target SES device
* @param [in] mac      Ethernet port to get tx priority
*
* @retval int32_t     
*     - #tx priority     -- Transmit priority
*     - #SES_PARAM_ERROR -- Invalid parameter(s) passed
*/
int32_t SES_MX_LLDP_GetXmitPriority(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Clear remote statistics
 *
 * @param [in] sesId -- ID of target SES device
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter passed
 *  - #SES_ERROR -- Unable to clear statistics
 *  - #SES_OK for Successfully cleared the statistics
 */
int32_t SES_MX_LLDP_ClearRemoteStatistics(
    sesID_t sesId);

/**
 * @brief Clear port transmit statistics
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter passed
 *  - #SES_ERROR -- Unable to clear statistics
 *  - #SES_OK for Successfully cleared the statistics
 */
int32_t SES_MX_LLDP_ClearTxStatistics(sesID_t sesId,
                                      SES_mac_t mac);

/**
 * @brief Clear port receive statistics
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] mac -- Port to query for
 *
 * @return
 *  - #SES_PARAM_ERROR -- Invalid parameter passed
 *  - #SES_ERROR -- Unable to clear statistics
 *  - #SES_OK for Successfully cleared the statistics
 */
int32_t SES_MX_LLDP_ClearRxStatistics(sesID_t sesId,
                                      SES_mac_t mac);

// End Functions **************************************************************

#endif /* __SES_LLDP_H__ */
