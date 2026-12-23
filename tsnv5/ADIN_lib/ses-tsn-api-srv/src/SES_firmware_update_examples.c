/*
 * Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include "SES_PORT_firmware_update.h" /* header is part of the OS specific porting layer*/

/* local dependencies */
#include "SES_codes.h"
#include "SES_debug.h"
#include "SES_firmware_update.h"
#include "SES_firmware_update_examples.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
#define SES_EXPECTED_FIRMWARE_EXTENSION    (".bin")
#define SES_EXPECTED_EXTENSION_LENGTH      (strlen(SES_EXPECTED_FIRMWARE_EXTENSION))
// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */
// ----------------------------------------------------------------------------
/* globals go here */
// ----------------------------------------------------------------------------
static char *firmwareImageFilename_gp = NULL;

// End Global Variables *******************************************************

// Static Function Prototypes *************************************************
static uint32_t GetFileImageSize(char *filename_p);

static bool OpenFiles(char *filename_p,
                      FILE **firmware_p,
                      uint32_t *fwSize_p,
                      FILE **bootloader_p,
                      uint32_t *blSize_p);

static bool CloseFiles(FILE *firmware_p,
                       FILE *bootloader_p);

static uint32_t GetBlockSize(uint32_t total, uint32_t current, bool *last_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_ImageLoadFromFileSetup(void *param_p)
{
  uint32_t fileSize;
  char *filename_p = param_p;
  char *extension_p = &(filename_p[strlen(filename_p)-SES_EXPECTED_EXTENSION_LENGTH]);

  if (filename_p == NULL)
    return (SES_PARAM_ERROR);

  if (strncmp(extension_p, SES_EXPECTED_FIRMWARE_EXTENSION, SES_EXPECTED_EXTENSION_LENGTH) != 0) {
    DBG_ERROR("Selected file is not a \".bin\" file");
    return (SES_FILE_TYPE_INVALID);
  }

  /* good practice to check the binary image size */
  fileSize = GetFileImageSize(filename_p);
  if (fileSize > SES_FW_IMAGE_MAX_LENGTH) {
    DBG_ERROR("Firmware file size (%d bytes) is too large\n", fileSize);
    return (SES_IMAGE_SIZE_INVALID);
  }
  firmwareImageFilename_gp = filename_p;
  return (SES_OK);

}

#ifdef LINK_FIRMWARE_ARRAY
int32_t GetImageBlockFromCharacterArray(uint8_t *imgBlk_p,
                                        uint32_t *blkSize_p,
                                        SES_imageType_t imageType)
{
  uint32_t blockLength = 0;
  uint32_t totalImageSize = 0;
  static uint32_t byteSentCount = 0;
  static uint8_t *currentLocation_p = NULL;

  switch (imageType) {

  case SES_imageTypeBootloader:
    totalImageSize = SES_bootloaderLength_g;
    if (byteSentCount != 0) {
      currentLocation_p += SES_UPDATE_BLOCK_SIZE;
    } else {
      currentLocation_p = SES_bootloader_g;
      if ((SES_bootloaderLength_g == 0) ||
          (SES_bootloaderLength_g > SES_SRAM_IMAGE_MAX_LENGTH) ||
          (SES_firmwareLength_g == 0) ||
          (SES_firmwareLength_g > SES_FW_IMAGE_MAX_LENGTH)) {
        DBG_ERROR("Unable to setup block transfer, firmware length=%d, "
          "bootloader length=%d\n", SES_firmwareLength_g, SES_bootloaderLength_g);
      }
    }
    break;

  case SES_imageTypeFirmware:
    totalImageSize = SES_firmwareLength_g;
    if (byteSentCount != 0) {
      currentLocation_p += SES_UPDATE_BLOCK_SIZE;
    } else {
      currentLocation_p = SES_firmware_g;
    }
    break;

  default:
    return SES_PARAM_ERROR;
  }

  if ((totalImageSize - byteSentCount) > SES_UPDATE_BLOCK_SIZE) {
    blockLength = SES_UPDATE_BLOCK_SIZE;
    byteSentCount += blockLength;
  } else {
    /* Last block. Reset all variables */
    blockLength = (totalImageSize - byteSentCount);
    byteSentCount = 0;
  }

  *blkSize_p = blockLength;
  memcpy(imgBlk_p, currentLocation_p, *blkSize_p);

  DBG_INFO("totalImageSize: %u, byteSentCount: %u, blkSize: %u\n",
           totalImageSize,
           byteSentCount,
           blockLength);

  return SES_OK;
}
#endif /* LINK_FIRMWARE_ARRAY */

int32_t GetImageBlockFromFile(uint8_t *imgBlk_p,
                              uint32_t *blkSize_p,
                              SES_imageType_t imageType)
{
  bool last;
  int rv_rdwrapper;
  uint32_t returnedReadSize = 0;
  static bool filesOpen = false;
  static FILE *fw_p = NULL;
  static FILE *bl_p = NULL;
  static uint32_t fwSize;
  static uint32_t blSize;
  static uint32_t transfered;

  /* On first call, open binary files in file system */
  if (filesOpen == false) {
    filesOpen = OpenFiles(firmwareImageFilename_gp,
                          &fw_p,
                          &fwSize,
                          &bl_p,
                          &blSize);
    if ((filesOpen != true) ||
        (fwSize == 0) ||
        (fwSize > SES_FW_IMAGE_MAX_LENGTH) ||
        (blSize == 0) ||
        (blSize > SES_SRAM_IMAGE_MAX_LENGTH)) {
      DBG_ERROR("Unable to setup block transfer,"
        " firmware length=%d, bootloader length=%d\n", fwSize, blSize);
      filesOpen = false;
      return (SES_ERROR);
    }
    transfered = 0;
  }

  /* read a block of data into the buffer */
  if (imageType == SES_imageTypeBootloader) {
    *blkSize_p = GetBlockSize(blSize, transfered, &last);
    DBG_INFO("Expected block size=%d\n", *blkSize_p);
    rv_rdwrapper = fread_wrapper(imgBlk_p,
                                     sizeof(uint8_t),
                                     *blkSize_p,
                                     bl_p);
    if(rv_rdwrapper >= 0) {
      returnedReadSize = (uint32_t)rv_rdwrapper;
    }
  } else {
    *blkSize_p = GetBlockSize(fwSize, transfered, &last);
    DBG_INFO("Expected block size=%d\n", *blkSize_p);
    rv_rdwrapper = fread_wrapper(imgBlk_p,
                                     sizeof(uint8_t),
                                     *blkSize_p,
                                     fw_p);
    if(rv_rdwrapper >= 0) {
      returnedReadSize = (uint32_t)rv_rdwrapper;
    }
  }
  if ((returnedReadSize != *blkSize_p) || (rv_rdwrapper < 0)) {
    DBG_ERROR("Did not read the correct number of bytes into buffer, read=%d,"
              " expected=%d\n", returnedReadSize, *blkSize_p);
    *blkSize_p = returnedReadSize;
    filesOpen = CloseFiles(fw_p, bl_p);
    return (SES_ERROR);
  }
  transfered += *blkSize_p;
  if (last)
    transfered = 0;

  DBG_INFO("last: %s, transfered: %u, blkSize: %u\n",
           last?"True":"False",
           transfered,
           *blkSize_p);

  /* On final call, clean up by closing files */
  if ((last) && (imageType == SES_imageTypeFirmware)) {
    filesOpen = CloseFiles(fw_p, bl_p);
  }

  return (SES_OK);
}


/**
* SES Automatic Firmware Update Status
* -Firmware callback function to host
* @param[in]    data     Firmware update progress
*/
void SES_AutomaticFirmwareUpdateStatus(uint8_t data)
{
  if (data <= SES_STATUS_FW_IMAGE_BIN_TRANSFERED) {
	DBG_INFO("Firmware update in progress,%d%% complete\n", data);
  } else {
    DBG_INFO("Firmware update process failed with error code %d\n", data);
  }
}
// End Functions **************************************************************

// Static Functions ***********************************************************
uint32_t GetFileImageSize(char *filename_p)
{
  struct stat sb;

  /* retrieve info structure for file binary image */
  if (stat_wrapper(filename_p, &sb) < 0) {
    DBG_ERROR("Unable to retrieve binary file info");
    return (uint32_t)(SES_ERROR);
  }

  return (sb.st_size);
}

bool OpenFiles(char *filename_p,
               FILE **firmware_p,
               uint32_t *fwSize_p,
               FILE **bootloader_p,
               uint32_t *blSize_p)
{
  struct stat sb;

  /* open the bootloader binary */
  *bootloader_p = fopen_wrapper(SES_BOOTLOADER_BIN, "r");
  if (*bootloader_p <= (FILE *)0) {
    DBG_ERROR("Unable to open binary bootloader file");
    return (false);
  }

  /* retrieve info structure for bootloader binary image */
  if (stat_wrapper(SES_BOOTLOADER_BIN, &sb) < 0) {
    DBG_ERROR("Unable to retrieve bootloader binary file info");
    return (false);
  }
  *blSize_p = sb.st_size;
  DBG_INFO("bootloader length = %d\n", *blSize_p);

  /* open the firmware binary */
  *firmware_p = fopen_wrapper(filename_p, "r");
  if (*firmware_p < (FILE *)0) {
    DBG_ERROR("Unable to open binary firmware file");
    return (false);
  }

  /* retrieve info structure for firmware binary image */
  if (stat_wrapper(filename_p, &sb) < 0) {
    DBG_ERROR("Unable to retrieve firmware binary file info");
    return (false);
  }
  *fwSize_p = sb.st_size;
  DBG_INFO("firmware length = %d\n", *fwSize_p);

  return (true);
}

bool CloseFiles(FILE *firmware_p,
                FILE *bootloader_p)
{
  fclose_wrapper(firmware_p);
  fclose_wrapper(bootloader_p);
  firmwareImageFilename_gp = NULL;
  return (false);
}

uint32_t GetBlockSize(uint32_t total, uint32_t current, bool *last_p)
{
  if ((total-current) > SES_UPDATE_BLOCK_SIZE) {
    *last_p = false;
    return (SES_UPDATE_BLOCK_SIZE);
  } else {
    *last_p = true;
    return (total-current);
  }
}
// End Static Functions *******************************************************
