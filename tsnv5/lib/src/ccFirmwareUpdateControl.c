/*
*  Copyright (c) 2026 Clearcom All Rights Reserved.
*
*  This software is proprietary and confidential to Clearcom
*  and its licensors.
*
*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "../h/ccPortApi.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"

#include "../h_stock/ccRouteLibrary.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccMxByteOrder.h"
#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccDebug.h"
#include "../h/ccFirmwareUpdate.h"
#include "../h_stock/ccFirmwareUpdateInternal.h"
#include "../h_stock/ccFirmwareUpdateExamples.h"

// Macros, typedefs, enums ****************************************************

/* Note: If the default MAC address in pc_defaults.h and ses_defaults.h
changes, the below data must be updated accordingly */
#define DEFAULT_MAC_0  (0x7A)
#define DEFAULT_MAC_1  (0xC6)
#define DEFAULT_MAC_2  (0xBB)
#define DEFAULT_MAC_3  (0xFF)
#define DEFAULT_MAC_4  (0xFE)
#define DEFAULT_MAC_5  (0x00)

#define CC_FIRMWARE_APP_INFO_ADDR              (0x2344)
#define CC_ONE_SEC                             (1000)

/* Programing mode command retry timout - Milliseconds*/
#define CC_PROGRAMMING_MODE_TIME_OUT           (6 * CC_ONE_SEC)
#define CC_FW_MSG_TIMEOUT_MS                   (300)

/* BootROM image request timeout*/
#define CC_BOOTROM_IMAGE_REQUEST_TIME_OUT      (2 * CC_ONE_SEC)

/* Image transfer timout and retry limit*/
#define CC_NACK_RETRY_LIMIT                    (5)
#define CC_ERASE_RETRY_LIMIT                   (5)
/* The first block adds two reserved words, stage size and destination. */
#define CC_BLOCK_HEADER_BYTES                  (2 * sizeof(uint32_t))
#define CC_FIRST_BLOCK_HEADER_BYTES            (6 * sizeof(uint32_t))
#define CC_IMAGE_REQUEST_OFFSET                (2 * sizeof(uint32_t))

/* Firmware update statemachine status */
#define CC_FW_SM_IN_PROGRESS                   (0)
#define CC_FW_SM_DONE                          (1)

/**
 * @enum CC_uploadState_t
 * @brief Enumeration of the different states in the firmware
 * update process.
 */
typedef enum {
  CC_DEFAULT,
  CC_BOOTLOADER_HEADER,
  CC_BOOTLOADER_IMAGE,
  CC_FW_HEADER,
  CC_FW_IMAGE
} CC_uploadState_t;

/**
 * @enum CC_transferState_t
 * @brief The states are used to determine the next action in the
 * firmware update process.
 */
typedef enum {
  CC_HOST_PROGRAM_STATE,
  CC_HOST_PARK_STATE,
  CC_HOST_SEND_FIRST_DATA_STATE,
  CC_HOST_SEND_NEXT_DATA_STATE,
  CC_HOST_NACK_RETRY_STATE,
  CC_HOST_ABORT_STATE,
} CC_transferState_t;

/**
 * @struct CC_fwUpdateInstance_t
 * @brief This structure holds instance parameters for the firmware update process.
 *
 */
typedef struct {
  uint8_t eraseRetryCount;  /**< Retry count for flash erase */
  uint8_t nackRetryCount;   /**< Retry count for NACK */

  uint32_t timeout;         /**< Timeout value */

  SMP_service_t serviceCode; /**< Service code */
  /* Keep counters in host order and retain the encoded block for retries. */
  uint32_t blockId;
  uint32_t blockLength;
  uint32_t bytesRemaining;
  uint8_t txData[CC_FIRST_BLOCK_HEADER_BYTES + CC_UPDATE_MAX_BLOCK_SIZE];

  uint32_t totalImageSize;    /**< Total size of the image */

  uint32_t blockType;         /**< Type of the image block */
  uint16_t blockSize;          /**< Size of the image block */

  /**< Function pointer to the image block retrieval function */
  CC_getImgBlk_tp getImgBlkFunc_p;
  /**< Function pointer to the firmware update status callback function */
  CC_fwUpdateStatusCallback_tp firmwareCallbackHost_p;
} CC_fwUpdateInstance_t;

/**
 * @brief Structure to hold the status and transition states
 * of the firmware update process.
 */
typedef struct {
  uint32_t imageStartAddress;    /**< Image start address */
  uint8_t status;                /**< Firmware update status */
  uint8_t prgmFunctionCode;      /**< Programming function code */
  CC_uploadState_t uploadState; /**< Upload state */
  CC_transferState_t transferState; /**< Transfer state */
} CC_fwUpdateStateInfo_t;

typedef int* CC_sem_t;

