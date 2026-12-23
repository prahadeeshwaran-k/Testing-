/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

// Includes *******************************************************************
#include <vxworks.h>
#include <stdio.h>
#include <string.h>

#include "../h/ccPortApi.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"
#include "../h/ccInterfaceManagement.h"

#include "../h_stock/ccDebug.h"
#include "../h/ccFirmwareUpdate.h"
#include "../h_stock/ccFirmwareUpdateInternal.h"
#include "../h_stock/ccFirmwareUpdateExamples.h"
#include "../h/ccFrameApi.h"
#include "../h_stock/ccSmpEthFork.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRouteLibrary.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */

#define CC_ROUTE_MIN_FRAME_SIZE                           (60)

#define CC_ROUTE_ETH_HEADER_SIZE_NO_VLAN                  (20)
#define CC_ROUTE_ETYPE_OFFSET                             (12)
#define CC_ROUTE_SMP_SUBTYPE_OFFSET                       (14)
#define CC_ROUTE_SMP_MSG_RESERVED_BYTES_OFFSET            (16)
#define CC_ROUTE_SMP_MSG_SIZE_OFFSET                      (18)

#define CC_ROUTE_BOOT_MSG_HEADER_SIZE_NO_VLAN             (16)
#define CC_ROUTE_BOOT_SMP_MSG_SIZE_OFFSET                 (14)

// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */

extern uint8_t defaultMac_g[CC_ROUTE_SIZE_OF_MAC_ADDR]; // Default MAC address

// ----------------------------------------------------------------------------
/* Globals go here */

// ----------------------------------------------------------------------------
/* Static globals go here */

static CC_interface_t CC_ROUTE_interfaces_g[CC_MAX_HW_INTERFACES];

static CC_device_t CC_ROUTE_devices_g[CC_MAX_DEVICES];

/* Data structure protection */
static void *dataTablesProtectionSem_gp = NULL;

/* used to provide SPI interfaces with a mock MAC for chained SES use case */
static uint8_t spiForwardingMac_g[CC_ROUTE_SIZE_OF_MAC_ADDR] = {
  0x7A, 0xC6, 0xBB, 0xFF, 0xFD, 0x00
};

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
static uint8_t bootRomMcastMac_g[CC_ROUTE_SIZE_OF_MAC_ADDR] = {
  0x79, 0xC6, 0xBB, 0xFF, 0xFE, 0x00
};
#endif
#endif

// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int32_t GetAvailableInterfacesEntry(void);
static int32_t ReserveDeviceEntry(uint8_t* macAddress_p, ccID_t* deviceId_p);
static int32_t ReturnDeviceEntry(ccID_t* deviceId_p);
static int32_t IsInterfaceAssigned(uint32_t ifIndex);
static int32_t InsertEthHeader(int msgHdrVersion,
                               uint8_t *dstMac,
                               uint8_t *srcMac,
                               uint8_t *txBuff_p,
                               int txBuffSize,
                               uint8_t *smpMsgBuff_p,
                               int smpMsgSize,
                               bool clearMem);
static int32_t InsertSpiHeader(uint8_t *smpBuff_p,
                               int smpBuffSize,
                               uint8_t **txBuff_p,
                               int *txBuffSize_p);
static int32_t CountSpiInterfaces(uint8_t *intfCnt_p);

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
static int32_t GetRemoteSesInterfaces(ccID_t ccId);
static int32_t ConfigureFirstSpiForwarding(uint32_t intfIndex);
static int32_t SetMacCheckFirmwareVersion(uint32_t intfIndex,
                                          uint8_t* macAddress_p,
                                          ccID_t ccId);
#endif
#endif

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

