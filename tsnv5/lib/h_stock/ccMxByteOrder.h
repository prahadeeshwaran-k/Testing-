/* Little-endian byte vectors returned by the switch to the CCMx APIs. */
#ifndef CC_MX_BYTE_ORDER_H
#define CC_MX_BYTE_ORDER_H

#include <string.h>
#include "../h/ccPortApi.h"
#include "../h/ccSwitch.h"

/* RPC decodes scalar arguments itself. Use this only for structures made
 * entirely of 32-bit counters. Copying bytes avoids type-punning members. */
static inline void CCMxDecodeCounters32(void *counters, size_t bytes)
{
  uint8_t *p = counters;
  for (size_t i = 0; i + sizeof(uint32_t) <= bytes; i += sizeof(uint32_t)) {
    uint32_t value;
    memcpy(&value, p + i, sizeof(value));
    value = _SWAP32(value);
    memcpy(p + i, &value, sizeof(value));
  }
}

/* The device reply and the metadata inside linked images use the same format. */
static inline void CCMxDecodeAppInfo(CC_appInfo_t *info)
{
  info->appInfoVersion = _SWAP32(info->appInfoVersion);
  info->buildNumber = _SWAP32(info->buildNumber);
}

#endif
