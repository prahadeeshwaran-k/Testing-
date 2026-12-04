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
#include <stdlib.h>

#include "SES_debug.h"
#include "SES_port_api.h"
#include "SES_PORT_interface.h"
#include "SES_PORT_message_tap.h"
#include "SES_PORT_spi_analysis.h"

#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <linux/gpio.h>
#include <pthread.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#include <dirent.h>
#include <gpiod.h>

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* General Defines */
#define POSIX_PATH_MAX                       (256+3)

/* SPI CONFIG */
#define SPI_BITS_PER_WORD 8

#define SPIDEV_PATH   "/dev/"
#define SPIDEV_PREFIX "spi"
// ----------------------------------------------------------------------------
/* Typedefs go here */

typedef struct {
  bool initialized;
  void* spiProtectSem;
  bool stopThread;
  int spiDev;
  struct gpiod_chip* gpioPin;
  uint32_t pinNumber;
  uint32_t mode;
  uint32_t speed;
  pthread_t thread;
  int32_t *rxEnabledSem;
  SES_PORT_SPI_mode_t spiMode;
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

/* SPI operation hook function pointers */
SES_PORT_SpiWriteHook_t *spiWriteHook_gp = NULL;
SES_PORT_SpiHeaderReadHook_t *spiHeaderReadHook_gp = NULL;
SES_PORT_SpiDataReadHook_t *spiDataReadHook_gp = NULL;
// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int GetNextEntryAvailable(void);
static int ReadMessage(int tblIndex);
static int SpiRead(int tblIndex, uint16_t readLength, void *dataRx_p);
static void SpiReadWriteReset(int tblIndex, bool read);
static void* ThreadSpiRecv(void *data);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
* Initialize the interface
*/
int SES_PORT_SPI_Init(void *param_p,
                      SES_PORT_intfType_t *intfType_p,
                      uint8_t *srcMac)
{
  int intfHandle = 0;
  uint32_t tempU32 = 0;
  char buffer[POSIX_PATH_MAX] = {0};
  const char *portNumber_p = 0;
  int32_t rv = SES_PORT_ERROR;

  SES_PORT_SpidevInitParams_t* initParams_p = param_p;

  // Parameter check
  if ((initParams_p == NULL) || (initParams_p->gpioPin == NULL)) {
    return SES_PORT_INVALID_PARAM;
  }

#ifdef ENABLE_MESSAGE_TAP
  rv = SES_PORT_CreatePcapFile(SES_CAPTURE_FILE);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("Create Pcap file failed, %d", rv);
    return SES_PORT_ERROR;
  }
#endif

  // First call, initialize the semaphore
  if (dataTableProtectionSem_gp == NULL) {
    dataTableProtectionSem_gp = SES_PORT_CreateSemaphore(1, 1);
    if (dataTableProtectionSem_gp == NULL) {
      return SES_PORT_ERROR;
    }
  }

  SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                         SES_PORT_PROTECTION_TIMEOUT);

  intfHandle = GetNextEntryAvailable();
  if (intfHandle < SES_PORT_OK) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  // Create semaphore that will manage the SPI DEV access
  spiLinkDescription_g[intfHandle].spiProtectSem = SES_PORT_CreateSemaphore(1, 1);
  if (spiLinkDescription_g[intfHandle].spiProtectSem == NULL) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }
  
  spiLinkDescription_g[intfHandle].rxEnabledSem = SES_PORT_CreateSemaphore(1, 1);
  if (spiLinkDescription_g[intfHandle].rxEnabledSem == NULL) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  // Open SPI INT pin PATH:pinNumber
  strcpy(buffer, initParams_p->gpioPin);
  strtok(buffer, ":");
  portNumber_p = strtok(NULL, ":");
  if(portNumber_p == NULL) {
    printf("Invalid GPIO port number\n");
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  spiLinkDescription_g[intfHandle].pinNumber = atoi(portNumber_p);
  spiLinkDescription_g[intfHandle].gpioPin = gpiod_chip_open(buffer);
  if(spiLinkDescription_g[intfHandle].gpioPin == NULL) {
     SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  // Open SPI DEV
  spiLinkDescription_g[intfHandle].spiDev = open(initParams_p->spiDevice, O_RDWR);
  if(spiLinkDescription_g[intfHandle].spiDev < 0) {
     SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  // Apply SPI Setup
  tempU32 = SPI_MODE_0;

  spiLinkDescription_g[intfHandle].spiMode = initParams_p->spiMode;
  if(spiLinkDescription_g[intfHandle].spiMode == SES_PORT_SPI_dualMode){
    tempU32 |= (SPI_TX_DUAL| SPI_RX_DUAL);
  } else if(spiLinkDescription_g[intfHandle].spiMode == SES_PORT_SPI_quadMode){
    tempU32 |= (SPI_TX_QUAD| SPI_RX_QUAD);
  }

  if(ioctl(spiLinkDescription_g[intfHandle].spiDev, SPI_IOC_WR_MODE32, &tempU32) < 0) {
     SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  tempU32 = 0;
  if(ioctl(spiLinkDescription_g[intfHandle].spiDev, SPI_IOC_WR_LSB_FIRST , &tempU32) < 0) {
     SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  if(ioctl(spiLinkDescription_g[intfHandle].spiDev, SPI_IOC_WR_MAX_SPEED_HZ , &initParams_p->speed) < 0) {
     SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }
  spiLinkDescription_g[intfHandle].speed = initParams_p->speed;

  // Create thread that will wait SPI INT to trigger read on SPI DEV
  SES_PORT_threadData_t* threadData =0;
  if(SES_PORT_Malloc((void**)&threadData, sizeof(SES_PORT_threadData_t)))
  {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  threadData->drvHdlIdx = intfHandle;
  pthread_create(&spiLinkDescription_g[intfHandle].thread, NULL, ThreadSpiRecv, threadData);

  spiLinkDescription_g[intfHandle].initialized = true;
  SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);

  *intfType_p = SES_PORT_spiInterface;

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

  if(!spiLinkDescription_g[intfHandle].initialized) {
    return SES_PORT_NOT_INITIALIZED;
  }

  // Request the thread to stop
  spiLinkDescription_g[intfHandle].stopThread = true;

  rv = pthread_join(spiLinkDescription_g[intfHandle].thread, NULL);

  // Return 0 if join
  if (rv != 0) {
    return SES_PORT_ERROR;
  }

  SES_PORT_WaitSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem, SES_PORT_PROTECTION_TIMEOUT);

  gpiod_chip_close(spiLinkDescription_g[intfHandle].gpioPin);
  close(spiLinkDescription_g[intfHandle].spiDev);

  SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);

  rv = SES_PORT_DeleteSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
  if (rv != 0) {
    return SES_PORT_ERROR;
  }

  SES_PORT_WaitSemaphore(dataTableProtectionSem_gp, SES_PORT_PROTECTION_TIMEOUT);
  memset(&spiLinkDescription_g[intfHandle], 0, sizeof(SES_PORT_spiLinkDescription_t));
  SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);

  return SES_PORT_OK;
}

/**
 * Send a message over the appropriate interface
 */
int SES_PORT_SPI_SendMessage(int intfHandle, int size, void *data_p)
{
  int response = SES_PORT_OK;
  struct spi_ioc_transfer message = {0};

  if (!spiLinkDescription_g[intfHandle].initialized) {
    return SES_PORT_NOT_INITIALIZED;
  }

  if (spiLinkDescription_g[intfHandle].stopThread) {
    return SES_PORT_NOT_INITIALIZED;
  }

  if (data_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }
  
  if (spiWriteHook_gp) {
    spiWriteHook_gp(intfHandle, &size, &data_p);
  }

  message.tx_buf = (uint64_t)data_p;
  message.rx_buf = 0; // Dropped
  message.len = size;
  message.bits_per_word = SPI_BITS_PER_WORD;
  message.speed_hz = spiLinkDescription_g[intfHandle].speed;

  if (spiLinkDescription_g[intfHandle].spiMode == SES_PORT_SPI_dualMode) {
    message.tx_nbits = 2;
  } else if (spiLinkDescription_g[intfHandle].spiMode == SES_PORT_SPI_quadMode) {
    message.tx_nbits = 4;
  }

  SES_PORT_WaitSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem, SES_PORT_INFINITE_TIMEOUT);
  if (ioctl(spiLinkDescription_g[intfHandle].spiDev, SPI_IOC_MESSAGE(1), &message) < 0) {
    response = SES_PORT_ERROR;
  }

#ifdef ENABLE_MESSAGE_TAP
  if (response == SES_PORT_OK) {
    SES_PORT_LogHeaderlessMessage(SES_CAPTURE_FILE, size, (uint8_t *)data_p);
  }
#endif
  SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
  SES_PORT_Free(data_p);

  return response;
}

