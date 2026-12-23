/*
 * Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

// Includes *******************************************************************

#include <stdlib.h>
#include "SES_port_api.h"

// End Includes ***************************************************************

// Functions ******************************************************************

/**
* Get a buffer of at least the requested size
*
*/
int SES_PORT_Malloc(void **buf_p, int size)
{
  *buf_p = malloc(size);
  if (*buf_p == NULL) {
    return SES_PORT_BUF_ERR;
  }
  return SES_PORT_OK;
}

/**
* put a buffer back in the pool
*
*/
int SES_PORT_Free(void *buf_p)
{
  if (buf_p == NULL) {
    return SES_PORT_BUF_ERR;
  }

  free(buf_p);

  return SES_PORT_OK;
}

// End Functions **************************************************************