// Add a HW interface
int32_t CCAddHwInterface(void *param_p,
                           CC_driverFunctions_t *driverFunctions_p,
                           uint32_t *interfaceId_p)
{
  int rv = CC_OK;
  int itfidx;
  int intfHandle;

  // Parameter check
  if ((driverFunctions_p == NULL) ||
      (driverFunctions_p->init_p == NULL)) {
    return CC_PARAM_ERROR;
  }

  itfidx = GetAvailableInterfacesEntry();
  if (itfidx < CC_OK) {
    return itfidx;
  }

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  memcpy(&CC_ROUTE_interfaces_g[itfidx].driverFunctions,
         driverFunctions_p,
         sizeof(CC_driverFunctions_t));
  CC_ROUTE_interfaces_g[itfidx].attachedDevices = 0;

  intfHandle = CC_ROUTE_interfaces_g[itfidx].driverFunctions.init_p(
                 param_p,
                 &CC_ROUTE_interfaces_g[itfidx].intfType,
                 CC_ROUTE_interfaces_g[itfidx].interfaceMac);
  if (intfHandle >= 0) {

    //printf("intfHandle.... LINE : %d\n", __LINE__);

    /* Interface is succesfully initialized */
    CC_ROUTE_interfaces_g[itfidx].used = 1;
    CC_ROUTE_interfaces_g[itfidx].handle = intfHandle;
    *interfaceId_p = itfidx;

    if (CC_ROUTE_interfaces_g[itfidx].driverFunctions.sendMessage_p == NULL) {
    	printf("\n\tsendMessage_p is NULL");
      rv = CC_PARAM_ERROR;
    }
    if ((CC_ROUTE_interfaces_g[itfidx].intfType == CC_PORT_ethInterface) &&
        (CC_ROUTE_interfaces_g[itfidx].driverFunctions.updateFilter_p == NULL)) {
    	printf("\n\tupdateFilter_p is NULL, intfType : %d", CC_ROUTE_interfaces_g[itfidx].intfType);
      rv = CC_PARAM_ERROR;
    }
    if (CC_ROUTE_interfaces_g[itfidx].intfType == CC_PORT_spiInterface) {
      /* Give the SPI interface a locally administered MAC to support chained SES
       * devices.  Each SPI interface gets a different value in the last octet.
       */
      memcpy(CC_ROUTE_interfaces_g[itfidx].interfaceMac,
             spiForwardingMac_g,
             CC_ROUTE_SIZE_OF_MAC_ADDR);
      CountSpiInterfaces(&(CC_ROUTE_interfaces_g[itfidx].interfaceMac[CC_ROUTE_SIZE_OF_MAC_ADDR-1]));
	//printf("CountSpiInterfaces .....\n");
    }

  } else {
    /* Interface did not initialize */
    rv = CC_ERROR;
    printf("intfHandlei.... LINE : %d\n", __LINE__);

  }

  if (rv != CC_OK) {
    // Close the driver on the SP side if it was initialized
    if ((intfHandle >= 0) && (driverFunctions_p->release_p != NULL)) {
      CC_ROUTE_interfaces_g[itfidx].driverFunctions.release_p(
        CC_ROUTE_interfaces_g[itfidx].handle);
    }
    //Clear out the interface entry
    memset(&CC_ROUTE_interfaces_g[itfidx], 0, sizeof(CC_interface_t));
	printf("CC_INTERFACE_INITIALIZATION_FAILED .....\n");
    rv = CC_INTERFACE_INITIALIZATION_FAILED;
  }

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

// Remove a HW interface
int32_t CCRemoveHwInterface(uint32_t interfaceId)
{
  int rv;

  //printf("func: %s, LINE: %d\n", __func__, __LINE__);

  if (CC_ROUTE_interfaces_g[interfaceId].driverFunctions.release_p == NULL) {
    return CC_PARAM_ERROR;
  }

  //printf("func: %s, LINE: %d\n", __func__, __LINE__);

  rv = IsInterfaceAssigned(interfaceId);
  if (rv != CC_OK) {
    return CC_CANNOT_REMOVE_ASSIGNED_INTERFACE;
  }

 // printf("func: %s, LINE: %d\n", __func__, __LINE__);

  rv = CC_ROUTE_interfaces_g[interfaceId].driverFunctions.release_p(
    CC_ROUTE_interfaces_g[interfaceId].handle);
  if (rv < CC_OK) {
    return CC_ERROR;
  }

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);
  memset(&CC_ROUTE_interfaces_g[interfaceId], 0, sizeof(CC_interface_t));
  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return CC_OK;
}

// Add an SES device and optionally perform basic initialization
int32_t CCAddDeviceAux(bool basicInit,
                         uint32_t intfIndex,
                         uint8_t* macAddress_p,
                         ccID_t* deviceId_p)
{
  int rv;
  ccID_t ccId;

  // Parameter check
  if ((deviceId_p == NULL) || (macAddress_p == NULL)) {
    return CC_PARAM_ERROR;
  }

  // Protect data structures
  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  // Attempt to find an available device table entry
  rv = ReserveDeviceEntry(macAddress_p, &ccId);
  if (rv < CC_OK) {
    if (rv == CC_ALREADY_INITIALIZED)
      *deviceId_p = ccId;

    CCPortSignalSemaphore(dataTablesProtectionSem_gp);
    return rv;
  }

  // Check that the hardware interface is valid
  if ((intfIndex >= CC_MAX_HW_INTERFACES) ||
      (!CC_ROUTE_interfaces_g[intfIndex].used)) {
    ReturnDeviceEntry(&ccId);
    CCPortSignalSemaphore(dataTablesProtectionSem_gp);
    return CC_INVALID_INTERFACE;
  }

  // Add the device to the devices table and log it in the interfaces table
  CC_ROUTE_devices_g[ccId].intfIndex = intfIndex;
  memcpy(CC_ROUTE_devices_g[ccId].deviceMac,
         macAddress_p,
         CC_ROUTE_SIZE_OF_MAC_ADDR);
  CC_ROUTE_interfaces_g[intfIndex].attachedDevices++;
  CC_ROUTE_devices_g[ccId].isFirst =
    (CC_ROUTE_interfaces_g[intfIndex].attachedDevices == 1);
  if (CC_ROUTE_devices_g[ccId].isFirst) {
    CC_ROUTE_interfaces_g[intfIndex].firstSesId = ccId;
  }

  // Unprotect data structures
  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
  if (basicInit) {
    /* Configure frame forwarding on first SPI device if necessary */
    rv = ConfigureFirstSpiForwarding(intfIndex);
    if (rv < 0) {
      /* Unable to configure first device in chain to forward response frames */
      CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                             CC_ROUTE_PROTECTION_TIMEOUT);
      memset(&CC_ROUTE_devices_g[ccId], 0, sizeof(CC_device_t));
      CC_ROUTE_interfaces_g[intfIndex].attachedDevices--;
      CCPortSignalSemaphore(dataTablesProtectionSem_gp);
      return CC_ERROR;
    }

    /* Set remote device's MAC and check firmware */
    rv = SetMacCheckFirmwareVersion(intfIndex, macAddress_p, ccId);
    if (rv != CC_OK) {
      /* Remote device failed to initalize, clear out the device entry */
      CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                             CC_ROUTE_PROTECTION_TIMEOUT);
      memset(&CC_ROUTE_devices_g[ccId], 0, sizeof(CC_device_t));
      CC_ROUTE_interfaces_g[intfIndex].attachedDevices--;
      CCPortSignalSemaphore(dataTablesProtectionSem_gp);
      return CC_ERROR;
    }

    /* Check for matching security version and SES rollback value */
    rv = CCCheckSecurityVersion();
    /* If above API returns mismatch, it is up to the customer to call
       CCUpdateSecurityVersion to update the security version on the part. See
       the API description for more information and example below.

       Example:
        if (rv == CC_SECURITY_VER_MISMATCH) {
          rv = CCMxUpdateSecurityVersion();
          if (rv != CC_OK) {
            return CC_ERROR;
          }
        }
    */
  }
