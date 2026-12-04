#include "SES_firmware_update_config.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "SES_codes.h"
#include "SES_switch.h"

extern uint8_t * SES_firmware_g;
extern uint32_t SES_firmwareLength_g;
extern uint8_t * SES_bootloader_g;
extern uint32_t SES_bootloaderLength_g;

void sesImageLoaderSingleblock_Array(void) {


	/*int8_t SES_ImageLoader(sesID_t sesId,
                       SES_fwUpdateStatusCallback_tp statusCallback_p,
                       SES_fwUpdateRequestSetup_tp requestSetup_p,
                       void *param_p,
                       SES_getImgBlk_tp imgBlkRequestFunc_p);*/

	sesID_t sesId = 0;

	printf("Updating firmware in single block, reading Firmware for Character Array !! \n");
	printf("Firmware API call status :: %d\n",SES_ImageLoader(sesId, sesImageLoaderCallback_Array, NULL, NULL, GetImageBlockFromCharacterArray));
	
	
}

/* Call Back Function */
void sesImageLoaderCallback_Array(uint8_t status) {

	switch (status) {
		case SES_IMAGE_SIZE_INVALID: {
			printf("FAIL - FWU SES_IMAGE_SIZE_INVALID\n");
			break;
		}
		case SES_DEVICE_NOT_RESPONDING: {
			printf("FAIL - FWU SES_DEVICE_NOT_RESPONDING\n");
			break;
		}
		case SES_FWU_BUSY: {
			printf("FAIL - FWU SES_FWU_BUSY\n");
			break;
		}
		case SES_SEC_HDR_VALIDATE_FAILED_RESPONSE: {
			printf("FAIL - FWU SES_SEC_HDR_VALIDATE_FAILED_RESPONSE\n");
			break;
		}
		case SES_IMG_HASH_INVALID_RESPONSE: {
			printf("FAIL - FWU SES_IMG_HASH_INVALID_RESPONSE\n");
			break;
		}
		case SES_ABORTED_BY_DEVICE: {
			printf("FAIL - FWU SES_ABORTED_BY_DEVICE\n");
			break;
		}
		case SES_STATUS_BL_HEADER_BIN_START: {
			printf("OK   - FWU(BL) 30%%\n");
			break;
		}
		case SES_STATUS_BL_HEADER_BIN_TRANSFERED: {
			printf("OK   - FWU (BL) 40%%\n");
			break;
		}
		case SES_STATUS_BL_IMAGE_BIN_START: {
			printf("OK   - FWU (BL) 50%%\n");
			break;
		}
		case SES_STATUS_BL_IMAGE_BIN_TRANSFERED: {
			printf("OK   - FWU (BL) 60%%\n");
			break;
		}
		case SES_STATUS_FW_HEADER_BIN_START: {
			printf("OK   - FWU (FW) 70%%\n");
			break;
		}
		case SES_STATUS_FW_HEADER_BIN_TRANSFERED: {
			printf("OK   - FWU (FW) 80%%\n");
			break;
		}
		case SES_STATUS_FW_IMAGE_BIN_START: {
			printf("OK   - FWU (FW) 90%%\n");
			break;
		}
		case SES_STATUS_FW_IMAGE_BIN_TRANSFERED: {
			printf("OK   - FWU (FW) 100%%\n");
			break;
		}
		case SES_STATUS_FW_UPDATE_INITIAL: {
			printf("OK   - Initial\n");
			break;
		}

		default: {
			printf("FAIL - FWU Invalid Firmware Update Status\n");
			break;
		}
	}
}

/* -------------------------------------------------------------------------- */
/* Static state for streaming the .bin file                                    */
/* -------------------------------------------------------------------------- */
static FILE     *s_fwBinFile   = NULL;
static uint32_t  s_fwFileSize  = 0;
static uint32_t  s_fwBytesSent = 0;
static uint32_t  s_blBytesSent = 0;
static uint8_t  *s_blLocation  = NULL;

