/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

#ifndef CC_FIRMWARE_UPDATE_INTERNAL_H
#define CC_FIRMWARE_UPDATE_INTERNAL_H

#include "../h/ccInterfaceManagement.h"

 /*
 * ccFirmwareUpdateInternal.h is an internal header file.
 * External update controls are exposed in ccFirmwareUpdate.h.
 */

/*! Image Identifiers */
#define CC_BOOTLOADER_HEADER_IDENTIFIER        (0x49484253u)  /*!< "SBHI" */
#define CC_BOOTLOADER_IMAGE_IDENTIFIER         (0x49494253u)  /*!< "SBII" */
#define CC_FW_HEADER_IDENTIFIER                (0x49484653u)  /*!< "SFHI" */
#define CC_FW_IMAGE_IDENTIFIER                 (0x49494653u)  /*!< "SFII" */
#define CC_DEFAULT_BOOTLOADER_HEADER_IDENTIFER (0x48434553u)  /*!< "SECH" */
#define CC_DEFAULT_BOOTLOADER_IMAGE_IDENTIFER  (0X494c4253u)  /*!< "SBLI" */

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
#define CC_SEC_HDR_SIZE                   (8192)
#define CC_IMAGE_SIZE_OFFSET              (0x3C) /* Little-endian payload size */
//
// These values are used to store the ses-bootloader-app header in SRAM:
#define CC_SRAM_HEADER_LOW_LIMIT          0x18000000
//To load the bootloader header when BootROM sends image request
#define CC_BOOTLOADER_HEADER_LOW_LIMIT    0x20000000
#define CC_SRAM_HEADER_MAX_LENGTH         CC_SEC_HDR_SIZE
// This means the image loader will not write data anywhere outside this range
//
// These values are used to store the ses-bootloader-app image in SRAM:
#define CC_SRAM_IMAGE_LOW_LIMIT           0x18002000
//To load the bootloader image when BootROM sends image request
#define CC_BOOTLOADER_IMAGE_LOW_LIMIT     0x20002000
// This means the image loader will not write data anywhere outside this range
//
// These values are used to store the ses-ae-tsn-app header in SRAM:
#define CC_FW_HEADER_LOW_LIMIT            0x00000000
#define CC_FW_HEADER_MAX_LENGTH           CC_SEC_HDR_SIZE
// This means the image loader will not write data anywhere outside this range
//
// These values are used to store the ses-ae-tsn-app image in SRAM:
#define CC_FW_IMAGE_LOW_LIMIT             0x00002000
// This means the image loader will not write data anywhere outside this range
//
////////////////////////////////////////////////////////////////////////////////

/**
 * SMP message callback for SMP_ServiceProgrammingMode service code
 */
int32_t SMP_ServiceProgrammingModeCallback(ccID_t ccId,
                                           uint8_t function,
                                           uint16_t size,
                                           void *data_p);

/**
* @brief SES Image Transfer Init - Register for SMP image transfer and
* programming mode message callbacks
* @return                  Status
*  - #CC_OK               success
*  - #CC_ERROR            failure
*/
int8_t CCImageTransferInit(void);

/**
* @brief SES Rom Request Image - Check if the SES bootROM is requesting
*        a firmware image
*
* @return                    Status
*   - #CC_OK                if firmware image request detected
*   - #CC_TIMEOUT           if no firmware image request detected
*/
int8_t CCRomRequestImage(void);

/**
* @brief SES check firmware version - Check firmware version on SES
* and perform the fimrware update if older firmware is present on SES
*
* @return                    Status
*   - #CC_OK                success
*   - #CC_INVALID_FIRMWARE  invalid firmware present on SES
*/
int32_t CCCheckFirmwareVersion(ccID_t ccId);

#endif  // __CC_FIRMWARE_UPDATE_INTERNAL_H__
