/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

// Includes *******************************************************************

#ifndef _CC_PORT_INTERFACE_H
#define _CC_PORT_INTERFACE_H

// Includes *******************************************************************

#include "ccPortApi.h"

// End Includes ***************************************************************

#define CC_PORT_PROTECTION_TIMEOUT (-1)

typedef struct {
  int drvHdlIdx;
} CC_PORT_threadData_t;

typedef struct {
  union{
    uint32_t deviceIndex;        // Base Index of the Device
    uint32_t baseLocationId;     // Base location of the SPI module
  };
  int chipSelect;              // Not used with configuration mode 0
  CC_PORT_SPI_mode_t spiMode; // Type of SPI (Quad, Double or Single)
} CC_PORT_ft4222InitParams_t;

typedef struct {
  const char* spiDevice;
  const char* gpioPin;
  uint32_t speed;
  CC_PORT_SPI_mode_t spiMode; // Type of SPI (Quad, Double or Single)
} CC_PORT_SpidevInitParams_t;

CCPortInit_t CCPortEthInit;
CCPortRelease_t CCPortEthRelease;
CCPortSendMessage_t CCPortEthSendMessage;
CCPortUpdateFilter_t CCPortEthUpdateFilter;
CCPortGetInterfaceInfo_t CCPortEthGetInterfaceInfo;

// Forward declarations for SPI driver functions
CCPortInit_t CCPortSpiInit;
CCPortRelease_t CCPortSpiRelease;
CCPortSendMessage_t CCPortSpiSendMessage;
CCPortGetInterfaceInfo_t CCPortSpiGetInterfaceInfo;
// End Functions **************************************************************

#endif /* _CC_PORT_INTERFACE_H_ */
