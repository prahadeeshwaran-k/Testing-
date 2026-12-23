/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

// Includes *******************************************************************

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <endian.h>
#include <ftd2xx.h>
#include <libft4222.h>

#include "SES_debug.h"
#include "SES_port_api.h"
#include "SES_PORT_interface.h"
#include "SES_PORT_message_tap.h"
#include "SES_PORT_spi_analysis.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
// We use the FT4222H in configuration mode 0 --> Chipselect == 0
#define CHIP_SELECT                          (0)

// ----------------------------------------------------------------------------
/* Typedefs go here */

typedef struct {
  int initialized;
  void* spiProtectSem;
  FT_HANDLE ftHandle;
  FT_HANDLE ftGpioHandle;
  GPIO_Dir gpioDir[4];
  EVENT_HANDLE hRxEvent;
  pthread_t thread;
  int32_t *rxEnabledSem;
  bool stopThread;
  SES_PORT_SPI_mode_t activeSpiMode;
  uint32_t deviceIndex;
  int chipSelect;
} SES_PORT_spiLinkDescription_t;

// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */
// ----------------------------------------------------------------------------
/* Globals go here */
// ----------------------------------------------------------------------------
/* Static globals go here */

static SES_PORT_spiLinkDescription_t spiLinkDescription_g[SES_PORT_MAX_SPI_LINKS] = { { 0 } };

/* Data structure protection */
static void *dataTableProtectionSem_gp = NULL;
SES_PORT_SpiWriteHook_t *spiWriteHook_gp = NULL;
SES_PORT_SpiHeaderReadHook_t *spiHeaderReadHook_gp = NULL;
SES_PORT_SpiDataReadHook_t *spiDataReadHook_gp = NULL;
// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int GetLinkDescriptionEntry(void);
static void* HandleReceivedMessage(void *data_p);
static int InitDrv(int tblIndex);
static int SpiClose(int tblIndex);
static int SpiRead(int tblIndex, uint16_t readLength, void *dataRx_p);
static void SpiReadWriteReset(int tblIndex, bool isRead);
static int SetThreadHighPriority(pthread_attr_t* threadAttr);
static void* ThreadSpiIrq(void *data);
static void ReleaseEventHandle(EVENT_HANDLE *handle);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
* Initialize the interface
*/
int SES_PORT_SPI_Init(void *param_p,
                      SES_PORT_intfType_t *intfType_p,
                      uint8_t *srcMac)
{
  DWORD numOfDevices;
  FT_STATUS ftStatus;
  int response;
  int intfHandle;
  SES_PORT_ft4222InitParams_t *ft4222InitParams_p =
    (SES_PORT_ft4222InitParams_t*)param_p;
  int32_t rv = SES_PORT_ERROR;

  // Parameter check
  if ((param_p == NULL) || (srcMac == NULL) ||
      (ft4222InitParams_p->spiMode > SES_PORT_SPI_quadMode)) {
    return SES_PORT_INVALID_PARAM;
  }

#ifdef ENABLE_MESSAGE_TAP
  rv = SES_PORT_CreatePcapFile(SES_CAPTURE_FILE);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("Create Pcap file failed, %d\n", rv);
    return SES_PORT_ERROR;
  }
