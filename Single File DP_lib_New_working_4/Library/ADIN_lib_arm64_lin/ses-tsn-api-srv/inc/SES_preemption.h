/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef __SES_PREEMPTION_H__
#define __SES_PREEMPTION_H__

// Includes *******************************************************************
#include "TSN_ieee802_dot1q_types.h"
#include "TSN_ieee802_dot1q_preempt.h"
#include "SES_switch.h"
#include "SES_interface_management.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
// ----------------------------------------------------------------------------
/* Typedefs go here*/
// ----------------------------------------------------------------------------
typedef enum {
  SES_verifyStatusUnknown,
  SES_verifyStatusInitial,
  SES_verifyStatusVerifying,
  SES_verifyStatusSucceeded,
  SES_verifyStatusFailed,
  SES_verifyStatusDisabled
} SES_preemptionVerifyStatus_t;

/** @struct SES_preemptionStats_t
*  @brief This structure is used to hold preemption statistics information
*  @var SES_preemptionStats_t::supported
*  Whether the device supports a MAC Merge sublayer.
*  @var SES_preemptionStats_t::verifyStatus
*  Preemption verification status. See SES_preemptionVerifyStatus_t
*  @var SES_preemptionStats_t::enableTx
*  Whether preemption is enabled in transmit direction
*  @var SES_preemptionStats_t::verifyDisableTx
*  Whether preemption verification functionality is enabled or disabled.
*  0 - Verification enabled
*  1 - Verification disabled
*  @var SES_preemptionStats_t::statusTx
*  Whether preemption is active or inactive.
*  0 - Inactive
*  1 - Active
*  @var SES_preemptionStats_t::verifyTimeMs
*  The wait time between verification attempts in milliseconds.
*  Valid range is 1 ms to 128 ms. The default value is 10 ms.
*  @var SES_preemptionStats_t::addFragSize
*  Minimum non-final mPacket length (Can take values 0, 1, 2, 3 representing
*  64, 128, 192, 256 bytes respectively)
*  @var SES_preemptionStats_t::frameAssemblyErrorCount
*  Count of MAC frames with reassembly errors
*  @var SES_preemptionStats_t::frameSmdErrorCount
*  Count of received MAC frames/MAC frame fragments rejected due to unknown
*  SMD value or arriving with an SMD-C when no frame is in progress
*  @var SES_preemptionStats_t::frameAssemblyOkCount
*  Count of frames that were successfully reassembled and delivered to MAC
*  @var SES_preemptionStats_t::fragCountRx
*  Count of the number of additional mPackets received due to preemption
*  @var SES_preemptionStats_t::fragCountTx
*  Count of the number of additional mPackets transmitted due to preemption
*  @var SES_preemptionStats_t::holdCount
*  Count of the number of times the variable HOLD enable transitions from
*  false to true
*/
typedef struct {
  uint32_t supported;
  SES_preemptionVerifyStatus_t verifyStatus;
  uint32_t enableTx;
  uint32_t verifyDisableTx;
  uint32_t statusTx;
  uint32_t verifyTimeMs;
  uint32_t addFragSize;
  uint32_t frameAssemblyErrorCount;
  uint32_t frameSmdErrorCount;
  uint32_t frameAssemblyOkCount;
  uint32_t fragCountRx;
  uint32_t fragCountTx;
  uint32_t holdCount;
} SES_preemptionStats_t;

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
 * @brief Set or clear the preemption support flag for the specified port. The
 * preemption state machine will manage the enable and active flags.
 * 
 * @note It is mandatory to call SES_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] mac: Specifies which mac
 * @param [in] support: true or false
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_SetSupport(SES_mac_t mac, bool support);

