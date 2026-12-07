/*
 * Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_MRP_H_
#define SES_MRP_H_

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include "SES_switch.h"
#include "SES_frame_api.h"
#include "SES_interface_management.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
// ----------------------------------------------------------------------------
#define SES_MRP_OUI_SIZE                  (3U)
#define SES_MRP_DOMAIN_UUID_SIZE          (16U)
// ----------------------------------------------------------------------------

/** @enum SES_mrpRingRole_t
 * @brief This type is used to indicate various ring roles configured for MRP
 */
typedef enum {
  SES_ringRoleInactive = 0,               /**< Ring Role Disabled */
  SES_ringRoleAutoManager,                /**< Ring Role AutoManager */
  SES_ringRoleManager,                    /**< Ring Role Manager */
  SES_ringRoleClient,                     /**< Ring Role Client */
  SES_ringRoleLastEntry = 0x7FFFFFFF
} SES_mrpRingRole_t;

/** @enum SES_mrpRecoveryRate_t
 * @brief This type is used to indicate various recovery rates configured for MRP
 */
typedef enum {
  SES_recoveryRate500 = 0,                /**< Timing Profile 500 ms */
  SES_recoveryRate200,                    /**< Timing Profile 200 ms */
  SES_recoveryRate30,                     /**< Timing Profile 30 ms */
  SES_recoveryRate10,                     /**< Timing Profile 10 ms */
  SES_recoveryLastEntry = 0x7FFFFFFF
} SES_mrpRecoveryRate_t;

/** @enum SES_mrpRingState_t
 * @brief This type is used to indicate the ring states supported by MRP.
 */
typedef enum {
  SES_ringStateOpen = 0x00,               /**< MRP ring state Open */
  SES_ringStateClosed,                    /**< MRP ring state Closed */
  SES_ringStateUndefined,                 /**< MRP ring state Undefined */
  SES_ringStateDisabled,                  /**< MRP ring state Disabled */
  SES_ringStateLastEntry = 0x7FFFFFFF
} SES_mrpRingState_t;

/** @enum SES_mrpPortState_t
 * @brief This type is used to indicate the port states supported by MRP
 */
typedef enum {
  SES_portStateDisabled = 0,              /**< MRP port state Disabled */
  SES_portStateBlocked,                   /**< MRP port state Blocked */
  SES_portStateForwarding,                /**< MRP port state Forwarding */
  SES_portStateNotConnected,              /**< MRP port state Not Connected */
  SES_portStateLastEntry = 0x7FFFFFFF
} SES_mrpPortState_t;

/** @struct SES_mrpPortInfo_t
 * @brief This structure is used to hold the ring port information
 */
typedef struct {
  SES_mac_t mac;                          /**< Ring port identifier */
  SES_mrpPortState_t portState;           /**< Ring port state */
} SES_mrpPortInfo_t;

/** @struct SES_mrpManagerInfo_t
 * @brief This structure is used to hold the best manager information
 */
typedef struct {
  uint8_t srcMac[SES_MAC_ADDR_BYTES];     /**< Best manager source mac address */
  uint16_t priority;                      /**< Best manager priority */
} SES_mrpManagerInfo_t;

/** @struct SES_mrpStatistics_t
 * @brief This structure is used to hold the MRP domain statistics information
 */
typedef struct {
  uint32_t ringOpenCount;                /**< Counter for ring state changes to Open */
  uint32_t lastRingOpenTimestamp;        /**< Timestamp of last change of ring state to ring Open */
  uint32_t roundTripDelaysMin;           /**< Minimum round trip delay (in ms) measured since startup */
  uint32_t roundTripDelaysMax;           /**< Maximum round trip delay (in ms) measured since startup */
} SES_mrpStatistics_t;

/** @struct SES_mrpErrors_t
 * @brief This structure is used to hold the MRP domain error information
 */
