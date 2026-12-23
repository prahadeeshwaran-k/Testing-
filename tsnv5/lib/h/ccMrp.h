/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_MRP_H
#define CC_MRP_H

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include "ccSwitch.h"
#include "ccFrameApi.h"
#include "ccInterfaceManagement.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
// ----------------------------------------------------------------------------
#define CC_MRP_OUI_SIZE                  (3U)
#define CC_MRP_DOMAIN_UUID_SIZE          (16U)
// ----------------------------------------------------------------------------

/** @enum CC_mrpRingRole_t
 * @brief This type is used to indicate various ring roles configured for MRP
 */
typedef enum {
  CC_ringRoleInactive = 0,               /**< Ring Role Disabled */
  CC_ringRoleAutoManager,                /**< Ring Role AutoManager */
  CC_ringRoleManager,                    /**< Ring Role Manager */
  CC_ringRoleClient,                     /**< Ring Role Client */
  CC_ringRoleLastEntry = 0x7FFFFFFF
} CC_mrpRingRole_t;

/** @enum CC_mrpRecoveryRate_t
 * @brief This type is used to indicate various recovery rates configured for MRP
 */
typedef enum {
  CC_RecoveryRate500 = 0,                /**< Timing Profile 500 ms */
  CC_RecoveryRate200,                    /**< Timing Profile 200 ms */
  CC_RecoveryRate30,                     /**< Timing Profile 30 ms */
  CC_RecoveryRate10,                     /**< Timing Profile 10 ms */
  CC_RecoveryLastEntry = 0x7FFFFFFF
} CC_mrpRecoveryRate_t;

/** @enum CC_mrpRingState_t
 * @brief This type is used to indicate the ring states supported by MRP.
 */
typedef enum {
  CC_ringStateOpen = 0x00,               /**< MRP ring state Open */
  CC_ringStateClosed,                    /**< MRP ring state Closed */
  CC_ringStateUndefined,                 /**< MRP ring state Undefined */
  CC_ringStateDisabled,                  /**< MRP ring state Disabled */
  CC_ringStateLastEntry = 0x7FFFFFFF
} CC_mrpRingState_t;

/** @enum CC_mrpPortState_t
 * @brief This type is used to indicate the port states supported by MRP
 */
typedef enum {
  CC_portStateDisabled = 0,              /**< MRP port state Disabled */
  CC_portStateBlocked,                   /**< MRP port state Blocked */
  CC_portStateForwarding,                /**< MRP port state Forwarding */
  CC_portStateNotConnected,              /**< MRP port state Not Connected */
  CC_portStateLastEntry = 0x7FFFFFFF
} CC_mrpPortState_t;

/** @struct CC_mrpPortInfo_t
 * @brief This structure is used to hold the ring port information
 */
typedef struct {
  CC_mac_t mac;                          /**< Ring port identifier */
  CC_mrpPortState_t portState;           /**< Ring port state */
} CC_mrpPortInfo_t;

/** @struct CC_mrpManagerInfo_t
 * @brief This structure is used to hold the best manager information
 */
typedef struct {
  uint8_t srcMac[CC_MAC_ADDR_BYTES];     /**< Best manager source mac address */
  uint16_t priority;                      /**< Best manager priority */
} CC_mrpManagerInfo_t;

/** @struct CC_mrpStatistics_t
 * @brief This structure is used to hold the MRP domain statistics information
 */
typedef struct {
  uint32_t ringOpenCount;                /**< Counter for ring state changes to Open */
  uint32_t lastRingOpenTimestamp;        /**< Timestamp of last change of ring state to ring Open */
  uint32_t roundTripDelaysMin;           /**< Minimum round trip delay (in ms) measured since startup */
  uint32_t roundTripDelaysMax;           /**< Maximum round trip delay (in ms) measured since startup */
} CC_mrpStatistics_t;

/** @struct CC_mrpErrors_t
 * @brief This structure is used to hold the MRP domain error information
 */
typedef struct {
  bool invalid;                         /**< Indicates the last applied MRP configuration was invalid */
  bool invalidVlanID;                   /**< Indicates the last applied Domain VLAN ID was invalid */
  bool multipleMRMs;                    /**< Indicates multiple active managers in the ring */
  bool singleSideReceive;               /**< Indicates test frames on MRM been seen, only on one port */
} CC_mrpErrors_t;

/**
 * @struct CC_mrpInstanceInfo_t
 * @brief  This structure has the instance configurations for MRP
 */
