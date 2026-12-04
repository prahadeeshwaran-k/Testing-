/*
*  Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <endian.h>

#include "SES_ROUTE_library.h"

#include "SMP_services.h"
#include "SMP_stack_api.h"

#include "SES_codes.h"
#include "SES_debug.h"
#include "SES_switch.h"
#include "SES_port_api.h"
#include "SES_firmware_update.h"
#include "SES_firmware_update_internal.h"
#include "SES_firmware_update_examples.h"

// Macros, typedefs, enums ****************************************************

/* Max binary bytes*/
/* (64 + 8) kbytes (Bootloader image + header)*/
#define SES_BL_IMAGE_BINARY_MAX                 (73728)
/* Note: If the default MAC address in pc_defaults.h and ses_defaults.h
changes, the below data must be updated accordingly */
#define DEFAULT_MAC_0  (0x7A)
#define DEFAULT_MAC_1  (0xC6)
#define DEFAULT_MAC_2  (0xBB)
#define DEFAULT_MAC_3  (0xFF)
#define DEFAULT_MAC_4  (0xFE)
#define DEFAULT_MAC_5  (0x00)

#define SES_FIRMWARE_APP_INFO_ADDR              (0x2344)
#define SES_ONE_SEC                             (1000)

/* Programing mode command retry timout - Milliseconds*/
#define SES_PROGRAMMING_MODE_TIME_OUT           (6 * SES_ONE_SEC)
#define SES_PM_RETRY_LIMIT                      (5)
#define SES_FW_MSG_TIMEOUT_MS                   (300)

/* BootROM image request timeout*/
#define SES_BOOTROM_IMAGE_REQUEST_TIME_OUT      (2 * SES_ONE_SEC)

/* Image transfer timout and retry limit*/
#define SES_NACK_RETRY_LIMIT                    (5)
#define SES_ERASE_RETRY_LIMIT                   (5)
#define SES_MAX_BLOCK_SIZE                      (1024)
#define SES_MIN_BLOCK_SIZE                      (256)
#define SES_FIRST_BLOCK_OVERHEAD                (16) /* SES_imageHeader_t */
#define SES_MAX_IMG_BLK_SIZE                    (SES_MAX_BLOCK_SIZE + \
                                                 SES_FIRST_BLOCK_OVERHEAD)
#define SES_IMAGE_REQUEST_TYPE                  (2)
#define SES_LAST_BLOCK                          (1)

/* Max binary bytes*/
/* (512 + 8)kbytes (firmware + header)*/
#define SES_FW_IMAGE_BINARY_MAX                 (532480)

#define SES_IMAGE_SIZE_OFFSET                   (0x3C)

/* Firmware update statemachine status */
#define SES_FW_SM_IN_PROGRESS                   (0)
#define SES_FW_SM_DONE                          (1)

/**
 * @enum SES_imageHeader_t;
 * @brief Structure representing the header of an SES firmware image.
 */
typedef struct {
  int32_t   IML_reserved1;
  uint32_t  IML_reserved2;
  uint32_t  imageSize;
  uint32_t   imageDest;
} SES_imageHeader_t;

/**
 * @struct SES_image_t
 * @brief Represents an image block used in the firmware
 * update process.
 */
typedef struct {
  uint32_t  blockId;
  uint32_t  blockLength;
  union {
    uint8_t             block[SES_MAX_IMG_BLK_SIZE];
    SES_imageHeader_t   imageHeader;
  };
} SES_image_t;

/**
 * @enum SES_uploadState_t
 * @brief Enumeration of the different states in the firmware
 * update process.
 */
typedef enum {
  SES_DEFAULT,
  SES_BOOTLOADER_HEADER,
  SES_BOOTLOADER_IMAGE,
  SES_FW_HEADER,
  SES_FW_IMAGE
} SES_uploadState_t;

/**
 * @enum SES_transferState_t
 * @brief The states are used to determine the next action in the
 * firmware update process.
 */
typedef enum {
  SES_HOST_PROGRAM_STATE,
  SES_HOST_PARK_STATE,
  SES_HOST_SEND_FIRST_DATA_STATE,
  SES_HOST_SEND_NEXT_DATA_STATE,
  SES_HOST_NACK_RETRY_STATE,
  SES_HOST_ABORT_STATE,
} SES_transferState_t;

/**
 * @struct SES_fwUpdateInstance_t
 * @brief This structure holds instance parameters for the firmware update process.
 *
 */
typedef struct {
  uint8_t eraseRetryCount;  /**< Retry count for flash erase */
  uint8_t nackRetryCount;   /**< Retry count for NACK */

  uint32_t timeout;         /**< Timeout value */

  SMP_service_t serviceCode; /**< Service code */
  SES_image_t image;         /**< Image data */
  SES_imageType_t imageType; /**< Type of the image */

  uint32_t fmuTotalByteCount; /**< Total byte count for firmware update */
  uint32_t totalImageSize;    /**< Total size of the image */

  uint32_t blockType;         /**< Type of the image block */
  uint32_t blockSize;          /**< Size of the image block */

  /**< Function pointer to the image block retrieval function */
  SES_getImgBlk_tp getImgBlkFunc_p;
  /**< Function pointer to the firmware update status callback function */
  SES_fwUpdateStatusCallback_tp firmwareCallbackHost_p;
} SES_fwUpdateInstance_t;

/**
 * @brief Structure to hold the status and transition states
 * of the firmware update process.
 */
