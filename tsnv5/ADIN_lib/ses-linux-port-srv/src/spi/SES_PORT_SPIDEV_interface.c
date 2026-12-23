/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

#define _GNU_SOURCE /* for O_CLOEXEC */

// Includes *******************************************************************

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <endian.h>
#include <errno.h>

#include "SES_debug.h"
#include "SES_port_api.h"
#include "SES_PORT_interface.h"
#include "SES_PORT_message_tap.h"
#include "SES_PORT_spi_analysis.h"

#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <pthread.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#include <dirent.h>

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* Toggle Logging Here */
#define ENABLE_SPI_LOGGING 0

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
  int gpioFd;            /* sysfs value descriptor */
  uint32_t pinNumber;    /* numeric GPIO line */
  uint32_t mode;
  uint32_t speed;
  pthread_t thread;
  int32_t *rxEnabledSem;
  SES_PORT_SPI_mode_t spiMode;
} SES_PORT_spiLinkDescription_t;

// ----------------------------------------------------------------------------
/* Enumerations go here */


/*===================================================================
 *  Optional definitions for newer kernel headers
 *===================================================================*/
#ifndef SPI_TX_DUAL
#define SPI_TX_DUAL   (1 << 0)
#endif
#ifndef SPI_RX_DUAL
#define SPI_RX_DUAL   (1 << 1)
#endif
#ifndef SPI_TX_QUAD
#define SPI_TX_QUAD   (1 << 2)
#endif
#ifndef SPI_RX_QUAD
#define SPI_RX_QUAD   (1 << 3)
#endif
#ifndef SPI_IOC_WR_MODE32
#define SPI_IOC_WR_MODE32   _IOW(SPI_IOC_MAGIC, 5, __u32)
#endif


// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************

static SES_PORT_spiLinkDescription_t spiLinkDescription_g[SES_PORT_MAX_SPI_LINKS] = { 
    { .gpioFd = -1 } 
};

/* Data structure protection */
static void *dataTableProtectionSem_gp = NULL;

/* SPI operation hook function pointers */
SES_PORT_SpiWriteHook_t *spiWriteHook_gp = NULL;
SES_PORT_SpiHeaderReadHook_t *spiHeaderReadHook_gp = NULL;
SES_PORT_SpiDataReadHook_t *spiDataReadHook_gp = NULL;

/* Logging Variables */
#if ENABLE_SPI_LOGGING
static FILE* spi_log_file = NULL;
static pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;
#endif

// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int GetNextEntryAvailable(void);
static int ReadMessage(int tblIndex);
static int SpiRead(int tblIndex, uint16_t readLength, void *dataRx_p);
static void SpiReadWriteReset(int tblIndex, bool read);
static void* ThreadSpiRecv(void *data);
static int gpio_export_and_open(uint32_t gpio_number);
static void gpio_close_and_unexport(int fd, uint32_t gpio_number);

// Logging Helper Functions
static void init_logging(void) {
#if ENABLE_SPI_LOGGING
    pthread_mutex_lock(&log_mutex);
    if (!spi_log_file) {
        spi_log_file = fopen("spi_transactions.log", "a");
        if (spi_log_file) {
            fprintf(spi_log_file, "--- SPI Log Started ---\n");
            fflush(spi_log_file);
        }
    }
    pthread_mutex_unlock(&log_mutex);
#endif
}

static void log_spi_tx(const char* direction, int len, uint8_t* data) {
#if ENABLE_SPI_LOGGING
    if (!spi_log_file) return;
    pthread_mutex_lock(&log_mutex);
    fprintf(spi_log_file, "[%s] Len: %d, Data: ", direction, len);
    for(int i = 0; i < len; i++) {
        fprintf(spi_log_file, "%02X ", data[i]);
    }
    fprintf(spi_log_file, "\n");
    fflush(spi_log_file);
    pthread_mutex_unlock(&log_mutex);
#endif
}

static void log_gpio_toggle(char val) {
#if ENABLE_SPI_LOGGING
    if (!spi_log_file) return;
    pthread_mutex_lock(&log_mutex);
    fprintf(spi_log_file, "[GPIO] Interrupt Toggled. Value: %c\n", val);
    fflush(spi_log_file);
    pthread_mutex_unlock(&log_mutex);
#endif
}

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

