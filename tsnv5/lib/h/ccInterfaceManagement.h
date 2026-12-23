/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 */

#ifndef _CC_INTERFACE_MANAGEMENT_H
#define _CC_INTERFACE_MANAGEMENT_H

// Includes *******************************************************************

#include <stdint.h>
#include <stdbool.h>

#include "ccPortApi.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define CC_MAX_HW_INTERFACES                      ((int32_t)  10)
#define CC_MAX_DEVICES                            ((int32_t)  10)

#define DEFAULT_CC_DEVICE_ID                      ((int8_t)  0)
#define INVALID_CC_DEVICE_ID                      ((int8_t) -1)

// ----------------------------------------------------------------------------

typedef int8_t ccID_t;

typedef struct {
  CCPortInit_t *init_p;                       // Pointer to initialize interface function
  CCPortRelease_t *release_p;                 // Pointer to release interface function
  CCPortSendMessage_t *sendMessage_p;         // Pointer to send message function
  CCPortUpdateFilter_t *updateFilter_p;       // Pointer to update MAC/ethertype filter function
} CC_driverFunctions_t;

typedef struct {
  uint8_t used;                          // True -> initialized and active
  CC_PORT_intfType_t intfType;          // Interface type, CC_PORT_ethInterface
                                         // or CC_PORT_spiInterface
  int handle;                            // Index to control structure defined by the HW driver
  CC_driverFunctions_t driverFunctions; // Holds the pointers to the required driver functions
  int attachedDevices;                   // Number of devices attached to the interface
  uint8_t interfaceMac[6];               // Interface MAC address
  ccID_t firstSesId;                    // True -> is the first SES in the chain
} CC_interface_t;

typedef struct {
  uint32_t intfIndex;             // Identify the hardware interface
  bool isFirst;                   // True -> is the first device attached to the interface
                                  // False -> is not directly attached to the interface,
                                  //          may requires frame header insertion
  uint8_t used;                   // True -> initialized and active
  uint8_t deviceMac[6];           // Destination SES MAC address
  int32_t remoteInterfaceHandle;  // Remote interface handle
} CC_device_t;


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
* @return CC_OK                                On success
*         CC_ERROR                             On failure
*         CC_PARAM_ERROR                       Invalid argument
*         CC_INTERFACE_INITIALIZATION_FAILED   Interface init failed
*         CC_NO_INTERFACE_ENTRIES_AVAILABLE    Out of interface entries
*
*/
int32_t CCAddHwInterface(void *param_p,
                           CC_driverFunctions_t *driverFunctions_p,
                           uint32_t *interfaceId_p);

/**
* @brief  Remove a hardware interface
*
* @param[in]  interfaceId:  ID of HW Interface
*
* @return CC_OK                                On success
*         CC_ERROR                             On failure
*         CC_PARAM_ERROR                       Invalid argument
*         CC_CANNOT_REMOVE_ASSIGNED_INTERFACE  If the interface is in use
*
*/
int32_t CCRemoveHwInterface(uint32_t interfaceId);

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
* @return CC_OK                                On success
*         CC_ERROR                             On failure
*         CC_PARAM_ERROR                       Invalid argument
*         CC_INVALID_INTERFACE                 Invalid HW interface
*         CC_NO_DEVICE_ENTRY_AVAILABLE         Out of device entries
*         CC_ALREADY_INITIALIZED               Device already added
*
*/
int32_t CCAddDeviceAux(bool basicInit,
	uint32_t ifIndex,
	uint8_t *macAddress_p,
	ccID_t *deviceId_p);

/**
* @brief  Add an SES device and perform basic initialization
*
* @note  During initialization the SES firmware will be automatically updated to
* version associated with this driver. The automatic update feature can
* be disabled using the DISABLE_AUTOMATIC_FW_UPDATE macro.
* See ccFirmwareUpdate.h
*
* @param[in]   ifIndex:        HW Interface to be used
* @param[in]   macAddress_p:   Pointer to MAC address
* @param[out]  deviceId_p:     Pointer to device ID
*
* @return CC_OK                                On success
*         CC_ERROR                             On failure
*         CC_PARAM_ERROR                       Invalid argument
*         CC_INVALID_INTERFACE                 Invalid HW interface
*         CC_NO_DEVICE_ENTRY_AVAILABLE         Out of device entries
*         CC_ALREADY_INITIALIZED               Device already added
*
*/
int32_t CCAddDevice(uint32_t ifIndex,
                      uint8_t *macAddress_p,
                      ccID_t *deviceId_p);

/**
* @brief  Remove a SES device
*
* @param[in]  ccId:  ID of target SES device
*
* @return CC_OK                                On success
*         CC_DEVICE_NOT_INITIALIZED            If the device was not initialized
*
*/
int32_t CCRemoveDevice(ccID_t ccId);

// End Functions **************************************************************

#endif /* _CC_INTERFACE_MANAGEMENT_H_ */