static CC_fwUpdateStateInfo_t stateParam_g = {
  .status = CC_FWU_BUSY,
  .imageStartAddress = 0,
  .uploadState = CC_BOOTLOADER_HEADER,
  .transferState = CC_HOST_PROGRAM_STATE,
  .prgmFunctionCode = SMP_FW_PROGRAMMING_MODE
};

/* Semaphore for firmware update sync*/
static CC_sem_t g_ccFwUpdateSyncSemaphore;
/* Automatic Firmware update signal semaphore */
static CC_sem_t g_ccAutoFwUpdateSemaphore;
/* Semaphore for protecting global access*/
static CC_sem_t g_ccStateProtectSemaphore;
static bool updateActive;
// End Macros, typedefs, enums *************************************************

// Global variables (globals, static globals, externs) *************************

#ifndef LINK_FIRMWARE_ARRAY
/* Define bootloader image information with default data. */
const CC_appInfo_t g_ccBootloaderAppInfo = {
  1,                                      /* appInfoVersion */
  258,                                      /* buildNumber */
  {"SES Bootloader Application"},         /* name */
  {"SC0000520"},                          /* partNum */
  {"005"}                                 /* version */
};

const CC_appInfo_t g_ccBootloaderAppInfoDev = {
  1,                                                     /* appInfoVersion */
  258,                                                     /* buildNumber */
  {"SES Bootloader Application, Development Signature"}, /* name */
  {"SC0000520"},                                         /* partNum */
  {"005"}                                                /* version */
};

const CC_appInfo_t g_ccFirmwareAppInfo = {
  1,                                      /* appInfoVersion */
  329,                                      /* buildNumber */
  {"TSN Agent SES Application"},          /* name */
  {"SC0000519"},                          /* partNum */
  {"005"}                                 /* version */
};

const CC_appInfo_t g_ccFirmwareAppInfoDev = {
  1,                                                     /* appInfoVersion */
  329,                                                     /* buildNumber */
  {"TSN Agent SES Application, Development Signature"},  /* name */
  {"SC0000519"},                                         /* partNum */
  {"005"}                                                /* version */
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
    ccID_t ccId,
    uint32_t imageRequestType,
    uint8_t functionCode);
static int32_t ImageTransferStateMachine(
    ccID_t ccId,
    CC_fwUpdateInstance_t *instanceParam_p);
static int8_t HandleProgrammingMessage(
    ccID_t ccId,
    CC_fwUpdateInstance_t *instanceParam_p);
static int32_t PrepareImageBlock(CC_fwUpdateInstance_t *instanceParam_p);
static int32_t HandleTransferStage(
    ccID_t ccId,
    CC_fwUpdateInstance_t *instanceParam_p);
static int8_t StateDefault(void);

// End Static Function Prototypes **********************************************

/*===============================  C O D E  ===============================*/

/**
* SMP message callback for SMP_serviceProgram mode
* -Request SES to Load mode
* @param[in]    ccId               SES ID
* @param[in]    function            Function code
* @param[in]    size                Message size
* @param[in]    data_p              Data
*
* @return  CC_OK
*/
int32_t CCFwUpdateProgrammingModeCallback(ccID_t ccId,
                                            uint8_t function,
                                            uint16_t size,
                                            void *data_p)
{
  /* eliminate warnings for unused parameters */
  (void)size;
  (void)data_p;

  /* Protect global access */
  CCPortWaitSemaphore(g_ccStateProtectSemaphore, CC_MSG_INFINITE_WAIT);
  if (updateActive) {
    stateParam_g.prgmFunctionCode = function;
    stateParam_g.transferState = CC_HOST_PROGRAM_STATE;
    CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
  }
  CCPortSignalSemaphore(g_ccStateProtectSemaphore);
  return CC_OK;
}

/**
* SMP message callback for SMP_serviceProgram for image transfer
*
* @param[in]    ccId               SES ID
* @param[in]    function            Function code
* @param[in]    messageSize         Message size
* @param[in]    data_p              Data
*
* @return  CC_OK
*/
int32_t CCImageTransferMessageCallback(ccID_t ccId,
                                          uint8_t function,
                                          uint16_t messageSize,
                                          void *data_p)
{
  uint32_t imageRequestType = 0;
  if (function == SMP_PROG_SERVICE_IMG_REQUEST) {
    if (data_p == NULL || messageSize < CC_IMAGE_REQUEST_OFFSET + sizeof(uint32_t))
      return CC_PARAM_ERROR;

    /* The identifier is the third little-endian word. ACKs can be empty. */
    uint8_t *identifier = (uint8_t *)data_p + CC_IMAGE_REQUEST_OFFSET;
    imageRequestType = Pull32(&identifier);
  }

  CCPortWaitSemaphore(g_ccStateProtectSemaphore, CC_MSG_INFINITE_WAIT);
  /* Boot ROM can request its header before the loader has started. Ignore
   * late acknowledgments from a previous transfer while idle. */
  if (updateActive || imageRequestType == CC_DEFAULT_BOOTLOADER_HEADER_IDENTIFER)
    ImageRequestResponse(ccId, imageRequestType, function);
  CCPortSignalSemaphore(g_ccStateProtectSemaphore);

  return CC_OK;
}

