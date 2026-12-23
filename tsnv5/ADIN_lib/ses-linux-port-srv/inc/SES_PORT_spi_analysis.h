/*
 * Copyright (c) 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_PORT_SPI_ANALYSIS_H_
#define SES_PORT_SPI_ANALYSIS_H_

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */
// ----------------------------------------------------------------------------
/**
 * @brief Hook for monitoring/modifying SPI write operations
 *
 * @param[in]  intfHandle   Handle to the HW interface on which the write
 *                          operation is about to occur
 * @param[in]  length_p     Pointer to the length in bytes of the SPI write
 * @param[in]  data_pp      Pointer to the pointer to the SPI write data
 *
 *  @return
 *    - Nothing
 */
typedef void SES_PORT_SpiWriteHook_t(int intfHandle,
                                     int *length_p,
                                     void **data_pp);

/**
 * @brief Hook for monitoring/modifying SPI header read operations
 * 
 * @note This function is called immediately after a SPI header read has
 *       occurred
 *
 * @param[in]  intfHandle   Handle to the HW interface on which the header read
 *                          operation just occurred
 * @param[in]  length_p     Pointer to the length in bytes of the SPI read
 * @param[in]  data_pp      Pointer to the pointer to the SPI read buffer
 *
 *  @return
 *    - Nothing
 */
typedef void SES_PORT_SpiHeaderReadHook_t(int intfHandle,
                                          int *length_p,
                                          void **data_pp);

/**
 * @brief Hook for monitoring/modifying SPI data read operations
 *
 * @note This function is called immediately after a SPI data read has
 *       occurred
 *
 * @param[in]  intfHandle   Handle to the HW interface on which the data read
 *                          operation just occurred
 * @param[in]  length_p     Pointer to the length in bytes of the SPI read
 * @param[in]  data_pp      Pointer to the pointer to the SPI read buffer
 *
 *  @return
 *    - Nothing
 */
typedef void SES_PORT_SpiDataReadHook_t(int intfHandle,
                                        int *length_p,
                                        void **data_pp);

/* Typedefs go here */
// ----------------------------------------------------------------------------
/* Enumerations go here */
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
 * @brief Enable SPI read operations for the specified hardware handle
 *
 * @param[in]  interfaceHandle   Handle of the interface for which SPI read
 *                               operations are to be enabled
 * @param[in]  enable            Set to true to enable SPI read operations,
 *                               false to disable
 *
 * @note If this function is called while SPI read operations are in progress,
 *       it will block until those operations complete.
 *
 *  @return
 *   - #SES_PORT_OK                  On success
 *   - #SES_PORT_INVALID_PARAM       On invalid interface handle
 */
int32_t SES_PORT_SPI_EnableReadOperations(int32_t interfaceHandle,
                                          bool enable);

/**
 * @brief Install hook(s) for monitoring/modifying SPI operations
 *
 * @param[in]  writeHook_p       Pointer to SPI write operation hook function
 * @param[in]  headerReadHook_p  Pointer to SPI header read operation hook function
 * @param[in]  dataReadHook_p    Pointer to SPI data read operation hook function
 *
 * @note  Use NULL for any hook function pointer to not be notified for that
 *        kind of SPI operation
 *
 *  @return
 *   - #SES_PORT_OK                  On success
 *   - #SES_PORT_ERROR               On failure
 */
int32_t SES_PORT_SPI_InstallOperationHooks(
    SES_PORT_SpiWriteHook_t *writeHook_p,
    SES_PORT_SpiHeaderReadHook_t *headerReadHook_p,
    SES_PORT_SpiDataReadHook_t *dataReadHook_p);

// End Functions **************************************************************

#endif /* SES_PORT_SPI_ANALYSIS_H_ */