#endif

  if (dataTableProtectionSem_gp == NULL) {
    dataTableProtectionSem_gp = SES_PORT_CreateSemaphore(1, 1);
    if (dataTableProtectionSem_gp == NULL) {
      return SES_PORT_ERROR;
    }
  }

  SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                         SES_PORT_PROTECTION_TIMEOUT);

  intfHandle = GetLinkDescriptionEntry();
  if (intfHandle < SES_PORT_OK) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  spiLinkDescription_g[intfHandle].spiProtectSem =
    SES_PORT_CreateSemaphore(1, 1);
  if (spiLinkDescription_g[intfHandle].spiProtectSem == NULL) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  if (pthread_mutex_init(
        &spiLinkDescription_g[intfHandle].hRxEvent.eMutex, NULL) != 0) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  if (pthread_cond_init(
        &spiLinkDescription_g[intfHandle].hRxEvent.eCondVar, NULL) != 0) {
    pthread_mutex_destroy(&spiLinkDescription_g[intfHandle].hRxEvent.eMutex);
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }
  spiLinkDescription_g[intfHandle].rxEnabledSem = SES_PORT_CreateSemaphore(1, 1);
  
  if (spiLinkDescription_g[intfHandle].rxEnabledSem == NULL) {
    pthread_cond_destroy(&spiLinkDescription_g[intfHandle].hRxEvent.eCondVar);
    pthread_mutex_destroy(&spiLinkDescription_g[intfHandle].hRxEvent.eMutex);
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }
  

  SES_PORT_WaitSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem, SES_PORT_INFINITE_TIMEOUT);

  spiLinkDescription_g[intfHandle].deviceIndex = ft4222InitParams_p->deviceIndex;
  spiLinkDescription_g[intfHandle].chipSelect = CHIP_SELECT;
  spiLinkDescription_g[intfHandle].activeSpiMode = ft4222InitParams_p->spiMode;

  // Check device index
  ftStatus = FT_CreateDeviceInfoList(&numOfDevices);
  if (ftStatus != FT_OK) {
    ReleaseEventHandle(&spiLinkDescription_g[intfHandle].hRxEvent);
    SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  if (spiLinkDescription_g[intfHandle].deviceIndex >= numOfDevices) {
    ReleaseEventHandle(&spiLinkDescription_g[intfHandle].hRxEvent);
    SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);

  response = InitDrv(intfHandle);
  if (response != SES_PORT_OK) {
    ReleaseEventHandle(&spiLinkDescription_g[intfHandle].hRxEvent);
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  spiLinkDescription_g[intfHandle].initialized = 1;
  *intfType_p = SES_PORT_spiInterface;

  SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);

  /* The returned intfHandle will be stored in the handle member
  * of SES_PORT_interfaces_g in the Routing Layer */
  return intfHandle;
}

/**
* Release the interface
*/
int SES_PORT_SPI_Release(int intfHandle)
{
    int rv = SES_PORT_OK;

    SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                           SES_PORT_PROTECTION_TIMEOUT);

    if (!spiLinkDescription_g[intfHandle].initialized) {
      DBG_INFO("SES_PORT_SPI_Release called before Initialization");
      rv = SES_PORT_NOT_INITIALIZED;
    }

    if (rv == SES_PORT_OK) {
      rv = SpiClose(intfHandle);
      if (rv != SES_PORT_OK) {
        rv = SES_PORT_ERROR;
      }
    }

    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);

  return rv;
}

/**
 * Send a message over the appropriate interface
 */
int SES_PORT_SPI_SendMessage(int intfHandle, int size, void *data_p)
{
  int response = SES_PORT_OK;
  FT4222_STATUS ftStatus;
  uint16 sizeTransferred;

  // The following variables are required for QSPI write operations
  static uint8 readData[16];  // A read buffer is required, even if not used
  uint32 sizeOfRead = 0;      // This always remains zero as we don't read here
  uint8 singleWriteBytes = 0; // We send all bytes on multi-line always
  uint16 multiReadBytes = 0;  // We don't read here, hence always zero

  if (!spiLinkDescription_g[intfHandle].initialized) {
    return SES_PORT_NOT_INITIALIZED;
  }

  if (data_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }
  
  if (spiWriteHook_gp) {
    spiWriteHook_gp(intfHandle, &size, &data_p);
  }

  /* SPI header is at data_p + 1 (after the 1-byte command).
   * Swap host byte order to little-endian for transmission over SPI. */
  if (size >= (int)(1 + sizeof(SES_PORT_spiHeader_t))) {
    SES_PORT_spiHeader_t *header_p = (SES_PORT_spiHeader_t *)((uint8_t *)data_p + 1);
    header_p->lengthResetReadWrite = htole16(header_p->lengthResetReadWrite);
    header_p->lengthResetReadWriteInv = htole16(header_p->lengthResetReadWriteInv);
  }

  SES_PORT_WaitSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem,
                         SES_PORT_INFINITE_TIMEOUT);

  // Based on SPI mode, call the appropriate FT4222 write APIs
  if (spiLinkDescription_g[intfHandle].activeSpiMode == SES_PORT_SPI_singleMode) {
    ftStatus = FT4222_SPIMaster_SingleWrite(spiLinkDescription_g[intfHandle].ftHandle,
                                            data_p,
                                            size,
                                            &sizeTransferred,
                                            TRUE);
    if ((ftStatus != FT4222_OK) || (sizeTransferred != size)) {
      response = SES_PORT_ERROR;
    }
  } else if ((spiLinkDescription_g[intfHandle].activeSpiMode == SES_PORT_SPI_dualMode) ||
	           (spiLinkDescription_g[intfHandle].activeSpiMode == SES_PORT_SPI_quadMode)) {
    ftStatus = FT4222_SPIMaster_MultiReadWrite(spiLinkDescription_g[intfHandle].ftHandle,
                                               readData,
                                               data_p,
                                               singleWriteBytes,
                                               size,
                                               multiReadBytes,
                                               &sizeOfRead);
    if (ftStatus != FT4222_OK) {
      response = SES_PORT_ERROR;
    }
  }

  SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