/**
 * @brief Set the "ignore peer state" flag
 *
 * @note Use this function to ignore the AEC TLV values received from the peer
 * on the indicated port. This will bypass the checks "preemption supported",
 * "preemption enabled" and "preemption active" flags received from the peer.
 * The flags will be assumed to be set.
 *
 * @note If local preemption support is turned on and the peer's state is
 * ignored, the state machine will "short circuit" to the "preemption active"
 * state for the indicated port (after performing the verify process if
 * enabled).
 * 
 * @note It is mandatory to call SES_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @note Ignoring peer settings should ONLY ever be used for TESTING!!!
 *
 * @param [in] mac: Specifies which mac
 * @param [in] ignore: true or false
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_SetIgnorePeer(SES_mac_t mac, bool ignore);

/**
 * @brief Set the minFragmentSize for the specified port
 * 
 * @note It is mandatory to call SES_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] mac: Specifies which mac
 * @param [in] minFragmentSize: The value to set the minFragmentSize variable to.
 *
 * @note The valid settings for the minFragmentSize are:
 *    - 0x00: minimum fragment size = 64 bytes
 *    - 0x01: minimum fragment size = 128 bytes
 *    - 0x02: minimum fragment size = 192 bytes
 *    - 0x03: minimum fragment size = 256 bytes
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_SetMinFragmentSize(SES_mac_t mac,  int minFragmentSize);

/**
 * @brief Set the verify frame transmit retry timer for the specified port
 * 
 * @note It is mandatory to call SES_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
  * @param [in] mac: Specifies which mac
 * @param [in] time_MS: Verify retry time in milliseconds (min 1 ms, max 128 ms)
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_SetVerifyPeriod(SES_mac_t mac, uint8_t time_MS);

/**
 * @brief Disable or enable the preemption verify processing for the specified port
 * 
 * @note It is mandatory to call SES_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] mac: Specifies which mac
 * @param [in] disable ---- true or false
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_SetVerifyDisable(SES_mac_t mac, bool disable);

/**
 * @brief Set the express queue mask value for the specified port. On a bit by bit
 * basis this value will tell the hardware which queues (of the 8) are Express
 * queues and which as preemptable.
 * 
 * @note It is mandatory to call SES_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @note This value should be set at initialization, the default value is 0xFF.
 *
 * @param [in] mac: Specifies which mac
 * @param [in] mask: bit field with a bit for each of eight queues
 *          0 = preemptable - Packets in this queue are preemptable
 *          1 = express - Packets in this queue are not preemptable.
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_SetExpressQueueMask(SES_mac_t mac, uint8_t mask);

/**
 * @brief Get the value of the preemption support flag that was previously set for the
 * specified port. If the support flag was not previously set, the default will
 * be returned.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption marked as not supported on the specified port
 *   - 1 if preemption marked as supported on the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetSupport(SES_mac_t mac);

/**
 * @brief Get the "ignore peer state" flag
 *
 * @note Use this function to determine if the peer preemption state is currently
 * being ignored on the indicated port.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if the peer state is currently being processed
 *   - 1 if the peer state is currently being ignored
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetIgnorePeer(SES_mac_t mac);

/**
 * @brief Get the previously set fragment size for the indicated port. If the fragment
 * size was not previously set, the default value will be returned.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - fragment size value for the specified port (2-bit value)
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetMinFragmentSize(SES_mac_t mac);

/**
 * @brief Get the previously set verify frame transmit retry timer value. If the value
 * was not previously set, the default value will be returned.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - time (in ms) between transmission of verify frames for the
 *   - specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetVerifyPeriod(SES_mac_t mac);

/**
 * @brief Get the previously set verify disable flag. If the flag was not previously
 * set, the default value will be returned.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - verify disable flag for the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetVerifyDisable(SES_mac_t mac);

/**
 * @brief Get the previously set express queue mask value for the specified port.
 * If the queue mask was not previously set, the default will be returned.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - express queue mask for the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetExpressQueueMask(SES_mac_t mac);

/**
 * @brief Get the current active/inactive status of preemption for the specified
 * port. This is distinct from the enabled/disabled status. Preemption may
 * be disabled in which case it will be inactive. Preemption could be enabled
 * but not active (if, for instance the peer does not support preemption).
 * Preemption could also be enabled and active.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption inactive on the specified port
 *   - 1 if preemption active on the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetActive(SES_mac_t mac);

/**
 * @brief Get the current status of the verify process (i.e. where the device is in
 * the process of sending and receiving verify/respond frames to/from the peer)
 * on the indicated port)
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - Current verify status for the indicated port
 *   - (0=unknown, 1=initial 2=verifying, 3=success, 4=fail, 5=disabled)
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetVerifyStatus(SES_mac_t mac);

/**
 * @brief Get the current enabled/disabled status of preemption for the PEER
 * connected to the indicated port. This will use the information collected
 * via LLDP from the peer.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption disabled on the peer
 *   - 1 if preemption enabled on the peer
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetPeerEnable(SES_mac_t mac);

/**
 * @brief Get the current supported/unsupported status of preemption for the PEER
 * connected to the indicated port. This will use the information collected
 * via LLDP from the peer.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption not supported by the peer
 *   - 1 if preemption supported by the peer
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetPeerSupported(SES_mac_t mac);

/**
 * @brief Get the current active/inactive status of preemption for the PEER connected
 * to the indicated port. This will use the information collected via LLDP from
 * the peer.
 *
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption is not active on the the peer
 *   - 1 if preemption is active on the peer
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_PREEMPT_GetPeerActive(SES_mac_t mac);

/**
 * @brief Process the most recent set of preemption settings written via this API
 * 
 * @note Call this function after calling any SET preemption API to apply
 * preemption settings on SES
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_PREEMPT_ProcessSettings(void);

/**
 * @brief Get the preemption state for the requested port
 *
 * @param [in] mac: Specifies which mac
 * @param [out] state_p: Pointer to hold preemption state
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_PREEMPT_GetPreemptionState(SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p);

/**
 * @brief Get the preemption configuration for the requested port
 *
 * @param [in] mac: Specifies which mac
 * @param [out] config_p: Pointer to hold preemption configuration
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_PREEMPT_GetPreemptionConfig(SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p);

/**
 * @brief Set the preemption configuration for the requested port
 *
 * @param [in] mac: Specifies which mac
 * @param [out] config_p: Pointer to hold preemption configuration
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_PREEMPT_SetPreemptionConfig(SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p);

/**
* @brief Synchronize AECTLV data with LLDP database and preemption.
*
*
* @param [in] rxData_p: Push AECTLV rx data for all the ports.
* @param [out] txData_p: Pull AECTLV tx data for all the ports.
*
* @return
*   - #SES_OK for success
*   - #SES_ERROR for failure
*/
int32_t SES_PREEMPT_SyncAECTLV(char* rxData_p, char* txData_p);

