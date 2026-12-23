/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_LOGICAL_MAC_H
#define CC_LOGICAL_MAC_H

#include <stdint.h>
#include <stdbool.h>
#include "ccSwitch.h"
#include "ccFrameApi.h"
#include "ccInterfaceManagement.h"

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
  CC_rxCallback_tp rxLogicalMacCallback;
  /**< Callback function for frames with logical MAC
   * destination address.
   * Note: This parameter is optional
   */
} CC_logicalMacConfig_t; /**< Logical MAC configuration*/

/** @brief This data structure is provide SES logical MAC interface returns */
typedef struct {
  int8_t entryIndex;
  /**< Logical MAC instance index */
  int8_t txPrpXformIndex;
  /**< Logical MAC transform entry index for tagging*/
  int8_t sgaIndex;
  /**< Logical MAC sequence generator entry index*/
} CC_logicalMacReturns_t;/**< Logical MAC returns(optional)*/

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
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*   - #CC_ERROR         failure
*/
int32_t CCAddLogicalMac(CC_logicalMacConfig_t *logicalMacConfig_p,
                          CC_logicalMacReturns_t *logicalMacReturns_p);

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
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*   - #CC_ERROR         failure
*/
int32_t CCDeleteLogicalMac(int8_t entryIndex,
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
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*   - #CC_ERROR         failure
*/
int32_t CCConfigureLogicalMacFrame(uint8_t *tempAddr_p,
                                     CC_mac_t mac,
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
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*/
int32_t CCApplyForwardMask(CC_mac_t mac, uint8_t portMap);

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
* @param [in] ccId                  -- ID of target SES device
* @param [in] logicalMacConfig_p     -- Logical MAC configuration structure
* @param [out] logicalMacReturns_p   -- Logical MAC returns structure
*
* @return
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*   - #CC_ERROR         failure
*/
int32_t CCMxAddLogicalMac(ccID_t ccId,
                             CC_logicalMacConfig_t *logicalMacConfig_p,
                             CC_logicalMacReturns_t *logicalMacReturns_p);

/**
* @brief Delete logical MAC configuration
*
* @details This function will disable existing logical mac configuration
*
* @param [in] ccId             -- ID of target SES device
*
* @param [in] entryIndex        -- Logical MAC instance index to be deleted
*
* @param [in] entryMacAddress_p -- Source MAC address corresponding to
*                                  logical MAC entry
*
* @return
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*   - #CC_ERROR         failure
*/
int32_t CCMxDeleteLogicalMac(ccID_t ccId,
                                int8_t entryIndex,
                                uint8_t *entryMacAddress_p);

/**
* @brief Configure logical MAC frame
*
* @details Use this function to enable the automatic source MAC address
* replacement for frames transmitted out a network port
*
* @param [in] ccId         -- ID of target SES device
*
* @param [in] tempAddr_p    -- Source MAC address in frame to be replaced
*
* @param [in] mac           -- MAC to which the frame needs to be egressed
*
* @param [in] useDeviceMac  -- 1 :frames will send out with logical mac address
*                              0 : frames will send out with port mac address
*
* @return                   Status
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*   - #CC_ERROR         failure
*/
int32_t CCMxConfigureLogicalMacFrame(ccID_t ccId,
                                        uint8_t *tempAddr_p,
                                        CC_mac_t mac,
                                        uint8_t useDeviceMac);

/**
* @brief Apply forwarding map on a port
*
* @details Use this function when partitioning the switch's physical ports
* without enabling tail tagging in the frames sent to the device link port
*
* @param [in] ccId      -- ID of target SES device
*
* @param [in] mac        -- MAC to which the frame needs to be egressed
*
* @param [in] portMap    -- grouping of physical switch ports,
*                           bit 0 indicates port 0
*
* @return                   Status
*   - #CC_OK            success
*   - #CC_PARAM_ERROR   invalid parameter passed in
*/
int32_t CCMxApplyForwardMask(ccID_t ccId,
                                CC_mac_t mac,
                                uint8_t portMap);

// End Functions *************************************************************

#endif /* CC_LOGICAL_MAC_H_ */