typedef struct {
  uint8_t oui[CC_MRP_OUI_SIZE];
  /**< Organizational Unique Identifier */
  uint8_t domainUUID[CC_MRP_DOMAIN_UUID_SIZE];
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
  CC_mrpRingRole_t ringRole;
  /**< Tells the operational ring role of the MRP instance */
  CC_mrpRingRole_t autoMgrActiveRole;
  /**< Tells the operational ring role of the MRP instance, when ringRole object holds the value as _AutoManager_\n
   * If the operational ring role is set to forced client/manager, will hold an _Inactive_ role and can be safely ignored
   */
  CC_mrpRingState_t ringState;
  /**< The operational ring state of the MRP instance */
  CC_mrpRecoveryRate_t recoveryRate;
  /**< The operational recovery rate of the MRP instance */
} CC_mrpInstanceInfo_t;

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
 *   - #CCOK                               Success
 *   - #CCOTHERREDUNDANCYPROTOACTIVE    Other redundancy protocols
 *                                           like MSTP are active
 *   - #CCERROR                            Failure
 */
int32_t CCMrpStart(void);

/**
 * @brief Get the operational MRP instance configuration
 *
 * @param [out] config_p -- Pointer to the received instance configuration buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpGetInstanceConfig(CC_mrpInstanceInfo_t *config_p);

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
 *   - #CCOK            success
 *   - #CCERROR         failure
 *   - #CCPARAMERROR   failure
 */
int32_t CCMrpSetInstanceConfig(CC_mrpInstanceInfo_t *config_p);

/**
 * @brief Get the operational ring port information
 *
 * @param [out] rPort1Info_p -- Pointer to the received ring port 1 information buffer
 * @param [out] rPort2Info_p -- Pointer to the received ring port 2 information buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 *   - #CCPARAMERROR   failure
 */
int32_t CCMrpGetRingPortInfo(CC_mrpPortInfo_t *rPort1Info_p,
                               CC_mrpPortInfo_t *rPort2Info_p);

/**
 * @brief Set the domain ring ports
 *
 * @param [in] port1Mac -- MRP ring port 1 identifier
 * @param [in] port2Mac -- MRP ring port 2 identifier
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpSetRingPorts(CC_mac_t rPort1Mac, CC_mac_t rPort2Mac);

/**
 * @brief Reset domain round trip delays
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpResetRoundTripDelays(void);

/**
 * @brief Get the operational best manager information
 *
 * @param [out] bstMgrInfo_p -- Pointer to the received best manager information buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpGetBestManagerInfo(CC_mrpManagerInfo_t *bstMgrInfo_p);

/**
 * @brief Get domain statistics
 *
 * @param [out] stats_p -- Pointer to the received statistics buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpGetDomainStatistics(CC_mrpStatistics_t *stats_p);

/**
 * @brief Get domain errors
 *
 * @param [out] errors_p -- Pointer to the received error buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpGetDomainError(CC_mrpErrors_t *errors_p);

/**
 * @brief Clear domain errors
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMrpClearDomainError(void);

/**
 * @brief  Set the tx priority for Media Redundancy Protocol
 *
 * @param[in] mac              Ethernet port to set tx priority
 * @param[in] xmitPriority     Tx priority to be set
 *
 * @retval int32_t
 * - #CCOK -- Successfully set priority
 * - #CCPARAMERROR -- Invalid parameter(s) passed
 */
int32_t CCMrpSetXmitPriority(CC_mac_t mac, uint8_t xmitPriority);

/**
 * @brief  Get the tx priority for Media Redundancy Protocol
 *
 * @param[in] mac      Ethernet port to get tx priority
 *
 * @return int32_t
 * - #tx priority     -- Transmit prioirity
 * - #CCPARAMERROR -- Invalid parameter(s) passed
 */
int32_t CCMrpGetXmitPriority(CC_mac_t mac);

/**
 * @brief  Verify if Media Redundancy Protocol is enabled
 *
 * @param[out] enabled_p      True if MRP is enabled
 *
 * @return
 *   - #CCOK                success
 *   - #CCERROR             failure
 */
int32_t CCMrpVerifyEnabled(bool *enabled_p);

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
 * @param [in]  ccId -- ID of target SES device
 *
 * @return
 *   - #CCOK                               Success
 *   - #CCOTHERREDUNDANCYPROTOACTIVE    Other redundancy protocols
 *                                           like MSTP are active
 *   - #CCERROR                            Failure
 */