typedef struct {
  bool invalid;                         /**< Indicates the last applied MRP configuration was invalid */
  bool invalidVlanID;                   /**< Indicates the last applied Domain VLAN ID was invalid */
  bool multipleMRMs;                    /**< Indicates multiple active managers in the ring */
  bool singleSideReceive;               /**< Indicates test frames on MRM been seen, only on one port */
} SES_mrpErrors_t;

/**
 * @struct SES_mrpInstanceInfo_t
 * @brief  This structure has the instance configurations for MRP
 */
typedef struct {
  uint8_t oui[SES_MRP_OUI_SIZE];
  /**< Organizational Unique Identifier */
  uint8_t domainUUID[SES_MRP_DOMAIN_UUID_SIZE];
  /**< Universally Unique Identifier belongs to the MRP domain */
  uint8_t reactOnLinkChange;
  /**< Indicates whether the MRM reacts on link down MRP link change frames */
  uint8_t isBlockedSupported;
  /**< Indicates the entity supports blocked ring ports\n
   * Set to _enabled_, the client supports ring ports whose port state can be blocked\n
   * Set to _enabled_, the manager can work only with clients that support blocked ring ports\n
   * If set to _disabled_, the manager can work with clients supporting/not supporting blocked ring ports
   */
  uint16_t priority;
  /**< Tells the priority of the MRP instance, on operational ring role as Manager\n
   * If client, the value of this object can be safely ignored
   */
  uint16_t domainVlanID;
  /**< The VLAN ID assigned to the MRP instance\n
   * Set the value of this object to __0x0FFF__, for No VLAN tag
   */
  SES_mrpRingRole_t ringRole;
  /**< Tells the operational ring role of the MRP instance */
  SES_mrpRingRole_t autoMgrActiveRole;
  /**< Tells the operational ring role of the MRP instance, when ringRole object holds the value as _AutoManager_\n
   * If the operational ring role is set to forced client/manager, will hold an _Inactive_ role and can be safely ignored
   */
  SES_mrpRingState_t ringState;
  /**< The operational ring state of the MRP instance */
  SES_mrpRecoveryRate_t recoveryRate;
  /**< The operational recovery rate of the MRP instance */
} SES_mrpInstanceInfo_t;

// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************

// End Global Variables *******************************************************

// Functions ******************************************************************

/**
 * @brief Start Media Redundancy Protocol on the switch, By default a single call
 *        to this API, starts MRP with these default parameter set
 *             - **Ring Role** : Client
 *             - **Recovery Rate** : 500 ms
 *             - **Ring Ports** : Port 1 & 2
 *             - **VLAN** : No Vlan (0x0FFF)
 *             - **Priority** : Default Manager/AutoManager priorities
 *             - **OUI** : SIEMENS
 *             - **React On Link Change** : Disabled
 *
 * @note The configure the MRP settings, use the configuration APIs listed below
 *
 * @note The default vector can be overriden before starting the MRP, using the configuration APIs
 *
 * @return
 *   - #SES_OK                               Success
 *   - #SES_OTHER_REDUNDANCY_PROTO_ACTIVE    Other redundancy protocols
 *                                           like MSTP are active
 *   - #SES_ERROR                            Failure
 */
int32_t SES_MrpStart(void);

/**
 * @brief Get the operational MRP instance configuration
 *
 * @param [out] config_p -- Pointer to the received instance configuration buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpGetInstanceConfig(SES_mrpInstanceInfo_t *config_p);

/**
 * @brief Set the running MRP instance configuration
 *
 * @note Recovery rate of 10 ms is not supported currently
 * @note The Domain VLAN ID should be set after VLAN configuration is applied on
 *       the ports. For example, if the Domain VLAN ID is supposed to be 100, the
 *       corresponding ports should be configured as Access/Trunk members of VLAN
 *       100 first and then the Domain VLAN ID should be set to 100
 *
 * @param [in] config_p -- Pointer to the applied instance configuration buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *   - #SES_PARAM_ERROR   failure
 */
