/*
*  Copyright (c)  2020 - 2025 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/
#ifndef CC_FIRMWARE_UPDATE_H
#define CC_FIRMWARE_UPDATE_H

#include <stdint.h>

#include "ccInterfaceManagement.h"

/** @brief Define SIGNATURE_TYPE_PRODUCTION to use production signed images
 */
#define SIGNATURE_TYPE_PRODUCTION

/** @brief Define DISABLE_AUTOMATIC_FW_UPDATE for the driver not to perform
 * automatic firmware update
 */
//#define DISABLE_AUTOMATIC_FW_UPDATE

/** @brief Define LINK_FIRMWARE_ARRAY to include character arrays for
 *  g_ccFirmware and g_ccBootloader in the build of the driver code.
 */
#define LINK_FIRMWARE_ARRAY

/* Response to Browser */
/* Received Abort */
#define CC_ABORTED_BY_DEVICE                   ((uint8_t)255)
/*SES Header validation failed response */
#define CC_SEC_HDR_VALIDATE_FAILED_RESPONSE    ((uint8_t)254)
/* SES Image Hash invalid response */
#define CC_IMG_HASH_INVALID_RESPONSE           ((uint8_t)253)
/* Firmware Update process busy*/
#define CC_FWU_BUSY                            ((uint8_t)252)
/* SES device not responding */
#define CC_DEVICE_NOT_RESPONDING               ((uint8_t)251)
/* Firmware image file type is invalid */
#define CC_FILE_TYPE_INVALID                   ((uint8_t)250)
/* Firmware image file type is invalid */
#define CC_REQUEST_INVALID                     ((uint8_t)249)
/* SES firmware image size is invalid*/
#define CC_IMAGE_SIZE_INVALID                  ((uint8_t)247)
/* SES firmware update process aborted*/
#define CC_FWU_ABORTED                         ((uint8_t)246)
/* Invalid image block size*/
#define CC_IMG_BLK_SIZE_INVALID                ((uint8_t)245)
/* SES firmware update process started*/
#define CC_FWU_STARTED                         ((uint8_t)244)

/* Status update to Host*/
#define CC_STATUS_FW_UPDATE_INITIAL            ((uint8_t)1)
#define CC_STATUS_BL_HEADER_BIN_START          ((uint8_t)30)
#define CC_STATUS_BL_HEADER_BIN_TRANSFERED     ((uint8_t)40)
#define CC_STATUS_BL_IMAGE_BIN_START           ((uint8_t)50)
#define CC_STATUS_BL_IMAGE_BIN_TRANSFERED      ((uint8_t)60)
#define CC_STATUS_FW_HEADER_BIN_START          ((uint8_t)70)
#define CC_STATUS_FW_HEADER_BIN_TRANSFERED     ((uint8_t)80)
#define CC_STATUS_FW_IMAGE_BIN_START           ((uint8_t)90)
#define CC_STATUS_FW_IMAGE_BIN_TRANSFERED      ((uint8_t)100)


/** @brief CC_MSG_TIMEOUT_MS defines how long SES waits for the host to send
 * the next expected image block (in milliseconds), defaults to infinite */
#define CC_MSG_INFINITE_WAIT                   ((uint32_t)0xFFFFFFFF)
#define CC_MSG_TIMEOUT_MS                      CC_MSG_INFINITE_WAIT
#define CC_MSG_MIN_TIMEOUT_MS                  (20)

/** @brief CC_UPDATE_BLOCK_SIZE defines the size of blocks used when
 * transfering firmware to SES.  Default is 512.  Valid values are 256, 512,
 * 1024.
 */
#define CC_UPDATE_BLOCK_SIZE                   ((uint16_t)512)
#define CC_UPDATE_MAX_BLOCK_SIZE               ((uint16_t)1024)

/** @brief CC_FW_IMAGE_MAX_LENGTH defines the largest possible firmware image
 * for the SES.
 */
#define CC_FW_IMAGE_MAX_LENGTH                 ((uint32_t)(1024 * 512))

/** @brief CC_SRAM_IMAGE_MAX_LENGTH defines the largest possible bootloader image
 * for the SES.  This firmware executes out of internal RAM to support
 * programming flash with new firmware.
 */
#define CC_SRAM_IMAGE_MAX_LENGTH               ((uint32_t)(1024 * 100))