/**
 * @brief Get preemption statistics for the requested port
 *
 * @param [in] mac: Specifies which mac
 * @param [out] stats_p: Pointer to hold preemption statistics
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_PREEMPT_CollectStats(SES_mac_t mac,
                                 SES_preemptionStats_t* stats_p);

/**
* @brief Clear preemption statistics for the requested port
*
* @param [in] mac: Specifies which mac
*
* @return
*   - #SES_OK for success
*   - #SES_ERROR for failure
*/
int32_t SES_PREEMPT_ClearStats(SES_mac_t mac);

/**
 * @brief Set or clear the preemption support flag for the specified port. The
 * preemption state machine will manage the enable and active flags.
 * 
 * @note It is mandatory to call SES_MX_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [in] support: true or false
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_SetSupport(sesID_t sesId,
                                  SES_mac_t mac,
                                  bool support);

/**
 * @brief Set the "ignore peer state" flag
 *
 * @note Use this function to ignore the AEC TLV values received from the peer
 * on the indicated port. This will bypass the checks "preemption supported",
 * "preemption enabled" and "preemption active" flags received from the peer.
 * The flags will be assumed to be set.
 *
 * @note If local preemption support is turned on and the peer's state is
 * ignored, the state machine will "short circuit" to the "preemption active"
 * state for the indicated port (after performing the verify process if
 * enabled).
 * 
 * @note It is mandatory to call SES_MX_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @note Ignoring peer settings should ONLY ever be used for TESTING!!!
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [in] ignore: true or false
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_SetIgnorePeer(sesID_t sesId,
                                     SES_mac_t mac,
                                     bool ignore);

/**
 * @brief Set the minFragmentSize for the specified port
 * 
 * @note It is mandatory to call SES_MX_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [in] minFragmentSize: The value to set the minFragmentSize variable to.
 *
 * @note The valid settings for the minFragmentSize are:
 *    - 0x00: minimum fragment size = 64 bytes
 *    - 0x01: minimum fragment size = 128 bytes
 *    - 0x02: minimum fragment size = 192 bytes
 *    - 0x03: minimum fragment size = 256 bytes
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_SetMinFragmentSize(sesID_t sesId,
                                          SES_mac_t mac,
                                          int minFragmentSize);

/**
 * @brief Set the verify frame transmit retry timer for the specified port
 * 
 * @note It is mandatory to call SES_MX_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [in] time_MS: Verify retry time in milliseconds (min 1 ms, max 128 ms)
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_SetVerifyPeriod(sesID_t sesId,
                                       SES_mac_t mac,
                                       uint8_t time_MS);

/**
 * @brief Disable or enable the preemption verify processing for the specified port
 * 
 * @note It is mandatory to call SES_MX_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [in] disable ---- true or false
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_SetVerifyDisable(sesID_t sesId,
                                        SES_mac_t mac,
                                        bool disable);

/**
 * @brief Set the express queue mask value for the specified port. On a bit by bit
 * basis this value will tell the hardware which queues (of the 8) are Express
 * queues and which as preemptable.
 *
 * @note This value should be set at initialization, the default value is 0xFF.
 * 
 * @note It is mandatory to call SES_MX_PREEMPT_ProcessSettings() after calling
 * this function to apply preemption settings on SES
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [in] mask: bit field with a bit for each of eight queues
 *          0 = preemptable - Packets in this queue are preemptable
 *          1 = express - Packets in this queue are not preemptable.
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_SetExpressQueueMask(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint8_t mask);

/**
 * @brief Get the value of the preemption support flag that was previously set for the
 * specified port. If the support flag was not previously set, the default will
 * be returned.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption marked as not supported on the specified port
 *   - 1 if preemption marked as supported on the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetSupport(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the "ignore peer state" flag
 *
 * @note Use this function to determine if the peer preemption state is currently
 * being ignored on the indicated port.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if the peer state is currently being processed
 *   - 1 if the peer state is currently being ignored
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetIgnorePeer(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the previously set fragment size for the indicated port. If the fragment
 * size was not previously set, the default value will be returned.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - fragment size value for the specified port (2-bit value)
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetMinFragmentSize(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the previously set verify frame transmit retry timer value. If the value
 * was not previously set, the default value will be returned.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - time (in ms) between transmission of verify frames for the
 *   - specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetVerifyPeriod(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the previously set verify disable flag. If the flag was not previously
 * set, the default value will be returned.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - verify disable flag for the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetVerifyDisable(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the previously set express queue mask value for the specified port.
 * If the queue mask was not previously set, the default will be returned.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - express queue mask for the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetExpressQueueMask(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the current active/inactive status of preemption for the specified
 * port. This is distinct from the enabled/disabled status. Preemption may
 * be disabled in which case it will be inactive. Preemption could be enabled
 * but not active (if, for instance the peer does not support preemption).
 * Preemption could also be enabled and active.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption inactive on the specified port
 *   - 1 if preemption active on the specified port
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetActive(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the current status of the verify process (i.e. where the device is in
 * the process of sending and receiving verify/respond frames to/from the peer)
 * on the indicated port)
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - Current verify status for the indicated port
 *   - (0=unknown, 1=initial 2=verifying, 3=success, 4=fail, 5=disabled)
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetVerifyStatus(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the current enabled/disabled status of preemption for the PEER
 * connected to the indicated port. This will use the information collected
 * via LLDP from the peer.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption disabled on the peer
 *   - 1 if preemption enabled on the peer
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetPeerEnable(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the current supported/unsupported status of preemption for the PEER
 * connected to the indicated port. This will use the information collected
 * via LLDP from the peer.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption not supported by the peer
 *   - 1 if preemption supported by the peer
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetPeerSupported(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Get the current active/inactive status of preemption for the PEER connected
 * to the indicated port. This will use the information collected via LLDP from
 * the peer.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 *
 * @return
 *   - 0 if preemption is not active on the the peer
 *   - 1 if preemption is active on the peer
 *   - #SES_ERROR if port parameter invalid
 */
