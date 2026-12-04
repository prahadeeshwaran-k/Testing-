/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
*/

// Includes *******************************************************************
#include <string.h>

#include "SES_codes.h"
#include "SES_firmware_update.h"
#include "SES_firmware_update_internal.h"
#include "SES_firmware_update_examples.h"
#include "SES_interface_management.h"
#include "SES_port_api.h"
#include "SES_switch.h"
#include "SES_frame_api.h"

#include "SMP_debug.h"
#include "SMP_eth_fork.h"
#include "SMP_stack_api.h"

#include "SES_ROUTE_library.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */

#ifdef SERVER_SIDE

#ifdef SES_MAX_HW_INTERFACES
#undef SES_MAX_HW_INTERFACES
#endif
#define SES_MAX_HW_INTERFACES (1)

#ifdef SES_MAX_DEVICES
#undef SES_MAX_DEVICES
#endif
#define SES_MAX_DEVICES (1)
#endif

#define SES_ROUTE_MIN_FRAME_SIZE                           (60)

#define SES_ROUTE_HTONS(x)    (uint16_t)( \
    (((uint16_t)x << 8)  & 0xFF00) | \
    (((uint16_t)x >> 8)  & 0x00FF))
#define SES_ROUTE_HTONL(x)    (uint32_t)( \
    (((uint32_t)x << 24) & 0xFF000000) | \
    (((uint32_t)x << 8)  & 0x00FF0000) | \
    (((uint32_t)x >> 8)  & 0x0000FF00) | \
    (((uint32_t)x >> 24) & 0x000000FF))

// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */

extern uint8_t defaultMac_g[SES_ROUTE_SIZE_OF_MAC_ADDR]; // Default MAC address

// ----------------------------------------------------------------------------
/* Globals go here */

// ----------------------------------------------------------------------------
/* Static globals go here */

static SES_interface_t SES_ROUTE_interfaces_g[SES_MAX_HW_INTERFACES];

static SES_device_t SES_ROUTE_devices_g[SES_MAX_DEVICES];

/* Data structure protection */
static void *dataTablesProtectionSem_gp = NULL;

/* used to provide SPI interfaces with a mock MAC for chained SES use case */
static uint8_t spiForwardingMac_g[SES_ROUTE_SIZE_OF_MAC_ADDR] = {
  0x7A, 0xC6, 0xBB, 0xFF, 0xFD, 0x00
};

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
static uint8_t bootRomMcastMac_g[SES_ROUTE_SIZE_OF_MAC_ADDR] = {
  0x79, 0xC6, 0xBB, 0xFF, 0xFE, 0x00
};
#endif
#endif

// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int32_t GetAvailableInterfacesEntry(void);
static int32_t ReserveDeviceEntry(uint8_t* macAddress_p, sesID_t* deviceId_p);
static int32_t ReturnDeviceEntry(sesID_t* deviceId_p);
static int32_t IsInterfaceAssigned(int32_t ifIndex);
static void AttachEthSmpHeader(
    SMP_msgHdrVersion_t msgHdrVersion,
    void *smpHeaderData_p,
    SES_messageElement_t *smpMessageHeaderElement_p,
    SES_ROUTE_ethernetHeader_t *ethHeader_p,
    uint8_t *dstMac_p,
    uint8_t *srcMac_p,
    SES_messageElement_t *ethHeaderElement_p,
    SES_messageElement_t *messageElements_p,
    SES_messageElement_t **firstElement_p);
static void AttachSpiSmpHeader(SES_PORT_spiHeader_t *spiHeader_p,
                               bool resetReadChannel,
                               bool resetWriteChannel,
                               SES_messageElement_t *spiHeaderElement_p,
                               SES_messageElement_t *messageElements_p,
                               SES_messageElement_t **firstElement_p);
#ifndef SERVER_SIDE
static void AttachSpiCommand(uint8_t *command_p,
                             SES_messageElement_t *commandElement_p,
                             SES_messageElement_t *messageElements_p,
                             SES_messageElement_t **firstElement_p);
#endif
static void AttachPad(SES_messageElement_t *head_p,
                      void *padData_p,
                      SES_messageElement_t *padElement_p,
                      int padToLength);
static int32_t CountSpiInterfaces(uint8_t *intfCnt_p);
static void AssembleMessage(SES_messageElement_t *head_p, uint8_t *dest_p);

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
static int32_t GetRemoteSesInterfaces(sesID_t sesId);
static int32_t ConfigureFirstSpiForwarding(int32_t intfIndex);
static int32_t SetMacCheckFirmwareVersion(int32_t intfIndex,
                                          uint8_t* macAddress_p,
                                          sesID_t sesId);
#endif
#endif

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