#ifdef ENABLE_MESSAGE_TAP
    if (response == SES_PORT_OK) {
      SES_PORT_LogHeaderlessMessage(SES_CAPTURE_FILE, size, (uint8_t *)data_p);
    }
#endif
  SES_PORT_Free(data_p);

  return response;
}

int32_t SES_PORT_SPI_HandleError(int intfHandle, SES_PORT_interfaceError_t error)
{
  // Recommend actions or active active below
  switch (error) {
    case SES_PORT_errorWriteQOverflow:
      // Also recommend SPI re-transmission
    case SES_PORT_errorBufferBeginWrite:
      // Also recommend SPI re-transmission
    case SES_PORT_errorInvalidHeader:
      // Also recommend correction of SPI header
    case SES_PORT_errorMaxLength:
      // Also recommend reduction of transaction size or review length value
      // in SPI header
      // Requesting SPI write channel reset for any error code above
      SpiReadWriteReset(intfHandle, false); // False for write channel reset
      break;
    default:
      // SES_PORT_errorReadLength - No action
      // SES_PORT_errorWriteLength - No action
      // SES_PORT_errorInvalidCommand - Correct command byte or re-transmit
      // SES_PORT_errorReadQUnderflow - Confirm interrupt request line from device
      // was high when the SPI read transaction was initiated
      // SES_PORT_errorBusError - No action
      // SES_PORT_errorReadQueueDma - No action
      // SES_PORT_errorWriteQueueDma - No action
      // SES_PORT_errorBufferEndWrite - No action, could be used to throttle traffic
      // SES_PORT_errorDmaBlocked - Wait for reset and then re-transmit
      break;
  }

  return SES_PORT_OK;
}

int32_t SES_PORT_SPI_GetInterfaceInfo(char* interfaceInfo_p, uint16_t bufferSize)
{
  DWORD deviceCount, devIndex;
  char description[64];
  int strIndex = 0;
  FT_STATUS ftStatus = FT_CreateDeviceInfoList(&deviceCount);
  if (ftStatus != FT_OK) { return SES_PORT_ERROR; };

  for (devIndex = 0; devIndex < deviceCount; ++devIndex) {
    strIndex += snprintf(interfaceInfo_p + strIndex,
                         bufferSize - strIndex,
                         "%d,",
                         devIndex);
    if (strIndex < 0 || strIndex > (int)bufferSize) { return (SES_PORT_BUF_ERR); }

    ftStatus = FT_GetDeviceInfoDetail(devIndex,
                                      NULL,
                                      NULL,
                                      NULL,
                                      NULL,
                                      NULL,
                                      description,
                                      NULL);
    if (ftStatus != FT_OK) { return SES_PORT_ERROR; }

    strIndex += snprintf(interfaceInfo_p + strIndex,
                         bufferSize - strIndex,
                         "%s;",
                         description);
    if (strIndex < 0 || strIndex > (int)bufferSize) { return (SES_PORT_BUF_ERR); }
  }

  return (SES_PORT_OK);
}