/**
 * @enum CC_imageType_t
 * @brief Enumeration for different types of SES images.
 *
 * This enumeration defines the types of images that can be
 * used in the SES firmware update process.
 *
 * @var CC_imageType_t::CC_imageTypeBootloader
 * Bootloader image type.
 *
 * @var CC_imageType_t::CC_imageTypeFirmware
 * Firmware image type.
 */
typedef enum {
  CC_imageTypeBootloader,
  CC_imageTypeFirmware
} CC_imageType_t;

#ifdef LINK_FIRMWARE_ARRAY
extern uint8_t g_ccBootloader[];
extern uint32_t g_ccBootloaderLength;
extern uint8_t g_ccFirmware[];
extern uint32_t g_ccFirmwareLength;
#else
#include "ccSwitch.h"
extern const CC_appInfo_t g_ccBootloaderAppInfo;
extern const CC_appInfo_t g_ccBootloaderAppInfoDev;
#endif /* #ifdef LINK_FIRMWARE_ARRAY */

/** @typedef CC_fwUpdateStatusCallback_t
 *
 *  @brief Callback function to provide application with firmware update process
 *         completion status (refer to "Status update to Host") and error codes
 *         incase of failure
 *
 *  @param[in]  data     The status value. "See Status update to Host"
 */
typedef void (CC_fwUpdateStatusCallback_t)(uint8_t data);
typedef CC_fwUpdateStatusCallback_t (*CC_fwUpdateStatusCallback_tp);


/** @typedef CC_fwUpdateRequestSetup_t
 *
 *  @brief Callback function to allow application to initialize firmware update
 *         process.  This function can be optionally provided to CC_ImageLoader.
 *
 *  @param[in]  param_p    Optional pointer to a callback specific parameter
 *
  * @return                      Status
 *   - #CC_OK                  success
 *   - # <0                     Indicates failure, firmware update process will be halted
 */
typedef int32_t (CC_fwUpdateRequestSetup_t)(void *param_p);
typedef CC_fwUpdateRequestSetup_t (*CC_fwUpdateRequestSetup_tp);

/** @typedef CC_getImgBlk_t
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
 *   - #CC_OK                  success
 *   - # <0                     Indicates failure, firmware update process will be halted
 */
typedef int32_t (CC_getImgBlk_t)(uint8_t *imgBlk_p,
                                  uint32_t *blkSize_p,
                                  CC_imageType_t imageType);
typedef CC_getImgBlk_t (*CC_getImgBlk_tp);


/**
* @brief SES Image Loader - Invoke firmware update process
*
* @note  The timeout on the SES side between each image block is defined by
*        CC_MSG_TIMEOUT_MS.  By default the device will wait indefinitely
*        between blocks. A value less than CC_MSG_MIN_TIMEOUT_MS is invalid and
*        the default timeout will be used.
*
* @param[in]    ccId                  ID of target SES device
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
*   - #CC_OK                  success
*   - #CC_PARAM_ERROR         invalid parameter passed in
*   - #CC_DEVICE_NOT_RESPOND  SES not responding
*   - #CC_ERROR               failure
*/
int32_t CCImageLoader(ccID_t ccId,
                       CC_fwUpdateStatusCallback_tp statusCallback_p,
                       CC_fwUpdateRequestSetup_tp requestSetup_p,
                       void *param_p,
                       CC_getImgBlk_tp imgBlkRequestFunc_p);

/**
* @brief CC_ImageUpdatePreprocessor - Internal driver call to start firmware
*        update based on compile switch configuration.
*
* @note If LINK_FIRMWARE_ARRAY is not defined this function calls CC_ImageLoader
*       with parameters that use the file system to load code.  The symbols
*       CC_BOOTLOADER_BIN, CC_FIRMWARE_BIN, CCImageLoadFromFileSetup, and
*       GetImageBlockFromFile need to customized or replaced for the device
*       application.
*
* @param[in]    ccId                  ID of target SES device
*
* @return                      Status
*   - #CC_OK                  success
*   - #CC_PARAM_ERROR         invalid parameter passed in
*   - #CC_DEVICE_NOT_RESPOND  SES not responding
*   - #CC_ERROR               failure
*/
int32_t CCImageUpdatePreprocessor(ccID_t ccId);

#endif  /* __CC_FIRMWARE_UPDATE_H__*/