typedef struct {
  uint32_t imageStartAddress;    /**< Image start address */
  uint8_t status;                /**< Firmware update status */
  uint8_t prgmFunctionCode;      /**< Programming function code */
  SES_uploadState_t uploadState; /**< Upload state */
  SES_transferState_t transferState; /**< Transfer state */
} SES_fwUpdateStateInfo_t;

typedef int* SES_sem_t;

static SES_fwUpdateStateInfo_t stateParam_g = {
  .status = SES_FWU_BUSY,
  .imageStartAddress = 0,
  .uploadState = SES_BOOTLOADER_HEADER,
  .transferState = SES_HOST_PROGRAM_STATE,
  .prgmFunctionCode = SMP_FW_PROGRAMMING_MODE
};

/* Semaphore for firmware update sync*/
static SES_sem_t SES_fwUpdateSyncSemaphore_g;
/* Automatic Firmware update signal semaphore */
static SES_sem_t SES_autoFwUpdateSemaphore_g;
/* Semaphore for protecting global access*/
static SES_sem_t SES_stateProtectSemaphore_g;
// End Macros, typedefs, enums *************************************************

// Global variables (globals, static globals, externs) *************************

#ifndef LINK_FIRMWARE_ARRAY
/* Define bootloader image information with default data. */
const SES_appInfo_t SES_bootloaderAppInfo_g = {
  { 1 },                                    /* appInfoVersion */
  {384},                                    /* buildNumber */
  {"SES Bootloader Application"},         /* name */
  {"SC0000520"},                          /* partNum */
  {"006"}                                 /* version */
};


const SES_appInfo_t SES_firmwareAppInfo_g = {
  { 1 },                                    /* appInfoVersion */
  {453},                                    /* buildNumber */
  {"TSN Agent SES Application"},          /* name */
  {"SC0000519"},                          /* partNum */
  {"006"}                                 /* version */
};

#endif

/* Bootloader Image MAC address will be default mac */
uint8_t defaultMac_g[6] = { DEFAULT_MAC_0,
                            DEFAULT_MAC_1,
                            DEFAULT_MAC_2,
                            DEFAULT_MAC_3,
                            DEFAULT_MAC_4,
                            DEFAULT_MAC_5 };

// End Global variables (globals, static globals, externs) *********************

// Static Function Prototypes **************************************************
static int8_t ImageRequestResponse(
    sesID_t sesId,
    uint32_t imageRequestType,
    uint8_t functionCode);
static int32_t ImageTransferStateMachine(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p);
static int8_t HandleProgrammingMessage(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p);
static int32_t CalculateFwUpdateBytes(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p);
static int32_t HandleUploadState(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p);
static int32_t HandleTransferStage(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p);
static uint32_t GetImageSize(uint8_t *imgHdr_p);
static int8_t StateDefault(void);

// End Static Function Prototypes **********************************************

/*===============================  C O D E  ===============================*/

/**
* SMP message callback for SMP_serviceProgram mode
* -Request SES to Load mode
* @param[in]    sesId               SES ID
* @param[in]    function            Function code
* @param[in]    size                Message size
* @param[in]    data_p              Data
*
* @return  SES_OK
*/
int32_t SES_FwUpdateProgrammingModeCallback(sesID_t sesId,
                                            uint8_t function,
                                            uint16_t size,
                                            void *data_p)
{
  /* eliminate warnings for unused parameters */
  (void)sesId;
  (void)size;
  (void)data_p;

  /* Protect global access */
  SES_PORT_WaitSemaphore(SES_stateProtectSemaphore_g, SES_MSG_INFINITE_WAIT);
  stateParam_g.prgmFunctionCode = function;
  stateParam_g.transferState = SES_HOST_PROGRAM_STATE;
  SES_PORT_SignalSemaphore(SES_stateProtectSemaphore_g);

  SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
  return SES_OK;
}

/**
* SMP message callback for SMP_serviceProgram for image transfer
*
* @param[in]    sesId               SES ID
* @param[in]    function            Function code
* @param[in]    messageSize         Message size
* @param[in]    data_p              Data
*
* @return  SES_OK
*/
int32_t SES_ImageTransfer_MessageCallback(sesID_t sesId,
                                          uint8_t function,
                                          uint16_t messageSize,
                                          void *data_p)
{
  /* eliminate warnings for unused parameters */
  (void)messageSize;
  uint32_t *imageRequestMessage_p = (uint32_t *)data_p;

  /* Protect global access */
  SES_PORT_WaitSemaphore(SES_stateProtectSemaphore_g, SES_MSG_INFINITE_WAIT);
  ImageRequestResponse(sesId,
                       le32toh(imageRequestMessage_p[SES_IMAGE_REQUEST_TYPE]),
                       function);
  SES_PORT_SignalSemaphore(SES_stateProtectSemaphore_g);

  return SES_OK;
}

/**
* SES Image Transfer Init - Register for SMP image transfer and
* programming mode message callbacks

* @return  SES_OK/SES_ERROR
*/
int8_t SES_ImageTransferInit(void)
{
  /* create a semaphore for automatic firmware status */
  SES_autoFwUpdateSemaphore_g = SES_PORT_CreateSemaphore(0, 1);
  if (SES_autoFwUpdateSemaphore_g == NULL) {
    return SES_ERROR;
  }

  /* create a semaphore for firmware status */
  SES_fwUpdateSyncSemaphore_g = SES_PORT_CreateSemaphore(1, 1);
  if (SES_fwUpdateSyncSemaphore_g == NULL) {
    return SES_ERROR;
  }
  /* create a semaphore for protecting global access for state param */
  SES_stateProtectSemaphore_g = SES_PORT_CreateSemaphore(1, 1);
  if (SES_stateProtectSemaphore_g == NULL) {
    return SES_ERROR;
  }
  /* Register SMP message callback for SMP_serviceProgram */
  if (SMP_RegisterService(SMP_serviceProgram,
    (SMP_ServiceHandler_t)SES_ImageTransfer_MessageCallback) != false) {
    return SES_ERROR;
  }

  /* Register SMP message callback for SMP_serviceProgram mode */
  if (SMP_RegisterService(SMP_serviceProgrammingMode,
    (SMP_ServiceHandler_t)SES_FwUpdateProgrammingModeCallback) != false) {
    return SES_ERROR;
  }

  return SES_OK;
}