// Add a HW interface
int32_t SES_AddHwInterface(void *param_p,
                           SES_driverFunctions_t *driverFunctions_p,
                           int32_t *interfaceId_p)
{
  int rv = SES_OK;
  int32_t itfidx;
  int intfHandle;

  // Parameter check
  if ((driverFunctions_p == NULL) ||
      (driverFunctions_p->init_p == NULL)) {
    return SES_PARAM_ERROR;
  }

  itfidx = GetAvailableInterfacesEntry();
  if (itfidx < SES_OK) {
    return itfidx;
  }

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  memcpy(&SES_ROUTE_interfaces_g[itfidx].driverFunctions,
         driverFunctions_p,
         sizeof(SES_driverFunctions_t));
  SES_ROUTE_interfaces_g[itfidx].attachedDevices = 0;

  intfHandle = SES_ROUTE_interfaces_g[itfidx].driverFunctions.init_p(
                 param_p,
                 &SES_ROUTE_interfaces_g[itfidx].intfType,
                 SES_ROUTE_interfaces_g[itfidx].interfaceMac);
  if (intfHandle >= 0) {

    /* Interface is succesfully initialized */
    SES_ROUTE_interfaces_g[itfidx].used = 1;
    SES_ROUTE_interfaces_g[itfidx].handle = intfHandle;
    *interfaceId_p = itfidx;

    if (SES_ROUTE_interfaces_g[itfidx].driverFunctions.sendMessage_p == NULL) {
      rv = SES_PARAM_ERROR;
    }
    if ((SES_ROUTE_interfaces_g[itfidx].intfType == SES_PORT_ethInterface) &&
        (SES_ROUTE_interfaces_g[itfidx].driverFunctions.updateFilter_p == NULL)) {
      rv = SES_PARAM_ERROR;
    }
    if (SES_ROUTE_interfaces_g[itfidx].intfType == SES_PORT_spiInterface) {
      /* Give the SPI interface a locally administered MAC to support chained SES
       * devices.  Each SPI interface gets a different value in the last octet.
       */
      memcpy(SES_ROUTE_interfaces_g[itfidx].interfaceMac,
             spiForwardingMac_g,
             SES_ROUTE_SIZE_OF_MAC_ADDR);
      CountSpiInterfaces(&(SES_ROUTE_interfaces_g[itfidx].interfaceMac[SES_ROUTE_SIZE_OF_MAC_ADDR-1]));
    }

  } else {
    if (intfHandle == SES_WPCAP_DLL_NOT_FOUND) {
      rv = SES_WPCAP_DLL_NOT_FOUND;
    } else {
       /* Interface did not initialize */
      rv = SES_INTERFACE_INITIALIZATION_FAILED;
    }
  }

  if (rv != SES_OK) {
    // Close the driver on the SP side if it was initialized
    if ((intfHandle >= 0) && (driverFunctions_p->release_p != NULL)) {
      SES_ROUTE_interfaces_g[itfidx].driverFunctions.release_p(
        SES_ROUTE_interfaces_g[itfidx].handle);
    }
    //Clear out the interface entry
    memset(&SES_ROUTE_interfaces_g[itfidx], 0, sizeof(SES_interface_t));
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

// Remove a HW interface
int32_t SES_RemoveHwInterface(int32_t interfaceId)
{
  int rv;

  if (SES_ROUTE_interfaces_g[interfaceId].driverFunctions.release_p == NULL) {
    return SES_PARAM_ERROR;
  }

  rv = IsInterfaceAssigned(interfaceId);
  if (rv != SES_OK) {
    return SES_CANNOT_REMOVE_ASSIGNED_INTERFACE;
  }

  rv = SES_ROUTE_interfaces_g[interfaceId].driverFunctions.release_p(
    SES_ROUTE_interfaces_g[interfaceId].handle);
  if (rv < SES_OK) {
    return SES_ERROR;
  }

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);
  memset(&SES_ROUTE_interfaces_g[interfaceId], 0, sizeof(SES_interface_t));
  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return SES_OK;
}

// Add an SES device and optionally perform basic initialization
int32_t SES_AddDeviceAux(bool basicInit,
                         int32_t intfIndex,
                         uint8_t* macAddress_p,
                         sesID_t* deviceId_p)
{
  int rv;
  sesID_t sesId;

  // Parameter check
  if ((deviceId_p == NULL) || (macAddress_p == NULL)) {
    return SES_PARAM_ERROR;
  }

  // Protect data structures
  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  // Attempt to find an available device table entry
  rv = ReserveDeviceEntry(macAddress_p, &sesId);
  if (rv < SES_OK) {
    if (rv == SES_ALREADY_INITIALIZED)
      *deviceId_p = sesId;

    SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
    return rv;
  }

  // Check that the hardware interface is valid
  if ((intfIndex >= SES_MAX_HW_INTERFACES) ||
      (!SES_ROUTE_interfaces_g[intfIndex].used)) {
    ReturnDeviceEntry(&sesId);
    SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
    return SES_INVALID_INTERFACE;
  }

  // Add the device to the devices table and log it in the interfaces table
  SES_ROUTE_devices_g[sesId].intfIndex = intfIndex;
  memcpy(SES_ROUTE_devices_g[sesId].deviceMac,
         macAddress_p,
         SES_ROUTE_SIZE_OF_MAC_ADDR);
  SES_ROUTE_interfaces_g[intfIndex].attachedDevices++;
  SES_ROUTE_devices_g[sesId].isFirst =
    (SES_ROUTE_interfaces_g[intfIndex].attachedDevices == 1);
  if (SES_ROUTE_devices_g[sesId].isFirst) {
    SES_ROUTE_interfaces_g[intfIndex].firstSesId = sesId;
  }

  // Unprotect data structures
  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
  if (basicInit) {
    /* Configure frame forwarding on first SPI device if necessary */
    rv = ConfigureFirstSpiForwarding(intfIndex);
    if (rv < 0) {
      /* Unable to configure first device in chain to forward response frames */
      SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                             SES_ROUTE_PROTECTION_TIMEOUT);
      memset(&SES_ROUTE_devices_g[sesId], 0, sizeof(SES_device_t));
      SES_ROUTE_interfaces_g[intfIndex].attachedDevices--;
      SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
      return SES_ERROR;
    }

    /* Set remote device's MAC and check firmware */
    rv = SetMacCheckFirmwareVersion(intfIndex, macAddress_p, sesId);
    if (rv != SES_OK) {
      /* Remote device failed to initalize, clear out the device entry */
      SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                             SES_ROUTE_PROTECTION_TIMEOUT);
      memset(&SES_ROUTE_devices_g[sesId], 0, sizeof(SES_device_t));
      SES_ROUTE_interfaces_g[intfIndex].attachedDevices--;
      SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
      return SES_ERROR;
    }

    /* Check for matching security version and SES rollback value */
    rv = SES_MX_CheckSecurityVersion(sesId);
    /* If above API returns mismatch, it is up to the customer to call
       SES_MX_UpdateSecurityVersion to update the security version on the part. See
       the API description for more information and example below.

       Example:
        if (rv == SES_SECURITY_VER_MISMATCH) {
          rv = SES_MX_UpdateSecurityVersion(sesId);
          if (rv != SES_OK) {
            return SES_ERROR;
          }
        }
    */
  }
