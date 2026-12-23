/*
 * Copyright (c) 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/*
 * This file demonstrates how to create a PCAP of the commands sent to the
 * ADINx310. The example uses Linux specific functionality that must be
 * adapted to work properly in an embedded environment. To enable this
 * functionality, define the macro ENABLE_MESSAGE_TAP when compiling the
 * porting layer.
 */

// Includes *******************************************************************
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#include "SES_port_api.h"
#include "SES_PORT_message_tap.h"
#include "SES_debug.h"
#include "SES_PORT_firmware_update.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
/*
 * Size of the static buffer used for handling maximum length Ethernet frames,
 * which may be reduced based on max SDU size
 */
#define SES_PORT_MAX_FRAME_LEN                     (9216)

#define SES_PORT_SPI_HEADER_LENGTH_BYTES           (4)
#define SES_PORT_SIZE_OF_MAC_ADDR                  (6)
#define SES_PORT_SIZE_OF_TYPE                      (2)
#define SES_PORT_ETYPE_OFFSET                      (12)
#define SES_PORT_SMP_SUBTYPE_OFFSET                (14)
#define SES_PORT_SMP_MSG_RESERVED_BYTES_OFFSET     (16)
#define SES_PORT_SMP_MSG_SIZE_OFFSET               (18)

#define SES_PORT_SPI_DUMMY_HEADER_SIZE       (SES_PORT_SIZE_OF_MAC_ADDR*2 + SES_PORT_SIZE_OF_TYPE*4)

/* Macro to specify current system time for capture timestamps */
#ifndef CLOCK_REALTIME
#define CLOCK_REALTIME 0
#endif
// ----------------------------------------------------------------------------
/* Typedefs go here */
typedef struct {
  uint32_t magicNumber;   /* Magic number */
  uint16_t versionMajor;  /* Major version number */
  uint16_t versionMinor;  /* Minor version number */
  int32_t thisZone;       /* GMT to local correction */
  uint32_t sigFigs;       /* Accuracy of timestamps */
  uint32_t snapLen;       /* Max length of captured packets */
  uint32_t network;       /* Data link type */
} SES_PORT_pcapHeader_t;

typedef struct {
  uint32_t tsSec;      /* timestamp seconds */
  uint32_t tsUsec;     /* timestamp microseconds */
  uint32_t inclLen;    /* number of octets of packet saved in file */
  uint32_t origLen;    /* actual length of packet */
} SES_PORT_pcapRecordHeader_t;
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */
// ----------------------------------------------------------------------------
/* Globals go here */
// ----------------------------------------------------------------------------
/* Static globals go here */
static uint32_t messageLogErrorCnt_g = 0;

static uint8_t tapBuffer_g[SES_PORT_MAX_FRAME_LEN];
// End Global Variables *******************************************************

