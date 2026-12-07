/*
 * Copyright (c) 2024 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_IEEE802_DOT1Q_MSTP_H
#define TSN_IEEE802_DOT1Q_MSTP_H

#include <stdint.h>

#define TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN      (32)
#define TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_DIGEST_LEN    (16)
#define TSN_IEEE802_DOT1Q_MSTP_MAC_ADDR_LEN              (6)

/** @enum TSN_ieee802_dot1q_mstp_protocol_version_t
 *  @brief This type is used to force protocol version to STP, RSTP or MSTP
 *         (ieee8021SpanningTreeVersion)
 */
typedef enum {
  TSN_ieee802_dot1q_mstp_protocol_version_stp = 0,    /**< Protocol Version STP */
  TSN_ieee802_dot1q_mstp_protocol_version_rstp = 2,   /**< Protocol Version RSTP */
  TSN_ieee802_dot1q_mstp_protocol_version_mstp = 3,   /**< Protocol Version MSTP */

  TSN_ieee802_dot1q_mstp_protocol_version_last = 0x7FFFFFFF
} TSN_ieee802_dot1q_mstp_protocol_version_t;

/** @enum  TSN_ieee802_dot1q_mstp_port_state_t
 *  @brief This type is used to indicate port states supported by MSTP
 *        (ieee8021MstpPortState)
 */
typedef enum {
  TSN_ieee802_dot1q_mstp_port_state_disabled = 1,     /**< MSTP Port State Disabled */
  TSN_ieee802_dot1q_mstp_port_state_listening = 2,    /**< MSTP Port State Listening */
  TSN_ieee802_dot1q_mstp_port_state_learning = 3,     /**< MSTP Port State Learning */
  TSN_ieee802_dot1q_mstp_port_state_forwarding = 4,   /**< MSTP Port State Forwarding */
  TSN_ieee802_dot1q_mstp_port_state_blocking = 5,     /**< MSTP Port State Blocking */

  TSN_ieee802_dot1q_mstp_port_state_last = 0x7FFFFFFF
} TSN_ieee802_dot1q_mstp_port_state_t;

/** @enum  TSN_ieee802_dot1q_mstp_port_role_t
 *  @brief This type is used to indicate port roles supported by MSTP
 *         (ieee8021MstpPortRole)
 */
typedef enum {
  TSN_ieee802_dot1q_mstp_port_role_root = 1,         /**< MSTP Port Role Root */
  TSN_ieee802_dot1q_mstp_port_role_alternate = 2,    /**< MSTP Port Role Alternate */
  TSN_ieee802_dot1q_mstp_port_role_designated = 3,   /**< MSTP Port Role Designated */
  TSN_ieee802_dot1q_mstp_port_role_backup = 4,       /**< MSTP Port Role Backup */
  TSN_ieee802_dot1q_mstp_port_role_disabled = 5,     /**< MSTP Port Role Disabled */
  TSN_ieee802_dot1q_mstp_port_role_master = 6,       /**< MSTP Port Role Master */

  TSN_ieee802_dot1q_mstp_port_role_last = 0x7FFFFFFF
} TSN_ieee802_dot1q_mstp_port_role_t;

/** @enum  TSN_ieee802_dot1q_mstp_admin_p2p_t
 *  @brief This type is used to set admin value of point to point MAC.
 *        (ieee8021BridgeBasePortAdminPointToPoint)
 */
typedef enum {
  TSN_ieee802_dot1q_mstp_admin_p2p_forceTrue = 1,    /**< Admin point to point true */
  TSN_ieee802_dot1q_mstp_admin_p2p_forceFalse = 2,   /**< Admin point to point false */
  TSN_ieee802_dot1q_mstp_admin_p2p_auto = 3,         /**< Admin point to point auto */

  TSN_ieee802_dot1q_mstp_admin_p2p_last = 0x7FFFFFFF
} TSN_ieee802_dot1q_mstp_admin_p2p_t;

/** @struct TSN_ieee802_dot1q_mstp_bridge_identifier_t
 *  @brief  This structure is used to hold bridge identifier
 *          (ieee8021MstpBridgeId, ieee8021SpanningTreePriority and
 *           ieee8021BridgeBaseBridgeAddres)
 */
typedef struct {
  uint16_t priority;                                         /**< Bridge priority */
  uint8_t mac_address[TSN_IEEE802_DOT1Q_MSTP_MAC_ADDR_LEN];  /**< Bridge's MAC address */
} TSN_ieee802_dot1q_mstp_bridge_identifier_t;

/** @struct TSN_ieee802_dot1q_mstp_config_id_t
 *  @brief  This structure is used to hold MST Configuration Identifier (MCID)
 *          (ieee8021MstpConfigIdTable)
 */
typedef struct {
  uint8_t format_selector;                                                /**< Format Selector fixed to 0 */
  uint8_t pad;                                                            /**< Padding byte */
  char config_name[TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_NAME_LEN];          /**< Configuration Name */
  uint16_t revision_number;                                               /**< Revision Level  */
  uint8_t config_digest[TSN_IEEE802_DOT1Q_MSTP_MCID_CONFIG_DIGEST_LEN];   /**< Configuration Digest */
} TSN_ieee802_dot1q_mstp_config_id_t;

#endif
