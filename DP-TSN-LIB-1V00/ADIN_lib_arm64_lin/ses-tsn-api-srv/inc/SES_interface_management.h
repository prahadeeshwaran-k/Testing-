/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

#ifndef _SES_INTERFACE_MANAGEMENT_H_
#define _SES_INTERFACE_MANAGEMENT_H_

// Includes *******************************************************************

#include <stdint.h>
#include <stdbool.h>

#include "SES_port_api.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define SES_MAX_HW_INTERFACES                      ((int32_t)  10)
#define SES_MAX_DEVICES                            ((int32_t)  10)

#define DEFAULT_SES_DEVICE_ID                      ((int8_t)  0)
#define INVALID_SES_DEVICE_ID                      ((int8_t) -1)

#define SES_MAC_ADDR_LENGTH                        (6)

// ----------------------------------------------------------------------------

typedef int8_t sesID_t;

typedef struct {
  SES_PORT_init_t *init_p;                       // Pointer to initialize interface function
  SES_PORT_release_t *release_p;                 // Pointer to release interface function
  SES_PORT_sendMessage_t *sendMessage_p;         // Pointer to send message function
  SES_PORT_updateFilter_t *updateFilter_p;       // Pointer to update MAC/ethertype filter function
  SES_PORT_handleError_t *handleError_p;         // Pointer to handle error function
} SES_driverFunctions_t;

typedef struct {
  uint8_t used;                               // True -> initialized and active
  SES_PORT_intfType_t intfType;               // Interface type, SES_PORT_ethInterface
                                              // or SES_PORT_spiInterface
  int handle;                                 // Index to control structure defined by the HW driver
  SES_driverFunctions_t driverFunctions;      // Holds the pointers to the required driver functions
  int attachedDevices;                        // Number of devices attached to the interface
  uint8_t interfaceMac[SES_MAC_ADDR_LENGTH];  // Interface MAC address
  sesID_t firstSesId;                         // True -> is the first SES in the chain
} SES_interface_t;

typedef struct {
  int32_t intfIndex;                       // Identify the hardware interface
  bool isFirst;                            // True -> is the first device attached to the interface
                                           // False -> is not directly attached to the interface,
                                           //          may requires frame header insertion
  uint8_t used;                            // True -> initialized and active
  uint8_t deviceMac[SES_MAC_ADDR_LENGTH];  // Destination SES MAC address
  int32_t remoteInterfaceHandle;           // Remote interface handle
} SES_device_t;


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

// Porting Layer Functions ****************************************************

/**
* @brief  Add a hardware interface
*
* @param[in]   param_p:           Pointer to init parameter
* @param[in]   driverFunctions_p: Pointer to driver functions structure
* @param[out]  interfaceId_p:     Pointer to HW interface ID
*
* @return SES_OK                                On success
*         SES_ERROR                             On failure
*         SES_PARAM_ERROR                       Invalid argument
*         SES_INTERFACE_INITIALIZATION_FAILED   Interface init failed
*         SES_NO_INTERFACE_ENTRIES_AVAILABLE    Out of interface entries
*         SES_WPCAP_DLL_NOT_FOUND               wpcap.dll not found
*
*/
int32_t SES_AddHwInterface(void *param_p,
                           SES_driverFunctions_t *driverFunctions_p,
                           int32_t *interfaceId_p);

/**
* @brief  Remove a hardware interface
*
* @param[in]  interfaceId:  ID of HW Interface
*
* @return SES_OK                                On success
*         SES_ERROR                             On failure
*         SES_PARAM_ERROR                       Invalid argument
*         SES_CANNOT_REMOVE_ASSIGNED_INTERFACE  If the interface is in use
*
*/
int32_t SES_RemoveHwInterface(int32_t interfaceId);

/**
* @brief  Add an SES device and optionally perform basic initialization
*
* @param[in]   basicInit:      false to just add the device
*                              true to add and do basic device initialization
* @param[in]   ifIndex:        HW Interface to be used
* @param[in]   macAddress_p:   Pointer to MAC address
* @param[out]  deviceId_p:     Pointer to device ID
*
* @note Adding the device means updating the internal data structures to allow
*       communication with the device
* @note Basic device initialization means adding the device AND setting up SMP
*       frame forwarding for device daisy-chains, updating the firmware if not
*       present or if out of date, and checking the security version
*
* @return SES_OK                                On success
*         SES_ERROR                             On failure
*         SES_PARAM_ERROR                       Invalid argument
*         SES_INVALID_INTERFACE                 Invalid HW interface
*         SES_NO_DEVICE_ENTRY_AVAILABLE         Out of device entries
*         SES_ALREADY_INITIALIZED               Device already added
*
*/
int32_t SES_AddDeviceAux(bool basicInit,
	int32_t ifIndex,
	uint8_t *macAddress_p,
	sesID_t *deviceId_p);

/**
* @brief  Add an SES device and perform basic initialization
*
* @note  During initialization the SES firmware will be automatically updated to
* version associated with this driver. The automatic update feature can
* be disabled using the DISABLE_AUTOMATIC_FW_UPDATE macro.
* See SES_firmware_update.h
*
* @param[in]   ifIndex:        HW Interface to be used
* @param[in]   macAddress_p:   Pointer to MAC address
* @param[out]  deviceId_p:     Pointer to device ID
*
* @return SES_OK                                On success
*         SES_ERROR                             On failure
*         SES_PARAM_ERROR                       Invalid argument
*         SES_INVALID_INTERFACE                 Invalid HW interface
*         SES_NO_DEVICE_ENTRY_AVAILABLE         Out of device entries
*         SES_ALREADY_INITIALIZED               Device already added
*
*/
int32_t SES_AddDevice(int32_t ifIndex,
                      uint8_t *macAddress_p,
                      sesID_t *deviceId_p);

/**
* @brief  Remove a SES device
*
* @param[in]  sesId:  ID of target SES device
*
* @return SES_OK                                On success
*         SES_DEVICE_NOT_INITIALIZED            If the device was not initialized
*
*/
int32_t SES_RemoveDevice(sesID_t sesId);

// End Functions **************************************************************

#endif /* _SES_INTERFACE_MANAGEMENT_H_ */