#endif /* SIMPLE_ADD_DEVICE */
#endif /* SERVER_SIDE */

  // Mark the device table entry as used and copy the device ID to the caller
  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                        CC_ROUTE_PROTECTION_TIMEOUT);
  CC_ROUTE_devices_g[ccId].used = 1;
  *deviceId_p = ccId;
  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return CC_OK;
}

// Add an SES device and perform basic initialization
int32_t CCAddDevice(uint32_t ifIndex,
                      uint8_t *macAddress_p,
                      ccID_t *deviceId_p)
{
  return CCAddDeviceAux(true, ifIndex, macAddress_p, deviceId_p);
}


// Remove an SES device
int32_t CCRemoveDevice(ccID_t ccId)
{
  if ((CC_ROUTE_devices_g[ccId].used)) {
    CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                           CC_ROUTE_PROTECTION_TIMEOUT);
    CC_ROUTE_interfaces_g[CC_ROUTE_devices_g[ccId].intfIndex].attachedDevices--;
    memset(&CC_ROUTE_devices_g[ccId], 0, sizeof(CC_device_t));
    CCPortSignalSemaphore(dataTablesProtectionSem_gp);
  } else {
    return CC_DEVICE_NOT_INITIALIZED;
  }

  return CC_OK;
}

// Receive a message
int32_t CCReceiveMessage(int intfHandle,
                           CC_PORT_intfType_t intfType,
                           int32_t size,
                           void* data_p,
                           int32_t rxPort,
                           int32_t frameType,
                           CC_timeSpec_t* timestamp_p)
{
  int rv, idx, intfIdx;
  ccID_t ccId;
  uint8_t* devMac_p;

  // Lookup the interface index based on the provided handle
  for (idx = 0; idx < CC_MAX_HW_INTERFACES; idx++) {
    if ((CC_ROUTE_interfaces_g[idx].used) &&
        (CC_ROUTE_interfaces_g[idx].handle == intfHandle))
    {
      intfIdx = idx;
      break;
    }
  }

  // Exit early if handle lookup failed
  if (idx >= CC_MAX_HW_INTERFACES) {
    return CC_ERROR;
  }

  if (CC_ROUTE_interfaces_g[intfIdx].intfType == CC_PORT_ethInterface) {
#if !defined(SERVER_SIDE)
    devMac_p = (uint8_t*)data_p + CC_ROUTE_SIZE_OF_MAC_ADDR;
#else
    devMac_p = (uint8_t*)data_p;
#endif
    if (CCRouteReverseMacLookup(devMac_p, &ccId) == CC_ROUTE_ERROR) {
      ccId = INVALID_CC_DEVICE_ID;
    }
  } else {
    ccId = CC_ROUTE_interfaces_g[intfIdx].firstSesId;
  }

  rv = CCSmpForkReceiveMessage(ccId, intfType, size, data_p, rxPort, frameType, timestamp_p);

  return rv;
}

int32_t CCRouteInit(void)
{
  dataTablesProtectionSem_gp = CCPortCreateSemaphore(1, 1);
  if (dataTablesProtectionSem_gp == NULL) {
    return CC_ROUTE_ERROR;
  }

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);
  memset (CC_ROUTE_interfaces_g, 0, sizeof(CC_ROUTE_interfaces_g));
  memset (CC_ROUTE_devices_g, 0, sizeof(CC_ROUTE_devices_g));
  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return CC_ROUTE_OK;
}

int32_t CCRouteReverseMacLookup(uint8_t *devMac_p, ccID_t *sesId_p)
{
#if !defined(SERVER_SIDE)
  int i;

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  for (i = 0; i < CC_MAX_DEVICES; i++) {
    if (CC_ROUTE_devices_g[i].used) {
      if (memcmp(devMac_p,
                 CC_ROUTE_devices_g[i].deviceMac,
                 CC_ROUTE_SIZE_OF_MAC_ADDR) == 0)
      {
        *sesId_p = (ccID_t)i;
        CCPortSignalSemaphore(dataTablesProtectionSem_gp);
        return CC_ROUTE_OK;
      }
    }
  }

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return CC_ROUTE_ERROR;
#else
  if (memcmp(devMac_p,
             CC_ROUTE_interfaces_g[0].interfaceMac,
             CC_ROUTE_SIZE_OF_MAC_ADDR) == 0)
  {
    *sesId_p = 0;
    return CC_ROUTE_OK;
  } else {
    return CC_ROUTE_ERROR;
  }
#endif
}

