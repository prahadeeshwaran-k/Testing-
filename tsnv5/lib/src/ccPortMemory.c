/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 */

// Includes *******************************************************************

#include <stdlib.h>

#include "../h/ccPortApi.h"

// End Includes ***************************************************************

// Functions ******************************************************************

/**
* Get a buffer of at least the requested size
*
*/
int CCPortMalloc(void **buf_p, int size)
{
  *buf_p = malloc(size);
  if (*buf_p == NULL) {
    return CC_PORT_BUF_ERR;
  }
  return CC_PORT_OK;
}

/**
* put a buffer back in the pool
*
*/
int CCPortFree(void *buf_p)
{
  if (buf_p == NULL) {
    return CC_PORT_BUF_ERR;
  }

  free(buf_p);

  return CC_PORT_OK;
}

// End Functions **************************************************************
