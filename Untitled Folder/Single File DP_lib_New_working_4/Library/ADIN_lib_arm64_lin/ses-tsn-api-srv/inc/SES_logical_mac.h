/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_LOGICAL_MAC_H_
#define SES_LOGICAL_MAC_H_

#include <stdint.h>
#include <stdbool.h>
#include "SES_switch.h"
#include "SES_frame_api.h"
#include "SES_interface_management.h"

#define MAC_ADDR_BYTES    (6)

/** @brief This data structure is used to configure SES logical MAC */
typedef struct {
  uint8_t logicalMac[MAC_ADDR_BYTES];
  /**< Source MAC address for logical MAC */
  uint8_t portMap;
  /**< Grouping of physical switch ports,
   * bit 0 indicates port 0
   */
  int8_t deviceLinkPort;/**< Device interface port(tailtag added) */
  SES_rxCallback_tp rxLogicalMacCallback;
  /**< Callback function for frames with logical MAC
   * destination address.
   * Note: This parameter is optional
   */
} SES_logicalMacConfig_t; /**< Logical MAC configuration*/

/** @brief This data structure is provide SES logical MAC interface returns */
typedef struct {
  int8_t entryIndex;
  /**< Logical MAC instance index */
  int8_t txPrpXformIndex;
  /**< Logical MAC transform entry index for tagging*/
  int8_t sgaIndex;
  /**< Logical MAC sequence generator entry index*/
} SES_logicalMacReturns_t;/**< Logical MAC returns(optional)*/

// Functions ******************************************************************

/**
* @brief Add logical MAC configuration
*
* @details Logical MAC function partitions physical switch ports into logical
* groupings. The port in the grouping that is attached to a processor
* for transmitting and receiving frames is designated the device link.
* The other ports in the logical grouping are network ports.
* Frames sent to the device link from network ports will have port
* identifier in frame tail tag.
*
* @param [in]  logicalMacConfig_p    -- Logical MAC configuration structure
* @param [out] logicalMacReturns_p   -- Optional argument which returns structure for 
*                                       logical mac entry indices
*
* @return
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*   - #SES_ERROR         failure
*/
int32_t SES_AddLogicalMac(SES_logicalMacConfig_t *logicalMacConfig_p,
                          SES_logicalMacReturns_t *logicalMacReturns_p);

/**
* @brief Delete logical MAC configuration
*
* @details This function will disable existing logical mac configuration
*
* @param [in] entryIndex        -- Logical MAC instance index to be deleted
*
* @param [in] entryMacAddress_p -- Source MAC address corresponding to
*                                  logical MAC entry
*
* @return
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*   - #SES_ERROR         failure
*/
int32_t SES_DeleteLogicalMac(int8_t entryIndex,
                             uint8_t *entryMacAddress_p);

/**
* @brief Configure logical MAC frame
*
* @details Use this function to enable the automatic source MAC address
* replacement for frames transmitted out a network port
*
* @param [in] tempAddr_p    -- Source MAC address in frame to be replaced
*
* @param [in] mac           -- MAC to which the frame needs to be egressed
*
* @param [in] useDeviceMac  -- 1 :frames will send out with logical mac address
*                              0 : frames will send out with port mac address
*
* @return                   Status
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*   - #SES_ERROR         failure
*/
int32_t SES_ConfigureLogicalMacFrame(uint8_t *tempAddr_p,
                                     SES_mac_t mac,
                                     uint8_t useDeviceMac);

/**
* @brief Apply forwarding map on a port
*
* @details Use this function when partitioning the switch's physical ports
* without enabling tail tagging in the frames sent to the device link port
*
* @param [in] mac        -- MAC to which the frame needs to be egressed
*
* @param [in] portMap    -- grouping of physical switch ports,
*                           bit 0 indicates port 0
*
* @return                   Status
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*/
int32_t SES_ApplyForwardMask(SES_mac_t mac, uint8_t portMap);

/**
* @brief Add logical MAC configuration
*
* @details Logical MAC function partitions physical switch ports into logical
* groupings. The port in the grouping that is attached to a processor
* for transmitting and receiving frames is designated the device link.
* The other ports in the logical grouping are network ports.
* Frames sent to the device link from network ports will have port
* identifier in frame tail tag.
*
* @param [in] sesId                  -- ID of target SES device
* @param [in] logicalMacConfig_p     -- Logical MAC configuration structure
* @param [out] logicalMacReturns_p   -- Logical MAC returns structure
*
* @return
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*   - #SES_ERROR         failure
*/
int32_t SES_MX_AddLogicalMac(sesID_t sesId,
                             SES_logicalMacConfig_t *logicalMacConfig_p,
                             SES_logicalMacReturns_t *logicalMacReturns_p);

/**
* @brief Delete logical MAC configuration
*
* @details This function will disable existing logical mac configuration
*
* @param [in] sesId             -- ID of target SES device
*
* @param [in] entryIndex        -- Logical MAC instance index to be deleted
*
* @param [in] entryMacAddress_p -- Source MAC address corresponding to
*                                  logical MAC entry
*
* @return
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*   - #SES_ERROR         failure
*/
int32_t SES_MX_DeleteLogicalMac(sesID_t sesId,
                                int8_t entryIndex,
                                uint8_t *entryMacAddress_p);

/**
* @brief Configure logical MAC frame
*
* @details Use this function to enable the automatic source MAC address
* replacement for frames transmitted out a network port
*
* @param [in] sesId         -- ID of target SES device
*
* @param [in] tempAddr_p    -- Source MAC address in frame to be replaced
*
* @param [in] mac           -- MAC to which the frame needs to be egressed
*
* @param [in] useDeviceMac  -- 1 :frames will send out with logical mac address
*                              0 : frames will send out with port mac address
*
* @return                   Status
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*   - #SES_ERROR         failure
*/
int32_t SES_MX_ConfigureLogicalMacFrame(sesID_t sesId,
                                        uint8_t *tempAddr_p,
                                        SES_mac_t mac,
                                        uint8_t useDeviceMac);

/**
* @brief Apply forwarding map on a port
*
* @details Use this function when partitioning the switch's physical ports
* without enabling tail tagging in the frames sent to the device link port
*
* @param [in] sesId      -- ID of target SES device
*
* @param [in] mac        -- MAC to which the frame needs to be egressed
*
* @param [in] portMap    -- grouping of physical switch ports,
*                           bit 0 indicates port 0
*
* @return                   Status
*   - #SES_OK            success
*   - #SES_PARAM_ERROR   invalid parameter passed in
*/
int32_t SES_MX_ApplyForwardMask(sesID_t sesId,
                                SES_mac_t mac,
                                uint8_t portMap);

// End Functions *************************************************************

#endif /* SES_LOGICAL_MAC_H_ */
