/*
* Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc.
* and its licensors.
*/

/* Exclusionary ifdef */
#ifndef _SES_IGMP_H_
#define _SES_IGMP_H_

// Includes *******************************************************************
#include <stdint.h>
#include "SES_interface_management.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/** @brief This type is used to indicate IGMP snooping status */
typedef struct {
  bool enable;                  /**< enabled is true, disabled is false */
  uint32_t groupMemberTimeout;  /**< timeout value of group member */
  uint32_t routerTimeout;       /**< timeout value of router */
} SES_igmpStatus_t;

// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************

// End Global Variables *******************************************************

// Functions ******************************************************************

/**
 * @brief  Enable IGMP snooping. The group timeout value defaults to 260 seconds.
 *         The router timeout value defaults to 260 seconds.
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_IgmpEnable(void);

/**
 * @brief  Disable IGMP snooping
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_IgmpDisable(void);

/**
 * @brief  Set group timeout value
 * 
 * @param [in]  seconds: Number of seconds for the group timeout value.
 *                       Range of values are 30 - 600 seconds.
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_IgmpSetGroupTimeout(uint32_t seconds);

/**
 * @brief  Set router timeout value
 * 
 * @param [in]  seconds: Number of seconds for the router timeout value.
 *                       Range of values are 1 - 300 seconds.
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_IgmpSetRouterTimeout(uint32_t seconds);

/**
 * @brief  Get IGMP snooping status. Acquires the enable value,
 *         group timeout value and router timeout value.
 * 
 * @param [out]  status_p: Pointer to IGMP snooping status values
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_IgmpGetStatus(SES_igmpStatus_t *status_p);

/**
 * @brief  Enable IGMP snooping. The group timeout value defaults to 260 seconds.
 *         The router timeout value defaults to 260 seconds.
 * 
 * @param [in] sesId: ID of target SES device
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_MX_IgmpEnable(sesID_t sesId);

/**
 * @brief  Disable IGMP snooping
 * 
 * @param [in] sesId: ID of target SES device
 *
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_MX_IgmpDisable(sesID_t sesId);

/**
 * @brief  Set group timeout value
 * 
 * @param [in] sesId: ID of target SES device
 * 
 * @param [in] seconds: Number of seconds for the group timeout value.
 *                       Range of values are 30 - 600 seconds.
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_MX_IgmpSetGroupTimeout(sesID_t sesId, uint32_t seconds);

/**
 * @brief  Set router timeout value
 * 
 * @param [in] sesId: ID of target SES device
 * 
 * @param [in] seconds: Number of seconds for the router timeout value.
 *                       Range of values are 1 - 300 seconds.
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_MX_IgmpSetRouterTimeout(sesID_t sesId, uint32_t seconds);

/**
 * @brief  Get IGMP snooping status. Acquires the enable value,
 *         group timeout value and router timeout value.
 *
 * @param [in]  sesId: ID of target SES device
 * 
 * @param [out] status_p: Pointer to IGMP snooping status values
 * 
 * @return 
 *   - #SES_OK                   on success
 *   - #SES_ERROR                on error
 *   - #SES_TIMEOUT              on RPC timeout
 *   - #SES_MEMORY_ERROR         on memory fail
 *   - #SES_RPC_NO_REQ_BUFFER    on no memory available
 */
int32_t SES_MX_IgmpGetStatus(sesID_t sesId, SES_igmpStatus_t *status_p);

// End Functions **************************************************************

#endif /* _SES_IGMP_H_ */