int32_t SES_MX_PREEMPT_GetPeerActive(sesID_t sesId, SES_mac_t mac);

/**
 * @brief Process the most recent set of preemption settings written via this API
 * 
 * @note Call this function after calling any SET preemption API to apply
 * preemption settings on SES
 *
 * @param [in] sesId: ID of target SES device
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 *
 */
int32_t SES_MX_PREEMPT_ProcessSettings(sesID_t sesId);

/**
 * @brief Get the preemption state for the requested port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [out] state_p: Pointer to hold preemption state
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_MX_PREEMPT_GetPreemptionState(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_state_t *state_p);

/**
 * @brief Get the preemption configuration for the requested port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [out] config_p: Pointer to hold preemption configuration
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_MX_PREEMPT_GetPreemptionConfig(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p);

/**
 * @brief Set the preemption configuration for the requested port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [out] config_p: Pointer to hold preemption configuration
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_MX_PREEMPT_SetPreemptionConfig(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_frame_preemption_config_t *config_p);

/**
* @brief Synchronize AECTLV data with LLDP database and preemption.
*
*
* @param [in] sesId:     ID of target SES device
* @param [in] rxData_p:  Push AECTLV rx data for all the ports.
* @param [out] txData_p: Pull AECTLV tx data for all the ports.
*
* @return
*   - #SES_OK for success
*   - #SES_ERROR for failure
*/
int32_t SES_MX_PREEMPT_SyncAECTLV(sesID_t sesId, char *rxData_p, char *txData_p);

/**
 * @brief Get preemption statistics for the requested port
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] mac: Specifies which mac
 * @param [out] stats_p: Pointer to hold preemption statistics
 *
 * @return
 *   - #SES_OK for success
 *   - #SES_ERROR for failure
 */
int32_t SES_MX_PREEMPT_CollectStats(sesID_t sesId,
                                    SES_mac_t mac,
                                    SES_preemptionStats_t* stats_p);


/**
* @brief Clear preemption statistics for the requested port
*
* @param [in] sesId: ID of target SES device
* @param [in] mac: Specifies which mac
*
* @return
*   - #SES_OK for success
*   - #SES_ERROR for failure
*/
int32_t SES_MX_PREEMPT_ClearStats(sesID_t sesId,
                                  SES_mac_t mac);

// End Functions **************************************************************

#endif /* __SES_PREEMPTION_H__ */