int32_t SES_PORT_SPI_InstallOperationHooks(
    SES_PORT_SpiWriteHook_t *writeHook_p,
    SES_PORT_SpiHeaderReadHook_t *headerReadHook_p,
    SES_PORT_SpiDataReadHook_t * dataReadHook_p)
{
  spiWriteHook_gp = writeHook_p;
  spiHeaderReadHook_gp = headerReadHook_p;
  spiDataReadHook_gp = dataReadHook_p;

  return SES_PORT_OK;
}

int32_t SES_PORT_SPI_EnableReadOperations(int32_t interfaceHandle,
                                          bool enable)
{
  int32_t rv;
  static bool isWaiting;

  /* Validate interfaceHandle before accessing spiLinkDescription_g */
  if ((interfaceHandle < 0) || (interfaceHandle >= SES_PORT_MAX_SPI_LINKS)) {
    return SES_PORT_INVALID_PARAM;
  }

  if (!spiLinkDescription_g[interfaceHandle].initialized) {
    if (enable) {
      // Release ownership of SPI read operations on the interface
      // (Unblock any pending read operations)
      SES_PORT_SignalSemaphore(
        spiLinkDescription_g[interfaceHandle].rxEnabledSem);
      isWaiting = false;
    } else {
      if (isWaiting) {
        return SES_PORT_ERROR; // Already waiting, cannot enable again
      }
      
      // Claim ownership of SPI read operation on the interface
      // (Block until in-progress operation finishes)
      SES_PORT_WaitSemaphore(
        spiLinkDescription_g[interfaceHandle].rxEnabledSem,
        SES_PORT_INFINITE_TIMEOUT);
      isWaiting = true;
    }

    rv = SES_PORT_OK;
  } else {
    rv = SES_PORT_INVALID_PARAM;
  }

  return rv;
}
// End Functions **************************************************************

// Static Functions ***********************************************************

/* Handle SPI message received from the host interface */
static void* HandleReceivedMessage(void *arg_p)
{
  int response = SES_PORT_OK;
  int32_t length;
  void *data_p;
  SES_PORT_spiHeader_t spiHeader;
  uint16_t validation;
  int tblIndex = *(int*)arg_p;

  // Read just the SPI header from the device
  length = sizeof(spiHeader);
  data_p = &spiHeader;
  response = SpiRead(tblIndex, length, data_p);
  
  if (spiHeaderReadHook_gp) {
    spiHeaderReadHook_gp(tblIndex, &length, &data_p);
  }
  
  if (response != SES_PORT_OK) {
    return (void*)(int64_t)response;
  }

  /* Swap little-endian fields received from the device to host byte order. */
  spiHeader.lengthResetReadWrite = le16toh(spiHeader.lengthResetReadWrite);
  spiHeader.lengthResetReadWriteInv = le16toh(spiHeader.lengthResetReadWriteInv);

  // Validate the header
  validation = spiHeader.lengthResetReadWrite ^ spiHeader.lengthResetReadWriteInv;
  if (validation != 0xFFFF) {
    SpiReadWriteReset(tblIndex, true); // True for read channel reset
    return (void*)(int64_t)SES_PORT_ERROR;
  }

  /* If the upper 4 bits of the length/reset field match the transfer type from
   * layout v0 of the transaction header, treat the header like a v0 header and
   * apply the v0 header length mask instead of the current v1 mask. */
  if ((spiHeader.lengthResetReadWrite >> 12) == SES_PORT_SPI_TRANSFER_TYPE)
    length = spiHeader.lengthResetReadWrite & SES_PORT_SPI_LENGTH_MASK_SHORT;
  else
    length = spiHeader.lengthResetReadWrite & SES_PORT_SPI_LENGTH_MASK;

  if (length > SES_PORT_SPI_MAX_TRANSACTION_LENGTH) {
    SpiReadWriteReset(tblIndex, true);
    return (void*)(int64_t)SES_PORT_ERROR;
  }
  
  // Don't process zero-length transactions
  if (length == 0) {
    return (void*)(int64_t)SES_PORT_OK;
  }

  // Allocate a buffer for the retrieved data
  response = SES_PORT_Malloc((void **)&data_p, length);
  if (response != SES_PORT_OK) {
    return (void*)(int64_t)SES_PORT_ERROR;
  }

  // Read the message from the device
  response = SpiRead(tblIndex, length, data_p);
  if (spiDataReadHook_gp) {
    spiDataReadHook_gp(tblIndex, &length, &data_p);
  }
  
  if (response != SES_PORT_OK) {
    SES_PORT_Free(data_p);
    return (void*)(int64_t)response;
  }

  // Relay the message to the driver
  response = SES_ReceiveMessage(tblIndex,
                                SES_PORT_spiInterface,
                                length,
                                (void *)data_p,
                                (-1),
                                (0),
                                NULL);
  // Free the Rx buffer
  SES_PORT_Free(data_p);
  return NULL;
}