/**
* @brief SES Rom Request Image - Check if the SES bootROM is requesting
*        a firmware image
*
* @return                    Status
*   - #SES_OK                if firmware image request detected
*   - #SES_TIMEOUT           if no firmware image request detected
*/
int32_t SES_RomRequestImage(void)
{
	// Wait for image request from BootROM to be received
	// Relay any timeouts or errors to the caller
	return SES_PORT_WaitSemaphore(SES_autoFwUpdateSemaphore_g,
		SES_BOOTROM_IMAGE_REQUEST_TIME_OUT);
}

/**
* SES check firmware version and update - Check the Firmware version on the SES
* with the firmware available at the driver and perform the fimrware update if
* older firmware is present on SES.
*
* @return  SES_OK/SES_INVALID_FIRMWARE
*/
#ifndef DISABLE_AUTOMATIC_FW_UPDATE
int32_t SES_CheckFirmwareVersion(sesID_t sesId)
{
  int32_t rv = SES_OK;
  SES_appInfo_t deviceFwInfo;
  SES_appInfo_t *localFwInfo_p;

#ifdef LINK_FIRMWARE_ARRAY
  localFwInfo_p = (SES_appInfo_t *)(SES_firmware_g + SES_FIRMWARE_APP_INFO_ADDR);
#else
#ifdef SIGNATURE_TYPE_PRODUCTION
  localFwInfo_p = (SES_appInfo_t *)&SES_firmwareAppInfo_g;
#else
  localFwInfo_p = (SES_appInfo_t *)&SES_firmwareAppInfoDev_g;
#endif /* SIGNATURE_TYPE_PRODUCTION */
#endif /* LINK_FIRMWARE_ARRAY */

  rv = SES_MX_GetFirmwareInfo(sesId, &deviceFwInfo, sizeof(deviceFwInfo));
  if (rv == SES_OK) {
    if ((strncmp(deviceFwInfo.version, "dev", strlen("dev")) != 0) &&
        (memcmp(&deviceFwInfo, localFwInfo_p, sizeof(deviceFwInfo)) != 0)) {
      /*Return SES_INVALID_FIRMWARE if there is firmware mismatch*/
      rv = SES_INVALID_FIRMWARE;
    }
  }
  return rv;
}
#endif /* DISABLE_AUTOMATIC_FW_UPDATE */

/**
* SES_ImageUpdatePreprocessor -
*
* @return  SES_OK/SES_INVALID_FIRMWARE/SES_FIRMWARE_UPDATE_FAILURE/
SES_DEVICE_NOT_RESPOND
*/
int32_t SES_ImageUpdatePreprocessor(sesID_t sesId)
{
#ifdef LINK_FIRMWARE_ARRAY
    return (SES_ImageLoader(sesId,
                            SES_AutomaticFirmwareUpdateStatus,
                            NULL,
                            NULL,
                            GetImageBlockFromCharacterArray));
#else
    /* Change filename parameter below and call SES_ImageLoader with the correct
     * info and block transfer functions */
    return (SES_ImageLoader(sesId,
                            SES_AutomaticFirmwareUpdateStatus,
                            SES_ImageLoadFromFileSetup,
                            SES_FIRMWARE_BIN, /* replace with correct file path */
                            GetImageBlockFromFile));
#endif /* LINK_FIRMWARE_ARRAY */
}

static void ReportFirmwareStatus(SES_fwUpdateStatusCallback_tp callback, uint8_t status)
{
  if (callback != NULL) {
    callback(status);
  }
}