int32_t CCRouteSetDeviceMac(ccID_t ccId, uint8_t *macAddress_p)
{
  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  memcpy(CC_ROUTE_devices_g[ccId].deviceMac,
         macAddress_p,
         CC_ROUTE_SIZE_OF_MAC_ADDR);

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return CC_OK;
}

int32_t CCRouteSendMessage(ccID_t ccId,
                              SMP_msgHdrVersion_t msgHdrVersion,
                              int size,
                              void **data_p)
{
  int rv;
  int intfId;
  int frameSize = CC_ROUTE_MIN_FRAME_SIZE;
  bool clearBuffer = false;
  uint8_t* tx_frame = NULL;
  uint8_t* ethTxBuff_p = NULL;

  intfId = CCRouteGetInterfaceFromSesId(ccId);
  if (intfId < CC_OK) {
    return intfId;
  }

  if (CC_ROUTE_interfaces_g[intfId].intfType == CC_PORT_ethInterface) {
    if (msgHdrVersion == SMP_msgHdrVersionBoot) {
      frameSize = size + CC_ROUTE_BOOT_MSG_HEADER_SIZE_NO_VLAN;
    }

    if (msgHdrVersion == SMP_msgHdrVersion1) {
      frameSize = size + CC_ROUTE_ETH_HEADER_SIZE_NO_VLAN;
    }

    if (frameSize < CC_ROUTE_MIN_FRAME_SIZE) {
      frameSize = CC_ROUTE_MIN_FRAME_SIZE;
      clearBuffer = true;
    }

    rv = CCPortMalloc((void**)&ethTxBuff_p,
                         frameSize);
    if (rv != CC_OK) {
      return CC_ERROR;
    }
	
    InsertEthHeader(msgHdrVersion,
                    CC_ROUTE_devices_g[ccId].deviceMac,
                    CC_ROUTE_interfaces_g[intfId].interfaceMac,
                    ethTxBuff_p,
                    frameSize,
                    *data_p,
                    size,
                    clearBuffer);

    rv = CC_ROUTE_interfaces_g[intfId].driverFunctions.sendMessage_p(
            CC_ROUTE_interfaces_g[intfId].handle,
            frameSize,
            (void *)ethTxBuff_p);

    if (rv == CC_OK) {
      // Free the provided buffer on Tx success
      CCPortFree(*data_p);
    }

    CCPortFree(ethTxBuff_p);
  } else {
    if (CC_ROUTE_devices_g[ccId].isFirst) {
      rv = InsertSpiHeader(*data_p, size, &tx_frame, &frameSize);
      if (rv == CC_OK) {
        rv = CC_ROUTE_interfaces_g[intfId].driverFunctions.sendMessage_p(
          CC_ROUTE_interfaces_g[intfId].handle,
          frameSize,
          tx_frame);
        // The synchronous SPI callback borrows the frame during the transfer.
        CCPortFree(tx_frame);
        if (rv == CC_OK) {
          // Free the provided buffer on Tx success
          CCPortFree(*data_p);
        }
      }
    } else {
      frameSize = size + CC_ROUTE_ETH_HEADER_SIZE_NO_VLAN;

      if (frameSize < CC_ROUTE_MIN_FRAME_SIZE) {
        frameSize = CC_ROUTE_MIN_FRAME_SIZE;
        clearBuffer = true;
      }

      rv = CCPortMalloc((void**)&ethTxBuff_p,
                           frameSize);
      if (rv != CC_OK) {
        return CC_ERROR;
      }

      InsertEthHeader(
          msgHdrVersion,
          CC_ROUTE_devices_g[ccId].deviceMac,
          CC_ROUTE_interfaces_g[intfId].interfaceMac,
          ethTxBuff_p,
          frameSize,
          *data_p,
          size,
          clearBuffer);

      rv = CCSmpSendMessage(CC_ROUTE_interfaces_g[intfId].firstSesId,
                           msgHdrVersion,
                           SMP_serviceMessaging,
                           SMP_interfaceForwardMessageRequest,
                           (uint16_t)frameSize,
                           SMP_bestEffort,
                           ethTxBuff_p,
                           false);

      CCPortFree(ethTxBuff_p);
    }
  }

  return rv;
}

int32_t CCRouteSendRawFrame(ccID_t ccId, int size, void** data_p)
{
  int rv;
  int intfId;

  intfId = CCRouteGetInterfaceFromSesId(ccId);
  if (intfId < CC_OK) {
    return intfId;
  }

  printf("\n\tCC_ROUTE_SendRawFrame : len-0x%X ", size);
  rv = CC_ROUTE_interfaces_g[intfId].driverFunctions.sendMessage_p(
         CC_ROUTE_interfaces_g[intfId].handle,
         size,
         *data_p);

  return rv;
}

