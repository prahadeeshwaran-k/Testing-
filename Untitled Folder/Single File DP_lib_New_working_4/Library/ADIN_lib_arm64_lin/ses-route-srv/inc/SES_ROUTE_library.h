/*
* Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc.
* and its licensors.
*/

#ifndef _SES_ROUTE_LIBRARY_H_
#define _SES_ROUTE_LIBRARY_H_

// Includes *******************************************************************

#include "SMP_stack_api.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */

#define SES_ROUTE_OK                                  ((int32_t)  0)
#define SES_ROUTE_ERROR                               ((int32_t) -1)
#define SES_ROUTE_PARAM_ERROR                         ((int32_t) -2)

#define SES_ROUTE_PROTECTION_TIMEOUT                  ((uint32_t) 0xFFFFFFFF)

#define SES_ROUTE_SIZE_OF_MAC_ADDR                    ((int32_t)  6)

// ----------------------------------------------------------------------------
typedef struct {
  uint8_t destMac[6];
  uint8_t srcMac[6];
  uint16_t ethertype;
} SES_ROUTE_ethernetHeader_t;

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
* @return SES_ROUTE_OK            On success
*         SES_ROUTE_ERROR         On failure
*
*/
int32_t SES_ROUTE_Init(void);

/**
* @brief  Send a message
*
* @param[in]   sesId:             ID of target SES device
* @param[in]   msgHdrVersion:     Message header version to use
* @param[in]   messageElements_p: Pointer to chain of message elements to be sent
*
* @return SES_OK                        On success
*         SES_ERROR                     On failure
*         SES_PARAM_ERROR               Invalid argument
*         SES_DEVICE_NOT_INITIALIZED    If device is not initialized
*
*/
int32_t SES_ROUTE_SendMessage(sesID_t sesId,
                              SMP_msgHdrVersion_t msgHdrVersion,
                              SES_messageElement_t *messageElements_p);

/**
* @brief  Send a frame over the interface
*
* @param[in]   interfaceId:       HW Interface to be used
* @param[in]   size:              Message size
* @param[in]   data_p:            Pointer to the data to be sent
*
* @return SES_OK                        On success
*         SES_ERROR                     On failure
*         SES_PARAM_ERROR               Invalid argument
*         SES_DEVICE_NOT_INITIALIZED    If device is not initialized
*
*/
int32_t SES_ROUTE_SendFrame(int interfaceId, int size, void* data_p);

/**
* @brief  Set the interface MAC address
*
* @note   Used on the server side to set the interface MAC
*
* @param[in]   interfaceId:       HW Interface to be used
* @param[in]   mac_p:             Interface MAC address
*
* @return SES_OK                        On success
*         SES_ERROR                     On failure
*         SES_PARAM_ERROR               Invalid argument
*         SES_DEVICE_NOT_INITIALIZED    If device is not initialized
*
*/
int32_t SES_ROUTE_SetInterfaceMac(int interfaceId, uint8_t *mac_p);

/**
* @brief  Update frame filter with the desired MAC or desired ethertype
*
* @param[in]   interfaceId:             HW Interface to be used
* @param[in]   mac_p:                   Desired MAC address
* @param[in]   ethertype:               Desired ethertype
* @param[in]   filterOperation          If the MAC that mac_p points to or ethertype
*                                       should be added to the filter or
*                                       removed from the filter
*
* @return SES_ROUTE_OK            On success
*         SES_ROUTE_ERROR         On failure
*         SES_ROUTE_PARAM_ERROR   Invalid argument
*
*/
int32_t SES_ROUTE_UpdateFilter(
  int32_t interfaceId,
  uint8_t *mac_p,
  uint16_t ethertype,
  SES_PORT_filterOperation_t filterOperation);

/**
 * @brief    Report an interface error to be processed
 *
 * @param[in]  sesId:      ID of target SES device
 * @param[in]  error:      Interface error
 *
 * @return SES_ROUTE_OK            On success
 *         SES_ROUTE_ERROR         On failure
 *         SES_DEVICE_NOT_INITIALIZED   Unreocognized device ID
 */
int32_t SES_ROUTE_HandleError(sesID_t sesId,
                              SES_PORT_interfaceError_t error);

/**
* @brief  Get the remote interface index for an SES
*
* @param[in]   sesId:             ID of target SES device
*
* @return Interface Index         On success
*
*/
int32_t SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesID_t sesId);

/**
* @brief  Get the interface type for an interface
*
* @param[in]   interfaceId:      HW Interface to be used
* @param[out]  intfType_p:       Pointer to the interface type
*
* @return SES_ROUTE_OK            On success
*         SES_ROUTE_PARAM_ERROR   Interface is not initialized or out of range,
*                                 Invalid interface type pointer
*
*/
int32_t SES_ROUTE_GetInterfaceType(int interfaceId, SES_PORT_intfType_t *intfType_p);

/**
* @brief  Get the HW interface handle for an SES
*
* @param[in]   sesId:                  ID of target SES device
*
* @return Interface Index              On success
*         SES_DEVICE_NOT_INITIALIZED   If device is not initialized
*
*/
int32_t SES_ROUTE_GetInterfaceFromSesId(sesID_t sesId);

/**
* @brief  Find the SES with the specified MAC address
*
* @param[in]   mac_p:             Device MAC address
* @param[out]  sesId:             ID of the SES device
*
* @return SES_ROUTE_OK            On success
*         SES_ROUTE_ERROR         If the MAC address was not found
*
*/
int32_t SES_ROUTE_ReverseMacLookup(uint8_t* devMac_p, sesID_t* sesId_p);

/**
* @brief  Set device MAC address.
*
* @note   Used on the server side to reply with the source MAC
*
* @param[in]   sesId:             ID of target SES device
* @param[in]   mac_p:             Device MAC address
*
* @return SES_ROUTE_OK            On success
*         SES_ROUTE_ERROR         On failure
*         SES_ROUTE_PARAM_ERROR   Invalid argument
*
*/
int32_t SES_ROUTE_SetDeviceMac(sesID_t sesId, uint8_t* macAddress_p);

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
* @return SES_ROUTE_OK            On success
*         SES_ROUTE_ERROR         On failure
*         SES_ROUTE_PARAM_ERROR   Invalid argument
*
*/
int32_t SES_ROUTE_UpdateFilterAllInterfaces(
  uint8_t *mac_p,
  uint16_t ethertype,
  SES_PORT_filterOperation_t filterOperation);

/**
* @brief  Get the interface MAC address
*
* @param[in]   interfaceId:   HW Interface to be used
*
* @return   Pointer to the interface MAC address
*
*/
uint8_t *SES_ROUTE_GetInterfaceMac(int interfaceId);

/**
* @brief  Get the device MAC address
*
* @param[in]   sesId:   ID of target SES device
*
* @return   Pointer to the device MAC address
*
*/
uint8_t *SES_ROUTE_GetDeviceMac(sesID_t sesId);

/**
* @brief  Get the interface handle for the given interface ID
*
* @param[in]   interfaceId:    ID of the hardware interface
*
* @return   Interface handle for the given interface
*           SES_ROUTE_PARAM_ERROR   Invalid interface ID
*           SES_ROUTE_PARAM_ERROR   Interface not used
*
*/
int32_t SES_ROUTE_GetInterfaceHandle(int interfaceId);

// End Functions **************************************************************

#endif /* _SES_ROUTE_LIBRARY_H_ */
