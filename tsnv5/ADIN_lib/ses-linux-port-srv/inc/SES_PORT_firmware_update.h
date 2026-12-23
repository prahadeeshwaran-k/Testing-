/*
 * Copyright (c) 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_PORT_FIRMWARE_UPDATE_H_
#define SES_PORT_FIRMWARE_UPDATE_H_

// Includes *******************************************************************
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
// End Includes ***************************************************************

/* @brief SES_PORT_firmware_update.h
 * This is example code for firmware updates without the character arrays
 * SES_bootloader_g defined in SES_bootloader.c and SES_firmware_g
 * defined in SES_firmware.c directly linked to the microprocessor code.
 * (When LINK_FIRMWARE_ARRAY is not defined by the driver code.)  This file
 * gives the customer a location to define application specific
 * support functions that are needed for the desired SES_getImgBlk_tp
 * implementation.
 */

// Macros, typedefs, enums ****************************************************
/* Macros go here*/
// ----------------------------------------------------------------------------
/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here*/
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here*/
// ----------------------------------------------------------------------------
/* Globals go here*/
// ----------------------------------------------------------------------------
/* Static globals go here*/
// End Global Variables *******************************************************

// Functions ******************************************************************

/**
* @brief stat_wrapper - Application-specific implementation of stat function
*
* @param[in]        path          path to the file of interest
* @param[in/out]    statbuf       location to store size information of file
*
*
* @return                              Status
*   - #SES_OK                          success, statbuf contains file size info
*   - #SES_PARAM_ERROR                 null pointers for path or statbuf
*   - #SES_ERROR                       unable to open file at path or retrieve size info
*/
static inline int32_t stat_wrapper(char *path, struct stat *statbuf)
{
  return (stat(path, statbuf));
}

/**
* @brief fopen_wrapper - Application-specific implementation of fopen function
*
* @param[in]        path          path to the file of interest
* @param[in]        mode          string indicates the permissions used when opening the file
*
*
* @return                              Status
*   - # != NULL                        success, returns FILE pointer
*   - #NULL                            unable to open file at path with the specified mode
*/
static inline FILE *fopen_wrapper(char *path, char *mode)
{
  return (fopen(path, mode));
}

/**
* @brief fread_wrapper - Application-specific implementation of fread function
*
* @param[in/out]    dst           location to store data read from the file
* @param[in]        elementSize   size of elements to read from the file
*                                 must be single byte in this application
* @param[in]        numbElements  desired number of elements to read from the file
* @param[in]        src           file pointer to location to read from
*
*
* @return                              Status
*   - # >0                             success, returned value represents the nubmer of bytes read
*   - #SES_PARAM_ERROR                 null pointers for dst or src or invalid size for elementSize
*   - # 0                              unable to read from file at src
*/
static inline int32_t fread_wrapper(void *dst, uint32_t elementSize, uint32_t numbElements, FILE *stream)
{
  return (fread(dst, elementSize, numbElements, stream));
}

/**
* @brief fclose_wrapper - Application-specific implementation of fclose function
*
* @param[in]        stream        file pointer to close
*
*
* @return                              Status
*   - #SES_OK                          success
*   - #SES_PARAM_ERROR                 null pointers for stream
*   - #SES_ERROR                       unable to open access file system or close stream
*/
static inline int32_t fclose_wrapper(FILE *stream)
{
  return (fclose(stream));
}

// End Functions **************************************************************

#endif /* SES_PORT_FIRMWARE_UPDATE_H_ */
