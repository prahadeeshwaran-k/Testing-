/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

#ifndef _CC_ROUTE_LIBRARY_H
#define _CC_ROUTE_LIBRARY_H

// Includes *******************************************************************

#include "../h_stock/ccSmpStackApi.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */

#define CC_ROUTE_OK                                  ((int32_t)  0)
#define CC_ROUTE_ERROR                               ((int32_t) -1)
#define CC_ROUTE_PARAM_ERROR                         ((int32_t) -2)

#define CC_ROUTE_PROTECTION_TIMEOUT                  ((int32_t) -1)

#define CC_ROUTE_SIZE_OF_MAC_ADDR                    ((int32_t)  6)

// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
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
* @brief  Initialize routing layer service
*
*
* @return CC_ROUTE_OK            On success
*         CC_ROUTE_ERROR         On failure
*
*/
int32_t CCRouteInit(void);

/**
* @brief  Send a message
*
* @param[in]   ccId:             ID of target SES device
* @param[in]   msgHdrVersion:     Message header version to use
* @param[in]   size:              Message size
* @param[in]   data_p:            Pointer to the data to be send
*
* @return CC_OK                        On success
*         CC_ERROR                     On failure
*         CC_PARAM_ERROR               Invalid argument
*         CC_DEVICE_NOT_INITIALIZED    If device is not initialized
*
*/
int32_t CCRouteSendMessage(ccID_t ccId,
                              SMP_msgHdrVersion_t msgHdrVersion,
                              int size,
                              void **data_p);

/**
* @brief  Send a raw frame over the interface
*
* @param[in]   ccId:             ID of target SES device
* @param[in]   size:              Message size
* @param[in]   data_p:            Pointer to the data to be send
*
* @return CC_OK                        On success
*         CC_ERROR                     On failure
*         CC_PARAM_ERROR               Invalid argument
*         CC_DEVICE_NOT_INITIALIZED    If device is not initialized
*
*/
int32_t CCRouteSendRawFrame(ccID_t ccId, int size, void** data_p);

/**
* @brief  Set the interface MAC address
*
* @note   Used on the server side to set the interface MAC
*
* @param[in]   interfacedId:      HW Interface to be used
* @param[in]   mac_p:             Interface MAC address
*
* @return CC_OK                        On success
*         CC_ERROR                     On failure
*         CC_PARAM_ERROR               Invalid argument
*         CC_DEVICE_NOT_INITIALIZED    If device is not initialized
*
*/
int32_t CCRouteSetInterfaceMac(int interfacedId, uint8_t *mac_p);

/**
* @brief  Update frame filter with the desired MAC or desired ethertype
*
* @param[in]   interfacedId:            HW Interface to be used
* @param[in]   mac_p:                   Desired MAC address
* @param[in]   ethertype:               Desired ethertype
* @param[in]   filterOperation          If the MAC that mac_p points to or ethertype
*                                       should be added to the filter or
*                                       removed from the filter
*
* @return CC_ROUTE_OK            On success
*         CC_ROUTE_ERROR         On failure
*         CC_ROUTE_PARAM_ERROR   Invalid argument
*
*/
int32_t CCRouteUpdateFilter(
  int interfacedId,
  uint8_t *mac_p,
  uint16_t ethertype,
  CC_PORT_filterOperation_t filterOperation);

/**
* @brief  Get the remote interface index for an SES
*
* @param[in]   ccId:             ID of target SES device
*
* @return Interface Index         On success
*
*/
int32_t CCRouteGetRemoteInterfaceIdxFromSesId(ccID_t ccId);

/**
* @brief  Get the HW interface handle for an SES
*
* @param[in]   ccId:                  ID of target SES device
*
* @return Interface Index              On success
*         CC_DEVICE_NOT_INITIALIZED   If device is not initialized
*
*/
int32_t CCRouteGetInterfaceFromSesId(ccID_t ccId);

/**
* @brief  Find the SES with the specified MAC address
*
* @param[in]   mac_p:             Device MAC address
* @param[out]  ccId:             ID of the SES device
*
* @return CC_ROUTE_OK            On success
*         CC_ROUTE_ERROR         If the MAC address was not found
*
*/
int32_t CCRouteReverseMacLookup(uint8_t* devMac_p, ccID_t* sesId_p);

/**
* @brief  Set device MAC address.
*
* @note   Used on the server side to reply with the source MAC
*
* @param[in]   ccId:             ID of target SES device
* @param[in]   mac_p:             Device MAC address
*
* @return CC_ROUTE_OK            On success
*         CC_ROUTE_ERROR         On failure
*         CC_ROUTE_PARAM_ERROR   Invalid argument
*
*/
int32_t CCRouteSetDeviceMac(ccID_t ccId, uint8_t* macAddress_p);

/**
* @brief  Update frame filter with the desired MAC or desired ethertype
*         for all installed Ethernet interfaces
*
* @param[in]   mac_p:                   Desired MAC address
* @param[in]   ethertype:               Desired ethertype
* @param[in]   filterOperation          If the MAC that mac_p points to or ethertype
*                                       should be added to the filter or
*                                       removed from the filter
*
* @return CC_ROUTE_OK            On success
*         CC_ROUTE_ERROR         On failure
*         CC_ROUTE_PARAM_ERROR   Invalid argument
*
*/
int32_t CCRouteUpdateFilterAllInterfaces(
  uint8_t *mac_p,
  uint16_t ethertype,
  CC_PORT_filterOperation_t filterOperation);

/**
* @brief  Get the interface MAC address
*
* @param[in]   interfacedId:   HW Interface to be used
*
* @return   Pointer to the interface MAC address
*
*/
uint8_t *CCRouteGetInterfaceMac(int interfacedId);

/**
* @brief  Get the device MAC address
*
* @param[in]   ccId:   ID of target SES device
*
* @return   Pointer to the device MAC address
*
*/
uint8_t *CCRouteGetDeviceMac(ccID_t ccId);

// End Functions **************************************************************

#endif /* _CC_ROUTE_LIBRARY_H_ */
