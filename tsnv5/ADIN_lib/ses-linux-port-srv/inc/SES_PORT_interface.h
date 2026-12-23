/*
* Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc.
* and its licensors.
*/

// Includes *******************************************************************

#ifndef _SES_PORT_INTERFACE_H_
#define _SES_PORT_INTERFACE_H_

// Includes *******************************************************************

#include "SES_port_api.h"

// End Includes ***************************************************************

#define SES_PORT_PROTECTION_TIMEOUT ((uint32_t) 0xFFFFFFFF)

typedef struct {
  int drvHdlIdx;
} SES_PORT_threadData_t;

typedef struct {
  union{
    uint32_t deviceIndex;        // Base Index of the Device
    uint32_t baseLocationId;     // Base location of the SPI module
  };
  int chipSelect;              // Not used with configuration mode 0
  SES_PORT_SPI_mode_t spiMode; // Type of SPI (Quad, Double or Single)
} SES_PORT_ft4222InitParams_t;

typedef struct {
  const char* spiDevice;
  const char* gpioPin;
  uint32_t speed;
  SES_PORT_SPI_mode_t spiMode; // Type of SPI (Quad, Double or Single)
} SES_PORT_SpidevInitParams_t;

SES_PORT_init_t SES_PORT_ETH_Init;
SES_PORT_release_t SES_PORT_ETH_Release;
SES_PORT_sendMessage_t SES_PORT_ETH_SendMessage;
SES_PORT_updateFilter_t SES_PORT_ETH_UpdateFilter;
SES_PORT_getInterfaceInfo_t SES_PORT_ETH_GetInterfaceInfo;

// Forward declarations for SPI driver functions
SES_PORT_init_t SES_PORT_SPI_Init;
SES_PORT_release_t SES_PORT_SPI_Release;
SES_PORT_sendMessage_t SES_PORT_SPI_SendMessage;
SES_PORT_getInterfaceInfo_t SES_PORT_SPI_GetInterfaceInfo;
SES_PORT_handleError_t SES_PORT_SPI_HandleError;
// End Functions **************************************************************

#endif /* _SES_PORT_INTERFACE_H_ */