static int gpio_export_and_open(uint32_t gpio_number)
{
    char path[64];
    int fd;
    char buf[32];

    /* 1. Export */
    fd = open("/sys/class/gpio/export", O_WRONLY | O_CLOEXEC);
    if (fd >= 0) {
        snprintf(buf, sizeof(buf), "%u", gpio_number);
        write(fd, buf, strlen(buf));
        close(fd);
        /* REQUIRED: Short delay for sysfs nodes to be created by the kernel */
        usleep(100000); 
    }

    /* 2. Set Direction */
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%u/direction", gpio_number);
    fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd >= 0) {
        write(fd, "in", 2);
        close(fd);
    }

    /* 3. Set Edge */
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%u/edge", gpio_number);
    int edge_fd = open(path, O_WRONLY);
    if (edge_fd >= 0) {
        write(edge_fd, "both", 4);
        close(edge_fd);
    }

    /* 4. Open value file for polling */
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%u/value", gpio_number);
    return open(path, O_RDONLY | O_CLOEXEC);
}

static void gpio_close_and_unexport(int fd, uint32_t gpio_number)
{
    if (fd >= 0)
        close(fd);

    fd = open("/sys/class/gpio/unexport", O_WRONLY | O_CLOEXEC);
    if (fd >= 0) {
        char buf[32];
        ssize_t len = snprintf(buf, sizeof(buf), "%u", gpio_number);
        write(fd, buf, len);
        close(fd);
    }
}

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

  // Parameter check
  if (param_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }
  
  init_logging();

#ifdef ENABLE_MESSAGE_TAP
  rv = SES_PORT_CreatePcapFile(SES_CAPTURE_FILE);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("Create Pcap file failed, %d", rv);
    return SES_PORT_ERROR;
  }