/**
* SES Image Loader - Load the firmware and bootloader images to the SES device.
*
* @param[in]    sesId                     SES ID
* @param[in]    statusCallback_p          Optional firmware update status callback function pointer
* @param[in]    requestSetup_p            Optional function pointer to application specific setup function
* @param[in]    param_p                   Optional parameter to be passed to setup callback
* @param[in]    imgBlkRequestFunc_p       Function pointer to the image block retrieval function
*
* @return  SES_OK/SES_PARAM_ERROR/SES_FIRMWARE_UPDATE_FAILURE
*/
int32_t SES_ImageLoader(sesID_t sesId,
                       SES_fwUpdateStatusCallback_tp statusCallback_p,
                       SES_fwUpdateRequestSetup_tp requestSetup_p,
                       void *param_p,
                       SES_getImgBlk_tp imgBlkRequestFunc_p)
{
  int32_t rv = SES_OK;
  int32_t done = SES_FW_SM_IN_PROGRESS;
  SES_fwUpdateInstance_t instanceParam;

  memset(&instanceParam, 0, sizeof(SES_fwUpdateInstance_t));

  instanceParam.firmwareCallbackHost_p = statusCallback_p;

  if (imgBlkRequestFunc_p == NULL) {
    if (statusCallback_p != NULL) {
      DBG_ERROR("Memory block update function address invalid\n");
    }
    ReportFirmwareStatus(statusCallback_p, SES_REQUEST_INVALID);
    return SES_REQUEST_INVALID;
  }
  instanceParam.getImgBlkFunc_p = imgBlkRequestFunc_p;

  if (requestSetup_p != NULL) {
    rv = requestSetup_p(param_p);
    if (rv < 0) {
      if (statusCallback_p != NULL) {
        DBG_ERROR("Unable to initialize firmware update\n");
      }
      ReportFirmwareStatus(statusCallback_p, (uint8_t)rv);
      return rv;
    }
  }
  /* initial checks are complete, update status */
  ReportFirmwareStatus(statusCallback_p, SES_STATUS_FW_UPDATE_INITIAL);

  /*
  * It waits for a response to the previous firmware update message
  * and updates the transfer state based on the response.
  * Manages the state machine for the image transfer process.
  */
  instanceParam.timeout = SES_FW_MSG_TIMEOUT_MS;
  while (!done) {
    /* Wait for the response for the previous firmware update message */
    rv = SES_PORT_WaitSemaphore(SES_fwUpdateSyncSemaphore_g,
                                instanceParam.timeout);
    if (rv == SES_PORT_TIMEOUT) {
      SES_PORT_WaitSemaphore(SES_stateProtectSemaphore_g, SES_MSG_INFINITE_WAIT);
      stateParam_g.status = SES_DEVICE_NOT_RESPONDING;
      stateParam_g.transferState = SES_HOST_NACK_RETRY_STATE;
      SES_PORT_SignalSemaphore(SES_stateProtectSemaphore_g);
    }

    /*Lock semaphore to protect global access */
    SES_PORT_WaitSemaphore(SES_stateProtectSemaphore_g, SES_MSG_INFINITE_WAIT);
    done = ImageTransferStateMachine(sesId, &instanceParam);
    /*Unlock semaphore for state*/
    SES_PORT_SignalSemaphore(SES_stateProtectSemaphore_g);
  }

  /* Release semaphore after the fw update so that sequential call to the
   * function won't get stuck indefinetly in the wait
   */
  SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);

  SES_PORT_WaitSemaphore(SES_stateProtectSemaphore_g, SES_MSG_INFINITE_WAIT);
  if (stateParam_g.status == SES_SEC_HDR_VALIDATE_FAILED_RESPONSE ||
      stateParam_g.status == SES_IMG_HASH_INVALID_RESPONSE ||
      stateParam_g.status == SES_ABORTED_BY_DEVICE ||
      stateParam_g.status == SES_FWU_ABORTED) {
    StateDefault();
    memset(&instanceParam, 0, sizeof(SES_fwUpdateInstance_t));
    rv = SES_FIRMWARE_UPDATE_FAILURE;
  }
  SES_PORT_SignalSemaphore(SES_stateProtectSemaphore_g);

  return rv;
}

/**
* @brief Responds to SES Device for an image request.
*
* This function handles various image request types and function codes
* to manage the firmware update process for SES devices. It updates the
* state parameters and signals the appropriate semaphores based on the
* request type and function code.
*
* @param[in] sesId              SES device identifier
* @param[in] imageRequestType   Image request type
* @param[in] functionCode       Function code
*
* @return int8_t                Status of the operation
*/
static int8_t ImageRequestResponse(sesID_t sesId,
                                   uint32_t imageRequestType,
                                   uint8_t functionCode)
{
  (void)sesId;
  switch (functionCode) {

  case SMP_PROG_SERVICE_IMG_REQUEST:
    /* Image is being requested. The image identifier is provided. */
    switch (imageRequestType) {
    case SES_DEFAULT_BOOTLOADER_HEADER_IDENTIFER:
      stateParam_g.imageStartAddress = SES_BOOTLOADER_HEADER_LOW_LIMIT;
      stateParam_g.uploadState = SES_BOOTLOADER_HEADER;
      stateParam_g.transferState = SES_HOST_SEND_FIRST_DATA_STATE;
      SES_PORT_SignalSemaphore(SES_autoFwUpdateSemaphore_g);
      break;

    case SES_DEFAULT_BOOTLOADER_IMAGE_IDENTIFER:
      stateParam_g.imageStartAddress = SES_BOOTLOADER_IMAGE_LOW_LIMIT;
      stateParam_g.uploadState = SES_BOOTLOADER_IMAGE;
      stateParam_g.transferState = SES_HOST_SEND_FIRST_DATA_STATE;
      SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
      break;

    case SES_BOOTLOADER_HEADER_IDENTIFIER:
      stateParam_g.imageStartAddress = SES_SRAM_HEADER_LOW_LIMIT;
      stateParam_g.uploadState = SES_BOOTLOADER_HEADER;
      stateParam_g.transferState = SES_HOST_SEND_FIRST_DATA_STATE;
      SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
      break;

    case SES_BOOTLOADER_IMAGE_IDENTIFIER:
      stateParam_g.imageStartAddress = SES_SRAM_IMAGE_LOW_LIMIT;
      stateParam_g.uploadState = SES_BOOTLOADER_IMAGE;
      stateParam_g.transferState = SES_HOST_SEND_FIRST_DATA_STATE;
      SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
      break;

    case SES_FW_HEADER_IDENTIFIER:
      stateParam_g.imageStartAddress = SES_FW_HEADER_LOW_LIMIT;
      stateParam_g.uploadState = SES_FW_HEADER;
      stateParam_g.transferState = SES_HOST_SEND_FIRST_DATA_STATE;
      SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
      break;

    case SES_FW_IMAGE_IDENTIFIER:
      stateParam_g.imageStartAddress = SES_FW_IMAGE_LOW_LIMIT;
      stateParam_g.uploadState = SES_FW_IMAGE;
      stateParam_g.transferState = SES_HOST_SEND_FIRST_DATA_STATE;
      SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
      break;

    default:
      DBG_INFO("SMP_PROG_SERVICE_IMG_REQUEST[Unknown Identifier] \n");
      break;
    }
    break;

  case SMP_PROG_SERVICE_ACK:
    stateParam_g.status = SES_FWU_STARTED;
    stateParam_g.transferState = SES_HOST_SEND_NEXT_DATA_STATE;
    SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
    DBG_INFO("SMP_PROG_SERVICE_ACK\n");
    break;

  case SMP_PROG_SERVICE_NAK:
    if (stateParam_g.status == SES_FWU_STARTED) {
      /* Avoid NACK frames with Image requests*/
      stateParam_g.transferState = SES_HOST_NACK_RETRY_STATE;
      SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
      DBG_INFO("SMP_PROG_SERVICE_NAK\n");
    }
    break;

  case SMP_PROG_SERVICE_ABORT_ACK:
    stateParam_g.transferState = SES_HOST_ABORT_STATE;
    SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
    DBG_INFO("SMP_PROG_SERVICE_ABORT_ACK\n");
    break;

  case SMP_PROG_SERVICE_XFER_SUCCESS:
    stateParam_g.transferState = SES_HOST_PARK_STATE;
    SES_PORT_SignalSemaphore(SES_fwUpdateSyncSemaphore_g);
    DBG_INFO("SMP_PROG_SERVICE_XFER_SUCCESS\n");
    break;

  default:
    break;
  }
  return SES_OK;
}