#endif /* SIMPLE_ADD_DEVICE */
#endif /* SERVER_SIDE */

  // Mark the device table entry as used and copy the device ID to the caller
  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                        SES_ROUTE_PROTECTION_TIMEOUT);
  SES_ROUTE_devices_g[sesId].used = 1;
  *deviceId_p = sesId;
  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return SES_OK;
}

// Add an SES device and perform basic initialization
int32_t SES_AddDevice(int32_t ifIndex,
                      uint8_t *macAddress_p,
                      sesID_t *deviceId_p)
{
  return SES_AddDeviceAux(true, ifIndex, macAddress_p, deviceId_p);
}


// Remove an SES device
int32_t SES_RemoveDevice(sesID_t sesId)
{
  if ((SES_ROUTE_devices_g[sesId].used)) {
    SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                           SES_ROUTE_PROTECTION_TIMEOUT);
    SES_ROUTE_interfaces_g[SES_ROUTE_devices_g[sesId].intfIndex].attachedDevices--;
    memset(&SES_ROUTE_devices_g[sesId], 0, sizeof(SES_device_t));
    SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
  } else {
    return SES_DEVICE_NOT_INITIALIZED;
  }

  return SES_OK;
}

// Receive a message
int32_t SES_ReceiveMessage(int intfHandle,
                           SES_PORT_intfType_t intfType,
                           int32_t size,
                           void* data_p,
                           int32_t rxPort,
                           int32_t frameType,
                           SES_timeSpec_t* timestamp_p)
{
#if !defined(SERVER_SIDE)
  int32_t idx, intfIdx;
  uint8_t* devMac_p;
#endif
  int32_t rv;
  sesID_t sesId;

#if defined(SERVER_SIDE)
  /* SES firmware only has one device */
  sesId = DEFAULT_SES_DEVICE_ID;

#else

  /* Lookup the interface index based on the provided handle */
  for (idx = 0; idx < SES_MAX_HW_INTERFACES; idx++) {
    if ((SES_ROUTE_interfaces_g[idx].used) &&
        (SES_ROUTE_interfaces_g[idx].handle == intfHandle))
    {
      intfIdx = idx;
      break;
    }
  }
  /* Exit early if handle lookup failed */
  if (idx >= SES_MAX_HW_INTERFACES) {
    return SES_ERROR;
  }

  /* Determine sesId */
  if (SES_ROUTE_interfaces_g[intfIdx].intfType == SES_PORT_ethInterface) {
    /* look up the sesId for the device based on the src mac in the frame */
    devMac_p = (uint8_t*)data_p + SES_ROUTE_SIZE_OF_MAC_ADDR;
    if (SES_ROUTE_ReverseMacLookup(devMac_p, &sesId) == SES_ROUTE_ERROR) {
      /* Frame did not come from an SES device.  Set the sesID to check the fork
       * entries for local receive.  If no match is found frame will be
       * discarded prior to SMP processing.
       */
      sesId = SES_MAX_DEVICES;
    }
  } else {
    /* All messages have been SMP encapsulated for receive from the first SES device */
    sesId = SES_ROUTE_interfaces_g[intfIdx].firstSesId;
  }
#endif

  rv = SMP_ForkReceiveMessage(sesId, intfType, size, data_p, rxPort, frameType, timestamp_p);
  return rv;
}

int32_t SES_ROUTE_Init(void)
{
  dataTablesProtectionSem_gp = SES_PORT_CreateSemaphore(1, 1);
  if (dataTablesProtectionSem_gp == NULL) {
    return SES_ROUTE_ERROR;
  }

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);
  memset (SES_ROUTE_interfaces_g, 0, sizeof(SES_ROUTE_interfaces_g));
  memset (SES_ROUTE_devices_g, 0, sizeof(SES_ROUTE_devices_g));
  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return SES_ROUTE_OK;
}