#endif

  SES_PORT_SpidevInitParams_t* initParams_p = param_p;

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

  /* GPIO handling sysfs version */
  strcpy(buffer, initParams_p->gpioPin);
  strtok(buffer, ":");
  portNumber_p = strtok(NULL, ":");
  if(portNumber_p == NULL) {
    printf("Invalid GPIO port number\n");
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  spiLinkDescription_g[intfHandle].pinNumber = (uint32_t)atoi(portNumber_p);
  spiLinkDescription_g[intfHandle].gpioFd = gpio_export_and_open(spiLinkDescription_g[intfHandle].pinNumber);
  
  if(spiLinkDescription_g[intfHandle].gpioFd < 0) {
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
  SES_PORT_threadData_t* threadData = 0;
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

  gpio_close_and_unexport(spiLinkDescription_g[intfHandle].gpioFd, spiLinkDescription_g[intfHandle].pinNumber);
  close(spiLinkDescription_g[intfHandle].spiDev);

  SES_PORT_SignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);

  rv = SES_PORT_DeleteSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
  if (rv != 0) {
    return SES_PORT_ERROR;
  }

  SES_PORT_WaitSemaphore(dataTableProtectionSem_gp, SES_PORT_PROTECTION_TIMEOUT);
  memset(&spiLinkDescription_g[intfHandle], 0, sizeof(SES_PORT_spiLinkDescription_t));
  spiLinkDescription_g[intfHandle].gpioFd = -1;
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

  /* SPI header is at data_p + 1 (after the 1-byte command).
   * Swap host byte order to little-endian for transmission over SPI. */
  if (size >= (int)(1 + sizeof(SES_PORT_spiHeader_t))) {
    SES_PORT_spiHeader_t *header_p = (SES_PORT_spiHeader_t *)((uint8_t *)data_p + 1);
    header_p->lengthResetReadWrite = htole16(header_p->lengthResetReadWrite);
    header_p->lengthResetReadWriteInv = htole16(header_p->lengthResetReadWriteInv);
  }

  log_spi_tx("TX", size, (uint8_t*)data_p);

  message.tx_buf = (uint64_t)data_p;
  message.rx_buf = 0; // Dropped
  message.len = size;
  message.bits_per_word = SPI_BITS_PER_WORD;
  message.speed_hz = spiLinkDescription_g[intfHandle].speed;
  message.delay_usecs = 100;
  message.cs_change = 1;

  #ifdef HAVE_SPI_NBITS
  if (spiLinkDescription_g[intfHandle].spiMode == SES_PORT_SPI_dualMode) {
    message.tx_nbits = 2;
  } else if (spiLinkDescription_g[intfHandle].spiMode == SES_PORT_SPI_quadMode) {
    message.tx_nbits = 4;
  }
#endif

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
  switch (error) {
    case SES_PORT_errorWriteQOverflow:
    case SES_PORT_errorBufferBeginWrite:
    case SES_PORT_errorInvalidHeader:
    case SES_PORT_errorMaxLength:
      SpiReadWriteReset(intfHandle, false);
      break;
    default:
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

  if ((interfaceHandle < 0) || (interfaceHandle >= SES_PORT_MAX_SPI_LINKS)) {
    return SES_PORT_INVALID_PARAM;
  }

  if (!spiLinkDescription_g[interfaceHandle].initialized) {
    if (enable) {
      SES_PORT_SignalSemaphore(
        spiLinkDescription_g[interfaceHandle].rxEnabledSem);
      isWaiting = false;
    } else {
      if (isWaiting) {
        return SES_PORT_ERROR;
      }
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

static int ReadMessage(int tblIndex)
{
  int response = SES_PORT_OK;
  int32_t length;
  SES_PORT_spiHeader_t spiHeader;
  uint16_t validation;
  void* data_p = NULL;
  
  length = sizeof(spiHeader);
  data_p = &spiHeader;
  response = SpiRead(tblIndex, length, data_p);
  
  if (spiHeaderReadHook_gp) {
    spiHeaderReadHook_gp(tblIndex, &length, &data_p);
  }
  
  if (response != SES_PORT_OK) {
    return response;
  }

  spiHeader.lengthResetReadWrite = le16toh(spiHeader.lengthResetReadWrite);
  spiHeader.lengthResetReadWriteInv = le16toh(spiHeader.lengthResetReadWriteInv);

  validation = spiHeader.lengthResetReadWrite ^ spiHeader.lengthResetReadWriteInv;
  if (validation != 0xFFFF) {
    SpiReadWriteReset(tblIndex, true);
    return SES_PORT_ERROR;
  }

  if ((spiHeader.lengthResetReadWrite >> 12) == SES_PORT_SPI_TRANSFER_TYPE)
    length = spiHeader.lengthResetReadWrite & SES_PORT_SPI_LENGTH_MASK_SHORT;
  else
    length = spiHeader.lengthResetReadWrite & SES_PORT_SPI_LENGTH_MASK;
  
  if (length > SES_PORT_SPI_MAX_TRANSACTION_LENGTH) {
    SpiReadWriteReset(tblIndex, true); 
    return SES_PORT_ERROR;
  }

  if (length == 0) {
    return SES_PORT_OK;
  }

  response = SES_PORT_Malloc((void **)&data_p, length);
  if (response != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }

  response = SpiRead(tblIndex, length, data_p);

  if (spiDataReadHook_gp) {
    spiDataReadHook_gp(tblIndex, &length, &data_p);
  }
  
  if (response != SES_PORT_OK) {
    SES_PORT_Free(data_p);
    return response;
  }

  response = SES_ReceiveMessage(tblIndex,
                                SES_PORT_spiInterface,
                                length,
                                (void *)data_p,
                                (-1),
                                (0),
                                NULL);

  SES_PORT_Free(data_p);

  return response;
}

static void SpiReadWriteReset(int tblIndex, bool read)
{
  uint32_t size = 5; 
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

static int SpiRead(int tblIndex, uint16_t readLength, void *dataRx_p)
{
  int response = SES_PORT_OK;
  uint16_t transactionLength;
  uint8_t *txFrame_p = NULL;
  uint8_t *rxFrame_p = NULL;
  struct spi_ioc_transfer message = {0};

  transactionLength = readLength + SES_PORT_SPI_BLOCK_LENGTH - 1;
  transactionLength &= ~(SES_PORT_SPI_BLOCK_LENGTH - 1);
  transactionLength += SES_PORT_SPI_CMD_SIZE;

  response = SES_PORT_Malloc((void **)&txFrame_p, transactionLength);
  if (response != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }
  response = SES_PORT_Malloc((void **)&rxFrame_p, transactionLength);
  if (response != SES_PORT_OK) {
    (void)SES_PORT_Free(txFrame_p);
    return SES_PORT_ERROR;
  }

  txFrame_p[0] = SES_PORT_SPI_READ_CMD;
  memset(txFrame_p + SES_PORT_SPI_CMD_SIZE, 0x0, transactionLength - SES_PORT_SPI_CMD_SIZE);

  message.tx_buf = (uint64_t) txFrame_p;
  message.rx_buf = (uint64_t) rxFrame_p;
  message.len = transactionLength;
  message.bits_per_word = SPI_BITS_PER_WORD;
  message.speed_hz = spiLinkDescription_g[tblIndex].speed;
  message.delay_usecs = 100;
  message.cs_change = 1;
 #ifdef HAVE_SPI_NBITS
  if(spiLinkDescription_g[tblIndex].spiMode == SES_PORT_SPI_dualMode){
    message.tx_nbits = 2;
    message.rx_nbits = 2;
  } else if(spiLinkDescription_g[tblIndex].spiMode == SES_PORT_SPI_quadMode){
    message.tx_nbits = 4;
    message.rx_nbits = 4;
  }
#endif

  SES_PORT_WaitSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem,
                         SES_PORT_INFINITE_TIMEOUT);

  if (ioctl(spiLinkDescription_g[tblIndex].spiDev, SPI_IOC_MESSAGE(1), &message) < 0) {
    response = SES_PORT_ERROR;
  }
  SES_PORT_SignalSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem);

  if (SES_PORT_Free(txFrame_p) != SES_PORT_OK) {
    (void)SES_PORT_Free(rxFrame_p);
    response = SES_PORT_ERROR;
  }

  memcpy(dataRx_p, rxFrame_p + SES_PORT_SPI_CMD_SIZE, readLength);
  
  log_spi_tx("RX", readLength, (uint8_t*)dataRx_p);

  if (SES_PORT_Free(rxFrame_p) != SES_PORT_OK) {
    response = SES_PORT_ERROR;
  }

  return response;
}

static void* ThreadSpiRecv(void *data)
{
  uint32_t ret = SES_PORT_OK;
  SES_PORT_threadData_t thdStruct;

  SES_PORT_threadData_t* thStruct_p = (SES_PORT_threadData_t*)data;
  memcpy(&thdStruct, thStruct_p, sizeof(SES_PORT_threadData_t));
  SES_PORT_Free(thStruct_p);

  int gpio_fd = spiLinkDescription_g[thdStruct.drvHdlIdx].gpioFd;
  if (gpio_fd < 0) {
      return (void *)(intptr_t)SES_PORT_ERROR;
  }

  char cur_val;

  if (lseek(gpio_fd, 0, SEEK_SET) == (off_t)-1) {
      perror("lseek failed");
      ret = SES_PORT_ERROR;
  }

  while (!spiLinkDescription_g[thdStruct.drvHdlIdx].stopThread) {
      if (read(gpio_fd, &cur_val, 1) != 1) {
          perror("read failed");
          ret = SES_PORT_ERROR;
          break;
      }

      if (cur_val == '1') {
          log_gpio_toggle(cur_val);
          
          SES_PORT_WaitSemaphore(
            spiLinkDescription_g[thdStruct.drvHdlIdx].rxEnabledSem,
            SES_PORT_INFINITE_TIMEOUT);

          ReadMessage(thdStruct.drvHdlIdx);
          
          SES_PORT_SignalSemaphore(
            spiLinkDescription_g[thdStruct.drvHdlIdx].rxEnabledSem);
      }

      if (lseek(gpio_fd, 0, SEEK_SET) == (off_t)-1) {
          perror("lseek failed");
          ret = SES_PORT_ERROR;
          break;
      }
      
      usleep(100);
  }

  return (void*)(intptr_t)ret;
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