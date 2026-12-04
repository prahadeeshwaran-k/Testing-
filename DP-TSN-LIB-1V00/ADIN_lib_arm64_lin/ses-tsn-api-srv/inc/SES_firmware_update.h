/*
*  Copyright (c)  2020 - 2025 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/
#ifndef __SES_FIRMWARE_UPDATE_H__
#define __SES_FIRMWARE_UPDATE_H__

#include <stdint.h>

#include "SES_interface_management.h"

/** @brief Define SIGNATURE_TYPE_PRODUCTION to use production signed images
 */
#define SIGNATURE_TYPE_PRODUCTION

/** @brief Define DISABLE_AUTOMATIC_FW_UPDATE for the driver not to perform
 * automatic firmware update
 */
//#define DISABLE_AUTOMATIC_FW_UPDATE

/** @brief Define LINK_FIRMWARE_ARRAY to include character arrays for
 *  SES_firmware_g and SES_bootloader_g in the build of the driver code.
 */
#define LINK_FIRMWARE_ARRAY

/* Response to Browser */
/* Received Abort */
#define SES_ABORTED_BY_DEVICE                   ((uint8_t)255)
/*SES Header validation failed response */
#define SES_SEC_HDR_VALIDATE_FAILED_RESPONSE    ((uint8_t)254)
/* SES Image Hash invalid response */
#define SES_IMG_HASH_INVALID_RESPONSE           ((uint8_t)253)
/* Firmware Update process busy*/
#define SES_FWU_BUSY                            ((uint8_t)252)
/* SES device not responding */
#define SES_DEVICE_NOT_RESPONDING               ((uint8_t)251)
/* Firmware image file type is invalid */
#define SES_FILE_TYPE_INVALID                   ((uint8_t)250)
/* Firmware image file type is invalid */
#define SES_REQUEST_INVALID                     ((uint8_t)249)
/* SES firmware image size is invalid*/
#define SES_IMAGE_SIZE_INVALID                  ((uint8_t)247)
/* SES firmware update process aborted*/
#define SES_FWU_ABORTED                         ((uint8_t)246)
/* Invalid image block size*/
#define SES_IMG_BLK_SIZE_INVALID                ((uint8_t)245)
/* SES firmware update process started*/
#define SES_FWU_STARTED                         ((uint8_t)244)

/* Status update to Host*/
#define SES_STATUS_FW_UPDATE_INITIAL            ((uint8_t)1)
#define SES_STATUS_BL_HEADER_BIN_START          ((uint8_t)30)
#define SES_STATUS_BL_HEADER_BIN_TRANSFERED     ((uint8_t)40)
#define SES_STATUS_BL_IMAGE_BIN_START           ((uint8_t)50)
#define SES_STATUS_BL_IMAGE_BIN_TRANSFERED      ((uint8_t)60)
#define SES_STATUS_FW_HEADER_BIN_START          ((uint8_t)70)
#define SES_STATUS_FW_HEADER_BIN_TRANSFERED     ((uint8_t)80)
#define SES_STATUS_FW_IMAGE_BIN_START           ((uint8_t)90)
#define SES_STATUS_FW_IMAGE_BIN_TRANSFERED      ((uint8_t)100)


/** @brief SES_MSG_TIMEOUT_MS defines how long SES waits for the host to send
 * the next expected image block (in milliseconds), defaults to infinite */
#define SES_MSG_INFINITE_WAIT                   ((uint32_t) 0xFFFFFFFF)
#define SES_MSG_TIMEOUT_MS                      SES_MSG_INFINITE_WAIT
#define SES_MSG_MIN_TIMEOUT_MS                  (20)

/** @brief SES_UPDATE_BLOCK_SIZE defines the size of blocks used when
 * transfering firmware to SES.  Default is 512.  Valid values are 256, 512,
 * 1024.
 */
#define SES_UPDATE_BLOCK_SIZE                   ((uint16_t)512)
#define SES_UPDATE_MAX_BLOCK_SIZE               ((uint16_t)1024)

/** @brief SES_FW_IMAGE_MAX_LENGTH defines the largest possible firmware image
 * for the SES.
 */
#define SES_FW_IMAGE_MAX_LENGTH                 ((uint32_t)(1024 * 512))

/** @brief SES_SRAM_IMAGE_MAX_LENGTH defines the largest possible bootloader image
 * for the SES.  This firmware executes out of internal RAM to support
 * programming flash with new firmware.
 */
#define SES_SRAM_IMAGE_MAX_LENGTH               ((uint32_t)(1024 * 100))

/**
 * @enum SES_imageType_t
 * @brief Enumeration for different types of SES images.
 *
 * This enumeration defines the types of images that can be
 * used in the SES firmware update process.
 *
 * @var SES_imageType_t::SES_imageTypeBootloader
 * Bootloader image type.
 *
 * @var SES_imageType_t::SES_imageTypeFirmware
 * Firmware image type.
 */
typedef enum {
  SES_imageTypeBootloader,
  SES_imageTypeFirmware
} SES_imageType_t;

extern uint8_t * SES_firmware_g;
extern uint8_t * SES_bootloader_g;

