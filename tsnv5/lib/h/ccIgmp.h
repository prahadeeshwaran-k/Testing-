/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

/* Exclusionary ifdef */
#ifndef _SES_IGMP_H_
#define _SES_IGMP_H_

// Includes *******************************************************************
#include <stdint.h>
#include "ccInterfaceManagement.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/** @brief This type is used to indicate IGMP snooping status */
typedef struct {
  bool enable;                  /**< enabled is true, disabled is false */
  uint32_t groupMemberTimeout;  /**< timeout value of group member */
  uint32_t routerTimeout;       /**< timeout value of router */
} CC_igmpStatus_t;

// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************

// End Global Variables *******************************************************

// Functions ******************************************************************

/**
 * @brief  Enable IGMP snooping. The group timeout value defaults to 260 seconds.
 *         The router timeout value defaults to 260 seconds.
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCIgmpEnable(void);

/**
 * @brief  Disable IGMP snooping
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCIgmpDisable(void);

/**
 * @brief  Set group timeout value
 * 
 * @param [in]  seconds: Number of seconds for the group timeout value.
 *                       Range of values are 30 - 600 seconds.
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCIgmpSetGroupTimeout(uint32_t seconds);

/**
 * @brief  Set router timeout value
 * 
 * @param [in]  seconds: Number of seconds for the router timeout value.
 *                       Range of values are 1 - 300 seconds.
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCIgmpSetRouterTimeout(uint32_t seconds);

/**
 * @brief  Get IGMP snooping status. Acquires the enable value,
 *         group timeout value and router timeout value.
 * 
 * @param [out]  status_p: Pointer to IGMP snooping status values
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCIgmpGetStatus(CC_igmpStatus_t *status_p);

/**
 * @brief  Enable IGMP snooping. The group timeout value defaults to 260 seconds.
 *         The router timeout value defaults to 260 seconds.
 * 
 * @param [in] ccId: ID of target SES device
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCMxIgmpEnable(ccID_t ccId);

/**
 * @brief  Disable IGMP snooping
 * 
 * @param [in] ccId: ID of target SES device
 *
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCMxIgmpDisable(ccID_t ccId);

/**
 * @brief  Set group timeout value
 * 
 * @param [in] ccId: ID of target SES device
 * 
 * @param [in] seconds: Number of seconds for the group timeout value.
 *                       Range of values are 30 - 600 seconds.
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCMxIgmpSetGroupTimeout(ccID_t ccId, uint32_t seconds);

/**
 * @brief  Set router timeout value
 * 
 * @param [in] ccId: ID of target SES device
 * 
 * @param [in] seconds: Number of seconds for the router timeout value.
 *                       Range of values are 1 - 300 seconds.
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCMxIgmpSetRouterTimeout(ccID_t ccId, uint32_t seconds);

/**
 * @brief  Get IGMP snooping status. Acquires the enable value,
 *         group timeout value and router timeout value.
 *
 * @param [in]  ccId: ID of target SES device
 * 
 * @param [out] status_p: Pointer to IGMP snooping status values
 * 
 * @return 
 *   - #CCOK                   on success
 *   - #CCERROR                on error
 *   - #CCTIMEOUT              on RPC timeout
 *   - #CCMEMORYERROR         on memory fail
 *   - #CCRPCNOREQBUFFER    on no memory available
 */
int32_t CCMxIgmpGetStatus(ccID_t ccId, CC_igmpStatus_t *status_p);

// End Functions **************************************************************

#endif /* _SES_IGMP_H_ */