int32_t SES_ROUTE_ReverseMacLookup(uint8_t *devMac_p, sesID_t *sesId_p)
{
#if !defined(SERVER_SIDE)
  sesID_t i;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  for (i = 0; i < SES_MAX_DEVICES; i++) {
    if (SES_ROUTE_devices_g[i].used) {
      if (memcmp(devMac_p,
                 SES_ROUTE_devices_g[i].deviceMac,
                 SES_ROUTE_SIZE_OF_MAC_ADDR) == 0)
      {
        *sesId_p = i;
        SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
        return SES_ROUTE_OK;
      }
    }
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return SES_ROUTE_ERROR;
#else
  if (memcmp(devMac_p,
             SES_ROUTE_interfaces_g[0].interfaceMac,
             SES_ROUTE_SIZE_OF_MAC_ADDR) == 0)
  {
    *sesId_p = 0;
    return SES_ROUTE_OK;
  } else {
    return SES_ROUTE_ERROR;
  }
#endif
}

int32_t SES_ROUTE_SetDeviceMac(sesID_t sesId, uint8_t *macAddress_p)
{
  if (macAddress_p == NULL) {
    return SES_PARAM_ERROR;
  }

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  memcpy(SES_ROUTE_devices_g[sesId].deviceMac,
         macAddress_p,
         SES_ROUTE_SIZE_OF_MAC_ADDR);

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return SES_OK;
}

int32_t SES_ROUTE_SendMessage(sesID_t sesId,
                              SMP_msgHdrVersion_t msgHdrVersion,
                              SES_messageElement_t *messageElements_p)
{
  int rv;
  int intfId;
  int frameSize;
  uint8_t *txBuffer_p;
  SES_ROUTE_ethernetHeader_t ethHeader;
  SES_PORT_spiHeader_t spiHeader;
  SMP_messageHeaderBoot_t msgHeaderBoot;
  SMP_messageHeaderVersion1_t msgHeaderVersion1;
  SES_messageElement_t ethernetHeaderElement,
                       spiHeaderElement,
                       smpMessageHeaderElement,
                       padMessageElement,
                       *firstElement_p = NULL;
  static uint8_t padData[] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
  };
#ifndef SERVER_SIDE
  uint8_t command;
  SES_messageElement_t commandElement;
#endif

  intfId = SES_ROUTE_GetInterfaceFromSesId(sesId);
  if (intfId < SES_OK) {
    return intfId;
  }

  if (SES_ROUTE_interfaces_g[intfId].intfType == SES_PORT_ethInterface) {
    // Attach the Ethernet header with the SMP message header
    if (msgHdrVersion == SMP_msgHdrVersionBoot) {
      AttachEthSmpHeader(msgHdrVersion,
                         &msgHeaderBoot,
                         &smpMessageHeaderElement,
                         &ethHeader,
                         SES_ROUTE_devices_g[sesId].deviceMac,
                         SES_ROUTE_interfaces_g[intfId].interfaceMac,
                         &ethernetHeaderElement,
                         messageElements_p,
                         &firstElement_p);
    } else if (msgHdrVersion == SMP_msgHdrVersion1) {
      AttachEthSmpHeader(msgHdrVersion,
                         &msgHeaderVersion1,
                         &smpMessageHeaderElement,
                         &ethHeader,
                         SES_ROUTE_devices_g[sesId].deviceMac,
                         SES_ROUTE_interfaces_g[intfId].interfaceMac,
                         &ethernetHeaderElement,
                         messageElements_p,
                         &firstElement_p);
    }

    if (firstElement_p == NULL) {
      return SES_PARAM_ERROR;
    }

    // Create and attach a pad message element if necessary
    AttachPad(firstElement_p,
              padData,
              &padMessageElement,
              SES_ROUTE_MIN_FRAME_SIZE);
  } else {
    if (SES_ROUTE_devices_g[sesId].isFirst) {
      AttachSpiSmpHeader(&spiHeader,
                         0,                  // resetReadChannel
                         0,                  // resetWriteChannel
                         &spiHeaderElement,
                         messageElements_p,
                         &firstElement_p);

      // Compute the frame size and pad to even block length
      frameSize = SES_GetElementChainLength(firstElement_p);
      frameSize += (SES_PORT_SPI_BLOCK_LENGTH - 1);
      frameSize &= ~(SES_PORT_SPI_BLOCK_LENGTH - 1);
      AttachPad(firstElement_p,
                padData,
                &padMessageElement,
                frameSize);

#ifndef SERVER_SIDE
      // Attach SPI command if executing on client side
      AttachSpiCommand(&command,
                       &commandElement,
                       firstElement_p,
                       &firstElement_p);
#endif
    } else {
      // Attach the Ethernet header with the SMP message header
      if (msgHdrVersion == SMP_msgHdrVersionBoot) {
        AttachEthSmpHeader(msgHdrVersion,
                           &msgHeaderBoot,
                           &smpMessageHeaderElement,
                           &ethHeader,
                           SES_ROUTE_devices_g[sesId].deviceMac,
                           SES_ROUTE_interfaces_g[intfId].interfaceMac,
                           &ethernetHeaderElement,
                           messageElements_p,
                           &firstElement_p);
      } else if (msgHdrVersion == SMP_msgHdrVersion1) {
        AttachEthSmpHeader(msgHdrVersion,
                           &msgHeaderVersion1,
                           &smpMessageHeaderElement,
                           &ethHeader,
                           SES_ROUTE_devices_g[sesId].deviceMac,
                           SES_ROUTE_interfaces_g[intfId].interfaceMac,
                           &ethernetHeaderElement,
                           messageElements_p,
                           &firstElement_p);
      }

      if (firstElement_p == NULL) {
        return SES_PARAM_ERROR;
      }

      // Create and attach a pad message element if necessary
      AttachPad(firstElement_p,
                padData,
                &padMessageElement,
                SES_ROUTE_MIN_FRAME_SIZE);

      // Encapsulate this SMP message and transmit it to the first device on the interface
      rv = SMP_SendMessageByElements(SES_ROUTE_interfaces_g[intfId].firstSesId,
                                     SMP_msgHdrVersion1,
                                     SMP_serviceMessaging,
                                     SMP_interfaceForwardMessageRequest,
                                     SMP_bestEffort,
                                     firstElement_p,
                                     false);
      if (rv == SMP_OK)
        return SES_ROUTE_OK;
      else
        return SES_ROUTE_ERROR;
    }
  }

  // Compute the final message length
  frameSize = SES_GetElementChainLength(firstElement_p);

  // Allocate a buffer for the assembled message
  rv = SES_PORT_Malloc((void**)&txBuffer_p, frameSize);
  if (rv != SES_OK) {
    return SES_ERROR;
  }

  // Assemble all of the message elements into a frame in one buffer
  AssembleMessage(firstElement_p, txBuffer_p);

  // Send the message
  rv = SES_ROUTE_SendFrame(intfId, frameSize, (void*)txBuffer_p);

  /* The porting layer is responsible for freeing the buffer */

  return rv;
}

int32_t SES_ROUTE_SendFrame(int interfaceId, int size, void* data_p)
{
  int rv;

  rv = SES_ROUTE_interfaces_g[interfaceId].driverFunctions.sendMessage_p(
         SES_ROUTE_interfaces_g[interfaceId].handle,
         size,
         data_p);

  /* The porting layer will free the buffer pointed to by data_p */

  return rv;
}