static void SpiReadWriteReset(int tblIndex, bool read)
{
  uint32_t size = 5; // total bytes
  SES_PORT_spiHeader_t spiHeader;
  uint8_t *data_p = NULL;
  int response = SES_PORT_OK;

  response = SES_PORT_Malloc((void**)&data_p, size);
  if (response != SES_PORT_OK) {
    return;
  }

  data_p[0] = SES_PORT_SPI_WRITE_CMD;
  if (read == false) {
    spiHeader.lengthResetReadWrite = SES_PORT_SPI_RESET_WRITE_CHAN;
    spiHeader.lengthResetReadWriteInv = ~spiHeader.lengthResetReadWrite;
  } else {
    spiHeader.lengthResetReadWrite = SES_PORT_SPI_RESET_READ_CHAN;
    spiHeader.lengthResetReadWriteInv = ~spiHeader.lengthResetReadWrite;
  }
  memcpy(&data_p[1], &spiHeader, sizeof(SES_PORT_spiHeader_t));
  SES_PORT_SPI_SendMessage(tblIndex, size, data_p);
}

/* Initialize the SPI driver */
static int InitDrv(int tblIndex)
{
  int rv = 0;
  uint32_t locationA = 0;
  uint32_t locationB = 0;
  FT_STATUS ftStatus = 0;
  FT4222_SPIClock spiClock = CLK_DIV_4;
  SES_PORT_threadData_t* thStruct_p;
  pthread_attr_t threadAttr;

  if ((spiLinkDescription_g[tblIndex].activeSpiMode != SES_PORT_SPI_singleMode) &&
      (spiLinkDescription_g[tblIndex].activeSpiMode != SES_PORT_SPI_dualMode)   &&
      (spiLinkDescription_g[tblIndex].activeSpiMode != SES_PORT_SPI_quadMode)) {
    return SES_PORT_ERROR;
  }

  locationA = spiLinkDescription_g[tblIndex].deviceIndex;
  locationB = spiLinkDescription_g[tblIndex].deviceIndex + 1;

  ftStatus = FT_Open(locationA, &spiLinkDescription_g[tblIndex].ftHandle);
  if (ftStatus != FT_OK) {
    return SES_PORT_ERROR;
  }

  /* Initialize the FT4222H as an SPI master */
  if (spiLinkDescription_g[tblIndex].activeSpiMode != SES_PORT_SPI_singleMode) {
    spiClock = CLK_DIV_16;
  }
  ftStatus = FT4222_SPIMaster_Init(spiLinkDescription_g[tblIndex].ftHandle,
                                   (FT4222_SPIMode)spiLinkDescription_g[tblIndex].activeSpiMode,
                                   spiClock,
                                   CLK_IDLE_LOW,
                                   CLK_LEADING,
                                   0x01);
  if (ftStatus != FT_OK) {
    return SES_PORT_ERROR;
  }

  /* open the device and get a handle for subsequent accesses */
  ftStatus = FT_Open(locationB, &spiLinkDescription_g[tblIndex].ftGpioHandle);
  if (ftStatus !=  FT_OK) {
    return SES_PORT_ERROR;
  }

  /* send notification while there is an interrupt */
  ftStatus = FT_SetEventNotification(spiLinkDescription_g[tblIndex].ftGpioHandle,
                                     FT_EVENT_RXCHAR,
                                     (PVOID)(&spiLinkDescription_g[tblIndex].hRxEvent));
  if (ftStatus != FT_OK) {
    DBG_INFO("FT_SetEventNotification failed!\n");
    return SES_PORT_ERROR;
  }

  // disable SuspendOut
  FT4222_SetSuspendOut(spiLinkDescription_g[tblIndex].ftGpioHandle, 0);

  // Enable interrupt
  FT4222_SetWakeUpInterrupt(spiLinkDescription_g[tblIndex].ftGpioHandle, 1);

  spiLinkDescription_g[tblIndex].gpioDir[0] = GPIO_INPUT;
  spiLinkDescription_g[tblIndex].gpioDir[1] = GPIO_INPUT;
  spiLinkDescription_g[tblIndex].gpioDir[2] = GPIO_INPUT;
  spiLinkDescription_g[tblIndex].gpioDir[3] = GPIO_INPUT;

  // master initialize
  FT4222_GPIO_Init(spiLinkDescription_g[tblIndex].ftGpioHandle,
                   spiLinkDescription_g[tblIndex].gpioDir);

  /* Set software trigger conditions on the GPIO interrupt pin */
  FT4222_GPIO_SetInputTrigger(spiLinkDescription_g[tblIndex].ftGpioHandle,
                              GPIO_PORT3,
                              (GPIO_Trigger)GPIO_TRIGGER_RISING);

  if (SES_PORT_Malloc((void**)&thStruct_p,
                      sizeof(SES_PORT_threadData_t)) != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }

  thStruct_p->drvHdlIdx = tblIndex;

  spiLinkDescription_g[tblIndex].stopThread = false;

  pthread_attr_init(&threadAttr);
  rv = SetThreadHighPriority(&threadAttr);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("SetThreadHighPriority failed!\n");
  }

  rv = pthread_create(&spiLinkDescription_g[tblIndex].thread,
                      &threadAttr,
                      ThreadSpiIrq,
                      thStruct_p);

  pthread_attr_destroy(&threadAttr);

  if (rv != 0) {
    SES_PORT_Free(thStruct_p);
    FT4222_UnInitialize(spiLinkDescription_g[tblIndex].ftHandle);
    FT_Close(spiLinkDescription_g[tblIndex].ftHandle);
    FT4222_UnInitialize(spiLinkDescription_g[tblIndex].ftGpioHandle);
    FT_Close(spiLinkDescription_g[tblIndex].ftGpioHandle);
    return SES_PORT_THREAD_FAIL;
  }

  return SES_PORT_OK;
}

