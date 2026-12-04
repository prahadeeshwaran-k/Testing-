/*
 * Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "TSN_ptp.h"

#include "SES_time_synchronization.h"
#include "SES_time_synchronization_common.h"
#include "SES_debug.h"

static int32_t SES_PtpStart_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PtpSetXmitPriority_non_blocking(
    sesID_t sesId,
    uint32_t port,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PtpGetXmitPriority_non_blocking(
    sesID_t sesId,
    uint32_t port,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_InitCmlds_non_blocking(
    sesID_t sesId,
    const TSN_ptp_init_cmlds_ds_t *initDs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_CreatePtpInstance_non_blocking(
    sesID_t sesId,
    TSN_ptp_instance_type_t instanceType,
    uint16_t numberPtpPorts,
    uint16_t linkPortNumber[],
    const TSN_ptp_init_instance_ds_t *initDs_p,
    uint32_t *instanceIndex_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_DeletePtpInstance_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetNumberPtpInstances_non_blocking(
    sesID_t sesId,
    uint32_t *numOfInstances_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPtpInstanceIndexes_non_blocking(
    sesID_t sesId,
    uint32_t *instanceIndexes_p,
    uint32_t *numberPtpInstances_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetNumberLinkPorts_non_blocking(
    sesID_t sesId,
    uint16_t *numberLinkPorts_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetDefaultDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    const TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetDefaultDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetCurrentDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_current_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetParentDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_parent_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetTimePropertiesDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_time_properties_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetPathTraceDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    const TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPathTraceDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetTimestampCorrectionPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetTimestampCorrectionPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetDescriptionPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_description_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPortStatisticsDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetExternalPortConfigPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetExternalPortConfigPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetCommonServicesPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_common_services_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetCmldsDefaultDs_non_blocking(
    sesID_t sesId,
    TSN_ptp_cmlds_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetCmldsLinkPortDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetCmldsLinkPortDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetCmldsLinkPortStatisticsDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetCmldsAsymmetryMeasurementModeDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetCmldsAsymmetryMeasurementModeDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);
// Functions ******************************************************************

/**
 *
 */
int32_t SES_PtpStart(void)
{
  return SES_MX_PtpStart(DEFAULT_SES_DEVICE_ID);
}

/**
 *
 */
int32_t SES_PtpSetXmitPriority(uint32_t port, uint8_t xmitPriority) {
  return SES_MX_PtpSetXmitPriority(DEFAULT_SES_DEVICE_ID, port, xmitPriority);
}

/**
 *
 */
int32_t SES_PtpGetXmitPriority(uint32_t port) {
  return SES_MX_PtpGetXmitPriority(DEFAULT_SES_DEVICE_ID, port);
}

/**
 *
 */
int32_t SES_PtpInitCmlds(const TSN_ptp_init_cmlds_ds_t *initDs_p)
{
  return SES_MX_InitCmlds(DEFAULT_SES_DEVICE_ID,
                          initDs_p);
}

/**
 *
 */
int32_t SES_PtpCreatePtpInstance(TSN_ptp_instance_type_t instanceType,
                                 uint16_t numberPtpPorts,
                                 uint16_t linkPortNumber[],
                                 const TSN_ptp_init_instance_ds_t *initDs_p,
                                 uint32_t *instanceIndex_p)
{
  return SES_MX_CreatePtpInstance(DEFAULT_SES_DEVICE_ID,
                                  instanceType,
                                  numberPtpPorts,
                                  linkPortNumber,
                                  initDs_p,
                                  instanceIndex_p);
}

/**
 *
 */
int32_t SES_PtpDeletePtpInstance(uint32_t instanceIndex)
{
  return SES_MX_DeletePtpInstance(DEFAULT_SES_DEVICE_ID, instanceIndex);
}

/**
 *
 */
int32_t SES_PtpGetNumberPtpInstances(uint32_t *numOfInstances_p)
{
  return SES_MX_GetNumberPtpInstances(DEFAULT_SES_DEVICE_ID,
                                      numOfInstances_p);
}

/**
 *
 */