/* -------------------------------------------------------------------------- */
/* Status callback: displays real-time progress & error codes                */
/* -------------------------------------------------------------------------- */
static void SES_FirmwareUploadStatusCb(uint8_t status)
{
    switch (status) {
        case SES_STATUS_FW_UPDATE_INITIAL:
            printf("[FW_UPDATE] Firmware upload initiated...\n");
            break;
        case SES_STATUS_BL_HEADER_BIN_START:
            printf("[FW_UPDATE] Transmitting Bootloader header...\n");
            break;
        case SES_STATUS_BL_IMAGE_BIN_START:
            printf("[FW_UPDATE] Uploading Bootloader to SRAM...\n");
            break;
        case SES_STATUS_BL_IMAGE_BIN_TRANSFERED:
            printf("[FW_UPDATE] Bootloader uploaded successfully.\n");
            break;
        case SES_STATUS_FW_HEADER_BIN_START:
            printf("[FW_UPDATE] Transmitting Application Firmware header...\n");
            break;
        case SES_STATUS_FW_IMAGE_BIN_START:
            printf("[FW_UPDATE] Flashing Firmware .bin image...\n");
            break;
        case SES_STATUS_FW_IMAGE_BIN_TRANSFERED:
            printf("[FW_UPDATE] Firmware upload completed 100%%!\n");
            break;
        case SES_IMAGE_SIZE_INVALID:
            printf("[FW_UPDATE] ERROR: Firmware file size is invalid or exceeds maximum!\n");
            break;
        case SES_DEVICE_NOT_RESPONDING:
            printf("[FW_UPDATE] ERROR: ADIN switch is not responding!\n");
            break;
        case SES_FWU_BUSY:
            printf("[FW_UPDATE] ERROR: Switch firmware update engine is busy!\n");
            break;
        case SES_SEC_HDR_VALIDATE_FAILED_RESPONSE:
            printf("[FW_UPDATE] ERROR: Switch rejected secure header validation!\n");
            break;
        case SES_IMG_HASH_INVALID_RESPONSE:
            printf("[FW_UPDATE] ERROR: Image hash/signature verification failed!\n");
            break;
        case SES_FWU_ABORTED:
            printf("[FW_UPDATE] ERROR: Firmware update process was aborted!\n");
            break;
        default:
            if (status <= 100) {
                printf("[FW_UPDATE] Progress: %u%%\n", status);
            }
            break;
    }
}

/* -------------------------------------------------------------------------- */
/* Block provider: feeds Bootloader from memory, Firmware from .bin file      */
/* -------------------------------------------------------------------------- */
static int32_t SES_GetImageBlockFromBinFile(uint8_t *imgBlk_p,
                                            uint32_t *blkSize_p,
                                            SES_imageType_t imageType)
{
    if (imgBlk_p == NULL || blkSize_p == NULL) {
        return SES_PARAM_ERROR;
    }

    if (imageType == SES_imageTypeBootloader) {
        /* Supply bootloader blocks from the embedded SES_bootloader_g array */
        uint32_t totalBlSize = SES_bootloaderLength_g;
        uint32_t remaining   = totalBlSize - s_blBytesSent;
        uint32_t chunk       = (remaining > SES_UPDATE_BLOCK_SIZE) ? SES_UPDATE_BLOCK_SIZE : remaining;

        if (s_blBytesSent == 0) {
            s_blLocation = SES_bootloader_g;
        }

        memcpy(imgBlk_p, s_blLocation, chunk);
        s_blLocation  += chunk;
        s_blBytesSent += chunk;
        *blkSize_p     = chunk;

        if (s_blBytesSent >= totalBlSize) {
            s_blBytesSent = 0;
            s_blLocation  = NULL;
        }
        return SES_OK;
    }
    else if (imageType == SES_imageTypeFirmware) {
        /* Supply firmware blocks directly from the open .bin file */
        if (s_fwBinFile == NULL) {
            return SES_ERROR;
        }

        uint32_t remaining = s_fwFileSize - s_fwBytesSent;
        uint32_t chunk     = (remaining > SES_UPDATE_BLOCK_SIZE) ? SES_UPDATE_BLOCK_SIZE : remaining;

        size_t bytesRead = fread(imgBlk_p, 1, chunk, s_fwBinFile);
        if (bytesRead != chunk) {
            printf("[FW_UPDATE] File read error: requested %u, read %zu\n", chunk, bytesRead);
            return SES_ERROR;
        }

        s_fwBytesSent += chunk;
        *blkSize_p     = chunk;

        if (s_fwBytesSent >= s_fwFileSize) {
            /* Transfer complete - close file */
            fclose(s_fwBinFile);
            s_fwBinFile   = NULL;
            s_fwBytesSent = 0;
        }
        return SES_OK;
    }

    return SES_PARAM_ERROR;
}

