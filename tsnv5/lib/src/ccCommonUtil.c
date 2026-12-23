/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"

int EX_StringToMacAddress(char *macString_p, uint8_t *mac_p, char *delimiter_p)
{
  int i;
  char *token, *endPtr;
  token = strtok(macString_p, delimiter_p);

  for (i = 0; i < SMP_SIZE_OF_MAC_ADDR; ++i) {
    errno = 0;
    endPtr = NULL;
    if (token == NULL) {
      return (CC_PARAM_ERROR);
    }
    mac_p[i] = (uint8_t)strtol(token, &endPtr, 16);

    if ((token == endPtr) || (errno != 0)) {
      return (CC_PARAM_ERROR);
    }

    token = strtok(NULL, delimiter_p);
  }

  return (CC_OK);
}