int32_t SES_PtpGetPtpInstanceIndexes(uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p)
{
  return SES_MX_GetPtpInstanceIndexes(DEFAULT_SES_DEVICE_ID,
                                      instanceIndexes_p,
                                      numberPtpInstances_p);
}

/**
 *
 */
int32_t SES_PtpGetNumberLinkPorts(uint16_t *numberLinkPorts_p)
{
  return SES_MX_GetNumberLinkPorts(DEFAULT_SES_DEVICE_ID,
                                   numberLinkPorts_p);
}

/**
 *
 */
int32_t SES_PtpSetDefaultDs(uint32_t instanceIndex, const TSN_ptp_default_ds_t *ds_p)
{
  return SES_MX_SetDefaultDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetDefaultDs(uint32_t instanceIndex, TSN_ptp_default_ds_t *ds_p)
{
  return SES_MX_GetDefaultDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetCurrentDs(uint32_t instanceIndex, TSN_ptp_current_ds_t *ds_p)
{
  return SES_MX_GetCurrentDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetParentDs(uint32_t instanceIndex, TSN_ptp_parent_ds_t *ds_p)
{
  return SES_MX_GetParentDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetTimePropertiesDs(uint32_t instanceIndex, TSN_ptp_time_properties_ds_t *ds_p)
{
  return SES_MX_GetTimePropertiesDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpSetPathTraceDs(uint32_t instanceIndex, const TSN_ptp_path_trace_ds_t *ds_p)
{
  return SES_MX_SetPathTraceDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetPathTraceDs(uint32_t instanceIndex, TSN_ptp_path_trace_ds_t *ds_p)
{
  return SES_MX_GetPathTraceDs(DEFAULT_SES_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpSetPortDs(uint32_t instanceIndex, uint16_t portIndex, const TSN_ptp_port_ds_t *ds_p)
{
  return SES_MX_SetPortDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetPortDs(uint32_t instanceIndex, uint16_t portIndex, TSN_ptp_port_ds_t *ds_p)
{
  return SES_MX_GetPortDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpSetTimestampCorrectionPortDs(uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            const TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  return SES_MX_SetTimestampCorrectionPortDs(DEFAULT_SES_DEVICE_ID,
                                             instanceIndex,
                                             portIndex,
                                             ds_p);
}

/**
 *
 */
int32_t SES_PtpGetTimestampCorrectionPortDs(uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  return SES_MX_GetTimestampCorrectionPortDs(DEFAULT_SES_DEVICE_ID,
                                             instanceIndex,
                                             portIndex,
                                             ds_p);
}

/**
 *
 */
int32_t SES_PtpGetDescriptionPortDs(uint32_t instanceIndex,
                                    uint16_t portIndex,
                                    TSN_ptp_description_port_ds_t *ds_p)
{
  return SES_MX_GetDescriptionPortDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetPortStatisticsDs(uint32_t instanceIndex,
                                   uint16_t portIndex,
                                   TSN_ptp_port_statistics_ds_t *ds_p)
{
  return SES_MX_GetPortStatisticsDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpSetExternalPortConfigPortDs(uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           const TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  return SES_MX_SetExternalPortConfigPortDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetExternalPortConfigPortDs(uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  return SES_MX_GetExternalPortConfigPortDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetCommonServicesPortDs(uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p)
{
  return SES_MX_GetCommonServicesPortDs(DEFAULT_SES_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t SES_PtpGetCmldsDefaultDs(TSN_ptp_cmlds_default_ds_t *ds_p)
{
  return SES_MX_GetCmldsDefaultDs(DEFAULT_SES_DEVICE_ID, ds_p);
}

/**
 *
 */
int32_t SES_PtpSetCmldsLinkPortDs(uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  return SES_MX_SetCmldsLinkPortDs(DEFAULT_SES_DEVICE_ID,
                                   portIndex,
                                   ds_p);
}

/**
 *
 */
int32_t SES_PtpGetCmldsLinkPortDs(uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  return SES_MX_GetCmldsLinkPortDs(DEFAULT_SES_DEVICE_ID,
                                   portIndex,
                                   ds_p);
}

/**
 *
 */
int32_t SES_PtpGetCmldsLinkPortStatisticsDs(uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p)
{
  return SES_MX_GetCmldsLinkPortStatisticsDs(DEFAULT_SES_DEVICE_ID,
                                             portIndex,
                                             ds_p);
}

/**
 *
 */
int32_t SES_PtpSetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  return SES_MX_SetCmldsAsymmetryMeasurementModeDs(DEFAULT_SES_DEVICE_ID,
                                                   portIndex,
                                                   ds_p);
}

/**
 *
 */
int32_t SES_PtpGetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  return SES_MX_GetCmldsAsymmetryMeasurementModeDs(DEFAULT_SES_DEVICE_ID,
                                                   portIndex,
                                                   ds_p);
}

/*
 *
 */
int32_t SES_MX_PtpStart(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PtpStart_non_blocking(sesId,
                                 NULL,
                                 sem,
                                 &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
int32_t SES_MX_PtpSetXmitPriority(sesID_t sesId,
  uint32_t port, uint8_t xmitPriority)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PtpSetXmitPriority_non_blocking(sesId,
                                           port,
                                           xmitPriority,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
int32_t SES_MX_PtpGetXmitPriority(sesID_t sesId, uint32_t port)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PtpGetXmitPriority_non_blocking(sesId,
                                           port,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_InitCmlds(sesID_t sesId, const TSN_ptp_init_cmlds_ds_t *initDs_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_InitCmlds_non_blocking(sesId,
                                  initDs_p,
                                  NULL,
                                  sem,
                                  &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_CreatePtpInstance(sesID_t sesId,
                                 TSN_ptp_instance_type_t instanceType,
                                 uint16_t numberPtpPorts,
                                 uint16_t linkPortNumber[],
                                 const TSN_ptp_init_instance_ds_t *initDs_p,
                                 uint32_t *instanceIndex_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_CreatePtpInstance_non_blocking(sesId,
                                          instanceType,
                                          numberPtpPorts,
                                          linkPortNumber,
                                          initDs_p,
                                          instanceIndex_p,
                                          NULL,
                                          sem,
                                          &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_DeletePtpInstance(sesID_t sesId, uint32_t instanceIndex)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_DeletePtpInstance_non_blocking(sesId,
                                          instanceIndex,
                                          NULL,
                                          sem,
                                          &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetNumberPtpInstances(sesID_t sesId,
                                     uint32_t *numOfInstances_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetNumberPtpInstances_non_blocking(sesId,
                                              numOfInstances_p,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetPtpInstanceIndexes(sesID_t sesId,
                                     uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPtpInstanceIndexes_non_blocking(sesId,
                                              instanceIndexes_p,
                                              numberPtpInstances_p,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetNumberLinkPorts(sesID_t sesId,
                                  uint16_t *numberLinkPorts_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetNumberLinkPorts_non_blocking(sesId,
                                           numberLinkPorts_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetDefaultDs(sesID_t sesId,
                            uint32_t instanceIndex,
                            const TSN_ptp_default_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetDefaultDs_non_blocking(sesId,
                                     instanceIndex,
                                     ds_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetDefaultDs(sesID_t sesId,
                            uint32_t instanceIndex,
                            TSN_ptp_default_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetDefaultDs_non_blocking(sesId,
                                     instanceIndex,
                                     ds_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->current_time.seconds = le64toh(ds_p->current_time.seconds);
    ds_p->current_time.nanoseconds = le32toh(ds_p->current_time.nanoseconds);
    ds_p->clock_quality.offset_scaled_log_variance = le16toh(ds_p->clock_quality.offset_scaled_log_variance);
    ds_p->instance_type = (TSN_ptp_instance_type_t)le32toh((uint32_t)ds_p->instance_type);
    ds_p->time_source = (TSN_ptp_time_source_t)le32toh((uint32_t)ds_p->time_source);
    ds_p->sdo_id = le16toh(ds_p->sdo_id);
    ds_p->number_ports = le16toh(ds_p->number_ports);
    ds_p->current_utc_offset = (int16_t)le16toh((uint16_t)ds_p->current_utc_offset);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetCurrentDs(sesID_t sesId,
                            uint32_t instanceIndex,
                            TSN_ptp_current_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCurrentDs_non_blocking(sesId,
                                     instanceIndex,
                                     ds_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->steps_removed = le16toh(ds_p->steps_removed);
    ds_p->gm_timebase_indicator = le16toh(ds_p->gm_timebase_indicator);
    ds_p->offset_from_master = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->offset_from_master);
    ds_p->mean_delay = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->mean_delay);
    ds_p->mean_path_delay = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->mean_path_delay);
    ds_p->gm_change_count = le32toh(ds_p->gm_change_count);
    ds_p->time_of_last_gm_change = le32toh(ds_p->time_of_last_gm_change);
    ds_p->time_of_last_phase_change = le32toh(ds_p->time_of_last_phase_change);
    ds_p->time_of_last_freq_change = le32toh(ds_p->time_of_last_freq_change);
    uint64_t *last_gm_freq_p = (uint64_t *)&ds_p->last_gm_freq_change;
    *last_gm_freq_p = le64toh(*last_gm_freq_p);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetParentDs(sesID_t sesId,
                           uint32_t instanceIndex,
                           TSN_ptp_parent_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetParentDs_non_blocking(sesId,
                                    instanceIndex,
                                    ds_p,
                                    NULL,
                                    sem,
                                    &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->observed_parent_offset_scaled_log_variance = le16toh(ds_p->observed_parent_offset_scaled_log_variance);
    ds_p->observed_parent_clock_phase_change_rate = (int32_t)le32toh((uint32_t)ds_p->observed_parent_clock_phase_change_rate);
    ds_p->cumulative_rate_ratio = (int32_t)le32toh((uint32_t)ds_p->cumulative_rate_ratio);
    ds_p->parent_port_identity.port_number = le16toh(ds_p->parent_port_identity.port_number);
    ds_p->grandmaster_clock_quality.offset_scaled_log_variance = le16toh(ds_p->grandmaster_clock_quality.offset_scaled_log_variance);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetTimePropertiesDs(sesID_t sesId,
                                   uint32_t instanceIndex,
                                   TSN_ptp_time_properties_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetTimePropertiesDs_non_blocking(sesId,
                                             instanceIndex,
                                             ds_p,
                                             NULL,
                                             sem,
                                             &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->current_utc_offset = (int16_t)le16toh((uint16_t)ds_p->current_utc_offset);
    ds_p->time_source = (TSN_ptp_time_source_t)le32toh((uint32_t)ds_p->time_source);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetPathTraceDs(sesID_t sesId,
                              uint32_t instanceIndex,
                              const TSN_ptp_path_trace_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetPathTraceDs_non_blocking(sesId,
                                       instanceIndex,
                                       ds_p,
                                       NULL,
                                       sem,
                                       &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetPathTraceDs(sesID_t sesId,
                              uint32_t instanceIndex,
                              TSN_ptp_path_trace_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPathTraceDs_non_blocking(sesId,
                                       instanceIndex,
                                       ds_p,
                                       NULL,
                                       sem,
                                       &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->path_trace_length = le16toh(ds_p->path_trace_length);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetPortDs(sesID_t sesId,
                         uint32_t instanceIndex,
                         uint16_t portIndex,
                         const TSN_ptp_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetPortDs_non_blocking(sesId,
                                  instanceIndex,
                                  portIndex,
                                  ds_p,
                                  NULL,
                                  sem,
                                  &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetPortDs(sesID_t sesId,
                         uint32_t instanceIndex,
                         uint16_t portIndex,
                         TSN_ptp_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPortDs_non_blocking(sesId,
                                  instanceIndex,
                                  portIndex,
                                  ds_p,
                                  NULL,
                                  sem,
                                  &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->port_identity.port_number = le16toh(ds_p->port_identity.port_number);
    ds_p->port_state = (TSN_ptp_port_state_t)le32toh((uint32_t)ds_p->port_state);
    ds_p->delay_mechanism = (TSN_ptp_delay_mechanism_t)le32toh((uint32_t)ds_p->delay_mechanism);
    ds_p->neighbor_rate_ratio = (int32_t)le32toh((uint32_t)ds_p->neighbor_rate_ratio);
    ds_p->mean_link_delay = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->mean_link_delay);
    ds_p->delay_asymmetry = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->delay_asymmetry);
    ds_p->mean_link_delay_thresh = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->mean_link_delay_thresh);
    uint64_t *nup_p = (uint64_t *)&ds_p->nup;
    *nup_p = le64toh(*nup_p);
    uint64_t *ndown_p = (uint64_t *)&ds_p->ndown;
    *ndown_p = le64toh(*ndown_p);
    for (int k = 0; k < 4; k++) {
      ds_p->pdelay_truncated_timestamps[k] = le64toh(ds_p->pdelay_truncated_timestamps[k]);
    }
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetTimestampCorrectionPortDs(sesID_t sesId,
                                            uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            const TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetTimestampCorrectionPortDs_non_blocking(sesId,
                                                     instanceIndex,
                                                     portIndex,
                                                     ds_p,
                                                     NULL,
                                                     sem,
                                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetTimestampCorrectionPortDs(sesID_t sesId,
                                            uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetTimestampCorrectionPortDs_non_blocking(sesId,
                                                     instanceIndex,
                                                     portIndex,
                                                     ds_p,
                                                     NULL,
                                                     sem,
                                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->egress_latency = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->egress_latency);
    ds_p->ingress_latency = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->ingress_latency);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetDescriptionPortDs(sesID_t sesId,
                                    uint32_t instanceIndex,
                                    uint16_t portIndex,
                                    TSN_ptp_description_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetDescriptionPortDs_non_blocking(sesId,
                                             instanceIndex,
                                             portIndex,
                                             ds_p,
                                             NULL,
                                             sem,
                                             &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetPortStatisticsDs(sesID_t sesId,
                                   uint32_t instanceIndex,
                                   uint16_t portIndex,
                                   TSN_ptp_port_statistics_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPortStatisticsDs_non_blocking(sesId,
                                            instanceIndex,
                                            portIndex,
                                            ds_p,
                                            NULL,
                                            sem,
                                            &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  /* This dataset is returned as an RPC byte vector in switch byte order. */
  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->rx_sync_count = le32toh(ds_p->rx_sync_count);
    ds_p->rx_one_step_sync_count = le32toh(ds_p->rx_one_step_sync_count);
    ds_p->rx_follow_up_count = le32toh(ds_p->rx_follow_up_count);
    ds_p->rx_pdelay_req_count = le32toh(ds_p->rx_pdelay_req_count);
    ds_p->rx_pdelay_resp_count = le32toh(ds_p->rx_pdelay_resp_count);
    ds_p->rx_pdelay_resp_follow_up_count = le32toh(ds_p->rx_pdelay_resp_follow_up_count);
    ds_p->rx_announce_count = le32toh(ds_p->rx_announce_count);
    ds_p->rx_packet_discard_count = le32toh(ds_p->rx_packet_discard_count);
    ds_p->sync_receipt_timeout_count = le32toh(ds_p->sync_receipt_timeout_count);
    ds_p->announce_receipt_timeout_count = le32toh(ds_p->announce_receipt_timeout_count);
    ds_p->pdelay_allowed_lost_exceeded_count = le32toh(ds_p->pdelay_allowed_lost_exceeded_count);
    ds_p->tx_sync_count = le32toh(ds_p->tx_sync_count);
    ds_p->tx_one_step_sync_count = le32toh(ds_p->tx_one_step_sync_count);
    ds_p->tx_follow_up_count = le32toh(ds_p->tx_follow_up_count);
    ds_p->tx_pdelay_req_count = le32toh(ds_p->tx_pdelay_req_count);
    ds_p->tx_pdelay_resp_count = le32toh(ds_p->tx_pdelay_resp_count);
    ds_p->tx_pdelay_resp_follow_up_count = le32toh(ds_p->tx_pdelay_resp_follow_up_count);
    ds_p->tx_announce_count = le32toh(ds_p->tx_announce_count);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetExternalPortConfigPortDs(sesID_t sesId,
                                           uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           const TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetExternalPortConfigPortDs_non_blocking(sesId,
                                                    instanceIndex,
                                                    portIndex,
                                                    ds_p,
                                                    NULL,
                                                    sem,
                                                    &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetExternalPortConfigPortDs(sesID_t sesId,
                                           uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetExternalPortConfigPortDs_non_blocking(sesId,
                                                    instanceIndex,
                                                    portIndex,
                                                    ds_p,
                                                    NULL,
                                                    sem,
                                                    &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetCommonServicesPortDs(sesID_t sesId,
                                       uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCommonServicesPortDs_non_blocking(sesId,
                                                instanceIndex,
                                                portIndex,
                                                ds_p,
                                                NULL,
                                                sem,
                                                &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetCmldsDefaultDs(sesID_t sesId,
                                 TSN_ptp_cmlds_default_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCmldsDefaultDs_non_blocking(sesId,
                                          ds_p,
                                          NULL,
                                          sem,
                                          &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->number_link_ports = le16toh(ds_p->number_link_ports);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetCmldsLinkPortDs(sesID_t sesId,
                                  uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetCmldsLinkPortDs_non_blocking(sesId,
                                           portIndex,
                                           ds_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetCmldsLinkPortDs(sesID_t sesId,
                                  uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCmldsLinkPortDs_non_blocking(sesId,
                                           portIndex,
                                           ds_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && ds_p != NULL) {
    ds_p->port_identity.port_number = le16toh(ds_p->port_identity.port_number);
    ds_p->mean_link_delay = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->mean_link_delay);
    ds_p->delay_asymmetry = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->delay_asymmetry);
    ds_p->mean_link_delay_thresh = (TSN_ptp_time_interval_t)le64toh((uint64_t)ds_p->mean_link_delay_thresh);
    for (int k = 0; k < 4; k++) {
      ds_p->pdelay_truncated_timestamps[k] = le64toh(ds_p->pdelay_truncated_timestamps[k]);
    }
    ds_p->scaled_neighbor_rate_ratio = (int32_t)le32toh((uint32_t)ds_p->scaled_neighbor_rate_ratio);
    ds_p->egress_latency = le32toh(ds_p->egress_latency);
    ds_p->ingress_latency = le32toh(ds_p->ingress_latency);
    ds_p->transport_type = (TSN_ptp_transport_type_t)le32toh((uint32_t)ds_p->transport_type);
  }

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetCmldsLinkPortStatisticsDs(sesID_t sesId,
                                            uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCmldsLinkPortStatisticsDs_non_blocking(sesId,
                                                     portIndex,
                                                     ds_p,
                                                     NULL,
                                                     sem,
                                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_SetCmldsAsymmetryMeasurementModeDs(sesID_t sesId,
                                                  uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetCmldsAsymmetryMeasurementModeDs_non_blocking(sesId,
                                                           portIndex,
                                                           ds_p,
                                                           NULL,
                                                           sem,
                                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t SES_MX_GetCmldsAsymmetryMeasurementModeDs(sesID_t sesId,
                                                  uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCmldsAsymmetryMeasurementModeDs_non_blocking(sesId,
                                                           portIndex,
                                                           ds_p,
                                                           NULL,
                                                           sem,
                                                           &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
static int32_t SES_PtpStart_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpStart_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_PtpSetXmitPriority_non_blocking(
    sesID_t sesId,
    uint32_t port,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetXmitPriority_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(port, &reqBuf_p, &rpcMsgSize);
  Put8(xmitPriority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_PtpGetXmitPriority_non_blocking(
    sesID_t sesId,
    uint32_t port,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetXmitPriority_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(port, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_InitCmlds_non_blocking(
    sesID_t sesId,
    const TSN_ptp_init_cmlds_ds_t *initDs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpInitCmlds_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(TSN_ptp_init_cmlds_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(initDs_p->clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_CreatePtpInstance_non_blocking(
    sesID_t sesId,
    TSN_ptp_instance_type_t instanceType,
    uint16_t numberPtpPorts,
    uint16_t linkPortNumber[],
    const TSN_ptp_init_instance_ds_t *initDs_p,
    uint32_t *instanceIndex_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpCreatePtpInstance_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if ((numberPtpPorts == 0) || (numberPtpPorts > TSN_PTP_MAX_NUM_PTP_PORTS))
    return RPC_PARAM_ERROR;

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = instanceIndex_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)instanceType, &reqBuf_p, &rpcMsgSize);
  Put16(numberPtpPorts, &reqBuf_p, &rpcMsgSize);
  Put32(TSN_PTP_MAX_NUM_PTP_PORTS*sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < numberPtpPorts; i++)
    Put16(linkPortNumber[i], &reqBuf_p, &rpcMsgSize);
  for (; i < TSN_PTP_MAX_NUM_PTP_PORTS; i++)
    Put16(0, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  // 4 byte boundary
  Put32(sizeof(TSN_ptp_init_instance_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < sizeof(initDs_p->clock_identity); i++) {
    Put8(initDs_p->clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  Put32((uint32_t)initDs_p->transport_type, &reqBuf_p, &rpcMsgSize);
  Put32(initDs_p->clock_number, &reqBuf_p, &rpcMsgSize);
  Put8(initDs_p->domain_number, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < sizeof(initDs_p->ptp_ipv4_src_address); i++) {
    Put8(initDs_p->ptp_ipv4_src_address[i], &reqBuf_p, &rpcMsgSize);
  }
  PutPad8(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_DeletePtpInstance_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpDeletePtpInstance_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetNumberPtpInstances_non_blocking(
    sesID_t sesId,
    uint32_t *numOfInstances_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetNumberPtpInstances_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* pointer args */
  dataStore_p->argStore_p[0] = numOfInstances_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPtpInstanceIndexes_non_blocking(
    sesID_t sesId,
    uint32_t *instanceIndexes_p,
    uint32_t *numberPtpInstances_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetPtpInstanceIndexes_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = instanceIndexes_p;
  dataStore_p->argStore_p[1] = numberPtpInstances_p;
  dataStore_p->numArgs = 2; // 2 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(TSN_PTP_MAX_NUM_PTP_INSTANCES*sizeof(uint32_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetNumberLinkPorts_non_blocking(
    sesID_t sesId,
    uint16_t *numberLinkPorts_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetNumberLinkPorts_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = numberLinkPorts_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetDefaultDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    const TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetDefaultDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_default_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(ds_p->clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  Put64(ds_p->current_time.seconds, &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->current_time.nanoseconds, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->clock_quality.clock_class, &reqBuf_p, &rpcMsgSize); //this is an enum is it actually put 8?
  Put32((uint32_t)ds_p->clock_quality.clock_accuracy, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->clock_quality.offset_scaled_log_variance, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->instance_type, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->time_source, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->priority1, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->priority2, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->domain_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->max_steps_removed, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->sdo_id, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->number_ports, &reqBuf_p, &rpcMsgSize);
  Put16((uint16_t)ds_p->current_utc_offset, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->two_step_flag, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->slave_only, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->instance_enable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->external_port_config_enable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->gm_capable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_utc_offset_valid, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->leap59, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->leap61, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->time_traceable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->frequency_traceable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->ptp_timescale, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetDefaultDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetDefaultDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_default_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetCurrentDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_current_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetCurrentDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_current_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetParentDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_parent_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetParentDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_parent_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetTimePropertiesDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_time_properties_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetTimePropertiesDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_time_properties_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_SetPathTraceDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    const TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int i, j, rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetPathTraceDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_path_trace_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_PTP_MAX_PATH_TRACE_LEN; i++)
    for (j = 0; j < 8; j++)
      Put8(ds_p->path_trace[i][j], &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPathTraceDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetPathTraceDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_path_trace_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t i;
  uint64_t *nup_p;
  uint64_t *ndown_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  Put32(sizeof(TSN_ptp_port_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(ds_p->port_identity.clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  Put16(ds_p->port_identity.port_number, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->port_state, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->delay_mechanism, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->neighbor_rate_ratio, &reqBuf_p, &rpcMsgSize);

  Put64((uint64_t)ds_p->mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->delay_asymmetry, &reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->mean_link_delay_thresh, &reqBuf_p, &rpcMsgSize);

  nup_p = (uint64_t *)&ds_p->nup;
  ndown_p = (uint64_t *)&ds_p->ndown;
  Put64(*nup_p, &reqBuf_p, &rpcMsgSize);
  Put64(*ndown_p, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 4; i++) {
    Put64(ds_p->pdelay_truncated_timestamps[i], &reqBuf_p, &rpcMsgSize);
  }

  for (i = 0; i < 12; i++) {
    Put8(ds_p->sync_receipt_timeout_interval[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(ds_p->announce_receipt_timeout, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->version_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->minor_version_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->sync_receipt_timeout, &reqBuf_p, &rpcMsgSize);

  Put8(ds_p->allowed_lost_responses, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->allowed_faults, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->gptp_cap_receipt_timeout, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->log_min_delay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->log_announce_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->log_sync_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->log_min_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_log_announce_interval, &reqBuf_p, &rpcMsgSize);

  Put8((uint8_t)ds_p->current_log_annouce_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_log_sync_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_log_sync_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);

  Put8((uint8_t)ds_p->mgt_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);

  Put8((uint8_t)ds_p->current_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->port_enable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->master_only, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->is_measuring_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->as_capable, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_log_announce_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_log_sync_interval, &reqBuf_p, &rpcMsgSize);

  Put8(ds_p->use_mgt_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->one_step_tx_oper, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->one_step_receive, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->one_step_transmit, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);

  Put8(ds_p->sync_locked, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetTimestampCorrectionPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetTimestampCorrectionPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_timestamp_correction_port_ds_t), &reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->egress_latency, &reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->ingress_latency, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetTimestampCorrectionPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetTimestampCorrectionPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_timestamp_correction_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetDescriptionPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_description_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetDescriptionPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_description_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPortStatisticsDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetPortStatisticsDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_port_statistics_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetExternalPortConfigPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetExternalPortConfigPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_external_port_config_port_ds_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(ds_p->desired_state), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_GetExternalPortConfigPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetExternalPortConfigPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_external_port_config_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_GetCommonServicesPortDs_non_blocking(
    sesID_t sesId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_common_services_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetCommonServicesPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_common_services_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_GetCmldsDefaultDs_non_blocking(
    sesID_t sesId,
    TSN_ptp_cmlds_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetCmldsDefaultDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(TSN_ptp_cmlds_default_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_SetCmldsLinkPortDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetCmldsLinkPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_link_port_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(ds_p->port_identity.clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  Put16(ds_p->port_identity.port_number, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->delay_asymmetry, &reqBuf_p, &rpcMsgSize);
  Put64((uint64_t)ds_p->mean_link_delay_thresh, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 4; i++) {
    Put64(ds_p->pdelay_truncated_timestamps[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(ds_p->domain_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->version_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->minor_version_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->allowed_lost_responses, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->allowed_faults, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->log_min_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->initial_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->current_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8((uint8_t)ds_p->mgt_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->scaled_neighbor_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->service_measurement_valid, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->cmlds_link_port_enabled, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->is_measuring_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->as_capable_across_domains, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->use_mgt_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  Put32(ds_p->egress_latency, &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->ingress_latency, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)ds_p->transport_type, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 4; i++) {
    Put8(ds_p->ptp_ipv4_src_address[i], &reqBuf_p, &rpcMsgSize);
  }

 

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetCmldsLinkPortDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetCmldsLinkPortDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_link_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetCmldsLinkPortStatisticsDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetCmldsLinkPortStatisticsDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_link_port_statistics_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetCmldsAsymmetryMeasurementModeDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpSetCmldsAsymmetryMeasurementModeDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t), &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->enabled, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetCmldsAsymmetryMeasurementModeDs_non_blocking(
    sesID_t sesId,
    uint16_t portIndex,
    TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_TimeSync_WhatDataArray[SES_PtpGetCmldsAsymmetryMeasurementModeDs_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = ds_p;
  dataStore_p->numArgs = 1;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_timeSyncServiceCode,
                       SES_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

// End Static Functions *******************************************************