/**
* @brief Handle image transfer and manage state transitions for firmware update.
*
* This function implements a state machine to handle the image transfer process
* during a firmware update. It manages different states such as parking, programming,
* sending first data block, sending next data block, retrying on NACK, and aborting
* the transfer. Depending on the current state, it performs the necessary actions
* and transitions to the next state.
*
* @param[in] sesId       SES ID
* @param[in] instanceParam_p Pointer to the instance parameters for the firmware update.
*
* @return int32_t Status of the state machine process.
*/
static int32_t ImageTransferStateMachine(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p)
{
  int32_t done = SES_FW_SM_IN_PROGRESS;
  int32_t rv;
  uint32_t *data_p = NULL;
  uint32_t msgTimeoutMs = SES_MSG_TIMEOUT_MS;

  switch (stateParam_g.transferState) {

  case SES_HOST_PARK_STATE:
    instanceParam_p->timeout = SES_PROGRAMMING_MODE_TIME_OUT;
    instanceParam_p->nackRetryCount = 0;
    done = HandleTransferStage(sesId, instanceParam_p);
    return done;

  case SES_HOST_PROGRAM_STATE:
    stateParam_g.status = SES_FWU_STARTED;
    instanceParam_p->serviceCode = SMP_serviceProgrammingMode;
    instanceParam_p->timeout = SES_PROGRAMMING_MODE_TIME_OUT;
    rv = HandleProgrammingMessage(sesId, instanceParam_p);
    if (rv != SES_OK) {
      stateParam_g.status = SES_FWU_ABORTED;
      return SES_FW_SM_DONE;
    }
    if (instanceParam_p->blockType == SMP_FW_PROGRAMMING_MODE) {
      instanceParam_p->blockSize = sizeof(msgTimeoutMs);
      data_p = &msgTimeoutMs;
    } else {
      instanceParam_p->blockSize = 0;
      data_p = NULL;
    }
    break;

  case SES_HOST_SEND_FIRST_DATA_STATE:
    instanceParam_p->serviceCode = SMP_serviceProgram;
    instanceParam_p->timeout = SES_BOOTROM_IMAGE_REQUEST_TIME_OUT;
    memset(&(instanceParam_p->image), 0, sizeof(SES_image_t));
    instanceParam_p->blockType = SMP_PROG_SERVICE_FIRST_DATA_BLOCK;
    rv = CalculateFwUpdateBytes(sesId, instanceParam_p);
    if (rv != SES_OK) {
      stateParam_g.status = SES_FWU_ABORTED;
      return SES_FW_SM_DONE;
    }
    data_p = (uint32_t *) &(instanceParam_p->image);
    DBG_INFO("SMP_PROG_SERVICE_FIRST_DATA_BLOCK : %d\n",
             instanceParam_p->image.blockId);
    break;

  case SES_HOST_SEND_NEXT_DATA_STATE:
    instanceParam_p->serviceCode = SMP_serviceProgram;
    instanceParam_p->image.blockId -= 1;
    instanceParam_p->timeout = SES_FW_MSG_TIMEOUT_MS;

    if (instanceParam_p->image.blockId == 0x0) {
      /* Send transfer complete message */
      DBG_INFO("SMP_PROG_SERVICE_XFER_COMPLETE\n");
      instanceParam_p->blockType = SMP_PROG_SERVICE_XFER_COMPLETE;
      instanceParam_p->blockSize = 0;
    } else {
      instanceParam_p->blockType = SMP_PROG_SERVICE_NEXT_DATA_BLOCK;
      rv = HandleUploadState(sesId, instanceParam_p);
      if (rv != SES_OK) {
        stateParam_g.status = SES_FWU_ABORTED;
        return SES_FW_SM_DONE;
      }
      data_p = (uint32_t *)&(instanceParam_p->image);
      DBG_INFO("SMP_PROG_SERVICE_NEXT_DATA_BLOCK: %d\n",
               instanceParam_p->image.blockId);
      /* Send next data block to device */
    }
    break;

  case SES_HOST_NACK_RETRY_STATE:
    /* Exit from state machine when NACK retry limit reached */
    if (instanceParam_p->nackRetryCount >= SES_NACK_RETRY_LIMIT) {
      ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_FWU_ABORTED);
      stateParam_g.status = SES_FWU_ABORTED;
      if (instanceParam_p->firmwareCallbackHost_p != NULL) {
        DBG_ERROR(" NACK retry limit excedded\n");
      }
      rv = SES_ERROR;
      done = SES_FW_SM_DONE;
    } else if (instanceParam_p->serviceCode == SMP_serviceProgrammingMode) {
      data_p = &msgTimeoutMs;
    } else {
      /* Resend the previous block */
      DBG_INFO("SMP_PROG_SERVICE_RETRY_DATA_BLOCK: %d\n",
               instanceParam_p->image.blockId);
      data_p = (uint32_t *)&(instanceParam_p->image);
    }
    instanceParam_p->nackRetryCount += 1;
    break;

  case SES_HOST_ABORT_STATE:
    stateParam_g.status = SES_FWU_ABORTED;
    instanceParam_p->serviceCode = SMP_serviceProgram;
    instanceParam_p->blockType = SMP_PROGRAM_SERVICE_ABORT_XFER;
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_ABORTED_BY_DEVICE);
    done = SES_FW_SM_DONE;
    break;

  default:
    break;
  }

  uint8_t txImageBuf[SES_MAX_IMG_BLK_SIZE + 32];
  void *sendData_p = (void *)data_p;
  uint16_t sendSize = (uint16_t)instanceParam_p->blockSize;
  uint32_t leMsgTimeout;

  if (instanceParam_p->serviceCode == SMP_serviceProgram && data_p != NULL && sendSize > 0) {
    uint8_t *p = txImageBuf;
    uint32_t u32_tmp;

    if (instanceParam_p->blockType == SMP_PROG_SERVICE_FIRST_DATA_BLOCK) {
      u32_tmp = htole32(instanceParam_p->image.blockId);
      memcpy(p, &u32_tmp, 4); p += 4;

      u32_tmp = htole32(instanceParam_p->image.blockLength);
      memcpy(p, &u32_tmp, 4); p += 4;

      u32_tmp = htole32((uint32_t)instanceParam_p->image.imageHeader.IML_reserved1);
      memcpy(p, &u32_tmp, 4); p += 4;

      u32_tmp = htole32(instanceParam_p->image.imageHeader.IML_reserved2);
      memcpy(p, &u32_tmp, 4); p += 4;

      u32_tmp = htole32(instanceParam_p->image.imageHeader.imageSize);
      memcpy(p, &u32_tmp, 4); p += 4;

      u32_tmp = htole32(instanceParam_p->image.imageHeader.imageDest);
      memcpy(p, &u32_tmp, 4); p += 4;

      memcpy(p, instanceParam_p->image.block + sizeof(SES_imageHeader_t), instanceParam_p->image.blockLength);
      sendData_p = txImageBuf;
    } else if (instanceParam_p->blockType == SMP_PROG_SERVICE_NEXT_DATA_BLOCK) {
      u32_tmp = htole32(instanceParam_p->image.blockId);
      memcpy(p, &u32_tmp, 4); p += 4;

      u32_tmp = htole32(instanceParam_p->image.blockLength);
      memcpy(p, &u32_tmp, 4); p += 4;

      memcpy(p, instanceParam_p->image.block, instanceParam_p->image.blockLength);
      sendData_p = txImageBuf;
    }
  } else if (instanceParam_p->serviceCode == SMP_serviceProgrammingMode && data_p != NULL && sendSize == sizeof(uint32_t)) {
    leMsgTimeout = htole32(*(uint32_t *)data_p);
    sendData_p = &leMsgTimeout;
  }

  SMP_SendMessage(sesId,
                  SMP_msgHdrVersionBoot,
                  instanceParam_p->serviceCode,
                  (uint8_t)instanceParam_p->blockType,
                  sendSize,
                  SMP_bestEffort,
                  sendData_p,
                  false);
  return done;
}