int32_t SES_MrpSetInstanceConfig(SES_mrpInstanceInfo_t *config_p);

/**
 * @brief Get the operational ring port information
 *
 * @param [out] rPort1Info_p -- Pointer to the received ring port 1 information buffer
 * @param [out] rPort2Info_p -- Pointer to the received ring port 2 information buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *   - #SES_PARAM_ERROR   failure
 */
int32_t SES_MrpGetRingPortInfo(SES_mrpPortInfo_t *rPort1Info_p,
                               SES_mrpPortInfo_t *rPort2Info_p);

/**
 * @brief Set the domain ring ports
 *
 * @param [in] port1Mac -- MRP ring port 1 identifier
 * @param [in] port2Mac -- MRP ring port 2 identifier
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpSetRingPorts(SES_mac_t rPort1Mac, SES_mac_t rPort2Mac);

/**
 * @brief Reset domain round trip delays
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpResetRoundTripDelays(void);

/**
 * @brief Get the operational best manager information
 *
 * @param [out] bstMgrInfo_p -- Pointer to the received best manager information buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpGetBestManagerInfo(SES_mrpManagerInfo_t *bstMgrInfo_p);

/**
 * @brief Get domain statistics
 *
 * @param [out] stats_p -- Pointer to the received statistics buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpGetDomainStatistics(SES_mrpStatistics_t *stats_p);

/**
 * @brief Get domain errors
 *
 * @param [out] errors_p -- Pointer to the received error buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpGetDomainError(SES_mrpErrors_t *errors_p);

/**
 * @brief Clear domain errors
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MrpClearDomainError(void);

/**
 * @brief  Set the tx priority for Media Redundancy Protocol
 *
 * @param[in] mac              Ethernet port to set tx priority
 * @param[in] xmitPriority     Tx priority to be set
 *
 * @retval int32_t
 * - #SES_OK -- Successfully set priority
 * - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 */
int32_t SES_MrpSetXmitPriority(SES_mac_t mac, uint8_t xmitPriority);

/**
 * @brief  Get the tx priority for Media Redundancy Protocol
 *
 * @param[in] mac      Ethernet port to get tx priority
 *
 * @return int32_t
 * - #tx priority     -- Transmit prioirity
 * - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 */
int32_t SES_MrpGetXmitPriority(SES_mac_t mac);

/**
 * @brief  Verify if Media Redundancy Protocol is enabled
 *
 * @param[out] enabled_p      True if MRP is enabled
 *
 * @return
 *   - #SES_OK                success
 *   - #SES_ERROR             failure
 */
int32_t SES_MrpVerifyEnabled(bool *enabled_p);

/**
 * @brief Start Media Redundancy Protocol on the switch, By default a single call
 *        to this API, starts MRP with these default parameter set
 *             - **Ring Role** : Client
 *             - **Recovery Rate** : 500 ms
 *             - **Ring Ports** : Port 1 & 2
 *             - **VLAN** : No Vlan (0x0FFF)
 *             - **Priority** : Default Manager/AutoManager priorities
 *             - **OUI** : SIEMENS
 *             - **React On Link Change** : Disabled
 *
 * @note The configure the MRP settings, use the configuration APIs listed below
 *
 * @note The default vector can be overriden before starting the MRP, using the configuration APIs
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @return
 *   - #SES_OK                               Success
 *   - #SES_OTHER_REDUNDANCY_PROTO_ACTIVE    Other redundancy protocols
 *                                           like MSTP are active
 *   - #SES_ERROR                            Failure
 */
int32_t SES_MX_MrpStart(sesID_t sesId);