static int SetThreadHighPriority(pthread_attr_t* threadAttr)
{
  struct sched_param schedParam;
  int threadPolicy;
  int rv = 0;

  rv = pthread_attr_getschedparam (threadAttr, &schedParam);
  rv |= pthread_attr_getschedpolicy(threadAttr, &threadPolicy);
  schedParam.sched_priority = sched_get_priority_max(threadPolicy);
  rv |= pthread_attr_setschedparam(threadAttr, &schedParam);

  return ((rv == 0) ? SES_PORT_OK : SES_PORT_ERROR);
}

/* Read Buffer from SPI slave */
static int SpiRead(int tblIndex, uint16_t readLength, void *dataRx_p)
{
  int response = SES_PORT_OK;
  uint16_t transactionLength;
  uint8_t *txFrame_p = NULL;
  uint8_t *rxFrame_p = NULL;
  uint16 bytesTransferred;
  uint32 bytesTransferredMulti;
  FT4222_STATUS ftStatus;

  // The following variables are required for QSPI read operations
  uint8 singleWriteBytes = 0; // We send all bytes on multi-line always
  uint16 multiWriteBytes = 1; // At the least we will write 1 byte "read" command

  // Compute the SPI transaction length
  // Round up to block boundary and compensate for command
  transactionLength = readLength + SES_PORT_SPI_BLOCK_LENGTH - 1;
  transactionLength &= ~(SES_PORT_SPI_BLOCK_LENGTH - 1);
  transactionLength += SES_PORT_SPI_CMD_SIZE;

  // Allocate Tx and Rx buffers
  response = SES_PORT_Malloc((void **)&txFrame_p, transactionLength);
  if (response != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }
  response = SES_PORT_Malloc((void **)&rxFrame_p, transactionLength);
  if (response != SES_PORT_OK) {
    (void)SES_PORT_Free(txFrame_p);
    return SES_PORT_ERROR;
  }

  // Build Tx message (just command)
  txFrame_p[0] = SES_PORT_SPI_READ_CMD;
  memset(txFrame_p + SES_PORT_SPI_CMD_SIZE, 0x0, transactionLength - SES_PORT_SPI_CMD_SIZE);

  SES_PORT_WaitSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem,
                         SES_PORT_INFINITE_TIMEOUT);

  // Based on SPI mode, call the appropriate FT4222 read APIs
  if (spiLinkDescription_g[tblIndex].activeSpiMode == SES_PORT_SPI_singleMode) {
    ftStatus = FT4222_SPIMaster_SingleReadWrite(spiLinkDescription_g[tblIndex].ftHandle,
                                                rxFrame_p,
                                                txFrame_p,
                                                transactionLength,
                                                &bytesTransferred,
                                                TRUE);
    if ((ftStatus != FT4222_OK) || (bytesTransferred != transactionLength)) {
		  response = SES_PORT_ERROR;
	  }
  } else if ((spiLinkDescription_g[tblIndex].activeSpiMode == SES_PORT_SPI_dualMode) ||
	           (spiLinkDescription_g[tblIndex].activeSpiMode == SES_PORT_SPI_quadMode)) {
    ftStatus = FT4222_SPIMaster_MultiReadWrite(spiLinkDescription_g[tblIndex].ftHandle,
                                               rxFrame_p,
                                               txFrame_p,
                                               singleWriteBytes,
                                               multiWriteBytes,
                                               transactionLength,
                                               &bytesTransferredMulti);
    if ((ftStatus != FT4222_OK) || (bytesTransferredMulti != transactionLength)) {
		  response = SES_PORT_ERROR;
	  }
  }

  SES_PORT_SignalSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem);

  // Release the Tx buffer
  if (SES_PORT_Free(txFrame_p) != SES_PORT_OK) {
	  (void)SES_PORT_Free(rxFrame_p);
	  response = SES_PORT_ERROR;
  }

  // Copy the read data to the caller's buffer
  memcpy(dataRx_p, rxFrame_p + SES_PORT_SPI_CMD_SIZE, readLength);

  // Release the Rx buffer
  if (SES_PORT_Free(rxFrame_p) != SES_PORT_OK) {
    response = SES_PORT_ERROR;
  }

  return response;
}

