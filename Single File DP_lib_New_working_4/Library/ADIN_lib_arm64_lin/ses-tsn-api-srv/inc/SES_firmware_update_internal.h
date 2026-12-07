/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef __SES_FIRMWARE_UPDATE_INTERNAL_H__
#define __SES_FIRMWARE_UPDATE_INTERNAL_H__

#include "SES_interface_management.h"

 /*
 * SES_firmware_update_internal.h is an internal header file.
 * External update controls are exposed in SES_firmware_update.h.
 */

/*! Image Identifiers */
#define SES_BOOTLOADER_HEADER_IDENTIFIER        (0x49484253u)  /*!< "SBHI" */
#define SES_BOOTLOADER_IMAGE_IDENTIFIER         (0x49494253u)  /*!< "SBII" */
#define SES_FW_HEADER_IDENTIFIER                (0x49484653u)  /*!< "SFHI" */
#define SES_FW_IMAGE_IDENTIFIER                 (0x49494653u)  /*!< "SFII" */
#define SES_DEFAULT_BOOTLOADER_HEADER_IDENTIFER (0x48434553u)  /*!< "SECH" */
#define SES_DEFAULT_BOOTLOADER_IMAGE_IDENTIFER  (0X494c4253u)  /*!< "SBLI" */

////////////////////////////////////////////////////////////////////////////////
//
// SECURITY: SRAM and Flash Image+Header Storage Range Limits:
//
//  1) specify where the low limit for safe storage is and
//  2) specify the max amount of data allowed to be stored there
//
// The secure header size is fixed to be of 8KB in Size.
// Note: If changed in future, this needs to be updated
// The size is derived from platform_confug.h macro SECURE_BOOT_HDR_SIZEs
#define SES_SEC_HDR_SIZE                   (8192)
//
// These values are used to store the ses-bootloader-app header in SRAM:
#define SES_SRAM_HEADER_LOW_LIMIT          0x18000000
//To load the bootloader header when BootROM sends image request
#define SES_BOOTLOADER_HEADER_LOW_LIMIT    0x20000000
#define SES_SRAM_HEADER_MAX_LENGTH         SES_SEC_HDR_SIZE
// This means the image loader will not write data anywhere outside this range
//
// These values are used to store the ses-bootloader-app image in SRAM:
#define SES_SRAM_IMAGE_LOW_LIMIT           0x18002000
//To load the bootloader image when BootROM sends image request
#define SES_BOOTLOADER_IMAGE_LOW_LIMIT     0x20002000
// This means the image loader will not write data anywhere outside this range
//
// These values are used to store the ses-ae-tsn-app header in SRAM:
#define SES_FW_HEADER_LOW_LIMIT            0x00000000
#define SES_FW_HEADER_MAX_LENGTH           SES_SEC_HDR_SIZE
// This means the image loader will not write data anywhere outside this range
//
// These values are used to store the ses-ae-tsn-app image in SRAM:
#define SES_FW_IMAGE_LOW_LIMIT             0x00002000
// This means the image loader will not write data anywhere outside this range
//
////////////////////////////////////////////////////////////////////////////////

/**
 * SMP message callback for SMP_ServiceProgrammingMode service code
 */
int32_t SMP_ServiceProgrammingModeCallback(sesID_t sesId,
                                           uint8_t function,
                                           uint16_t size,
                                           void *data_p);

/**
* @brief SES Image Transfer Init - Register for SMP image transfer and
* programming mode message callbacks
* @return                  Status
*  - #SES_OK               success
*  - #SES_ERROR            failure
*/
int8_t SES_ImageTransferInit(void);

/**
* @brief SES Rom Request Image - Check if the SES bootROM is requesting
*        a firmware image
*
* @return                    Status
*   - #SES_OK                if firmware image request detected
*   - #SES_TIMEOUT           if no firmware image request detected
*/
int32_t SES_RomRequestImage(void);

/**
* @brief SES check firmware version - Check firmware version on SES
* and perform the fimrware update if older firmware is present on SES
*
* @return                    Status
*   - #SES_OK                success
*   - #SES_INVALID_FIRMWARE  invalid firmware present on SES
*/
int32_t SES_CheckFirmwareVersion(sesID_t sesId);

#endif  // __SES_FIRMWARE_UPDATE_INTERNAL_H__