/**
* @brief Handles the upload state for firmware updates.
*
* This function processes the current upload state and sets the appropriate
* image type and start code. It also fills the image header with a valid
* address and requests the next image block.
*
* @param sesId        Session identifier.
* @param instanceParam_p  Pointer to the instance parameters for the firmware update.
*
* @return int32_t     Returns SES_OK on success, or SES_ERROR on failure.
*/
static int32_t HandleUploadState(sesID_t sesId,
                                 SES_fwUpdateInstance_t *instanceParam_p)
{
  (void)sesId;
  int32_t rv = SES_OK;
  uint8_t *imgBlk_p;
  uint32_t baseSize;

  /* Find the image type */
  switch (stateParam_g.uploadState) {
    case SES_BOOTLOADER_HEADER:
    case SES_BOOTLOADER_IMAGE:
      instanceParam_p->imageType = SES_imageTypeBootloader;
      break;
    case SES_FW_HEADER:
    case SES_FW_IMAGE:
      instanceParam_p->imageType = SES_imageTypeFirmware;
      break;
    default:
      return SES_ERROR;
  }

  /* Fill image header with valid address */
  instanceParam_p->image.imageHeader.IML_reserved1 = 0x00000000;
  instanceParam_p->image.imageHeader.IML_reserved2 = 0x00000000;
  instanceParam_p->image.imageHeader.imageDest = stateParam_g.imageStartAddress;

  /* First data block will have header*/
  imgBlk_p = instanceParam_p->image.block + \
      (instanceParam_p->blockType == SMP_PROG_SERVICE_FIRST_DATA_BLOCK ?
       sizeof(SES_imageHeader_t) : 0);

  /* Request image block */
  rv = instanceParam_p->getImgBlkFunc_p(imgBlk_p,
                                        &(instanceParam_p->image.blockLength),
                                        instanceParam_p->imageType);
  if (rv == SES_PARAM_ERROR) {
    return SES_ERROR;
  }

  if (instanceParam_p->image.blockId != SES_LAST_BLOCK) {
    if ((instanceParam_p->image.blockLength > SES_MAX_BLOCK_SIZE) ||
      (instanceParam_p->image.blockLength < SES_MIN_BLOCK_SIZE)) {
      ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_IMG_BLK_SIZE_INVALID);
      return SES_ERROR;
    }
  } else {
    /* The last block can be lesser than SES_MIN_BLOCK_SIZE. So check only
    for SES_MAX_BLOCK_SIZE */
    if (instanceParam_p->image.blockLength > SES_MAX_BLOCK_SIZE) {
      ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_IMG_BLK_SIZE_INVALID);
      return SES_ERROR;
    }
  }

  baseSize = sizeof(SES_image_t) - SES_MAX_IMG_BLK_SIZE + \
      instanceParam_p->image.blockLength;

  if (instanceParam_p->blockType == SMP_PROG_SERVICE_FIRST_DATA_BLOCK) {
    instanceParam_p->blockSize = baseSize + sizeof(SES_imageHeader_t);
  } else {
    instanceParam_p->blockSize = baseSize;
  }

  return rv;
}

