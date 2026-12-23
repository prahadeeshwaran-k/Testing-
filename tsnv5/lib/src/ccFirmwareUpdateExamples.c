/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include "../h/ccCodes.h"
#include "../h/ccPortApi.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h_stock/ccPORTFirmwareUpdate.h" /* header is part of the OS specific porting layer*/

/* local dependencies */
#include "../h_stock/ccDebug.h"
#include "../h/ccFirmwareUpdate.h"
#include "../h_stock/ccFirmwareUpdateExamples.h"
#include "../h_stock/ccFirmwareUpdateInternal.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
#define CC_EXPECTED_FIRMWARE_EXTENSION    (".bin")
_Static_assert(CC_UPDATE_BLOCK_SIZE == 256 || CC_UPDATE_BLOCK_SIZE == 512 ||
               CC_UPDATE_BLOCK_SIZE == CC_UPDATE_MAX_BLOCK_SIZE,
               "Invalid firmware block size");
// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

/* The loader serializes updates. A retry within an update reuses the encoded
 * block, while a new update must start at the beginning of each image. */
#ifdef LINK_FIRMWARE_ARRAY
static uint32_t arrayOffset;
#endif
static char *firmwareImageFilename_gp;
static FILE *imageFile;
static uint32_t fileBytesRemaining;

/* Check the actual source length before sending its secure header. The device
 * may erase flash as soon as it accepts the firmware header. */
static bool ImageSizeMatches(uint8_t *firstBlock, uint32_t sourceLength)
{
  uint8_t *sizeField = firstBlock + CC_IMAGE_SIZE_OFFSET;
  return Pull32(&sizeField) == sourceLength - CC_SEC_HDR_SIZE;
}

void CCResetImageSource(CC_getImgBlk_tp reader)
{
#ifdef LINK_FIRMWARE_ARRAY
  if (reader == GetImageBlockFromCharacterArray)
    arrayOffset = 0;
#endif
  if (reader == GetImageBlockFromFile) {
    if (imageFile != NULL)
      fclose_wrapper(imageFile);
    imageFile = NULL;
    fileBytesRemaining = 0;
    firmwareImageFilename_gp = NULL;
  }
}

static uint32_t GetFileImageSize(char *filename, uint32_t maxPayload)
{
  struct stat info;
  if (filename == NULL || stat_wrapper(filename, &info) != 0 ||
      info.st_size <= CC_SEC_HDR_SIZE || info.st_size > maxPayload + CC_SEC_HDR_SIZE)
    return 0;
  return (uint32_t)info.st_size;
}

int32_t CCImageLoadFromFileSetup(void *param_p)
{
  char *filename = param_p;
  if (filename == NULL)
    return CC_PARAM_ERROR;

  const char *extension = strrchr(filename, '.');
  if (extension == NULL || strcmp(extension, CC_EXPECTED_FIRMWARE_EXTENSION) != 0)
    return CC_FILE_TYPE_INVALID;

  if (GetFileImageSize(filename, CC_FW_IMAGE_MAX_LENGTH) == 0 ||
      GetFileImageSize(CC_BOOTLOADER_BIN, CC_SRAM_IMAGE_MAX_LENGTH) == 0)
    return CC_IMAGE_SIZE_INVALID;

  firmwareImageFilename_gp = filename;
  return CC_OK;
}

#ifdef LINK_FIRMWARE_ARRAY
int32_t GetImageBlockFromCharacterArray(uint8_t *imgBlk_p,
                                        uint32_t *blkSize_p,
                                        CC_imageType_t imageType)
{
  const uint8_t *image;
  uint32_t size;
  if (imageType == CC_imageTypeBootloader) {
    image = g_ccBootloader;
    size = g_ccBootloaderLength;
  } else if (imageType == CC_imageTypeFirmware) {
    image = g_ccFirmware;
    size = g_ccFirmwareLength;
  } else {
    return CC_PARAM_ERROR;
  }

  const uint32_t maxPayload = imageType == CC_imageTypeBootloader ?
                              CC_SRAM_IMAGE_MAX_LENGTH : CC_FW_IMAGE_MAX_LENGTH;
  if (size <= CC_SEC_HDR_SIZE || size > CC_SEC_HDR_SIZE + maxPayload || arrayOffset >= size)
    return CC_IMAGE_SIZE_INVALID;

  uint32_t remaining = size - arrayOffset;
  *blkSize_p = remaining < CC_UPDATE_BLOCK_SIZE ? remaining : CC_UPDATE_BLOCK_SIZE;
  memcpy(imgBlk_p, image + arrayOffset, *blkSize_p);
  if (arrayOffset == 0 && !ImageSizeMatches(imgBlk_p, size))
    return CC_IMAGE_SIZE_INVALID;
  arrayOffset += *blkSize_p;
  if (arrayOffset == size)
    arrayOffset = 0;
  return CC_OK;
}
#endif

int32_t GetImageBlockFromFile(uint8_t *imgBlk_p,
                              uint32_t *blkSize_p,
                              CC_imageType_t imageType)
{
  if (imageType != CC_imageTypeBootloader && imageType != CC_imageTypeFirmware)
    return CC_PARAM_ERROR;

  const bool firstBlock = imageFile == NULL;
  if (firstBlock) {
    const bool bootloader = imageType == CC_imageTypeBootloader;
    char *filename = bootloader ? CC_BOOTLOADER_BIN : firmwareImageFilename_gp;
    fileBytesRemaining = GetFileImageSize(filename,
        bootloader ? CC_SRAM_IMAGE_MAX_LENGTH : CC_FW_IMAGE_MAX_LENGTH);
    if (fileBytesRemaining == 0)
      return CC_ERROR;

    imageFile = fopen_wrapper(filename, "rb");
    if (imageFile == NULL)
      return CC_ERROR;
  }

  *blkSize_p = fileBytesRemaining < CC_UPDATE_BLOCK_SIZE ?
               fileBytesRemaining : CC_UPDATE_BLOCK_SIZE;
  if (fread_wrapper(imgBlk_p, 1, *blkSize_p, imageFile) != (int32_t)*blkSize_p) {
    CCResetImageSource(GetImageBlockFromFile);
    return CC_ERROR;
  }

  if (firstBlock && !ImageSizeMatches(imgBlk_p, fileBytesRemaining)) {
    CCResetImageSource(GetImageBlockFromFile);
    return CC_IMAGE_SIZE_INVALID;
  }
  fileBytesRemaining -= *blkSize_p;
  if (fileBytesRemaining == 0) {
    fclose_wrapper(imageFile);
    imageFile = NULL;
  }
  return CC_OK;
}

/**
* SES Automatic Firmware Update Status
* -Firmware callback function to host
* @param[in]    data     Firmware update progress
*/
void CCAutomaticFirmwareUpdateStatus(uint8_t data)
{
  if (data <= CC_STATUS_FW_IMAGE_BIN_TRANSFERED) {
	DBG_INFO("Firmware update in progress,%d%% complete\n", data);
  } else {
    DBG_INFO("Firmware update process failed with error code %d\n", data);
  }
}