/**
* SES Image Transfer Init - Register for SMP image transfer and
* programming mode message callbacks

* @return  CC_OK/CC_ERROR
*/
int8_t CCImageTransferInit(void)
{
  /* create a semaphore for automatic firmware status */
  g_ccAutoFwUpdateSemaphore = CCPortCreateSemaphore(0, 1);
  if (g_ccAutoFwUpdateSemaphore == NULL) {
    return CC_ERROR;
  }

  /* create a semaphore for firmware status */
  g_ccFwUpdateSyncSemaphore = CCPortCreateSemaphore(1, 1);
  if (g_ccFwUpdateSyncSemaphore == NULL) {
    return CC_ERROR;
  }
  /* create a semaphore for protecting global access for state param */
  g_ccStateProtectSemaphore = CCPortCreateSemaphore(1, 1);
  if (g_ccStateProtectSemaphore == NULL) {
    return CC_ERROR;
  }
  /* Register SMP message callback for SMP_serviceProgram */
  if (CCSmpRegisterService(SMP_serviceProgram,
    (SMP_ServiceHandler_t)CCImageTransferMessageCallback) != false) {
    return CC_ERROR;
  }

  /* Register SMP message callback for SMP_serviceProgram mode */
  if (CCSmpRegisterService(SMP_serviceProgrammingMode,
    (SMP_ServiceHandler_t)CCFwUpdateProgrammingModeCallback) != false) {
    return CC_ERROR;
  }

  return CC_OK;
}

/**
* @brief SES Rom Request Image - Check if the SES bootROM is requesting
*        a firmware image
*
* @return                    Status
*   - #CC_OK                if firmware image request detected
*   - #CC_TIMEOUT           if no firmware image request detected
*/
int8_t CCRomRequestImage(void)
{
	// Wait for image request from BootROM to be received
	// Relay any timeouts or errors to the caller
	return (int8_t)CCPortWaitSemaphore(g_ccAutoFwUpdateSemaphore,
		CC_BOOTROM_IMAGE_REQUEST_TIME_OUT);
}

/**
* SES check firmware version and update - Check the Firmware version on the SES
* with the firmware available at the driver and perform the fimrware update if
* older firmware is present on SES.
*
* @return  CC_OK/CC_INVALID_FIRMWARE
*/
#ifndef DISABLE_AUTOMATIC_FW_UPDATE
int32_t CCCheckFirmwareVersion(ccID_t ccId)
{
  int32_t rv;
  CC_appInfo_t deviceFwInfo;
  const CC_appInfo_t *localFwInfo_p;

#ifdef LINK_FIRMWARE_ARRAY
  if (g_ccFirmwareLength < CC_FIRMWARE_APP_INFO_ADDR + sizeof(deviceFwInfo))
    return CC_FIRMWARE_UPDATE_FAILURE;
  CC_appInfo_t linkedInfo;
  memcpy(&linkedInfo, &g_ccFirmware[CC_FIRMWARE_APP_INFO_ADDR], sizeof(linkedInfo));
  CCMxDecodeAppInfo(&linkedInfo);
  localFwInfo_p = &linkedInfo;
#else
#ifdef SIGNATURE_TYPE_PRODUCTION
  localFwInfo_p = &g_ccFirmwareAppInfo;
#else
  localFwInfo_p = &g_ccFirmwareAppInfoDev;
#endif /* SIGNATURE_TYPE_PRODUCTION */
#endif /* LINK_FIRMWARE_ARRAY */

  rv = CCMxGetFirmwareInfo(ccId, &deviceFwInfo, sizeof(deviceFwInfo));
  if (rv == CC_OK) {
    if ((strncmp(deviceFwInfo.version, "dev", strlen("dev")) != 0) &&
        (memcmp(&deviceFwInfo, localFwInfo_p, sizeof(deviceFwInfo)) != 0)) {
      /*Return CC_INVALID_FIRMWARE if there is firmware mismatch*/
      rv = CC_INVALID_FIRMWARE;
    }
  }
  return rv;
}
#endif /* DISABLE_AUTOMATIC_FW_UPDATE */