/**
* @brief Handles the programming message based on programming function code.
*
* This function processes different programming states and updates the firmware
* update instance parameters accordingly. It handles various cases such as
* programming mode, bootloader wakeup acknowledgment, flash erase success/failure,
* secure header validation, image hash validation, and abort programming mode.
*
* @param sesId The session ID.
* @param instanceParam_p Pointer to the firmware update instance parameters.
* @return int8_t Returns SES_OK on success, or SES_ERROR on failure.
*/
static int8_t HandleProgrammingMessage(sesID_t sesId,
                                       SES_fwUpdateInstance_t *instanceParam_p)
{
  (void)sesId;
  int8_t rv = SES_OK;

  switch (stateParam_g.prgmFunctionCode) {
  case SMP_FW_PROGRAMMING_MODE:
    DBG_INFO("SMP_FW_PROGRAMMING_MODE:\n");
    instanceParam_p->blockType = SMP_FW_PROGRAMMING_MODE;
    break;

  case SMP_BOOTLOADER_WAKEUP_ACK:
    DBG_INFO("SMP_BOOTLOADER_WAKEUP_ACK\n");
    instanceParam_p->blockType = SMP_BOOTLOADER_LOAD_MODE_HOST;
    break;

  case SMP_FLASH_ERASE_SUCCESS:
    instanceParam_p->eraseRetryCount = 0;
    break;

  case SMP_FLASH_ERASE_FAILED:
    if (instanceParam_p->eraseRetryCount < SES_ERASE_RETRY_LIMIT) {
      instanceParam_p->blockType = SMP_FLASH_ERASE_REQ;
      instanceParam_p->eraseRetryCount++;
    } else {
      ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_FWU_ABORTED);
      stateParam_g.status = SES_FWU_ABORTED;
      if (instanceParam_p->firmwareCallbackHost_p != NULL) {
        DBG_ERROR("Erase retry limit excedded\n");
      }
      rv = SES_ERROR;
    }
    break;

  case SMP_SEC_HDR_VER_FAILED:
    stateParam_g.status = SES_SEC_HDR_VALIDATE_FAILED_RESPONSE;
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p,
                         SES_SEC_HDR_VALIDATE_FAILED_RESPONSE);
    if (instanceParam_p->firmwareCallbackHost_p != NULL) {
      DBG_ERROR("SES_SEC_HDR_VALIDATE_FAILED_RESPONSE\n");
    }
    rv = SES_ERROR;
    break;

  case SMP_IMG_HASH_INVALID:
    stateParam_g.status = SES_IMG_HASH_INVALID_RESPONSE;
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_IMG_HASH_INVALID_RESPONSE);
    if (instanceParam_p->firmwareCallbackHost_p != NULL) {
      DBG_ERROR("SES_IMG_HASH_INVALID_RESPONSE\n");
    }
    rv = SES_ERROR;
    break;

  case SMP_ABORT_PROG_MODE:
    stateParam_g.status = SES_ABORTED_BY_DEVICE;
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_ABORTED_BY_DEVICE);
    rv = SES_ERROR;
    break;

  case SMP_SEC_HDR_VER_SUCCESS:
    instanceParam_p->blockType = SMP_FLASH_ERASE_REQ;
    DBG_INFO("Secure header validation success!\n");
    break;

  default:
    break;
  }
  return rv;
}