int32_t CCMxMrpStart(ccID_t ccId);

/**
 * @brief Get the operational MRP instance configuration
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @param [out] config_p -- Pointer to the received instance configuration buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpGetInstanceConfig(ccID_t ccId,
                                    CC_mrpInstanceInfo_t *config_p);

/**
 * @brief Set the running MRP instance configuration
 *
 * @note Recovery rate of 10 ms is not supported currently
 * @note The Domain VLAN ID should be set after VLAN configuration is applied on
 *       the ports. For example, if the Domain VLAN ID is supposed to be 100, the
 *       corresponding ports should be configured as Access/Trunk members of VLAN
 *       100 first and then the Domain VLAN ID should be set to 100
 *
 * @param [in] ccId -- ID of target SES device
 * @param [in] config_p -- Pointer to the applied instance configuration buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 *   - #CCPARAMERROR   failure
 */
int32_t CCMxMrpSetInstanceConfig(ccID_t ccId,
                                    CC_mrpInstanceInfo_t *config_p);

/**
 * @brief Get the operational ring port information
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @param [out] rPort1Info_p -- Pointer to the received ring port 1 information buffer
 * @param [out] rPort2Info_p -- Pointer to the received ring port 2 information buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 *   - #CCPARAMERROR   failure
 */
int32_t CCMxMrpGetRingPortInfo(ccID_t ccId,
                                  CC_mrpPortInfo_t *rPort1Info_p,
                                  CC_mrpPortInfo_t *rPort2Info_p);

/**
 * @brief Set the domain ring ports
 *
 * @param [in] ccId -- ID of target SES device
 * @param [in] port1Mac -- MRP ring port 1 identifier
 * @param [in] port2Mac -- MRP ring port 2 identifier
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpSetRingPorts(ccID_t ccId,
                               CC_mac_t rPort1Mac,
                               CC_mac_t rPort2Mac);

/**
 * @brief Reset domain round trip delays
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpResetRoundTripDelays(ccID_t ccId);

/**
 * @brief Get the operational best manager information
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @param [out] bstMgrInfo_p -- Pointer to the received best manager information buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpGetBestManagerInfo(ccID_t ccId,
                                     CC_mrpManagerInfo_t *bstMgrInfo_p);

/**
 * @brief Get domain statistics
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @param [out] stats_p -- Pointer to the received statistics buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpGetDomainStatistics(ccID_t ccId,
                                      CC_mrpStatistics_t *stats_p);

/**
 * @brief Get domain errors
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @param [out] errors_p -- Pointer to the received error buffer
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpGetDomainError(ccID_t ccId,
                                 CC_mrpErrors_t *errors_p);

/**
 * @brief Clear domain errors
 *
 * @param [in]  ccId -- ID of target SES device
 *
 * @return
 *   - #CCOK            success
 *   - #CCERROR         failure
 */
int32_t CCMxMrpClearDomainError(ccID_t ccId);

/**
 * @brief  Set the tx priority for Media Redundancy Protocol
 *
 * @param [in]  ccId            ID of target SES device
 * @param [in]  mac              Ethernet port to set tx priority
 * @param [in]  xmitPriority     Tx priority to be set
 *
 * @return
 *   - #CCOK -- Successfully set priority
 *   - #CCPARAMERROR -- Invalid parameter(s) passed
 */
int32_t CCMxMrpSetXmitPriority(ccID_t ccId,
                                  CC_mac_t mac,
                                  uint8_t xmitPriority);

/**
 * @brief  Get the tx priority for Media Redundancy Protocol
 *
 * @param [in]  ccId -- ID of target SES device
 * @param [in]  mac      Ethernet port to get tx priority
 *
 * * @return
 *   - #tx priority     -- Transmit prioirity
 *   - #CCPARAMERROR -- Invalid parameter(s) passed
 */
int32_t CCMxMrpGetXmitPriority(ccID_t ccId, CC_mac_t mac);

/**
* @brief  Verify if Media Redundancy Protocol is enabled
*
* @param [in]  ccId         ID of target SES device
* @param [out] enabled_p      True if MRP is enabled
*
* @return
*   - #CCOK                success
*   - #CCERROR             failure
*/
int32_t CCMxMrpVerifyEnabled(ccID_t ccId, bool *enabled_p);

// End Functions *************************************************************

#endif /* CC_MRP_H */