/**
 * @brief Get the operational MRP instance configuration
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @param [out] config_p -- Pointer to the received instance configuration buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpGetInstanceConfig(sesID_t sesId,
                                    SES_mrpInstanceInfo_t *config_p);

/**
 * @brief Set the running MRP instance configuration
 *
 * @note Recovery rate of 10 ms is not supported currently
 * @note The Domain VLAN ID should be set after VLAN configuration is applied on
 *       the ports. For example, if the Domain VLAN ID is supposed to be 100, the
 *       corresponding ports should be configured as Access/Trunk members of VLAN
 *       100 first and then the Domain VLAN ID should be set to 100
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] config_p -- Pointer to the applied instance configuration buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *   - #SES_PARAM_ERROR   failure
 */
int32_t SES_MX_MrpSetInstanceConfig(sesID_t sesId,
                                    SES_mrpInstanceInfo_t *config_p);

/**
 * @brief Get the operational ring port information
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @param [out] rPort1Info_p -- Pointer to the received ring port 1 information buffer
 * @param [out] rPort2Info_p -- Pointer to the received ring port 2 information buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *   - #SES_PARAM_ERROR   failure
 */
int32_t SES_MX_MrpGetRingPortInfo(sesID_t sesId,
                                  SES_mrpPortInfo_t *rPort1Info_p,
                                  SES_mrpPortInfo_t *rPort2Info_p);

/**
 * @brief Set the domain ring ports
 *
 * @param [in] sesId -- ID of target SES device
 * @param [in] port1Mac -- MRP ring port 1 identifier
 * @param [in] port2Mac -- MRP ring port 2 identifier
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpSetRingPorts(sesID_t sesId,
                               SES_mac_t rPort1Mac,
                               SES_mac_t rPort2Mac);

/**
 * @brief Reset domain round trip delays
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpResetRoundTripDelays(sesID_t sesId);

/**
 * @brief Get the operational best manager information
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @param [out] bstMgrInfo_p -- Pointer to the received best manager information buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpGetBestManagerInfo(sesID_t sesId,
                                     SES_mrpManagerInfo_t *bstMgrInfo_p);

/**
 * @brief Get domain statistics
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @param [out] stats_p -- Pointer to the received statistics buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpGetDomainStatistics(sesID_t sesId,
                                      SES_mrpStatistics_t *stats_p);

/**
 * @brief Get domain errors
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @param [out] errors_p -- Pointer to the received error buffer
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpGetDomainError(sesID_t sesId,
                                 SES_mrpErrors_t *errors_p);

/**
 * @brief Clear domain errors
 *
 * @param [in]  sesId -- ID of target SES device
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 */
int32_t SES_MX_MrpClearDomainError(sesID_t sesId);

/**
 * @brief  Set the tx priority for Media Redundancy Protocol
 *
 * @param [in]  sesId            ID of target SES device
 * @param [in]  mac              Ethernet port to set tx priority
 * @param [in]  xmitPriority     Tx priority to be set
 *
 * @return
 *   - #SES_OK -- Successfully set priority
 *   - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 */
int32_t SES_MX_MrpSetXmitPriority(sesID_t sesId,
                                  SES_mac_t mac,
                                  uint8_t xmitPriority);

/**
 * @brief  Get the tx priority for Media Redundancy Protocol
 *
 * @param [in]  sesId -- ID of target SES device
 * @param [in]  mac      Ethernet port to get tx priority
 *
 * * @return
 *   - #tx priority     -- Transmit prioirity
 *   - #SES_PARAM_ERROR -- Invalid parameter(s) passed
 */
int32_t SES_MX_MrpGetXmitPriority(sesID_t sesId, SES_mac_t mac);

/**
* @brief  Verify if Media Redundancy Protocol is enabled
*
* @param [in]  sesId         ID of target SES device
* @param [out] enabled_p      True if MRP is enabled
*
* @return
*   - #SES_OK                success
*   - #SES_ERROR             failure
*/
int32_t SES_MX_MrpVerifyEnabled(sesID_t sesId, bool *enabled_p);

// End Functions *************************************************************

#endif /* SES_MRP_H_ */