/**
* @brief Calculates the total firmware update bytes and
* updates the instance parameters.
*
* This function handles the upload state, copies the image block,
* and calculates the total firmware update bytes.
* It also determines the total block count and updates the instance
* parameters accordingly.
*
* @param sesId SES ID.
* @param instanceParam_p Pointer to the firmware update instance parameters.
* @return uint32_t Returns SES_OK on success.
*/
static int32_t CalculateFwUpdateBytes(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p)
{
  int rv = SES_OK;
  uint8_t startCode = 0;
  uint32_t blockCount = 0;

  rv = HandleUploadState(sesId, instanceParam_p);
  if (rv != SES_OK) {
    return SES_ERROR;
  }
  switch (stateParam_g.uploadState) {
  case SES_BOOTLOADER_HEADER:
  case SES_FW_HEADER:
    startCode = (stateParam_g.uploadState == SES_BOOTLOADER_HEADER) ?
        SES_STATUS_BL_HEADER_BIN_START : SES_STATUS_FW_HEADER_BIN_START;
    instanceParam_p->fmuTotalByteCount = SES_SEC_HDR_SIZE;
    instanceParam_p->totalImageSize =
        GetImageSize(instanceParam_p->image.block + sizeof(SES_imageHeader_t));
    break;

  case SES_BOOTLOADER_IMAGE:
  case SES_FW_IMAGE:
    startCode = (stateParam_g.uploadState == SES_BOOTLOADER_IMAGE) ?
        SES_STATUS_BL_IMAGE_BIN_START : SES_STATUS_FW_IMAGE_BIN_START;
    instanceParam_p->fmuTotalByteCount = instanceParam_p->totalImageSize;
    break;

  default:
    break;
  }

  instanceParam_p->image.imageHeader.imageSize =
      instanceParam_p->fmuTotalByteCount;
  /* find total block count as round */
  blockCount = (uint32_t)ceil((double)(instanceParam_p->fmuTotalByteCount) /
      instanceParam_p->image.blockLength);

  DBG_INFO("Block count: %d - Image size: %d\n",
           blockCount,
           instanceParam_p->image.imageHeader.imageSize);

  /* Fill block id with total block count */
  instanceParam_p->image.blockId = blockCount;
  ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, startCode);
  return rv;
}

static uint32_t GetImageSize(uint8_t *imgHdr_p)
{
  uint32_t imgSize;
  memcpy(&imgSize, (imgHdr_p + SES_IMAGE_SIZE_OFFSET), sizeof(uint32_t));
  return le32toh(imgSize);
}

/**
* @brief Handles the transfer stage of the firmware update process.
*
* This function processes different stages of the firmware update by checking the
* current upload state and performing the necessary actions for each state.
*
* @param sesId SES ID
* @param instanceParam_p Pointer to the instance parameters for the firmware update.
*
* @return int32_t Returns SES_FW_SM_IN_PROGRESS if the update is still in progress,
*                 SES_FW_SM_DONE if the update is completed, or an error code if
*                 an error occurs during the process.
*/
static int32_t HandleTransferStage(
    sesID_t sesId,
    SES_fwUpdateInstance_t *instanceParam_p)
{
  int32_t rv = SES_OK;
  int32_t intfId = 0;

  /* Find the image type */
  switch (stateParam_g.uploadState) {
  case SES_BOOTLOADER_HEADER:
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_STATUS_BL_HEADER_BIN_TRANSFERED);
    DBG_INFO("IMAGE UPLOADED [SES_BOOTLOADER_HEADER]\n");
    break;

  case SES_BOOTLOADER_IMAGE:
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_STATUS_BL_IMAGE_BIN_TRANSFERED);
    DBG_INFO("IMAGE UPLOADED [SES_BOOTLOADER_IMAGE]\n");
    intfId = SES_ROUTE_GetInterfaceFromSesId(sesId);
    if (intfId < SES_OK) {
      return intfId;
    }
    /* Bootloader image will send SMP messages in default source MAC, so accept
     * messages with default mac
     */
    SES_ROUTE_SetDeviceMac(sesId, defaultMac_g);
    rv = SES_ROUTE_UpdateFilter(intfId,
                                defaultMac_g,
                                0, // ethertype
                                SES_PORT_filterOperationAddSrcMac);
    if (rv != SES_ROUTE_OK) {
      if (instanceParam_p->firmwareCallbackHost_p != NULL) {
        DBG_ERROR("ERROR: %d on SES_ROUTE_UpdateFilter\n", rv);
      }
      return SES_FW_SM_DONE;
    }
    break;

  case SES_FW_HEADER:
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_STATUS_FW_HEADER_BIN_TRANSFERED);
    DBG_INFO("IMAGE UPLOADED [SES_FW_HEADER]\n");
    break;

  case SES_FW_IMAGE:
    ReportFirmwareStatus(instanceParam_p->firmwareCallbackHost_p, SES_STATUS_FW_IMAGE_BIN_TRANSFERED);
    DBG_INFO("FW UPDATE SUCCESS !!\n");
    StateDefault();
    return SES_FW_SM_DONE;

  default:
    break;
  }
  return SES_FW_SM_IN_PROGRESS;
}

/**
* @brief Cleans up and resets the state parameters for firmware update.
*
* This function sets the global state parameters to their initial values
* to prepare for a new firmware update process. It updates the status,
* image start address, upload state, transfer state, and programming function code.
*
* @return SES_OK on successful cleanup.
*/
static int8_t StateDefault(void)
{
  stateParam_g.status = SES_FWU_BUSY;
  stateParam_g.imageStartAddress = 0;
  stateParam_g.uploadState = SES_BOOTLOADER_HEADER;
  stateParam_g.transferState = SES_HOST_PROGRAM_STATE;
  stateParam_g.prgmFunctionCode = SMP_FW_PROGRAMMING_MODE;
  return SES_OK;
}