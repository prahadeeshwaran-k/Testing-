/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef _CC_FIRMWARE_UPDATE_EXAMPLES_
#define _CC_FIRMWARE_UPDATE_EXAMPLES_

// Includes *******************************************************************
#include <stdint.h>

#include "../h/ccFirmwareUpdate.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* @brief ccFirmwareUpdateExamples.h
 * This is example code for firmware updates with and without the character
 * arrays g_ccBootloader defined in CC_bootloader.c and g_ccFirmware
 * defined in CC_firmware.c.  When LINK_FIRMWARE_ARRAY is defined these symbols
 * are directly linked into the microprocessor control code.  When the
 * LINK_FIRMWARE_ARRAY is not defined the examples use file system access to
 * update the device firmware.
 */

/* @brief CC_BOOTLOADER_BIN and CC_FIRMWARE_BIN
 * To use the file system example code (GetImageBlockFromFile) that does not
 * directly link the bootloader and firmware character arrays you must implement
 * the porting layer functions defined in ccPORTFirmwareUpdate.h.  The
 * macros defined below document where the binary files for the firmware and
 * bootloader are located in your filesystem.  These example locations are
 * relative to the root directory for the evaluation application's device
 * process instance (FS_CC_InstanceX) and need to be adjusted for the specific
 * device application.
 */
#define CC_BOOTLOADER_BIN   "bin/bootloader/ses-bootloader-app.bin"
#define CC_FIRMWARE_BIN     "bin/firmware/ses-app.bin"

// ----------------------------------------------------------------------------
/* typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here*/
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here*/
// ----------------------------------------------------------------------------
/* Globals go here*/
// ----------------------------------------------------------------------------
/* Static globals go here*/
// End Global Variables *******************************************************

// Functions ******************************************************************

/**
* @brief CCImageLoadFromFileSetup - Example initialization of firmware update
*        when performing an update without the linked character arrays.
*
* @note  This function is optionally provided to the CC_ImageLoader call.  In
*        this example the parameter provided to CC_ImageLoader is the path to
*        the firmware binary file.
*
* @param[in]    ccId         ID of target SES device
* @param[in]    filename_p    path to the binary file representing the firmware
*
*
* @return                              Status
*   - #CC_OK                          success
*   - #CC_PARAM_ERROR                 configuration of firmware update invalid
*   - #CC_FILE_TYPE_INVALID           firmware path does not end in ".bin"
*   - #CC_IMAGE_SIZE_INVALID          firmware binary file is too large
*/
CC_fwUpdateRequestSetup_t CCImageLoadFromFileSetup;

/**
* @brief GetImageBlockFromCharacterArray is an example CC_getImgBlk_tp function
*        that can be used to transfer the bootloader and firmware to the SES for
*        programming.
*
* @note GetImageBlockFromCharacterArray is used when the firmware and bootloader
*       character arrays are directly linked into the SES driver code by defining
*       LINK_FIRMWARE_ARRAY.
*/
CC_getImgBlk_t GetImageBlockFromCharacterArray;

/**
* @brief GetImageBlockFromFile is an example CC_getImgBlk_tp function that can
*        used to transfer the bootloader and firmware to the SES for programming.
*
* @note GetImageBlockFromFile uses a file system implementation to read in blocks
*       of data from binary files representing the bootloader and firmware.  To
*       use this example you must implement the porting layer functions defined
*       in ccPORTFirmwareUpdate.h.
*/
CC_getImgBlk_t GetImageBlockFromFile;

/* Release built-in reader state after completion or abort. */
void CCResetImageSource(CC_getImgBlk_tp reader);

/**
* @brief CCAutomaticFirmwareUpdateStatus is an example CC_fwUpdateStatusCallback_tp
*        function that can provide the calling application with status on the
*        firmware update process.
*
* @note See "Status update to Host" information in ccFirmwareUpdate.h for
*       states and "Response to Browser" for error codes.
*/
CC_fwUpdateStatusCallback_t CCAutomaticFirmwareUpdateStatus;

// End Functions **************************************************************

#endif /* _CC_FIRMWARE_UPDATE_EXAMPLES_ */