/*
 * Thread waiting for the interrupt and to handle the received message
 */
static void* ThreadSpiIrq(void *data)
{
  uint32_t value;
  int portIdx = 3;
  struct timespec ts;
  SES_PORT_threadData_t thdStruct;
  pthread_t readThread;
  int rv = 0;
  void* res = NULL;

  SES_PORT_threadData_t* thStruct_p = (SES_PORT_threadData_t*)data;
  memcpy(&thdStruct, thStruct_p, sizeof(SES_PORT_threadData_t));
  SES_PORT_Free(thStruct_p);

  if (pthread_mutex_lock(
        &spiLinkDescription_g[thdStruct.drvHdlIdx].hRxEvent.eMutex) != 0) {
    DBG_ERROR("Failed acquiring read mutex!\n");
    return (void*) SES_PORT_ERROR;
  }
  while (!spiLinkDescription_g[thdStruct.drvHdlIdx].stopThread) {

    //wait one sec, if no msg received check if thread was stopped
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += 5;

    if ((pthread_cond_timedwait(&spiLinkDescription_g[thdStruct.drvHdlIdx].hRxEvent.eCondVar,
                               &spiLinkDescription_g[thdStruct.drvHdlIdx].hRxEvent.eMutex,
                               &ts) == 0) &&
        (FT4222_GPIO_Read(spiLinkDescription_g[thdStruct.drvHdlIdx].ftGpioHandle,
                         (GPIO_Port)portIdx,
                         &value) == FT4222_OK) &&
        (value)) {
      // Claim ownership of SPI read operations on the interface (Block until in-progress operation finishes)
      SES_PORT_WaitSemaphore(
        spiLinkDescription_g[thdStruct.drvHdlIdx].rxEnabledSem,
        SES_PORT_INFINITE_TIMEOUT);
      
      // Got the interrupt, now go and get the message from SES
      rv = pthread_create(&readThread,
                         NULL,
                         HandleReceivedMessage,
                         &thdStruct.drvHdlIdx);
      if(rv == 0){
         rv = pthread_join(readThread, &res);
      }
      
      // Release ownership of SPI read operations on the interface (Unblock any pending read operations)
      SES_PORT_SignalSemaphore(
        spiLinkDescription_g[thdStruct.drvHdlIdx].rxEnabledSem);
    }

  }
  pthread_mutex_unlock(&spiLinkDescription_g[thdStruct.drvHdlIdx].hRxEvent.eMutex);

  return (void*) SES_PORT_OK;
}