int32_t SES_ROUTE_UpdateFilter(
  int32_t interfaceId,
  uint8_t *mac_p,
  uint16_t ethertype,
  SES_PORT_filterOperation_t filterOperation)
{
  int rv = SES_OK;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  if (SES_ROUTE_interfaces_g[interfaceId].driverFunctions.updateFilter_p != NULL) {
    rv = SES_ROUTE_interfaces_g[interfaceId].driverFunctions.updateFilter_p(
      SES_ROUTE_interfaces_g[interfaceId].handle,
      mac_p,
      ethertype,
      filterOperation);
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

int32_t SES_ROUTE_UpdateFilterAllInterfaces(
  uint8_t *mac_p,
  uint16_t ethertype,
  SES_PORT_filterOperation_t filterOperation)
{
  int32_t i;
  int32_t rv;

  for (i = 0; i < SES_MAX_HW_INTERFACES; i++) {
    if ((SES_ROUTE_interfaces_g[i].used) &&
        (SES_ROUTE_interfaces_g[i].intfType == SES_PORT_ethInterface)) {
      rv = SES_ROUTE_UpdateFilter(i,
                                  mac_p,
                                  ethertype,
                                  filterOperation);
      if (rv != SES_OK) {
        return SES_ERROR;
      }
    }
  }

  return SES_OK;
}

int32_t SES_ROUTE_HandleError(sesID_t sesId,
                              SES_PORT_interfaceError_t error)
{
  int rv;
  int intfId;

  intfId = SES_ROUTE_GetInterfaceFromSesId(sesId);
  if (intfId < SES_OK) {
    return intfId;
  }

  if (SES_ROUTE_interfaces_g[intfId].driverFunctions.handleError_p) {
    rv = SES_ROUTE_interfaces_g[intfId].driverFunctions.handleError_p(
           intfId,
           error);
  } else {
    rv = SES_ROUTE_OK;
  }

  return rv;
}

int32_t SES_ROUTE_SetInterfaceMac(int interfaceId, uint8_t *mac_p)
{
  int rv = 0;

  // Parameter check
  if (mac_p == NULL) {
    return SES_PARAM_ERROR;
  }

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  memcpy(SES_ROUTE_interfaces_g[interfaceId].interfaceMac,
         mac_p,
         SES_ROUTE_SIZE_OF_MAC_ADDR);


  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

int32_t SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesID_t sesId)
{
  return SES_ROUTE_devices_g[sesId].remoteInterfaceHandle;
}

int32_t SES_ROUTE_GetInterfaceType(int interfaceId, SES_PORT_intfType_t *intfType_p)
{
  if (intfType_p == NULL ||
      interfaceId >= SES_MAX_HW_INTERFACES ||
      !SES_ROUTE_interfaces_g[interfaceId].used) {
    return SES_ROUTE_PARAM_ERROR;
  }

  *intfType_p = SES_ROUTE_interfaces_g[interfaceId].intfType;
  return SES_ROUTE_OK;
}

int32_t SES_ROUTE_GetInterfaceFromSesId(sesID_t sesId)
{
  int32_t rv;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  if (SES_ROUTE_devices_g[sesId].used) {
    rv = (int32_t)(SES_ROUTE_devices_g[sesId].intfIndex);
  } else {
    rv = SES_DEVICE_NOT_INITIALIZED;
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}

uint8_t *SES_ROUTE_GetInterfaceMac(int interfaceId)
{
  return SES_ROUTE_interfaces_g[interfaceId].interfaceMac;
}

uint8_t *SES_ROUTE_GetDeviceMac(sesID_t sesId)
{
  return SES_ROUTE_devices_g[sesId].deviceMac;
}

int32_t SES_ROUTE_GetInterfaceHandle(int interfaceId) {
  int32_t rv;

  if (interfaceId >= SES_MAX_INTERFACES)
    return SES_ROUTE_PARAM_ERROR;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  if (SES_ROUTE_interfaces_g[interfaceId].used) {
    rv = SES_ROUTE_interfaces_g[interfaceId].handle;
  } else {
    rv = SES_ROUTE_PARAM_ERROR;
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return rv;
}


// End Functions **************************************************************

// Static Functions ***********************************************************

static int32_t GetAvailableInterfacesEntry(void)
{
  int i;
  int freeEntry = SES_NO_INTERFACE_ENTRIES_AVAILABLE;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  for (i = 0; i < SES_MAX_HW_INTERFACES; i++) {
    if (SES_ROUTE_interfaces_g[i].used == 0) {
      SES_ROUTE_interfaces_g[i].used = 1;
      freeEntry = i;
      break;
    }
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return freeEntry;
}

static int32_t ReserveDeviceEntry(uint8_t* macAddress_p, sesID_t* sesId_p)
{
  sesID_t i;

  /* check if MAC address is already registerd, set the deviceId to that instead */
  for (i = 0; i < SES_MAX_DEVICES; i++) {
    if (memcmp(SES_ROUTE_devices_g[i].deviceMac, macAddress_p, SES_ROUTE_SIZE_OF_MAC_ADDR) == 0) {
      *sesId_p = i;
      return SES_ALREADY_INITIALIZED;
    }
    if (SES_ROUTE_devices_g[i].used == 0) {
      SES_ROUTE_devices_g[i].used = 1;
      *sesId_p = i;
      return SES_OK;
    }
  }

  /* Loop finished and no free entry was found */
  return SES_NO_DEVICE_ENTRY_AVAILABLE;
}

static int32_t ReturnDeviceEntry(sesID_t* sesId_p)
{
  SES_ROUTE_devices_g[*sesId_p].used = 0;

  return SES_OK;
}

static int32_t IsInterfaceAssigned(int32_t ifIndex)
{
  int i;
  int interfaceAssigned = SES_OK;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                         SES_ROUTE_PROTECTION_TIMEOUT);

  for (i = 0; i < SES_MAX_DEVICES; i++) {
    if ((SES_ROUTE_devices_g[i].intfIndex == ifIndex) &&
        (SES_ROUTE_devices_g[i].used)) {
      interfaceAssigned = SES_ERROR;
      break;
    }
  }

  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  return interfaceAssigned;
}

static void AttachEthSmpHeader(
    SMP_msgHdrVersion_t msgHdrVersion,
    void *smpHeaderData_p,
    SES_messageElement_t *smpMessageHeaderElement_p,
    SES_ROUTE_ethernetHeader_t *ethHeader_p,
    uint8_t *dstMac_p,
    uint8_t *srcMac_p,
    SES_messageElement_t *ethHeaderElement_p,
    SES_messageElement_t *messageElements_p,
    SES_messageElement_t **firstElement_p)
{
  SMP_messageHeaderBoot_t *msgHeaderBoot_p = smpHeaderData_p;
  SMP_messageHeaderVersion1_t *msgHeaderVersion1_p = smpHeaderData_p;

  // Populate the message header and message header element for the SMP message header
  if (msgHdrVersion == SMP_msgHdrVersionBoot) {
    msgHeaderBoot_p->messageSize = SES_GetElementChainLength(messageElements_p);

    smpMessageHeaderElement_p->length = sizeof(SMP_messageHeaderBoot_t);
    smpMessageHeaderElement_p->data_p = (uint8_t *)msgHeaderBoot_p;
  } else if (msgHdrVersion == SMP_msgHdrVersion1) {
    msgHeaderVersion1_p->subType = SES_ROUTE_HTONS(SES_PORT_SMP_ETH_SUBTYPE);
    msgHeaderVersion1_p->reserved = SES_ROUTE_HTONS(0x0000);
    msgHeaderVersion1_p->messageSize = SES_GetElementChainLength(messageElements_p);

    smpMessageHeaderElement_p->length = sizeof(SMP_messageHeaderVersion1_t);
    smpMessageHeaderElement_p->data_p = (uint8_t *)msgHeaderVersion1_p;
  }

  // Add the SMP message header to the beginning of the element chain
  smpMessageHeaderElement_p->next_p = messageElements_p;
  *firstElement_p = smpMessageHeaderElement_p;

  // Populate the Ethernet header
  memcpy(ethHeader_p->destMac, dstMac_p, SES_ROUTE_SIZE_OF_MAC_ADDR);
  memcpy(ethHeader_p->srcMac, srcMac_p, SES_ROUTE_SIZE_OF_MAC_ADDR);
  if (msgHdrVersion == SMP_msgHdrVersionBoot) {
    ethHeader_p->ethertype = SES_ROUTE_HTONS(SES_PORT_BOOT_ETH_TYPE);
  } else if (msgHdrVersion == SMP_msgHdrVersion1) {
    ethHeader_p->ethertype = SES_ROUTE_HTONS(SES_PORT_ADI_ETH_TYPE);
  }

  // Add the Ethernet header to the beginning of the element chain
  ethHeaderElement_p->length = sizeof(SES_ROUTE_ethernetHeader_t);
  ethHeaderElement_p->data_p = (uint8_t *)ethHeader_p;
  ethHeaderElement_p->next_p = smpMessageHeaderElement_p;
  *firstElement_p = ethHeaderElement_p;
}

static void AttachSpiSmpHeader(SES_PORT_spiHeader_t *spiHeader_p,
                               bool resetReadChannel,
                               bool resetWriteChannel,
                               SES_messageElement_t *spiHeaderElement_p,
                               SES_messageElement_t *messageElements_p,
                               SES_messageElement_t **firstElement_p)
{
  uint16_t length = SES_GetElementChainLength(messageElements_p);

  // Set the SPI header fields
  spiHeader_p->lengthResetReadWrite = length |
                                      (resetReadChannel << SES_PORT_SPI_RESET_READ_CHAN_SHIFT) |
                                      (resetWriteChannel << SES_PORT_SPI_RESET_WRITE_CHAN_SHIFT);
  spiHeader_p->lengthResetReadWriteInv = ~spiHeader_p->lengthResetReadWrite;

  // Create the SPI header element
  spiHeaderElement_p->length = sizeof(SES_PORT_spiHeader_t);
  spiHeaderElement_p->data_p = (uint8_t *)spiHeader_p;
  spiHeaderElement_p->next_p = messageElements_p;

  *firstElement_p = spiHeaderElement_p;
}

#ifndef SERVER_SIDE
static void AttachSpiCommand(uint8_t *command_p,
                             SES_messageElement_t *commandElement_p,
                             SES_messageElement_t *messageElements_p,
                             SES_messageElement_t **firstElement_p)
{
  // Set the command value
  *command_p = SES_PORT_SPI_WRITE_CMD;

  // Create the command element
  commandElement_p->length = SES_PORT_SPI_CMD_SIZE;
  commandElement_p->data_p = command_p;
  commandElement_p->next_p = messageElements_p;

  *firstElement_p = commandElement_p;
}
#endif

static void AttachPad(SES_messageElement_t *head_p,
                      void *padData_p,
                      SES_messageElement_t *padElement_p,
                      int padToLength)
{
  int currentLength = SES_GetElementChainLength(head_p);
  SES_messageElement_t *lastElement_p;

  if (currentLength < padToLength) {
    padElement_p->data_p = padData_p;
    padElement_p->length = padToLength - currentLength;
    padElement_p->next_p = NULL;

    lastElement_p = SES_GetLastChainElement(head_p);
    lastElement_p->next_p = padElement_p;
  }
}

static int32_t CountSpiInterfaces(uint8_t *intfCnt_p)
{
  int i;
  uint8_t cnt = 0;

  if (intfCnt_p == NULL)
    return SES_ROUTE_PARAM_ERROR;

  /* Function assumes dataTablesProtectionSem_gp is already taken since
   * it is only called from SES_ROUTE_AddHwInterface.
   */

  for (i = 0; i < SES_MAX_HW_INTERFACES; i++) {
    if (SES_ROUTE_interfaces_g[i].intfType == SES_PORT_spiInterface) {
      cnt++;
    }
  }
  *intfCnt_p = cnt;
  return SES_OK;
}

static void AssembleMessage(SES_messageElement_t *head_p, uint8_t *dest_p) {
  SES_messageElement_t *current_p = head_p;
  uint8_t *u8_p = dest_p;

  while (current_p) {
    memcpy(u8_p, current_p->data_p, current_p->length);
    u8_p += current_p->length;
    current_p = current_p->next_p;
  }
}

#ifndef SERVER_SIDE
#ifndef SIMPLE_ADD_DEVICE
static int32_t GetRemoteSesInterfaces(sesID_t sesId)
{
  int i, rv = SES_OK;
  static SES_interfaceDescriptor_t ethItfs[SES_MAX_INTERFACES];
  char sesItfstr[] = "SES Interface";

  rv = SES_MX_GetInterfaces(sesId, ethItfs, SES_MAX_INTERFACES);
  if ((rv > 0) && (rv <= SES_MAX_INTERFACES)) {
    for (i = 0; i < rv; i++) {
      if (strcmp(sesItfstr, ethItfs[i].name) == 0) {
        SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
                               SES_ROUTE_PROTECTION_TIMEOUT);
        SES_ROUTE_devices_g[sesId].remoteInterfaceHandle = ethItfs[i].handle;
        SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);
        rv = SES_OK;
        break;
      }
    }
  } else {
    rv = SES_ERROR;
  }

  return rv;
}

static int32_t ConfigureFirstSpiForwarding(int32_t intfIndex)
{
  bool configForwarding = false;
  int32_t rv = SES_OK;
  int32_t index;

  SES_PORT_WaitSemaphore(dataTablesProtectionSem_gp,
      SES_ROUTE_PROTECTION_TIMEOUT);
  /* if adding a chained device on a SPI interface update the fork to
   * forward response messages */
  if ((SES_ROUTE_interfaces_g[intfIndex].intfType == SES_PORT_spiInterface) &&
      (SES_ROUTE_interfaces_g[intfIndex].attachedDevices == 2)) {
    configForwarding = true;
  }
  SES_PORT_SignalSemaphore(dataTablesProtectionSem_gp);

  if (configForwarding) {
    /* Add static table entry */
    rv = SES_MX_AddStaticTableEntryEx(
        SES_ROUTE_interfaces_g[intfIndex].firstSesId,   // sesId
        1,                                              // index
        SES_ROUTE_interfaces_g[intfIndex].interfaceMac, // macAddr_p
        NULL,                                           // macMask_p
        SES_DYNTBL_NO_VLAN,                             // vlanID
        0,                                              // vlanMask
        0,                                              // sourceEntry
        0,                                              // override
        0,                                              // sourceOverride
        0,                                              // hsrOrPrpSupervisory
        SES_dynamicTblLookupBasic,                      // lookupType
        0,                                              // portMap
        1,                                              // sendToAE
        0,                                              // danp
        0,                                              // cutThrough
        0,                                              // syntTimestamp
        0,                                              // localTimestamp
        dynamicTblNoSequenceOp,                         // sequenceMgmt
        0,                                              // rxSequenceSet
        SES_DYNTBL_NO_ENTRY,                            // transmitFilter
        SES_DYNTBL_NO_ENTRY,                            // receiveFilter
        &index);                                        // index_p
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device static entry expected "\
        "responses from downstream devices (%d)\n", rv);
      return rv;
    }

    rv = SES_MX_RxSesFramesByMac(
        SES_ROUTE_interfaces_g[intfIndex].firstSesId,
        SES_ROUTE_interfaces_g[intfIndex].interfaceMac,
        0,
        (SES_rxCallback_tp)SES_REMOTE_FORWARD,
        NULL);
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device to forward expected "\
        "responses from downstream devices (%d)\n", rv);
      return rv;
    }

    /* Add static table entry */
    rv = SES_MX_AddStaticTableEntryEx(
      SES_ROUTE_interfaces_g[intfIndex].firstSesId,   // sesId
      1,                                              // index
      bootRomMcastMac_g,                              // macAddr_p
      NULL,                                           // macMask_p
      SES_DYNTBL_NO_VLAN,                             // vlanID
      0,                                              // vlanMask
      0,                                              // sourceEntry
      0,                                              // override
      0,                                              // sourceOverride
      0,                                              // hsrOrPrpSupervisory
      SES_dynamicTblLookupBasic,                      // lookupType
      0,                                              // portMap
      1,                                              // sendToAE
      0,                                              // danp
      0,                                              // cutThrough
      0,                                              // syntTimestamp
      0,                                              // localTimestamp
      dynamicTblNoSequenceOp,                         // sequenceMgmt
      0,                                              // rxSequenceSet
      SES_DYNTBL_NO_ENTRY,                            // transmitFilter
      SES_DYNTBL_NO_ENTRY,                            // receiveFilter
      &index);                                        // index_p
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device static entry expected "\
        "responses from downstream devices (%d)\n", rv);
      return rv;
    }

    rv = SES_MX_RxSesFramesByMac(
        SES_ROUTE_interfaces_g[intfIndex].firstSesId,
        bootRomMcastMac_g,
        0,
        (SES_rxCallback_tp)SES_REMOTE_FORWARD,
        NULL);
    if (rv < 0) {
      DBG_ERROR("Unable to configure first SPI device to forward default "\
        "responses from downstream BOOT ROM (%d)\n", rv);
      return rv;
    }
  }
  return rv;
}

