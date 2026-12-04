/*
 * Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef _SES_FIRMWARE_UPDATE_EXAMPLES_
#define _SES_FIRMWARE_UPDATE_EXAMPLES_

// Includes *******************************************************************
#include <stdint.h>

#include "SES_firmware_update.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* @brief SES_firmware_update_examples.h
 * This is example code for firmware updates with and without the character
 * arrays SES_bootloader_g defined in SES_bootloader.c and SES_firmware_g
 * defined in SES_firmware.c.  When LINK_FIRMWARE_ARRAY is defined these symbols
 * are directly linked into the microprocessor control code.  When the
 * LINK_FIRMWARE_ARRAY is not defined the examples use file system access to
 * update the device firmware.
 */

/* @brief SES_BOOTLOADER_BIN and SES_FIRMWARE_BIN
 * To use the file system example code (GetImageBlockFromFile) that does not
 * directly link the bootloader and firmware character arrays you must implement
 * the porting layer functions defined in SES_PORT_firmware_update.h.  The
 * macros defined below document where the binary files for the firmware and
 * bootloader are located in your filesystem.  These example locations are
 * relative to the root directory for the evaluation application's device
 * process instance (FS_SES_InstanceX) and need to be adjusted for the specific
 * device application.
 */
#define SES_BOOTLOADER_BIN   "bin/bootloader/ses-bootloader-app.bin"
#define SES_FIRMWARE_BIN     "bin/firmware/ses-app.bin"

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
* @brief SES_ImageLoadFromFileSetup - Example initialization of firmware update
*        when performing an update without the linked character arrays.
*
* @note  This function is optionally provided to the SES_ImageLoader call.  In
*        this example the parameter provided to SES_ImageLoader is the path to
*        the firmware binary file.
*
* @param[in]    sesId         ID of target SES device
* @param[in]    filename_p    path to the binary file representing the firmware
*
*
* @return                              Status
*   - #SES_OK                          success
*   - #SES_PARAM_ERROR                 configuration of firmware update invalid
*   - #SES_FILE_TYPE_INVALID           firmware path does not end in ".bin"
*   - #SES_IMAGE_SIZE_INVALID          firmware binary file is too large
*/
SES_fwUpdateRequestSetup_t SES_ImageLoadFromFileSetup;

/**
* @brief GetImageBlockFromCharacterArray is an example SES_getImgBlk_tp function
*        that can be used to transfer the bootloader and firmware to the SES for
*        programming.
*
* @note GetImageBlockFromCharacterArray is used when the firmware and bootloader
*       character arrays are directly linked into the SES driver code by defining
*       LINK_FIRMWARE_ARRAY.
*/
SES_getImgBlk_t GetImageBlockFromCharacterArray;

/**
* @brief GetImageBlockFromFile is an example SES_getImgBlk_tp function that can
*        used to transfer the bootloader and firmware to the SES for programming.
*
* @note GetImageBlockFromFile uses a file system implementation to read in blocks
*       of data from binary files representing the bootloader and firmware.  To
*       use this example you must implement the porting layer functions defined
*       in SES_PORT_firmware_update.h.
*/
SES_getImgBlk_t GetImageBlockFromFile;

/**
* @brief SES_AutomaticFirmwareUpdateStatus is an example SES_fwUpdateStatusCallback_tp
*        function that can provide the calling application with status on the
*        firmware update process.
*
* @note See "Status update to Host" information in SES_firmware_update.h for
*       states and "Response to Browser" for error codes.
*/
SES_fwUpdateStatusCallback_t SES_AutomaticFirmwareUpdateStatus;

// End Functions **************************************************************

#endif /* _SES_FIRMWARE_UPDATE_EXAMPLES_ */
