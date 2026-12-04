#ifndef __SES_FIRMWARE_UPDATE_CONFIG__
#define __SES_FIRMWARE_UPDATE_CONFIG__

#include <stdint.h>
#include "SES_firmware_update.h"
#include "SES_firmware_update_examples.h"
#include "SES_codes.h"
#include "SES_debug.h"

void sesImageLoaderCallback_Array(uint8_t status);
void sesImageLoaderSingleblock_Array(void);
int32_t SES_UploadFirmwareFromBin(sesID_t sesId, const char *binFileName);


#endif //__SES_FIRMWARE_UPDATE_CONFIG__