static int32_t SetMacCheckFirmwareVersion(int32_t intfIndex,
                                          uint8_t* macAddress_p,
                                          sesID_t sesId)
{
  bool filterUpdatedForDefault = false;
  int32_t rv;
  void* rebootSem_p;

  /* add expected device MAC to local filter */
  SES_ROUTE_SetDeviceMac(sesId, macAddress_p);
  rv = SES_ROUTE_UpdateFilter(intfIndex,
                              macAddress_p,
                              0,
                              SES_PORT_filterOperationAddSrcMac);
  if (rv < 0) {
    DBG_ERROR("Unable to program MAC filter with expected MAC (%d)\n", rv);
    return rv;
  }

  /* check if SES responds on the expected MAC */
  rv = GetRemoteSesInterfaces(sesId);
  if (rv == SES_ERROR) {
    /* SES didn't respond on the expected MAC,
     * so switch to default MAC address and try again */
    SES_ROUTE_SetDeviceMac(sesId, defaultMac_g);
    rv = SES_ROUTE_UpdateFilter(intfIndex,
                                defaultMac_g,
                                0,
                                SES_PORT_filterOperationAddSrcMac);
    if (rv < 0) {
      DBG_ERROR("Unable to program MAC filter with default MAC (%d)\n", rv);
      return rv;
    }
    filterUpdatedForDefault = true;

    rv = GetRemoteSesInterfaces(sesId);
    if (rv == SES_ERROR) {
      /* SES didn't respond on the default MAC */
#ifdef DISABLE_AUTOMATIC_FW_UPDATE
      /* Could not find target SES and automatic updates are disabled.
       * Can't continue, return error. */
      return SES_DEVICE_NOT_RESPOND;
#else
      /* Could not find target SES and automatic updates are enabled.
       * Attempt to load firmware and then find device. */

      // Check if bootROM is requesting firmware; handle the request if so
      rv = SES_RomRequestImage();
      if (rv == SES_OK) {
        // Boot ROM image requests detected; device is requesting firmware
        // Begin the firmware update process
        rv = SES_ImageUpdatePreprocessor(sesId);
        if (rv < 0) {
          DBG_ERROR("Firmware update failed (%d)\n", rv);
          return rv;
        }
      } else if (rv == SES_TIMEOUT) {
        // Boot ROM image requests not detected; device not found and is not requesting firmware
        return SES_DEVICE_NOT_RESPOND;
      } else {
        // Internal error; propagate it to the caller
        return rv;
      }

      // Allow SES to reboot before proceeding
      rebootSem_p = SES_PORT_CreateSemaphore(0, 1);
      if (rebootSem_p == NULL) {
        DBG_ERROR("Unable to create semaphore for reboot timing\n");
        return SES_ERROR;
      }
      SES_PORT_WaitSemaphore(rebootSem_p, SES_PORT_REBOOT_TIMEOUT);
      SES_PORT_DeleteSemaphore(rebootSem_p);

      // SES now has firmware; establish communication on default MAC
      rv = GetRemoteSesInterfaces(sesId);
      if (rv < 0) {
        DBG_ERROR("Unable to establish communication on default MAC after "\
          "programming (%d)\n", rv);
        return rv;
      }
#endif
    }

    /* SES responded on default MAC */

    // Set expected MAC address
    rv = SES_MX_SetMacAddress(sesId,
                              SES_macPrimary,
                              macAddress_p);
    if (rv < 0) {
      DBG_ERROR("Unable to set SES MAC address (%d)\n", rv);
      return rv;
    }
  }

  /* SES responded on expected MAC or is SPI slave */

  /* If SES is a SPI slave, the only task is set the device MAC address */
  if (SES_ROUTE_interfaces_g[intfIndex].intfType == SES_PORT_spiInterface) {
    rv = SES_MX_SetMacAddress(sesId,
                              SES_macPrimary,
                              macAddress_p);
    if (rv < 0) {
      DBG_ERROR("Unable to set SES MAC address (%d)\n", rv);
      return rv;
    }
  }

#ifndef DISABLE_AUTOMATIC_FW_UPDATE
  rv = SES_CheckFirmwareVersion(sesId);
  if (rv == SES_INVALID_FIRMWARE) {
    rv = SES_ImageUpdatePreprocessor(sesId);
    if (rv != SES_OK) {
      DBG_ERROR("Automatic firmware update failed (%d)\n", rv);
      rv = SES_FIRMWARE_UPDATE_FAILURE;
    } else {

      /* Firmware was updated */
      rebootSem_p = SES_PORT_CreateSemaphore(0, 1);
      if (rebootSem_p == NULL) {
        DBG_ERROR("Unable to create semaphore for automatic firmware update\n");
        return SES_PORT_ERROR;
      }
      /* Allow SES to reboot before we proceed, wait for 250ms */
      SES_PORT_WaitSemaphore(rebootSem_p, SES_PORT_REBOOT_TIMEOUT);
      SES_PORT_DeleteSemaphore(rebootSem_p);
      if (rv != SES_OK) {
        DBG_ERROR("Automatic firmware update failed (%d)\n", rv);
        return SES_PORT_ERROR;
      }

      /* Reestablish communication on default MAC */
      if (!filterUpdatedForDefault) {
        SES_ROUTE_SetDeviceMac(sesId, defaultMac_g);
        rv = SES_ROUTE_UpdateFilter(intfIndex,
                                    defaultMac_g,
                                    0,
                                    SES_PORT_filterOperationAddSrcMac);
        if (rv < 0) {
          DBG_ERROR("Unable to program MAC filter with default MAC (%d)\n", rv);
          return rv;
        }
      }
      rv = GetRemoteSesInterfaces(sesId);
      if (rv < 0) {
        DBG_ERROR("Unable to establish communication on default MAC after "\
          "automatic update (%d)\n", rv);
        return rv;
      }

      /* SES responded to default MAC address. Lets assign new MAC address */
      rv = SES_MX_SetMacAddress(sesId,
                                SES_macPrimary,
                                macAddress_p);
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