/**
* CCImageUpdatePreprocessor -
*
* @return  CC_OK/CC_INVALID_FIRMWARE/CC_FIRMWARE_UPDATE_FAILURE/
CC_DEVICE_NOT_RESPOND
*/
int32_t CCImageUpdatePreprocessor(ccID_t ccId)
{
#ifdef LINK_FIRMWARE_ARRAY
    return (CCImageLoader(ccId,
                            CCAutomaticFirmwareUpdateStatus,
                            NULL,
                            NULL,
                            GetImageBlockFromCharacterArray));
#else
    /* Change filename parameter below and call CCImageLoader with the correct
     * info and block transfer functions */
    return (CCImageLoader(ccId,
                            CCAutomaticFirmwareUpdateStatus,
                            CCImageLoadFromFileSetup,
                            CC_FIRMWARE_BIN, /* replace with correct file path */
                            GetImageBlockFromFile));
#endif /* LINK_FIRMWARE_ARRAY */
}

/**
* SES Image Loader - Load the firmware and bootloader images to the SES device.
*
* @param[in]    ccId                     SES ID
* @param[in]    statusCallback_p          Firmware update status callback function pointer
* @param[in]    requestSetup_p            Optional function pointer to application specific setup function
* @param[in]    param_p                   Optional parameter to be passed to setup callback
* @param[in]    imgBlkRequestFunc_p       Function pointer to the image block retrieval function
*
* @return  CC_OK/CC_PARAM_ERROR/CC_FIRMWARE_UPDATE_FAILURE
*/
int32_t CCImageLoader(ccID_t ccId,
                       CC_fwUpdateStatusCallback_tp statusCallback_p,
                       CC_fwUpdateRequestSetup_tp requestSetup_p,
                       void *param_p,
                       CC_getImgBlk_tp imgBlkRequestFunc_p)
{
  int32_t rv = CC_OK;
  int32_t done = CC_FW_SM_IN_PROGRESS;
  CC_fwUpdateInstance_t instanceParam;

  memset(&instanceParam, 0, sizeof(CC_fwUpdateInstance_t));

  if (statusCallback_p == NULL) {
    DBG_ERROR("Firmware callback address invalid\n");
    return CC_REQUEST_INVALID;
  }
  instanceParam.firmwareCallbackHost_p = statusCallback_p;

  if (imgBlkRequestFunc_p == NULL) {
    DBG_ERROR("Memory block update function address invalid\n");
    statusCallback_p(CC_REQUEST_INVALID);
    return CC_REQUEST_INVALID;
  }
  instanceParam.getImgBlkFunc_p = imgBlkRequestFunc_p;

  if (CCPortWaitSemaphore(g_ccStateProtectSemaphore, CC_MSG_INFINITE_WAIT) != CC_PORT_OK)
    return CC_ERROR;
  if (updateActive) {
    CCPortSignalSemaphore(g_ccStateProtectSemaphore);
    return CC_BUSY;
  }
  updateActive = true;
  CCPortSignalSemaphore(g_ccStateProtectSemaphore);

  if (requestSetup_p != NULL) {
    rv = requestSetup_p(param_p);
    if (rv != CC_OK) {
      DBG_ERROR("Unable to initialize firmware update\n");
      statusCallback_p((uint8_t)rv);
      goto finish;
    }
  }
  /* initial checks are complete, update status */
  statusCallback_p(CC_STATUS_FW_UPDATE_INITIAL);

  /*
  * It waits for a response to the previous firmware update message
  * and updates the transfer state based on the response.
  * Manages the state machine for the image transfer process.
  */
  instanceParam.timeout = CC_FW_MSG_TIMEOUT_MS;
  while (!done) {
    /* Wait for the response for the previous firmware update message */
    rv = CCPortWaitSemaphore(g_ccFwUpdateSyncSemaphore, instanceParam.timeout);
    CCPortWaitSemaphore(g_ccStateProtectSemaphore, CC_MSG_INFINITE_WAIT);
    if (rv == CC_PORT_TIMEOUT) {
      stateParam_g.transferState = CC_HOST_NACK_RETRY_STATE;
    } else if (rv != CC_PORT_OK) {
      stateParam_g.status = CC_FWU_ABORTED;
      CCPortSignalSemaphore(g_ccStateProtectSemaphore);
      break;
    }
    done = ImageTransferStateMachine(ccId, &instanceParam);
    CCPortSignalSemaphore(g_ccStateProtectSemaphore);
  }

finish:
  CCPortWaitSemaphore(g_ccStateProtectSemaphore, CC_MSG_INFINITE_WAIT);
  if (stateParam_g.status == CC_FWU_ABORTED || done < 0)
    rv = CC_FIRMWARE_UPDATE_FAILURE;
  StateDefault();
  CCResetImageSource(imgBlkRequestFunc_p);
  updateActive = false;
  CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
  CCPortSignalSemaphore(g_ccStateProtectSemaphore);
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
* @param[in] ccId              SES device identifier
* @param[in] imageRequestType   Image request type
* @param[in] functionCode       Function code
*
* @return int8_t                Status of the operation
*/
static int8_t ImageRequestResponse(ccID_t ccId,
                                   uint32_t imageRequestType,
                                   uint8_t functionCode)
{
  switch (functionCode) {

  case SMP_PROG_SERVICE_IMG_REQUEST:
    /* Image is being requested. The image identifier is provided. */
    switch (imageRequestType) {
    case CC_DEFAULT_BOOTLOADER_HEADER_IDENTIFER:
      stateParam_g.imageStartAddress = CC_BOOTLOADER_HEADER_LOW_LIMIT;
      stateParam_g.uploadState = CC_BOOTLOADER_HEADER;
      stateParam_g.transferState = CC_HOST_SEND_FIRST_DATA_STATE;
      CCPortSignalSemaphore(g_ccAutoFwUpdateSemaphore);
      break;

    case CC_DEFAULT_BOOTLOADER_IMAGE_IDENTIFER:
      stateParam_g.imageStartAddress = CC_BOOTLOADER_IMAGE_LOW_LIMIT;
      stateParam_g.uploadState = CC_BOOTLOADER_IMAGE;
      stateParam_g.transferState = CC_HOST_SEND_FIRST_DATA_STATE;
      CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
      break;

    case CC_BOOTLOADER_HEADER_IDENTIFIER:
      stateParam_g.imageStartAddress = CC_SRAM_HEADER_LOW_LIMIT;
      stateParam_g.uploadState = CC_BOOTLOADER_HEADER;
      stateParam_g.transferState = CC_HOST_SEND_FIRST_DATA_STATE;
      CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
      break;

    case CC_BOOTLOADER_IMAGE_IDENTIFIER:
      stateParam_g.imageStartAddress = CC_SRAM_IMAGE_LOW_LIMIT;
      stateParam_g.uploadState = CC_BOOTLOADER_IMAGE;
      stateParam_g.transferState = CC_HOST_SEND_FIRST_DATA_STATE;
      CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
      break;

    case CC_FW_HEADER_IDENTIFIER:
      stateParam_g.imageStartAddress = CC_FW_HEADER_LOW_LIMIT;
      stateParam_g.uploadState = CC_FW_HEADER;
      stateParam_g.transferState = CC_HOST_SEND_FIRST_DATA_STATE;
      CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
      break;

    case CC_FW_IMAGE_IDENTIFIER:
      stateParam_g.imageStartAddress = CC_FW_IMAGE_LOW_LIMIT;
      stateParam_g.uploadState = CC_FW_IMAGE;
      stateParam_g.transferState = CC_HOST_SEND_FIRST_DATA_STATE;
      CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
      break;

    default:
      DBG_INFO("SMP_PROG_SERVICE_IMG_REQUEST[Unknown Identifier] \n");
      break;
    }
    break;

  case SMP_PROG_SERVICE_ACK:
    stateParam_g.status = CC_FWU_STARTED;
    stateParam_g.transferState = CC_HOST_SEND_NEXT_DATA_STATE;
    CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
    DBG_INFO("SMP_PROG_SERVICE_ACK\n");
    break;

  case SMP_PROG_SERVICE_NAK:
    if (stateParam_g.status == CC_FWU_STARTED) {
      /* Avoid NACK frames with Image requests*/
      stateParam_g.transferState = CC_HOST_NACK_RETRY_STATE;
      CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
      DBG_INFO("SMP_PROG_SERVICE_NAK\n");
    }
    break;

  case SMP_PROG_SERVICE_ABORT_ACK:
    stateParam_g.transferState = CC_HOST_ABORT_STATE;
    CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
    DBG_INFO("SMP_PROG_SERVICE_ABORT_ACK\n");
    break;

  case SMP_PROG_SERVICE_XFER_SUCCESS:
    stateParam_g.transferState = CC_HOST_PARK_STATE;
    CCPortSignalSemaphore(g_ccFwUpdateSyncSemaphore);
    DBG_INFO("SMP_PROG_SERVICE_XFER_SUCCESS\n");
    break;

  default:
    break;
  }
  return CC_OK;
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
* @param[in] ccId       SES ID
* @param[in] instanceParam_p Pointer to the instance parameters for the firmware update.
*
* @return int8_t Status of the state machine process.
*/
static int32_t ImageTransferStateMachine(
    ccID_t ccId,
    CC_fwUpdateInstance_t *instanceParam_p)
{
  int32_t done = CC_FW_SM_IN_PROGRESS;
  int32_t rv;
  int32_t headerSize = 0;
  uint8_t *header = instanceParam_p->txData;

  switch (stateParam_g.transferState) {

  case CC_HOST_PARK_STATE:
    instanceParam_p->timeout = CC_PROGRAMMING_MODE_TIME_OUT;
    instanceParam_p->nackRetryCount = 0;
    done = HandleTransferStage(ccId, instanceParam_p);
    return done;

  case CC_HOST_PROGRAM_STATE:
    stateParam_g.status = CC_FWU_STARTED;
    instanceParam_p->serviceCode = SMP_serviceProgrammingMode;
    instanceParam_p->timeout = CC_PROGRAMMING_MODE_TIME_OUT;
    rv = HandleProgrammingMessage(ccId, instanceParam_p);
    if (rv != CC_OK) {
      stateParam_g.status = CC_FWU_ABORTED;
      return CC_FW_SM_DONE;
    }
    instanceParam_p->blockSize = 0;
    if (stateParam_g.prgmFunctionCode == SMP_FLASH_ERASE_SUCCESS) {
      /* The bootloader will request the firmware image after erasing. */
      /* Wait for SFII. Replaying the last command here would erase again. */
      instanceParam_p->serviceCode = SMP_serviceEndMsgSet;
      return CC_FW_SM_IN_PROGRESS;
    }
    if (instanceParam_p->blockType == SMP_FW_PROGRAMMING_MODE) {
      Put32(CC_MSG_TIMEOUT_MS, &header, &headerSize);
      instanceParam_p->blockSize = (uint16_t)headerSize;
    }
    break;

  case CC_HOST_SEND_FIRST_DATA_STATE:
    stateParam_g.status = CC_FWU_STARTED;
    instanceParam_p->serviceCode = SMP_serviceProgram;
    instanceParam_p->timeout = CC_BOOTROM_IMAGE_REQUEST_TIME_OUT;
    instanceParam_p->blockType = SMP_PROG_SERVICE_FIRST_DATA_BLOCK;
    if (PrepareImageBlock(instanceParam_p) != CC_OK) {
      stateParam_g.status = CC_FWU_ABORTED;
      return CC_FW_SM_DONE;
    }
    break;

  case CC_HOST_SEND_NEXT_DATA_STATE:
    instanceParam_p->serviceCode = SMP_serviceProgram;
    instanceParam_p->timeout = CC_FW_MSG_TIMEOUT_MS;
    if (instanceParam_p->blockId == 0) {
      stateParam_g.status = CC_FWU_ABORTED;
      return CC_FW_SM_DONE;
    }
    if (--instanceParam_p->blockId == 0) {
      instanceParam_p->blockType = SMP_PROG_SERVICE_XFER_COMPLETE;
      instanceParam_p->blockSize = 0;
    } else {
      instanceParam_p->blockType = SMP_PROG_SERVICE_NEXT_DATA_BLOCK;
      if (PrepareImageBlock(instanceParam_p) != CC_OK) {
        stateParam_g.status = CC_FWU_ABORTED;
        return CC_FW_SM_DONE;
      }
    }
    break;

  case CC_HOST_NACK_RETRY_STATE:
    /* Retry the exact message without advancing the input or swapping again. */
    if (instanceParam_p->serviceCode == SMP_serviceEndMsgSet ||
        instanceParam_p->nackRetryCount >= CC_NACK_RETRY_LIMIT) {
      instanceParam_p->firmwareCallbackHost_p(CC_FWU_ABORTED);
      stateParam_g.status = CC_FWU_ABORTED;
      return CC_FW_SM_DONE;
    }
    instanceParam_p->nackRetryCount++;
    break;

  case CC_HOST_ABORT_STATE:
    stateParam_g.status = CC_FWU_ABORTED;
    instanceParam_p->serviceCode = SMP_serviceProgram;
    instanceParam_p->blockType = SMP_PROGRAM_SERVICE_ABORT_XFER;
    instanceParam_p->blockSize = 0;
    instanceParam_p->firmwareCallbackHost_p(CC_ABORTED_BY_DEVICE);
    done = CC_FW_SM_DONE;
    break;

  default:
    break;
  }

  if (stateParam_g.transferState != CC_HOST_NACK_RETRY_STATE)
    instanceParam_p->nackRetryCount = 0;

  rv = CCSmpSendMessage(ccId,
                        SMP_msgHdrVersionBoot,
                        instanceParam_p->serviceCode,
                        (uint8_t)instanceParam_p->blockType,
                        instanceParam_p->blockSize,
                        SMP_bestEffort,
                        instanceParam_p->txData,
                        false);
  if (rv != CC_OK) {
    stateParam_g.status = CC_FWU_ABORTED;
    instanceParam_p->firmwareCallbackHost_p(CC_FWU_ABORTED);
    return CC_FW_SM_DONE;
  }
  return done;
}

/* Encode only the protocol words. The signed image bytes follow them verbatim. */
static int32_t PrepareImageBlock(CC_fwUpdateInstance_t *instanceParam_p)
{
  const bool first = instanceParam_p->blockType == SMP_PROG_SERVICE_FIRST_DATA_BLOCK;
  const bool bootloader = stateParam_g.uploadState == CC_BOOTLOADER_HEADER ||
                          stateParam_g.uploadState == CC_BOOTLOADER_IMAGE;
  const bool secureHeader = stateParam_g.uploadState == CC_BOOTLOADER_HEADER ||
                            stateParam_g.uploadState == CC_FW_HEADER;
  const uint32_t prefix = first ? CC_FIRST_BLOCK_HEADER_BYTES : CC_BLOCK_HEADER_BYTES;
  uint8_t *payload = instanceParam_p->txData + prefix;
  uint32_t length = 0;
  uint8_t *header = instanceParam_p->txData;
  int32_t headerSize = 0;
  int32_t rv = instanceParam_p->getImgBlkFunc_p(payload, &length,
      bootloader ? CC_imageTypeBootloader : CC_imageTypeFirmware);
  if (rv != CC_OK) {
    instanceParam_p->firmwareCallbackHost_p(rv == CC_IMAGE_SIZE_INVALID ?
                                            CC_IMAGE_SIZE_INVALID : CC_FWU_ABORTED);
    return rv;
  }

  if (first) {
    if (secureHeader) {
      if (length < CC_IMAGE_SIZE_OFFSET + sizeof(uint32_t)) {
        instanceParam_p->firmwareCallbackHost_p(CC_IMG_BLK_SIZE_INVALID);
        return CC_ERROR;
      }
      uint8_t *sizeField = payload + CC_IMAGE_SIZE_OFFSET;
      instanceParam_p->totalImageSize = Pull32(&sizeField);
    }

    const uint32_t maxSize = bootloader ? CC_SRAM_IMAGE_MAX_LENGTH : CC_FW_IMAGE_MAX_LENGTH;
    if (instanceParam_p->totalImageSize == 0 || instanceParam_p->totalImageSize > maxSize) {
      instanceParam_p->firmwareCallbackHost_p(CC_IMAGE_SIZE_INVALID);
      return CC_ERROR;
    }
    instanceParam_p->bytesRemaining = secureHeader ? CC_SEC_HDR_SIZE : instanceParam_p->totalImageSize;
    instanceParam_p->blockLength = length;
  }

  const uint32_t remaining = instanceParam_p->bytesRemaining;
  const uint32_t expected = remaining < instanceParam_p->blockLength ?
                            remaining : instanceParam_p->blockLength;
  if (length == 0 || length > CC_UPDATE_MAX_BLOCK_SIZE || length != expected ||
      (first && length < remaining && length != 256 && length != 512 && length != 1024)) {
    instanceParam_p->firmwareCallbackHost_p(CC_IMG_BLK_SIZE_INVALID);
    return CC_ERROR;
  }

  if (first) {
    /* Block IDs count down to one, including a short final block. */
    instanceParam_p->blockId = 1 + (instanceParam_p->bytesRemaining - 1) / length;
    uint8_t startCode;
    if (bootloader)
      startCode = secureHeader ? CC_STATUS_BL_HEADER_BIN_START : CC_STATUS_BL_IMAGE_BIN_START;
    else
      startCode = secureHeader ? CC_STATUS_FW_HEADER_BIN_START : CC_STATUS_FW_IMAGE_BIN_START;
    instanceParam_p->firmwareCallbackHost_p(startCode);
  }

  Put32(instanceParam_p->blockId, &header, &headerSize);
  Put32(length, &header, &headerSize);
  if (first) {
    Put32(0, &header, &headerSize);  /* IML_reserved1 */
    Put32(0, &header, &headerSize);  /* IML_reserved2 */
    Put32(instanceParam_p->bytesRemaining, &header, &headerSize);
    Put32(stateParam_g.imageStartAddress, &header, &headerSize);
  }
  instanceParam_p->bytesRemaining -= length;
  instanceParam_p->blockSize = (uint16_t)(headerSize + length);
  return CC_OK;
}

/**
* @brief Handles the programming message based on programming function code.
*
* This function processes different programming states and updates the firmware
* update instance parameters accordingly. It handles various cases such as
* programming mode, bootloader wakeup acknowledgment, flash erase success/failure,
* secure header validation, image hash validation, and abort programming mode.
*
* @param ccId The session ID.
* @param instanceParam_p Pointer to the firmware update instance parameters.
* @return int8_t Returns CC_OK on success, or CC_ERROR on failure.
*/
static int8_t HandleProgrammingMessage(ccID_t ccId,
                                       CC_fwUpdateInstance_t *instanceParam_p)
{
  int8_t rv = CC_OK;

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
    if (instanceParam_p->eraseRetryCount < CC_ERASE_RETRY_LIMIT) {
      instanceParam_p->blockType = SMP_FLASH_ERASE_REQ;
      instanceParam_p->eraseRetryCount++;
    } else {
      instanceParam_p->firmwareCallbackHost_p(CC_FWU_ABORTED);
      stateParam_g.status = CC_FWU_ABORTED;
      DBG_ERROR("Erase retry limit excedded\n");
      rv = CC_ERROR;
    }
    break;

  case SMP_SEC_HDR_VER_FAILED:
    stateParam_g.status = CC_SEC_HDR_VALIDATE_FAILED_RESPONSE;
    instanceParam_p->firmwareCallbackHost_p(
        CC_SEC_HDR_VALIDATE_FAILED_RESPONSE);
    DBG_ERROR("CC_SEC_HDR_VALIDATE_FAILED_RESPONSE\n");
    rv = CC_ERROR;
    break;

  case SMP_IMG_HASH_INVALID:
    stateParam_g.status = CC_IMG_HASH_INVALID_RESPONSE;
    instanceParam_p->firmwareCallbackHost_p(CC_IMG_HASH_INVALID_RESPONSE);
    DBG_ERROR("CC_IMG_HASH_INVALID_RESPONSE\n");
    rv = CC_ERROR;
    break;

  case SMP_ABORT_PROG_MODE:
    stateParam_g.status = CC_ABORTED_BY_DEVICE;
    instanceParam_p->firmwareCallbackHost_p(CC_ABORTED_BY_DEVICE);
    rv = CC_ERROR;
    break;

  case SMP_SEC_HDR_VER_SUCCESS:
    instanceParam_p->blockType = SMP_FLASH_ERASE_REQ;
    DBG_INFO("Secure header validation success!\n");
    break;

  default:
    instanceParam_p->firmwareCallbackHost_p(CC_FWU_ABORTED);
    rv = CC_ERROR;
    break;
  }
  return rv;
}

/**
* @brief Handles the transfer stage of the firmware update process.
*
* This function processes different stages of the firmware update by checking the
* current upload state and performing the necessary actions for each state.
*
* @param ccId SES ID
* @param instanceParam_p Pointer to the instance parameters for the firmware update.
*
* @return int32_t Returns CC_FW_SM_IN_PROGRESS if the update is still in progress,
*                 CC_FW_SM_DONE if the update is completed, or an error code if
*                 an error occurs during the process.
*/
static int32_t HandleTransferStage(
    ccID_t ccId,
    CC_fwUpdateInstance_t *instanceParam_p)
{
  int32_t rv = CC_OK;
  int intfId = 0;

  /* Find the image type */
  switch (stateParam_g.uploadState) {
  case CC_BOOTLOADER_HEADER:
    instanceParam_p->firmwareCallbackHost_p(CC_STATUS_BL_HEADER_BIN_TRANSFERED);
    DBG_INFO("IMAGE UPLOADED [CC_BOOTLOADER_HEADER]\n");
    break;

  case CC_BOOTLOADER_IMAGE:
    instanceParam_p->firmwareCallbackHost_p(CC_STATUS_BL_IMAGE_BIN_TRANSFERED);
    DBG_INFO("IMAGE UPLOADED [CC_BOOTLOADER_IMAGE]\n");
    intfId = CCRouteGetInterfaceFromSesId(ccId);
    if (intfId < CC_OK) {
      return intfId;
    }
    /* Bootloader image will send SMP messages in default source MAC, so accept
     * messages with default mac
     */
    CCRouteSetDeviceMac(ccId, defaultMac_g);
    rv = CCRouteUpdateFilter(intfId,
                                defaultMac_g,
                                0, // ethertype
                                CC_PORT_filterOperationAddSrcMac);
    if (rv != CC_ROUTE_OK) {
      DBG_ERROR("ERROR: %d on CC_ROUTE_UpdateFilter\n", rv);
      return CC_ERROR;
    }
    break;

  case CC_FW_HEADER:
    instanceParam_p->firmwareCallbackHost_p(CC_STATUS_FW_HEADER_BIN_TRANSFERED);
    DBG_INFO("IMAGE UPLOADED [CC_FW_HEADER]\n");
    break;

  case CC_FW_IMAGE:
    instanceParam_p->firmwareCallbackHost_p(CC_STATUS_FW_IMAGE_BIN_TRANSFERED);
    DBG_INFO("FW UPDATE SUCCESS !!\n");
    return CC_FW_SM_DONE;

  default:
    break;
  }
  return CC_FW_SM_IN_PROGRESS;
}

/**
* @brief Cleans up and resets the state parameters for firmware update.
*
* This function sets the global state parameters to their initial values
* to prepare for a new firmware update process. It updates the status,
* image start address, upload state, transfer state, and programming function code.
*
* @return CC_OK on successful cleanup.
*/
static int8_t StateDefault(void)
{
  stateParam_g.status = CC_FWU_BUSY;
  stateParam_g.imageStartAddress = 0;
  stateParam_g.uploadState = CC_BOOTLOADER_HEADER;
  stateParam_g.transferState = CC_HOST_PROGRAM_STATE;
  stateParam_g.prgmFunctionCode = SMP_FW_PROGRAMMING_MODE;
  return CC_OK;
}