/* -------------------------------------------------------------------------- */
/* Main function: Uploads firmware passing .bin file name as parameter        */
/* -------------------------------------------------------------------------- */
int32_t SES_UploadFirmwareFromBin(sesID_t sesId, const char *binFileName)
{
    struct stat st;
    int32_t rv = SES_OK;

    if (binFileName == NULL || strlen(binFileName) == 0) {
        fprintf(stderr, "[FW_UPDATE] Error: Invalid filename parameter.\n");
        return SES_PARAM_ERROR;
    }

    /* 1. Verify file exists and check extension */
    const char *ext = strrchr(binFileName, '.');
    if (ext == NULL || strcasecmp(ext, ".bin") != 0) {
        fprintf(stderr, "[FW_UPDATE] Error: '%s' is not a .bin file!\n", binFileName);
        return SES_FILE_TYPE_INVALID;
    }

    if (stat(binFileName, &st) != 0) {
        fprintf(stderr, "[FW_UPDATE] Error: Cannot open file '%s'\n", binFileName);
        return SES_ERROR;
    }

    if (st.st_size == 0 || st.st_size > SES_FW_IMAGE_MAX_LENGTH) {
        fprintf(stderr, "[FW_UPDATE] Error: Invalid size (%ld bytes, max is %u bytes)\n",
                st.st_size, SES_FW_IMAGE_MAX_LENGTH);
        return SES_IMAGE_SIZE_INVALID;
    }

    /* 2. Open .bin file */
    s_fwBinFile   = fopen(binFileName, "rb");
    if (!s_fwBinFile) {
        fprintf(stderr, "[FW_UPDATE] Error: Failed to open '%s'\n", binFileName);
        return SES_ERROR;
    }

    s_fwFileSize  = (uint32_t)st.st_size;
    s_fwBytesSent = 0;
    s_blBytesSent = 0;
    s_blLocation  = NULL;

    printf("[FW_UPDATE] Starting upload of '%s' (%u bytes) to SES Device %d...\n",
           binFileName, s_fwFileSize, (int)sesId);

    /* 3. Invoke driver state machine to upload */
    rv = SES_ImageLoader(sesId,
                         SES_FirmwareUploadStatusCb,
                         NULL,
                         NULL,
                         SES_GetImageBlockFromBinFile);

    /* Ensure file handle is closed on failure/early exit */
    if (s_fwBinFile != NULL) {
        fclose(s_fwBinFile);
        s_fwBinFile = NULL;
    }

    if (rv != SES_OK) {
        fprintf(stderr, "[FW_UPDATE] Firmware upload failed (error code %d)!\n", rv);
        return rv;
    }

    /* 4. Wait for switch reboot (minimum 500ms required) */
    printf("[FW_UPDATE] Flashing successful. Waiting for switch reboot...\n");
    usleep(600000); /* 600 ms */

    return SES_OK;
}