int32_t CCRouteUpdateFilter(
  int interfacedId,
  uint8_t *mac_p,
  uint16_t ethertype,
  CC_PORT_filterOperation_t filterOperation)
{
  int rv = CC_OK;

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  if (CC_ROUTE_interfaces_g[interfacedId].driverFunctions.updateFilter_p != NULL) {
    rv = CC_ROUTE_interfaces_g[interfacedId].driverFunctions.updateFilter_p(
      CC_ROUTE_interfaces_g[interfacedId].handle,
      mac_p,
      ethertype,
      filterOperation);
  }

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

int32_t CCRouteUpdateFilterAllInterfaces(
  uint8_t *mac_p,
  uint16_t ethertype,
  CC_PORT_filterOperation_t filterOperation)
{
  int i;
  int rv;

  for (i = 0; i < CC_MAX_HW_INTERFACES; i++) {
    if ((CC_ROUTE_interfaces_g[i].used) &&
        (CC_ROUTE_interfaces_g[i].intfType == CC_PORT_ethInterface)) {
      rv = CCRouteUpdateFilter(i,
                                  mac_p,
                                  ethertype,
                                  filterOperation);
      if (rv != CC_OK) {
        return CC_ERROR;
      }
    }
  }

  return CC_OK;
}

int32_t CCRouteSetInterfaceMac(int interfacedId, uint8_t *mac_p)
{
  int rv = 0;

  // Parameter check
  if (mac_p == NULL) {
    return CC_PARAM_ERROR;
  }

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  memcpy(CC_ROUTE_interfaces_g[interfacedId].interfaceMac,
         mac_p,
         CC_ROUTE_SIZE_OF_MAC_ADDR);


  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

int32_t CCRouteGetRemoteInterfaceIdxFromSesId(ccID_t ccId)
{
  return CC_ROUTE_devices_g[ccId].remoteInterfaceHandle;
}

int32_t CCRouteGetInterfaceFromSesId(ccID_t ccId)
{
  int32_t rv;

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  if ((CC_ROUTE_devices_g[ccId].used)) {
    rv = CC_ROUTE_devices_g[ccId].intfIndex;
  } else {
    rv = CC_DEVICE_NOT_INITIALIZED;
  }

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

uint8_t *CCRouteGetInterfaceMac(int interfacedId)
{
  return CC_ROUTE_interfaces_g[interfacedId].interfaceMac;
}

uint8_t *CCRouteGetDeviceMac(ccID_t ccId)
{
  return CC_ROUTE_devices_g[ccId].deviceMac;
}

// End Functions **************************************************************

// Static Functions ***********************************************************

static int32_t GetAvailableInterfacesEntry(void)
{
  int i;
  int freeEntry = CC_NO_INTERFACE_ENTRIES_AVAILABLE;

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  for (i = 0; i < CC_MAX_HW_INTERFACES; i++) {
    if (CC_ROUTE_interfaces_g[i].used == 0) {
      CC_ROUTE_interfaces_g[i].used = 1;
      freeEntry = i;
      break;
    }
  }

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return freeEntry;
}

static int32_t ReserveDeviceEntry(uint8_t* macAddress_p, ccID_t* sesId_p)
{
  int i;

  /* check if MAC address is already registerd, set the deviceId to that instead */
  for (i = 0; i < CC_MAX_DEVICES; i++) {
    if (memcmp(CC_ROUTE_devices_g[i].deviceMac, macAddress_p, CC_ROUTE_SIZE_OF_MAC_ADDR) == 0) {
      *sesId_p = (ccID_t)i;
      return CC_ALREADY_INITIALIZED;
    }
    if (CC_ROUTE_devices_g[i].used == 0) {
      CC_ROUTE_devices_g[i].used = 1;
      *sesId_p = (ccID_t)i;
      return CC_OK;
    }
  }

  /* Loop finished and no free entry was found */
  return CC_NO_DEVICE_ENTRY_AVAILABLE;
}

static int32_t ReturnDeviceEntry(ccID_t* sesId_p)
{
  CC_ROUTE_devices_g[*sesId_p].used = 0;

  return CC_OK;
}

static int32_t IsInterfaceAssigned(uint32_t ifIndex)
{
  int i;
  int interfaceAssigned = CC_OK;

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                         CC_ROUTE_PROTECTION_TIMEOUT);

  for (i = 0; i < CC_MAX_DEVICES; i++) {
    if ((CC_ROUTE_devices_g[i].intfIndex == ifIndex) &&
        (CC_ROUTE_devices_g[i].used)) {
      interfaceAssigned = CC_ERROR;
      break;
    }
  }

  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  return interfaceAssigned;
}

static int32_t InsertEthHeader(int msgHdrVersion,
                               uint8_t *dstMac,
                               uint8_t *srcMac,
                               uint8_t *txBuff_p,
                               int txBuffSize,
                               uint8_t *smpMsgBuff_p,
                               int smpMsgSize,
                               bool clearMem)
{
  if (clearMem) {
    memset(txBuff_p, 0, txBuffSize);
  }

  memcpy(txBuff_p, dstMac, SMP_SIZE_OF_MAC_ADDR);
  memcpy(txBuff_p + CC_ROUTE_SIZE_OF_MAC_ADDR,
         srcMac,
         SMP_SIZE_OF_MAC_ADDR);

  if (msgHdrVersion == SMP_msgHdrVersionBoot) {
    *(txBuff_p + CC_ROUTE_ETYPE_OFFSET) =
      ((CC_PORT_BOOT_ETH_TYPE >> 8) & 0x00ff);
    *(txBuff_p + CC_ROUTE_ETYPE_OFFSET + 1) =
      (CC_PORT_BOOT_ETH_TYPE & 0x00ff);

    // Write the SMP message size into the transmit buffer
    *(txBuff_p + CC_ROUTE_BOOT_SMP_MSG_SIZE_OFFSET) =
      (smpMsgSize & 0x00ff);
    *(txBuff_p + CC_ROUTE_BOOT_SMP_MSG_SIZE_OFFSET + 1) =
      ((smpMsgSize >> 8) & 0x00ff);

    // Copy the SMP message into the transmit buffer
    memcpy(txBuff_p + CC_ROUTE_BOOT_MSG_HEADER_SIZE_NO_VLAN,
           smpMsgBuff_p,
           smpMsgSize);
  } else if (msgHdrVersion == SMP_msgHdrVersion1) {
    *(txBuff_p + CC_ROUTE_ETYPE_OFFSET) =
      ((CC_PORT_ADI_ETH_TYPE >> 8) & 0x00ff);
    *(txBuff_p + CC_ROUTE_ETYPE_OFFSET + 1) =
      (CC_PORT_ADI_ETH_TYPE & 0x00ff);

    *(txBuff_p + CC_ROUTE_SMP_SUBTYPE_OFFSET) =
      ((CC_PORT_SMP_ETH_SUBTYPE >> 8) & 0x00ff);
    *(txBuff_p + CC_ROUTE_SMP_SUBTYPE_OFFSET + 1) =
      (CC_PORT_SMP_ETH_SUBTYPE & 0x00ff);

    *(txBuff_p + CC_ROUTE_SMP_MSG_RESERVED_BYTES_OFFSET) = 0;
    *(txBuff_p + CC_ROUTE_SMP_MSG_RESERVED_BYTES_OFFSET + 1) = 0;

    *(txBuff_p + CC_ROUTE_SMP_MSG_SIZE_OFFSET) =
      (smpMsgSize & 0x00ff);
    *(txBuff_p + CC_ROUTE_SMP_MSG_SIZE_OFFSET + 1) =
      ((smpMsgSize >> 8) & 0x00ff);

    // Copy the SMP message into the transmit buffer
    memcpy(txBuff_p + CC_ROUTE_ETH_HEADER_SIZE_NO_VLAN,
           smpMsgBuff_p,
           smpMsgSize);
  } else {
    return CC_ROUTE_PARAM_ERROR;
  }

  return CC_ROUTE_OK;
}

static int32_t InsertSpiHeader(uint8_t *smpBuff_p,
                               int smpBuffSize,
                               uint8_t **txBuff_p,
                               int *txBuffSize_p)
{
  int spiFrmSz;
  int rv;
  int16_t txLength;
  int16_t pad_to_block;
  uint32_t header;
  uint8_t* LocTxBuff_p;

  // round tx length up to block boundary
  txLength = (int16_t)((smpBuffSize + CC_PORT_SPI_BLOCK_LENGTH) - 1);
  txLength &= ~(CC_PORT_SPI_BLOCK_LENGTH - 1);
  pad_to_block = (int16_t)(txLength - smpBuffSize);

  /* Create the header (32 bits)
   * 12 bits of length information
   * 4 bits of transfer type */
  header = (txLength | ((~txLength & CC_PORT_SPI_LENGTH_MASK) <<
           CC_PORT_SPI_INVERTED_LENGTH_SHIFT) | \
           (CC_PORT_SPI_TFER_TYPE << CC_PORT_SPI_TYPE_SHIFT) | \
           ((uint32_t)~CC_PORT_SPI_TFER_TYPE << CC_PORT_SPI_INVERTED_TYPE_SHIFT))  \
           & 0xFFFFFFFF;

  spiFrmSz = CC_PORT_SPI_HEADER_LENGTH + smpBuffSize + pad_to_block;

  rv = CCPortMalloc((void**)txBuff_p, spiFrmSz);
  if (rv != CC_PORT_OK) {
    return CC_PORT_ERROR;
  }

  LocTxBuff_p = *txBuff_p;

  LocTxBuff_p[0] = (int8_t)((header >> 0) & 0xFF);
  LocTxBuff_p[1] = (int8_t)((header >> 8) & 0xFF);
  LocTxBuff_p[2] = (int8_t)((header >> 16) & 0xFF);
  LocTxBuff_p[3] = (int8_t)((header >> 24) & 0xFF);

  memcpy(*txBuff_p + CC_PORT_SPI_HEADER_LENGTH, smpBuff_p, smpBuffSize);
  memset(*txBuff_p + CC_PORT_SPI_HEADER_LENGTH + smpBuffSize, 0, pad_to_block);

  *txBuffSize_p = spiFrmSz;

  return CC_ROUTE_OK;
}

static int32_t CountSpiInterfaces(uint8_t *intfCnt_p)
{
  int i;
  uint8_t cnt = 0;

  if (intfCnt_p == NULL)
    return CC_ROUTE_PARAM_ERROR;

  /* Function assumes dataTablesProtectionSem_gp is already taken since
   * it is only called from CC_ROUTE_AddHwInterface.
   */

  for (i = 0; i < CC_MAX_HW_INTERFACES; i++) {
    if (CC_ROUTE_interfaces_g[i].intfType == CC_PORT_spiInterface) {
      cnt++;
    }
  }
  *intfCnt_p = cnt;
  return CC_OK;
}

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
static int32_t GetRemoteSesInterfaces(ccID_t ccId)
{
  int i, rv = CC_OK;
  static CC_interfaceDescriptor_t ethItfs[CC_MAX_INTERFACES];
  char sesItfstr[] = "SES Interface";

  rv = CCMxGetInterfaces(ccId, ethItfs, CC_MAX_INTERFACES);
  if ((rv > 0) && (rv <= CC_MAX_INTERFACES)) {
    for (i = 0; i < rv; i++) {
      if (strcmp(sesItfstr, ethItfs[i].name) == 0) {
        CCPortWaitSemaphore(dataTablesProtectionSem_gp,
                               CC_ROUTE_PROTECTION_TIMEOUT);
        CC_ROUTE_devices_g[ccId].remoteInterfaceHandle = ethItfs[i].handle;
        CCPortSignalSemaphore(dataTablesProtectionSem_gp);
        rv = CC_OK;
        break;
      }
    }
  } else {
    rv = CC_ERROR;
  }

  return rv;
}

static int32_t ConfigureFirstSpiForwarding(uint32_t intfIndex)
{
  bool configForwarding = false;
  int32_t rv = CC_OK;
  int32_t index;

  CCPortWaitSemaphore(dataTablesProtectionSem_gp,
      CC_ROUTE_PROTECTION_TIMEOUT);
  /* if adding a chained device on a SPI interface update the fork to
   * forward response messages */
  if ((CC_ROUTE_interfaces_g[intfIndex].intfType == CC_PORT_spiInterface) &&
      (CC_ROUTE_interfaces_g[intfIndex].attachedDevices == 2)) {
    configForwarding = true;
  }
  CCPortSignalSemaphore(dataTablesProtectionSem_gp);

  if (configForwarding) {
    /* Add static table entry */
    rv = CCMxAddStaticTableEntryEx(
        CC_ROUTE_interfaces_g[intfIndex].firstSesId,   // ccId
        1,                                              // index
        CC_ROUTE_interfaces_g[intfIndex].interfaceMac, // macAddr_p
        NULL,                                           // macMask_p
        CC_DYNTBL_NO_VLAN,                             // vlanID
        0,                                              // vlanMask
        0,                                              // sourceEntry
        0,                                              // override
        0,                                              // sourceOverride
        0,                                              // hsrOrPrpSupervisory
		CC_dynamicTblLookupBasic,                      // lookupType
        0,                                              // portMap
        1,                                              // sendToAE
        0,                                              // danp
        0,                                              // cutThrough
        0,                                              // syntTimestamp
        0,                                              // localTimestamp
        dynamicTblNoSequenceOp,                         // sequenceMgmt
        0,                                              // rxSequenceSet
        CC_DYNTBL_NO_ENTRY,                            // transmitFilter
        CC_DYNTBL_NO_ENTRY,                            // receiveFilter
        &index);                                        // index_p
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device static entry expected "\
        "responses from downstream devices (%d)\n", rv);
      return rv;
    }

    rv = CCMxRxSesFramesByMac(
        CC_ROUTE_interfaces_g[intfIndex].firstSesId,
        CC_ROUTE_interfaces_g[intfIndex].interfaceMac,
        0,
        (CC_rxCallback_tp)CC_REMOTE_FORWARD);
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device to forward expected "\
        "responses from downstream devices (%d)\n", rv);
      return rv;
    }

    /* Add static table entry */
    rv = CCMxAddStaticTableEntryEx(
      CC_ROUTE_interfaces_g[intfIndex].firstSesId,   // ccId
      1,                                              // index
      bootRomMcastMac_g,                              // macAddr_p
      NULL,                                           // macMask_p
      CC_DYNTBL_NO_VLAN,                             // vlanID
      0,                                              // vlanMask
      0,                                              // sourceEntry
      0,                                              // override
      0,                                              // sourceOverride
      0,                                              // hsrOrPrpSupervisory
	  CC_dynamicTblLookupBasic,                      // lookupType
      0,                                              // portMap
      1,                                              // sendToAE
      0,                                              // danp
      0,                                              // cutThrough
      0,                                              // syntTimestamp
      0,                                              // localTimestamp
      dynamicTblNoSequenceOp,                         // sequenceMgmt
      0,                                              // rxSequenceSet
	  CC_DYNTBL_NO_ENTRY,                            // transmitFilter
	  CC_DYNTBL_NO_ENTRY,                            // receiveFilter
      &index);                                        // index_p
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device static entry expected "\
        "responses from downstream devices (%d)\n", rv);
      return rv;
    }

    rv = CCMxRxSesFramesByMac(
        CC_ROUTE_interfaces_g[intfIndex].firstSesId,
        bootRomMcastMac_g,
        0,
        (CC_rxCallback_tp)CC_REMOTE_FORWARD);
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device to forward default "\
        "responses from downstream BOOT ROM (%d)\n", rv);
      return rv;
    }
  }
  return rv;
}