int SES_PORT_SPI_HandleError(int intfHandle,
                             SES_PORT_interfaceError_t error)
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
  interfaceInfo_p[0] = '\0';
  struct dirent* file_p = 0;
  DIR *dirp = opendir(SPIDEV_PATH);
  if(dirp == 0)
    return SES_PORT_ERROR;

  while ((file_p = readdir(dirp)) != NULL){
    if(strncmp(file_p->d_name, SPIDEV_PREFIX, sizeof(SPIDEV_PREFIX)-1) == 0){
      if(bufferSize > strlen(file_p->d_name) + sizeof(SPIDEV_PATH)){
        strcat(interfaceInfo_p, SPIDEV_PATH);
        strcat(interfaceInfo_p, file_p->d_name);
        strcat(interfaceInfo_p, ",");
        bufferSize -= strlen(file_p->d_name) + sizeof(SPIDEV_PATH);
      }
    }
  }
  (void)closedir(dirp);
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
static int ReadMessage(int tblIndex)
{
  int response = SES_PORT_OK;
  int32_t length;
  SES_PORT_spiHeader_t spiHeader;
  uint16_t validation;
  void* data_p = NULL;
  
  // Read just the SPI header from the device
  length = sizeof(spiHeader);
  data_p = &spiHeader;
  response = SpiRead(tblIndex, length, data_p);
  
  if (spiHeaderReadHook_gp) {
    spiHeaderReadHook_gp(tblIndex, &length, &data_p);
  }
  
  if (response != SES_PORT_OK) {
    return response;
  }

  // Validate the header
  validation = spiHeader.lengthResetReadWrite ^ spiHeader.lengthResetReadWriteInv;
  if (validation != 0xFFFF) {
    SpiReadWriteReset(tblIndex, true); // True for read channel reset
    return SES_PORT_ERROR;
  }

  /* If the upper 4 bits of the length/reset field match the transfer type from
   * layout v0 of the transaction header, treat the header like a v0 header and
   * apply the v0 header length mask instead of the current v1 mask. */
  if ((spiHeader.lengthResetReadWrite >> 12) == SES_PORT_SPI_TRANSFER_TYPE)
    length = spiHeader.lengthResetReadWrite & SES_PORT_SPI_LENGTH_MASK_SHORT;
  else
    length = spiHeader.lengthResetReadWrite & SES_PORT_SPI_LENGTH_MASK;
  
  if (length > SES_PORT_SPI_MAX_TRANSACTION_LENGTH) {
    SpiReadWriteReset(tblIndex, true); // True for read channel reset
    return SES_PORT_ERROR;
  }

  // Don't process zero-length transactions 
  if (length == 0) {
    return SES_PORT_OK;
  }

  // Allocate a buffer for the retrieved data
  response = SES_PORT_Malloc((void **)&data_p, length);
  if (response != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }

  // Read the message from the device
  response = SpiRead(tblIndex, length, data_p);

  if (spiDataReadHook_gp) {
    spiDataReadHook_gp(tblIndex, &length, &data_p);
  }
  
  if (response != SES_PORT_OK) {
    SES_PORT_Free(data_p);
    return response;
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

  return response;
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

/* Read Buffer from SPI slave */
static int SpiRead(int tblIndex, uint16_t readLength, void *dataRx_p)
{
  int response = SES_PORT_OK;
  uint16_t transactionLength;
  uint8_t *txFrame_p = NULL;
  uint8_t *rxFrame_p = NULL;
  struct spi_ioc_transfer message = {0};

  // Compute the SPI transaction length
  // Round tx length up to block boundary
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

  message.tx_buf = (uint64_t) txFrame_p;
  message.rx_buf = (uint64_t) rxFrame_p;
  message.len = transactionLength;
  message.bits_per_word = SPI_BITS_PER_WORD;
  message.speed_hz = spiLinkDescription_g[tblIndex].speed;
  if(spiLinkDescription_g[tblIndex].spiMode == SES_PORT_SPI_dualMode){
    message.tx_nbits = 2;
    message.rx_nbits = 2;
  } else if(spiLinkDescription_g[tblIndex].spiMode == SES_PORT_SPI_quadMode){
    message.tx_nbits = 4;
    message.rx_nbits = 4;
  }

  SES_PORT_WaitSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem,
                         SES_PORT_INFINITE_TIMEOUT);

  if (ioctl(spiLinkDescription_g[tblIndex].spiDev, SPI_IOC_MESSAGE(1), &message) < 0) {
    response = SES_PORT_ERROR;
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
static void* ThreadSpiRecv(void *data)
{
  uint32_t ret = SES_PORT_OK;
  SES_PORT_threadData_t thdStruct;
  struct gpiod_request_config *req_cfg = NULL;
  struct gpiod_line_request *request = NULL;
  struct gpiod_line_settings *settings= NULL;
  struct gpiod_line_config *line_cfg= NULL;

  SES_PORT_threadData_t* thStruct_p = (SES_PORT_threadData_t*)data;
  if (thStruct_p == NULL) {
    return (void*)(int64_t)SES_PORT_ERROR;
  }
  memcpy(&thdStruct, thStruct_p, sizeof(SES_PORT_threadData_t));
  SES_PORT_Free(thStruct_p);

   // Open switch line for input
  settings = gpiod_line_settings_new();
  if(!settings)
  {
    printf("Error: gpiod_line_settings_new failed\n");
    ret = SES_PORT_ERROR;
    goto gpio_free;
  }
  gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_INPUT);

  line_cfg = gpiod_line_config_new();
  if(!line_cfg)
  {
    printf("Error: gpiod_line_config_new failed\n");
    ret = SES_PORT_ERROR;
    goto gpio_free;
  }
  gpiod_line_config_add_line_settings(line_cfg,
                                      &spiLinkDescription_g[thdStruct.drvHdlIdx].pinNumber,
                                      1,
                                      settings);

  req_cfg = gpiod_request_config_new();
  if(!req_cfg)
  {
    printf("Error: gpiod_request_config_new failed\n");
    ret = SES_PORT_ERROR;
    goto gpio_free;
  }
  gpiod_request_config_set_consumer(req_cfg, "seshost spi interrupt");

  request = gpiod_chip_request_lines(spiLinkDescription_g[thdStruct.drvHdlIdx].gpioPin, req_cfg, line_cfg);

  while (request && !spiLinkDescription_g[thdStruct.drvHdlIdx].stopThread) {
    if(gpiod_line_request_get_value(request,
                                    spiLinkDescription_g[thdStruct.drvHdlIdx].pinNumber) == 1)
    {
      // Claim ownership of SPI read operation on the interface
      SES_PORT_WaitSemaphore(
        spiLinkDescription_g[thdStruct.drvHdlIdx].rxEnabledSem,
        SES_PORT_INFINITE_TIMEOUT);

      ReadMessage(thdStruct.drvHdlIdx);
      
      SES_PORT_SignalSemaphore(
        spiLinkDescription_g[thdStruct.drvHdlIdx].rxEnabledSem);
    }

    // Wait 100us
    usleep(100);
  }

gpio_free:
  gpiod_request_config_free(req_cfg);
  gpiod_line_config_free(line_cfg);
  gpiod_line_settings_free(settings);
  gpiod_line_request_release(request);

  return (void*)(int64_t)ret;
}

/* Get free (uninitialized) link description entry */
static int GetNextEntryAvailable(void)
{
  int i;
  for (i = 0; i < SES_PORT_MAX_SPI_LINKS; ++i) {
    if (spiLinkDescription_g[i].initialized == false) {
      return (i);
    }
  }

  return (-1);
}

// End Static Functions *******************************************************