#ifdef LINK_FIRMWARE_ARRAY
extern uint32_t SES_bootloaderLength_g;
extern uint32_t SES_firmwareLength_g;
#else
#include "SES_switch.h"
extern const SES_appInfo_t SES_bootloaderAppInfo_g;
extern const SES_appInfo_t SES_bootloaderAppInfoDev_g;
#endif /* #ifdef LINK_FIRMWARE_ARRAY */

/** @typedef SES_fwUpdateStatusCallback_t
 *
 *  @brief Callback function to provide application with firmware update process
 *         completion status (refer to "Status update to Host") and error codes
 *         incase of failure
 *
 *  @param[in]  data     The status value. "See Status update to Host"
 */
typedef void (SES_fwUpdateStatusCallback_t)(uint8_t data);
typedef SES_fwUpdateStatusCallback_t (*SES_fwUpdateStatusCallback_tp);


/** @typedef SES_fwUpdateRequestSetup_t
 *
 *  @brief Callback function to allow application to initialize firmware update
 *         process.  This function can be optionally provided to SES_ImageLoader.
 *
 *  @param[in]  param_p    Optional pointer to a callback specific parameter
 *
  * @return                      Status
 *   - #SES_OK                  success
 *   - # <0                     Indicates failure, firmware update process will be halted
 */
typedef int32_t (SES_fwUpdateRequestSetup_t)(void *param_p);
typedef SES_fwUpdateRequestSetup_t (*SES_fwUpdateRequestSetup_tp);

/** @typedef SES_getImgBlk_t
 *
 *  @brief Callback function signature through which firmware update state
 *         machine requests image blocks
 *
 *  @param[out]  imgBlk_p      Pointer to the image block. The data to be
 *                             transfered should be copied into this buffer.
 *  @param[out]  blkSize_p     Pointer to the image block size. The image block
 *                             size has to be filled in the callback.
 *                             The block sizes should be 256 bytes, 512 bytes or
 *                             1024 bytes only. The block size should be same
 *                             for all the blocks except the last block which
 *                             can be lesser than or equal to the chosen block
 *                             size.
 *  @param[in]   imageType     Tells the callback function if the process is
 *                             expecting data from the bootloader or firmware.
 *
 * @return                      Status
 *   - #SES_OK                  success
 *   - # <0                     Indicates failure, firmware update process will be halted
 */
typedef int32_t (SES_getImgBlk_t)(uint8_t *imgBlk_p,
                                  uint32_t *blkSize_p,
                                  SES_imageType_t imageType);
typedef SES_getImgBlk_t (*SES_getImgBlk_tp);


/**
* @brief SES Image Loader - Invoke firmware update process
*
* @note  The timeout on the SES side between each image block is defined by
*        SES_MSG_TIMEOUT_MS.  By default the device will wait indefinitely
*        between blocks. A value less than SES_MSG_MIN_TIMEOUT_MS is invalid and
*        the default timeout will be used.
*
* @param[in]    sesId                  ID of target SES device
* @param[in]    statusCallback_p       Function pointer to provide application
*                                      with firmware update process completion
*                                      status (refer to "Status update to Host")
*                                      and error codes incase of failure.
* @param[in]    requestSetup_p         Optional function pointer to application
*                                      specific callback for initializing the
*                                      firmware update process.
* @param{in]    param_p                Pointer to optional parameter data to be passed to requestSetup_p
*                                      function.
* @param[in]    imgBlkRequestFunc_p    Function pointer to get the image in
*                                      blocks. The firmware update state machine
*                                      requests a new block of image through
*                                      this callback function.
*
* @return                      Status
*   - #SES_OK                  success
*   - #SES_PARAM_ERROR         invalid parameter passed in
*   - #SES_DEVICE_NOT_RESPOND  SES not responding
*   - #SES_ERROR               failure
*/
int32_t SES_ImageLoader(sesID_t sesId,
                       SES_fwUpdateStatusCallback_tp statusCallback_p,
                       SES_fwUpdateRequestSetup_tp requestSetup_p,
                       void *param_p,
                       SES_getImgBlk_tp imgBlkRequestFunc_p);

/**
* @brief SES_ImageUpdatePreprocessor - Internal driver call to start firmware
*        update based on compile switch configuration.
*
* @note If LINK_FIRMWARE_ARRAY is not defined this function calls SES_ImageLoader
*       with parameters that use the file system to load code.  The symbols
*       SES_BOOTLOADER_BIN, SES_FIRMWARE_BIN, SES_ImageLoadFromFileSetup, and
*       GetImageBlockFromFile need to customized or replaced for the device
*       application.
*
* @param[in]    sesId                  ID of target SES device
*
* @return                      Status
*   - #SES_OK                  success
*   - #SES_PARAM_ERROR         invalid parameter passed in
*   - #SES_DEVICE_NOT_RESPOND  SES not responding
*   - #SES_ERROR               failure
*/
int32_t SES_ImageUpdatePreprocessor(sesID_t sesId);

#endif  /* __SES_FIRMWARE_UPDATE_H__*/