static int32_t SetMacCheckFirmwareVersion(uint32_t intfIndex,
                                          uint8_t* macAddress_p,
                                          ccID_t ccId)
{
  bool filterUpdatedForDefault = false;
  int32_t rv;
  void* rebootSem_p;

  /* add expected device MAC to local filter */
  CCRouteSetDeviceMac(ccId, macAddress_p);
  rv = CCRouteUpdateFilter(intfIndex,
                              macAddress_p,
                              0,
                              CC_PORT_filterOperationAddSrcMac);
  if (rv < 0) {
    DBG_ERROR("Unable to program MAC filter with expected MAC (%d)\n", rv);
    return rv;
  }

  /* check if SES responds on the expected MAC */
  rv = GetRemoteSesInterfaces(ccId);
  if (rv == CC_ERROR) {
    /* SES didn't respond on the expected MAC,
     * so switch to default MAC address and try again */
    CCRouteSetDeviceMac(ccId, defaultMac_g);
    rv = CCRouteUpdateFilter(intfIndex,
                                defaultMac_g,
                                0,
                                CC_PORT_filterOperationAddSrcMac);
    if (rv < 0) {
      DBG_ERROR("Unable to program MAC filter with default MAC (%d)\n", rv);
      return rv;
    }
    filterUpdatedForDefault = true;

    rv = GetRemoteSesInterfaces(ccId);
    if (rv == CC_ERROR) {
      /* SES didn't respond on the default MAC */
#ifdef DISABLE_AUTOMATIC_FW_UPDATE
      /* Could not find target SES and automatic updates are disabled.
       * Can't continue, return error. */
      return CC_DEVICE_NOT_RESPOND;
#else
      /* Could not find target SES and automatic updates are enabled.
       * Attempt to load firmware and then find device. */

      // Check if bootROM is requesting firmware; handle the request if so
      rv = CCRomRequestImage();
      if (rv == CC_OK) {
        // Boot ROM image requests detected; device is requesting firmware
        // Begin the firmware update process
        rv = CCImageUpdatePreprocessor(ccId);
        if (rv != CC_OK) {
          DBG_ERROR("Firmware update failed (%d)\n", rv);
          return CC_FIRMWARE_UPDATE_FAILURE;
        }
      } else if (rv == CC_TIMEOUT) {
        // Boot ROM image requests not detected; device not found and is not requesting firmware
        return CC_DEVICE_NOT_RESPOND;
      } else {
        // Internal error; propagate it to the caller
        return rv;
      }

      // Allow SES to reboot before proceeding
      rebootSem_p = CCPortCreateSemaphore(0, 1);
      if (rebootSem_p == NULL) {
        DBG_ERROR("Unable to create semaphore for reboot timing\n");
        return CC_ERROR;
      }
      CCPortWaitSemaphore(rebootSem_p, CC_PORT_REBOOT_TIMEOUT);
      CCPortDeleteSemaphore(rebootSem_p);

      // SES now has firmware; establish communication on default MAC
      rv = GetRemoteSesInterfaces(ccId);
      if (rv < 0) {
        DBG_ERROR("Unable to establish communication on default MAC after "\
          "programming (%d)\n", rv);
        return rv;
      }
#endif
    }

    /* SES responded on default MAC */

    // Set expected MAC address
    rv = CCMxSetMacAddress(ccId, CC_macPrimary, macAddress_p);
    if (rv < 0) {
      DBG_ERROR("Unable to set SES MAC address (%d)\n", rv);
      return rv;
    }
  }

  /* SES responded on expected MAC or is SPI slave */

  /* If SES is a SPI slave, the only task is set the device MAC address */
  if (CC_ROUTE_interfaces_g[intfIndex].intfType == CC_PORT_spiInterface) {
    rv = CCMxSetMacAddress(ccId, CC_macPrimary, macAddress_p);
    if (rv < 0) {
      DBG_ERROR("Unable to set SES MAC address (%d)\n", rv);
      return rv;
    }
  }

#ifndef DISABLE_AUTOMATIC_FW_UPDATE
  rv = CCCheckFirmwareVersion(ccId);
  if (rv == CC_INVALID_FIRMWARE) {
    rv = CCImageUpdatePreprocessor(ccId);
    if (rv != CC_OK) {
      DBG_ERROR("Automatic firmware update failed (%d)\n", rv);
      rv = CC_FIRMWARE_UPDATE_FAILURE;
    } else {

      /* Firmware was updated */
      rebootSem_p = CCPortCreateSemaphore(0, 1);
      if (rebootSem_p == NULL) {
        DBG_ERROR("Unable to create semaphore for automatic firmware update\n");
        return CC_PORT_ERROR;
      }
      /* Allow SES to reboot before we proceed, wait for 250ms */
      CCPortWaitSemaphore(rebootSem_p, CC_PORT_REBOOT_TIMEOUT);
      CCPortDeleteSemaphore(rebootSem_p);
      if (rv != CC_OK) {
        DBG_ERROR("Automatic firmware update failed (%d)\n", rv);
        return CC_PORT_ERROR;
      }

      /* Reestablish communication on default MAC */
      if (!filterUpdatedForDefault) {
        CCRouteSetDeviceMac(ccId, defaultMac_g);
        rv = CCRouteUpdateFilter(intfIndex,
                                    defaultMac_g,
                                    0,
                                    CC_PORT_filterOperationAddSrcMac);
        if (rv < 0) {
          DBG_ERROR("Unable to program MAC filter with default MAC (%d)\n", rv);
          return rv;
        }
      }
      rv = GetRemoteSesInterfaces(ccId);
      if (rv < 0) {
        DBG_ERROR("Unable to establish communication on default MAC after "\
          "automatic update (%d)\n", rv);
        return rv;
      }

      /* SES responded to default MAC address. Lets assign new MAC address */
      rv = CCMxSetMacAddress(ccId, CC_macPrimary, macAddress_p);
      if (rv < 0) {
        DBG_ERROR("Unable to set SES MAC address (%d)\n", rv);
        return rv;
      }
    }
  } /* firmware on device was the expected version */
#endif /* DISABLE_AUTOMATIC_FW_UPDATE */
  return rv;
}
#endif /* SIMPLE_ADD_DEVICE */
#endif /* SERVER_SIDE */

// End Static Functions *******************************************************