// Static Function Prototypes *************************************************
/* Pick a logical order for the functions here */
int32_t LogMessage(const char *pcapFileLocation_p,
                   int32_t size,
                   uint8_t *packetData_p,
                   SES_PORT_pcapRecordHeader_t *recordHeader_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************
int32_t SES_PORT_LogMessage(const char *pcapFileLocation_p,
                            uint32_t size,
                            uint8_t *packetData_p)
{
  int32_t rv;
  SES_PORT_pcapRecordHeader_t recordHeader;
  struct timespec ts;

  if (pcapFileLocation_p == NULL || packetData_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

  if (size > SES_PORT_MAX_FRAME_LEN) {
    DBG_ERROR("Packet size exceeds maximum frame length\n");
    return SES_PORT_ERROR;
  }

  clock_gettime(CLOCK_REALTIME, &ts);

  recordHeader.tsSec = (uint32_t)ts.tv_sec;
  recordHeader.tsUsec = (uint32_t)ts.tv_nsec / 1000;
  recordHeader.inclLen = size;
  recordHeader.origLen = size;

  rv = LogMessage(pcapFileLocation_p, size, packetData_p, &recordHeader);
  if (rv != SES_PORT_OK) {
    messageLogErrorCnt_g++;
    DBG_ERROR("Log Message Failed");
    return SES_PORT_ERROR;
  }

  return rv;
}

int32_t SES_PORT_LogHeaderlessMessage(const char *pcapFileLocation_p,
                                      uint32_t size,
                                      uint8_t *packetData_p)
{
  int32_t rv;
  int32_t packetDataOffset = SES_PORT_SPI_HEADER_LENGTH_BYTES + SES_PORT_SPI_CMD_SIZE;
  uint32_t frameSize = size - (SES_PORT_SPI_HEADER_LENGTH_BYTES + SES_PORT_SPI_CMD_SIZE);

  uint8_t dummySrcMac[SES_PORT_SIZE_OF_MAC_ADDR] = {0x64, 0xF9, 0xC0, 0x00, 0x00, 0x00};
  uint8_t dummyDstMac[SES_PORT_SIZE_OF_MAC_ADDR] = {0x64, 0xF9, 0xC0, 0x7A, 0xC6, 0xBB};
  uint8_t dummyType[SES_PORT_SIZE_OF_TYPE] = {0xaa, 0xc5};
  uint8_t dummySubtype[SES_PORT_SIZE_OF_TYPE] = {0xf0, 0x00};
  uint8_t dummyReserved[SES_PORT_SIZE_OF_TYPE] = {0x00, 0x00};
  uint8_t messageSize[SES_PORT_SIZE_OF_TYPE];
  messageSize[0] = frameSize & 0xff;
  messageSize[1] = (frameSize >> 8) & 0xff;

  if ((frameSize + SES_PORT_SPI_DUMMY_HEADER_SIZE) <= SES_PORT_MAX_FRAME_LEN) {
    /* Add dummy source and destination MAC */
    memcpy(tapBuffer_g, dummyDstMac, SES_PORT_SIZE_OF_MAC_ADDR);
    memcpy(tapBuffer_g + SES_PORT_SIZE_OF_MAC_ADDR,
           dummySrcMac,
           SES_PORT_SIZE_OF_MAC_ADDR);

    /* Add dummy type, subtype, and reserved */
    memcpy(tapBuffer_g + SES_PORT_ETYPE_OFFSET,
           dummyType,
           SES_PORT_SIZE_OF_TYPE);
    memcpy(tapBuffer_g + SES_PORT_SMP_SUBTYPE_OFFSET,
           dummySubtype,
           SES_PORT_SIZE_OF_TYPE);
    memcpy(tapBuffer_g + SES_PORT_SMP_MSG_RESERVED_BYTES_OFFSET,
           dummyReserved,
           SES_PORT_SIZE_OF_TYPE);

    /* Add message size */
    memcpy(tapBuffer_g + SES_PORT_SMP_MSG_SIZE_OFFSET,
           messageSize,
           SES_PORT_SIZE_OF_TYPE);

    /* Add frame data*/
    memcpy(tapBuffer_g + SES_PORT_SPI_DUMMY_HEADER_SIZE,
           packetData_p + packetDataOffset,
           frameSize);
  } else {
    DBG_ERROR("Frame size too large with dummy header added");
    return SES_PORT_ERROR;
  }

  rv = SES_PORT_LogMessage(pcapFileLocation_p, SES_PORT_SPI_DUMMY_HEADER_SIZE + frameSize, tapBuffer_g);

  return rv;
}

int32_t SES_PORT_CreatePcapFile(const char *pcapFileLocation_p)
{
  FILE *pcapFileHandle_p = NULL;
  SES_PORT_pcapHeader_t pcapHeader;
  size_t bytesWritten;
  int32_t rv;
  int32_t pcapFileDescriptor;

  if (pcapFileLocation_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

  /* Create directory if it does not exist */
  rv = mkdir(SES_PORT_LOG_DIRECTORY, 0777);
  if (rv != SES_PORT_OK) {
    DBG_INFO("Could not create log directory or directory already exists\n");
  }

  /* Check if file exists */
  pcapFileHandle_p = fopen((char *)pcapFileLocation_p, "r+");
  if (pcapFileHandle_p != NULL) {
    /* File exists, Delete file */
    fclose(pcapFileHandle_p);
    rv = remove((char *)pcapFileLocation_p);
    if (rv != SES_PORT_OK) {
      DBG_ERROR("Could not delete existing log file\n");
      return SES_PORT_ERROR;
    }
  }

  pcapFileDescriptor = open((char *)pcapFileLocation_p, O_RDWR | O_CREAT | O_TRUNC, S_IRWXU);
  if (pcapFileDescriptor < 0) {
    DBG_ERROR("Could not create message log file\n");
    return SES_PORT_ERROR;
  }

  pcapFileHandle_p = fdopen(pcapFileDescriptor, "w+");
  if (pcapFileHandle_p == NULL) {
    DBG_ERROR("Could not open message log file for writing\n");
    close(pcapFileDescriptor);
    return SES_PORT_ERROR;
  }

  /* Write the global pcap header */
  pcapHeader.magicNumber = 0xa1b2c3d4;
  pcapHeader.versionMajor = 2;
  pcapHeader.versionMinor = 4;
  pcapHeader.thisZone = 0;
  pcapHeader.sigFigs = 0;
  pcapHeader.snapLen = 65535;
  pcapHeader.network = 1;

  bytesWritten = fwrite((uint8_t *)&pcapHeader, sizeof(uint8_t), sizeof(pcapHeader), pcapFileHandle_p);
  if (bytesWritten != sizeof(pcapHeader)) {
    DBG_ERROR("Message log not written correctly\n");
    return SES_PORT_ERROR;
  }

  /* Commit changes to the file system*/
  fflush(pcapFileHandle_p);

  rv = fclose(pcapFileHandle_p);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("Could not close message log file\n");
    return SES_PORT_ERROR;
  }

  return SES_PORT_OK;
}

int32_t SES_PORT_DeletePcapFile(const char *pcapFileLocation_p)
{
  int32_t rv;

  if (pcapFileLocation_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

  rv = remove((char *)pcapFileLocation_p);
  if (rv != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }
  return SES_PORT_OK;
}
// End Functions **************************************************************

// Static Functions ***********************************************************
int32_t LogMessage(const char *pcapFileLocation_p,
                   int32_t size,
                   uint8_t *packetData_p,
                   SES_PORT_pcapRecordHeader_t *recordHeader_p)
{
  FILE *pcapFileHandle_p = NULL;
  int32_t bytesWritten;
  int32_t rv;

  if ((pcapFileLocation_p == NULL) || (packetData_p == NULL) ||
      (recordHeader_p == NULL)) {
    return SES_PORT_INVALID_PARAM;
  }

  /* Open the pcap file for packet capture*/
  pcapFileHandle_p = fopen((char *)pcapFileLocation_p, "a+");
  if (pcapFileHandle_p == NULL) {
    DBG_ERROR("Cannot open message log file for packet capture\n");
    return SES_PORT_ERROR;
  }

  /* Write the record header */
  bytesWritten = fwrite((uint8_t *)recordHeader_p,
                        sizeof(uint8_t),
                        sizeof(SES_PORT_pcapRecordHeader_t),
                        pcapFileHandle_p);
  if (bytesWritten != sizeof(SES_PORT_pcapRecordHeader_t)) {
    DBG_ERROR("Write Record Header Failed");
    fclose(pcapFileHandle_p);
    return SES_PORT_ERROR;
  }

  /* Write the packet data */
  bytesWritten = fwrite((uint8_t *)packetData_p, sizeof(uint8_t), size, pcapFileHandle_p);
  if (bytesWritten != size) {
    DBG_ERROR("Write Message Failed");
    fclose(pcapFileHandle_p);
    return SES_PORT_ERROR;
  }

  /* Commit changes to the file system*/
  fflush(pcapFileHandle_p);

  rv = fclose(pcapFileHandle_p);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("Cannot close message log file\n");
    return SES_PORT_ERROR;
  }

  return SES_PORT_OK;
}


// End Static Functions *******************************************************