/* Get free (uninitialized) link description entry */
static int GetLinkDescriptionEntry(void)
{
  int i;
  for (i = 0; i < SES_PORT_MAX_SPI_LINKS; ++i) {
    if (spiLinkDescription_g[i].initialized == 0) {
      return (i);
    }
  }

  return (-1);
}

/* Close the SPI driver */
static int SpiClose(int tblIndex)
{
  FT_STATUS ftStatus = 0;
  int rv;

  if (spiLinkDescription_g[tblIndex].ftHandle == NULL) {
    DBG_INFO("SpiClose called with invalid handle");
    return SES_PORT_INVALID_PARAM;
  }

  // Request the thread to stop, wake up the thread, then join
  spiLinkDescription_g[tblIndex].stopThread = true;
  pthread_cond_signal(&spiLinkDescription_g[tblIndex].hRxEvent.eCondVar);
  rv = pthread_join(spiLinkDescription_g[tblIndex].thread, NULL);

  // Return 0 if join
  if (rv != 0) {
    return SES_PORT_ERROR;
  }

  ReleaseEventHandle(&spiLinkDescription_g[tblIndex].hRxEvent);

  // Disable interrupt
  FT4222_SetWakeUpInterrupt(spiLinkDescription_g[tblIndex].ftGpioHandle, 0);

  ftStatus = FT4222_UnInitialize(spiLinkDescription_g[tblIndex].ftHandle);
  if (ftStatus != FT4222_OK) {
    return SES_PORT_ERROR;
  }

  ftStatus = FT_Close(spiLinkDescription_g[tblIndex].ftHandle);
  if (ftStatus != FT_OK) {
    return SES_PORT_ERROR;
  }

  ftStatus = FT4222_UnInitialize(spiLinkDescription_g[tblIndex].ftGpioHandle);
  if (ftStatus != FT4222_OK) {
    return SES_PORT_ERROR;
  }

  ftStatus = FT_Close(spiLinkDescription_g[tblIndex].ftGpioHandle);
  if (ftStatus != FT_OK) {
    return SES_PORT_ERROR;
  }

  SES_PORT_WaitSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem,
                         SES_PORT_PROTECTION_TIMEOUT);
  memset(&spiLinkDescription_g[tblIndex], 0, sizeof(SES_PORT_spiLinkDescription_t));
  SES_PORT_SignalSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem);

  return SES_PORT_OK;
}

static void ReleaseEventHandle(EVENT_HANDLE *handle)
{
  pthread_mutex_destroy(&handle->eMutex);
  pthread_cond_destroy(&handle->eCondVar);
}

// End Static Functions *******************************************************
