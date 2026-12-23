/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h/tsnPtp.h"
#include "../h/ccTimeSynchronization.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccMxByteOrder.h"
#include "../h_stock/ccTimeSynchronizationCommon.h"
#include "../h_stock/ccDebug.h"

/* Convert the IEEE 754 representation without aliasing or evaluating the
 * little-endian bytes as a native floating-point value. */
static void DecodePtpFloat64(TSN_ptp_float64_t *value)
{
  uint64_t bits;
  _Static_assert(sizeof(*value) == sizeof(bits), "PTP requires a 64-bit double");
  memcpy(&bits, value, sizeof(bits));
  bits = _SWAP64(bits);
  memcpy(value, &bits, sizeof(bits));
}

static int32_t CCPtpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPtpSetXmitPriorityNonBlocking(
    ccID_t ccId,
    uint32_t port,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPtpGetXmitPriorityNonBlocking(
    ccID_t ccId,
    uint32_t port,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCInitCmlds_non_blocking(
    ccID_t ccId,
    const TSN_ptp_init_cmlds_ds_t *initDs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCCreatePtpInstanceNonBlocking(
    ccID_t ccId,
    TSN_ptp_instance_type_t instanceType,
    uint16_t numberPtpPorts,
    uint16_t linkPortNumber[],
    const TSN_ptp_init_instance_ds_t *initDs_p,
    uint32_t *instanceIndex_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCDeletePtpInstanceNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetNumberPtpInstancesNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPtpInstanceIndexesNonBlocking(
    ccID_t ccId,
    uint32_t *instanceIndexes_p,
    uint32_t *numberPtpInstances_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetNumberLinkPortsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetDefaultDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    const TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetDefaultDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetCurrentDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_current_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetParentDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_parent_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetTimePropertiesDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_time_properties_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetPathTraceDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    const TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPathTraceDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetTimestampCorrectionPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetTimestampCorrectionPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetDescriptionPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_description_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPortStatisticsDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetExternalPortConfigPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetExternalPortConfigPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetCommonServicesPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_common_services_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetCmldsDefaultDsNonBlocking(
    ccID_t ccId,
    TSN_ptp_cmlds_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetCmldsLinkPortDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetCmldsLinkPortDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetCmldsLinkPortStatisticsDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetCmldsAsymmetryMeasurementModeDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetCmldsAsymmetryMeasurementModeDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);
// Functions ******************************************************************

/**
 *
 */
int32_t CCPtpStart(void)
{
  return CCMxPtpStart(DEFAULT_CC_DEVICE_ID);
}

/**
 *
 */
int32_t CCPtpSetXmitPriority(uint32_t port, uint8_t xmitPriority) {
  return CCMxPtpSetXmitPriority(DEFAULT_CC_DEVICE_ID, port, xmitPriority);
}

/**
 *
 */
int32_t CCPtpGetXmitPriority(uint32_t port) {
  return CCMxPtpGetXmitPriority(DEFAULT_CC_DEVICE_ID, port);
}

/**
 *
 */
int32_t CCPtpInitCmlds(const TSN_ptp_init_cmlds_ds_t *initDs_p)
{
  return CCMxInitCmlds(DEFAULT_CC_DEVICE_ID,
                          initDs_p);
}

/**
 *
 */
int32_t CCPtpCreatePtpInstance(TSN_ptp_instance_type_t instanceType,
                                 uint16_t numberPtpPorts,
                                 uint16_t linkPortNumber[],
                                 const TSN_ptp_init_instance_ds_t *initDs_p,
                                 uint32_t *instanceIndex_p)
{
  return CCMxCreatePtpInstance(DEFAULT_CC_DEVICE_ID,
                                  instanceType,
                                  numberPtpPorts,
                                  linkPortNumber,
                                  initDs_p,
                                  instanceIndex_p);
}

/**
 *
 */
int32_t CCPtpDeletePtpInstance(uint32_t instanceIndex)
{
  return CCMxDeletePtpInstance(DEFAULT_CC_DEVICE_ID, instanceIndex);
}

/**
 *
 */
uint32_t CCPtpGetNumberPtpInstances(void)
{
  return CCMxGetNumberPtpInstances(DEFAULT_CC_DEVICE_ID);
}

/**
 *
 */
int32_t CCPtpGetPtpInstanceIndexes(uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p)
{
  return CCMxGetPtpInstanceIndexes(DEFAULT_CC_DEVICE_ID,
                                      instanceIndexes_p,
                                      numberPtpInstances_p);
}

/**
 *
 */
uint16_t CCPtpGetNumberLinkPorts(void)
{
  return CCMxGetNumberLinkPorts(DEFAULT_CC_DEVICE_ID);
}

/**
 *
 */
int32_t CCPtpSetDefaultDs(uint32_t instanceIndex, const TSN_ptp_default_ds_t *ds_p)
{
  return CCMxSetDefaultDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetDefaultDs(uint32_t instanceIndex, TSN_ptp_default_ds_t *ds_p)
{
  return CCMxGetDefaultDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetCurrentDs(uint32_t instanceIndex, TSN_ptp_current_ds_t *ds_p)
{
  return CCMxGetCurrentDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetParentDs(uint32_t instanceIndex, TSN_ptp_parent_ds_t *ds_p)
{
  return CCMxGetParentDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetTimePropertiesDs(uint32_t instanceIndex, TSN_ptp_time_properties_ds_t *ds_p)
{
  return CCMxGetTimePropertiesDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpSetPathTraceDs(uint32_t instanceIndex, const TSN_ptp_path_trace_ds_t *ds_p)
{
  return CCMxSetPathTraceDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetPathTraceDs(uint32_t instanceIndex, TSN_ptp_path_trace_ds_t *ds_p)
{
  return CCMxGetPathTraceDs(DEFAULT_CC_DEVICE_ID, instanceIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpSetPortDs(uint32_t instanceIndex, uint16_t portIndex, const TSN_ptp_port_ds_t *ds_p)
{
  return CCMxSetPortDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetPortDs(uint32_t instanceIndex, uint16_t portIndex, TSN_ptp_port_ds_t *ds_p)
{
  return CCMxGetPortDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpSetTimestampCorrectionPortDs(uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            const TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  return CCMxSetTimestampCorrectionPortDs(DEFAULT_CC_DEVICE_ID,
                                             instanceIndex,
                                             portIndex,
                                             ds_p);
}

/**
 *
 */
int32_t CCPtpGetTimestampCorrectionPortDs(uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  return CCMxGetTimestampCorrectionPortDs(DEFAULT_CC_DEVICE_ID,
                                             instanceIndex,
                                             portIndex,
                                             ds_p);
}

/**
 *
 */
int32_t CCPtpGetDescriptionPortDs(uint32_t instanceIndex,
                                    uint16_t portIndex,
                                    TSN_ptp_description_port_ds_t *ds_p)
{
  return CCMxGetDescriptionPortDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetPortStatisticsDs(uint32_t instanceIndex,
                                   uint16_t portIndex,
                                   TSN_ptp_port_statistics_ds_t *ds_p)
{
  return CCMxGetPortStatisticsDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpSetExternalPortConfigPortDs(uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           const TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  return CCMxSetExternalPortConfigPortDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetExternalPortConfigPortDs(uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  return CCMxGetExternalPortConfigPortDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetCommonServicesPortDs(uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p)
{
  return CCMxGetCommonServicesPortDs(DEFAULT_CC_DEVICE_ID, instanceIndex, portIndex, ds_p);
}

/**
 *
 */
int32_t CCPtpGetCmldsDefaultDs(TSN_ptp_cmlds_default_ds_t *ds_p)
{
  return CCMxGetCmldsDefaultDs(DEFAULT_CC_DEVICE_ID, ds_p);
}

/**
 *
 */
int32_t CCPtpSetCmldsLinkPortDs(uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  return CCMxSetCmldsLinkPortDs(DEFAULT_CC_DEVICE_ID,
                                   portIndex,
                                   ds_p);
}

/**
 *
 */
int32_t CCPtpGetCmldsLinkPortDs(uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  return CCMxGetCmldsLinkPortDs(DEFAULT_CC_DEVICE_ID,
                                   portIndex,
                                   ds_p);
}

/**
 *
 */
int32_t CCPtpGetCmldsLinkPortStatisticsDs(uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p)
{
  return CCMxGetCmldsLinkPortStatisticsDs(DEFAULT_CC_DEVICE_ID,
                                             portIndex,
                                             ds_p);
}

/**
 *
 */
int32_t CCPtpSetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  return CCMxSetCmldsAsymmetryMeasurementModeDs(DEFAULT_CC_DEVICE_ID,
                                                   portIndex,
                                                   ds_p);
}

/**
 *
 */
int32_t CCPtpGetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  return CCMxGetCmldsAsymmetryMeasurementModeDs(DEFAULT_CC_DEVICE_ID,
                                                   portIndex,
                                                   ds_p);
}

/*
 *
 */
int32_t CCMxPtpStart(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPtpStartNonBlocking(ccId,
                                 NULL,
                                 sem,
                                 &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
int32_t CCMxPtpSetXmitPriority(ccID_t ccId,
  uint32_t port, uint8_t xmitPriority)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPtpSetXmitPriorityNonBlocking(ccId,
                                           port,
                                           xmitPriority,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
int32_t CCMxPtpGetXmitPriority(ccID_t ccId, uint32_t port)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPtpGetXmitPriorityNonBlocking(ccId,
                                           port,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxInitCmlds(ccID_t ccId, const TSN_ptp_init_cmlds_ds_t *initDs_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCInitCmlds_non_blocking(ccId,
                                  initDs_p,
                                  NULL,
                                  sem,
                                  &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxCreatePtpInstance(ccID_t ccId,
                                 TSN_ptp_instance_type_t instanceType,
                                 uint16_t numberPtpPorts,
                                 uint16_t linkPortNumber[],
                                 const TSN_ptp_init_instance_ds_t *initDs_p,
                                 uint32_t *instanceIndex_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCCreatePtpInstanceNonBlocking(ccId,
                                          instanceType,
                                          numberPtpPorts,
                                          linkPortNumber,
                                          initDs_p,
                                          instanceIndex_p,
                                          NULL,
                                          sem,
                                          &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxDeletePtpInstance(ccID_t ccId, uint32_t instanceIndex)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCDeletePtpInstanceNonBlocking(ccId,
                                          instanceIndex,
                                          NULL,
                                          sem,
                                          &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
uint32_t CCMxGetNumberPtpInstances(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetNumberPtpInstancesNonBlocking(ccId,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetPtpInstanceIndexes(ccID_t ccId,
                                     uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPtpInstanceIndexesNonBlocking(ccId,
                                              instanceIndexes_p,
                                              numberPtpInstances_p,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  /* Only the index array is a byte vector. The count is an RPC scalar. */
  if (retVal == CC_PORT_OK && instanceIndexes_p != NULL && numberPtpInstances_p != NULL) {
    if (*numberPtpInstances_p > TSN_PTP_MAX_NUM_PTP_INSTANCES)
      return CC_PORT_ERROR;
    for (uint32_t i = 0; i < *numberPtpInstances_p; ++i)
      instanceIndexes_p[i] = _SWAP32(instanceIndexes_p[i]);
  }
  return retVal;
}

/**
 *
 */
uint16_t CCMxGetNumberLinkPorts(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetNumberLinkPortsNonBlocking(ccId,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return (uint16_t)retVal;
}

/**
 *
 */
int32_t CCMxSetDefaultDs(ccID_t ccId,
                            uint32_t instanceIndex,
                            const TSN_ptp_default_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetDefaultDsNonBlocking(ccId,
                                     instanceIndex,
                                     ds_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetDefaultDs(ccID_t ccId,
                            uint32_t instanceIndex,
                            TSN_ptp_default_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetDefaultDsNonBlocking(ccId,
                                     instanceIndex,
                                     ds_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->current_time.seconds = _SWAP64(ds_p->current_time.seconds);
    ds_p->current_time.nanoseconds = _SWAP32(ds_p->current_time.nanoseconds);
    ds_p->clock_quality.clock_class = _SWAP32(ds_p->clock_quality.clock_class);
    ds_p->clock_quality.clock_accuracy = _SWAP32(ds_p->clock_quality.clock_accuracy);
    ds_p->instance_type = _SWAP32(ds_p->instance_type);
    ds_p->time_source = _SWAP32(ds_p->time_source);
    ds_p->clock_quality.offset_scaled_log_variance =
        _SWAP16(ds_p->clock_quality.offset_scaled_log_variance);
    ds_p->sdo_id = _SWAP16(ds_p->sdo_id);
    ds_p->number_ports = _SWAP16(ds_p->number_ports);
    ds_p->current_utc_offset = (int16_t)_SWAP16((uint16_t)ds_p->current_utc_offset);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetCurrentDs(ccID_t ccId,
                            uint32_t instanceIndex,
                            TSN_ptp_current_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCurrentDsNonBlocking(ccId,
                                     instanceIndex,
                                     ds_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->steps_removed = _SWAP16(ds_p->steps_removed);
    ds_p->gm_timebase_indicator = _SWAP16(ds_p->gm_timebase_indicator);
    ds_p->offset_from_master = (int64_t)_SWAP64((uint64_t)ds_p->offset_from_master);
    ds_p->mean_delay = (int64_t)_SWAP64((uint64_t)ds_p->mean_delay);
    ds_p->mean_path_delay = (int64_t)_SWAP64((uint64_t)ds_p->mean_path_delay);
    ds_p->gm_change_count = _SWAP32(ds_p->gm_change_count);
    ds_p->time_of_last_gm_change = _SWAP32(ds_p->time_of_last_gm_change);
    ds_p->time_of_last_phase_change = _SWAP32(ds_p->time_of_last_phase_change);
    ds_p->time_of_last_freq_change = _SWAP32(ds_p->time_of_last_freq_change);
    DecodePtpFloat64(&ds_p->last_gm_freq_change);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetParentDs(ccID_t ccId,
                           uint32_t instanceIndex,
                           TSN_ptp_parent_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetParentDsNonBlocking(ccId,
                                    instanceIndex,
                                    ds_p,
                                    NULL,
                                    sem,
                                    &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->observed_parent_offset_scaled_log_variance =
        _SWAP16(ds_p->observed_parent_offset_scaled_log_variance);
    ds_p->parent_port_identity.port_number = _SWAP16(ds_p->parent_port_identity.port_number);
    ds_p->grandmaster_clock_quality.offset_scaled_log_variance =
        _SWAP16(ds_p->grandmaster_clock_quality.offset_scaled_log_variance);
    ds_p->protocol_address.address_length = _SWAP16(ds_p->protocol_address.address_length);
    ds_p->observed_parent_clock_phase_change_rate =
        (int32_t)_SWAP32((uint32_t)ds_p->observed_parent_clock_phase_change_rate);
    ds_p->cumulative_rate_ratio = (int32_t)_SWAP32((uint32_t)ds_p->cumulative_rate_ratio);
    ds_p->grandmaster_clock_quality.clock_class =
        _SWAP32(ds_p->grandmaster_clock_quality.clock_class);
    ds_p->grandmaster_clock_quality.clock_accuracy =
        _SWAP32(ds_p->grandmaster_clock_quality.clock_accuracy);
    ds_p->protocol_address.network_protocol = _SWAP32(ds_p->protocol_address.network_protocol);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetTimePropertiesDs(ccID_t ccId,
                                   uint32_t instanceIndex,
                                   TSN_ptp_time_properties_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetTimePropertiesDsNonBlocking(ccId,
                                            instanceIndex,
                                            ds_p,
                                            NULL,
                                            sem,
                                            &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->current_utc_offset = (int16_t)_SWAP16((uint16_t)ds_p->current_utc_offset);
    ds_p->time_source = _SWAP32(ds_p->time_source);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxSetPathTraceDs(ccID_t ccId,
                              uint32_t instanceIndex,
                              const TSN_ptp_path_trace_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetPathTraceDsNonBlocking(ccId,
                                       instanceIndex,
                                       ds_p,
                                       NULL,
                                       sem,
                                       &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetPathTraceDs(ccID_t ccId,
                              uint32_t instanceIndex,
                              TSN_ptp_path_trace_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPathTraceDsNonBlocking(ccId,
                                       instanceIndex,
                                       ds_p,
                                       NULL,
                                       sem,
                                       &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->path_trace_length = _SWAP16(ds_p->path_trace_length);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxSetPortDs(ccID_t ccId,
                         uint32_t instanceIndex,
                         uint16_t portIndex,
                         const TSN_ptp_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetPortDsNonBlocking(ccId,
                                  instanceIndex,
                                  portIndex,
                                  ds_p,
                                  NULL,
                                  sem,
                                  &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetPortDs(ccID_t ccId,
                         uint32_t instanceIndex,
                         uint16_t portIndex,
                         TSN_ptp_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPortDsNonBlocking(ccId,
                                  instanceIndex,
                                  portIndex,
                                  ds_p,
                                  NULL,
                                  sem,
                                  &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->port_identity.port_number = _SWAP16(ds_p->port_identity.port_number);
    ds_p->port_state = _SWAP32(ds_p->port_state);
    ds_p->delay_mechanism = _SWAP32(ds_p->delay_mechanism);
    ds_p->neighbor_rate_ratio = (int32_t)_SWAP32((uint32_t)ds_p->neighbor_rate_ratio);
    ds_p->mean_link_delay = (int64_t)_SWAP64((uint64_t)ds_p->mean_link_delay);
    ds_p->delay_asymmetry = (int64_t)_SWAP64((uint64_t)ds_p->delay_asymmetry);
    ds_p->mean_link_delay_thresh = (int64_t)_SWAP64((uint64_t)ds_p->mean_link_delay_thresh);
    DecodePtpFloat64(&ds_p->nup);
    DecodePtpFloat64(&ds_p->ndown);
    for (size_t i = 0; i < 4; ++i)
      ds_p->pdelay_truncated_timestamps[i] = _SWAP64(ds_p->pdelay_truncated_timestamps[i]);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxSetTimestampCorrectionPortDs(ccID_t ccId,
                                            uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            const TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetTimestampCorrectionPortDsNonBlocking(ccId,
                                                     instanceIndex,
                                                     portIndex,
                                                     ds_p,
                                                     NULL,
                                                     sem,
                                                     &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetTimestampCorrectionPortDs(ccID_t ccId,
                                            uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            TSN_ptp_timestamp_correction_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetTimestampCorrectionPortDsNonBlocking(ccId,
                                                     instanceIndex,
                                                     portIndex,
                                                     ds_p,
                                                     NULL,
                                                     sem,
                                                     &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->egress_latency = _SWAP64(ds_p->egress_latency);
    ds_p->ingress_latency = _SWAP64(ds_p->ingress_latency);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetDescriptionPortDs(ccID_t ccId,
                                    uint32_t instanceIndex,
                                    uint16_t portIndex,
                                    TSN_ptp_description_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetDescriptionPortDsNonBlocking(ccId,
                                             instanceIndex,
                                             portIndex,
                                             ds_p,
                                             NULL,
                                             sem,
                                             &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->protocol_address.network_protocol = _SWAP32(ds_p->protocol_address.network_protocol);
    ds_p->protocol_address.address_length = _SWAP16(ds_p->protocol_address.address_length);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetPortStatisticsDs(ccID_t ccId,
                                   uint32_t instanceIndex,
                                   uint16_t portIndex,
                                   TSN_ptp_port_statistics_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPortStatisticsDsNonBlocking(ccId,
                                            instanceIndex,
                                            portIndex,
                                            ds_p,
                                            NULL,
                                            sem,
                                            &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    CCMxDecodeCounters32(ds_p, sizeof(*ds_p));
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxSetExternalPortConfigPortDs(ccID_t ccId,
                                           uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           const TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetExternalPortConfigPortDsNonBlocking(ccId,
                                                    instanceIndex,
                                                    portIndex,
                                                    ds_p,
                                                    NULL,
                                                    sem,
                                                    &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetExternalPortConfigPortDs(ccID_t ccId,
                                           uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           TSN_ptp_external_port_config_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetExternalPortConfigPortDsNonBlocking(ccId,
                                                    instanceIndex,
                                                    portIndex,
                                                    ds_p,
                                                    NULL,
                                                    sem,
                                                    &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->desired_state = _SWAP32(ds_p->desired_state);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetCommonServicesPortDs(ccID_t ccId,
                                       uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCommonServicesPortDsNonBlocking(ccId,
                                                instanceIndex,
                                                portIndex,
                                                ds_p,
                                                NULL,
                                                sem,
                                                &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->cmlds_link_port_port_number = _SWAP16(ds_p->cmlds_link_port_port_number);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetCmldsDefaultDs(ccID_t ccId,
                                 TSN_ptp_cmlds_default_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCmldsDefaultDsNonBlocking(ccId,
                                          ds_p,
                                          NULL,
                                          sem,
                                          &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->number_link_ports = _SWAP16(ds_p->number_link_ports);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxSetCmldsLinkPortDs(ccID_t ccId,
                                  uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetCmldsLinkPortDsNonBlocking(ccId,
                                           portIndex,
                                           ds_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetCmldsLinkPortDs(ccID_t ccId,
                                  uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCmldsLinkPortDsNonBlocking(ccId,
                                           portIndex,
                                           ds_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    ds_p->port_identity.port_number = _SWAP16(ds_p->port_identity.port_number);
    ds_p->mean_link_delay = (int64_t)_SWAP64((uint64_t)ds_p->mean_link_delay);
    ds_p->delay_asymmetry = (int64_t)_SWAP64((uint64_t)ds_p->delay_asymmetry);
    ds_p->mean_link_delay_thresh = (int64_t)_SWAP64((uint64_t)ds_p->mean_link_delay_thresh);
    ds_p->scaled_neighbor_rate_ratio = (int32_t)_SWAP32((uint32_t)ds_p->scaled_neighbor_rate_ratio);
    ds_p->egress_latency = _SWAP32(ds_p->egress_latency);
    ds_p->ingress_latency = _SWAP32(ds_p->ingress_latency);
    for (size_t i = 0; i < 4; ++i)
      ds_p->pdelay_truncated_timestamps[i] = _SWAP64(ds_p->pdelay_truncated_timestamps[i]);
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxGetCmldsLinkPortStatisticsDs(ccID_t ccId,
                                            uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCmldsLinkPortStatisticsDsNonBlocking(ccId,
                                                     portIndex,
                                                     ds_p,
                                                     NULL,
                                                     sem,
                                                     &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  if (retVal == CC_PORT_OK && ds_p != NULL) {
    CCMxDecodeCounters32(ds_p, sizeof(*ds_p));
  }
  return retVal;
}

/**
 *
 */
int32_t CCMxSetCmldsAsymmetryMeasurementModeDs(ccID_t ccId,
                                                  uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetCmldsAsymmetryMeasurementModeDsNonBlocking(ccId,
                                                           portIndex,
                                                           ds_p,
                                                           NULL,
                                                           sem,
                                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
 *
 */
int32_t CCMxGetCmldsAsymmetryMeasurementModeDs(ccID_t ccId,
                                                  uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCmldsAsymmetryMeasurementModeDsNonBlocking(ccId,
                                                           portIndex,
                                                           ds_p,
                                                           NULL,
                                                           sem,
                                                           &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
static int32_t CCPtpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpStart_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCPtpSetXmitPriorityNonBlocking(
    ccID_t ccId,
    uint32_t port,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetXmitPriority_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero


  Put32(port, &reqBuf_p, &rpcMsgSize);

  Put8(xmitPriority, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_timeSyncServiceCode,
    CC_TimeSync_TargetID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCPtpGetXmitPriorityNonBlocking(
    ccID_t ccId,
    uint32_t port,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetXmitPriority_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->numArgs = 0; // so nothing in arg store...

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero


  Put32(port, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_timeSyncServiceCode,
    CC_TimeSync_TargetID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCInitCmlds_non_blocking(
    ccID_t ccId,
    const TSN_ptp_init_cmlds_ds_t *initDs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpInitCmlds_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(sizeof(TSN_ptp_init_cmlds_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(initDs_p->clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCCreatePtpInstanceNonBlocking(
    ccID_t ccId,
    TSN_ptp_instance_type_t instanceType,
    uint16_t numberPtpPorts,
    uint16_t linkPortNumber[],
    const TSN_ptp_init_instance_ds_t *initDs_p,
    uint32_t *instanceIndex_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpCreatePtpInstance_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if ((numberPtpPorts == 0) || (numberPtpPorts > TSN_PTP_MAX_NUM_PTP_PORTS))
    return RPC_PARAM_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = instanceIndex_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceType, &reqBuf_p, &rpcMsgSize);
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
  Put32(initDs_p->transport_type, &reqBuf_p, &rpcMsgSize);
  Put32(initDs_p->clock_number, &reqBuf_p, &rpcMsgSize);
  Put8(initDs_p->domain_number, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < sizeof(initDs_p->ptp_ipv4_src_address); i++) {
    Put8(initDs_p->ptp_ipv4_src_address[i], &reqBuf_p, &rpcMsgSize);
  }
  PutPad8(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCDeletePtpInstanceNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpDeletePtpInstance_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetNumberPtpInstancesNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetNumberPtpInstances_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPtpInstanceIndexesNonBlocking(
    ccID_t ccId,
    uint32_t *instanceIndexes_p,
    uint32_t *numberPtpInstances_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetPtpInstanceIndexes_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = instanceIndexes_p;
    dataStore_p->argStore_p[1] = numberPtpInstances_p;
    dataStore_p->numArgs = 2; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(TSN_PTP_MAX_NUM_PTP_INSTANCES*sizeof(uint32_t), &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetNumberLinkPortsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetNumberLinkPorts_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetDefaultDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    const TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetDefaultDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero.
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_default_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(ds_p->clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  Put64(ds_p->current_time.seconds, &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->current_time.nanoseconds, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(ds_p->clock_quality.clock_class, &reqBuf_p, &rpcMsgSize); //this is an enum is it actually put 8?
  Put32(ds_p->clock_quality.clock_accuracy, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->clock_quality.offset_scaled_log_variance, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(ds_p->instance_type, &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->time_source, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->priority1, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->priority2, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->domain_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->max_steps_removed, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->sdo_id, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->number_ports, &reqBuf_p, &rpcMsgSize);
  Put16(ds_p->current_utc_offset, &reqBuf_p, &rpcMsgSize);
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
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetDefaultDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetDefaultDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_default_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetCurrentDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_current_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetCurrentDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_current_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetParentDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_parent_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetParentDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_parent_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetTimePropertiesDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_time_properties_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetTimePropertiesDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_time_properties_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCSetPathTraceDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    const TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int i, j, rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetPathTraceDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_path_trace_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_PTP_MAX_PATH_TRACE_LEN; i++)
    for (j = 0; j < 8; j++)
      Put8(ds_p->path_trace[i][j], &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->enable, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPathTraceDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    TSN_ptp_path_trace_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetPathTraceDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_path_trace_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;
  uint64_t *nup_p;
  uint64_t *ndown_p;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);

  Put32(sizeof(TSN_ptp_port_ds_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 8; i++) {
    Put8(ds_p->port_identity.clock_identity[i], &reqBuf_p, &rpcMsgSize);
  }
  Put16(ds_p->port_identity.port_number, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(ds_p->port_state, &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->delay_mechanism, &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->neighbor_rate_ratio, &reqBuf_p, &rpcMsgSize);

  Put64(ds_p->mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put64(ds_p->delay_asymmetry, &reqBuf_p, &rpcMsgSize);
  Put64(ds_p->mean_link_delay_thresh, &reqBuf_p, &rpcMsgSize);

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
  Put8(ds_p->log_min_delay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->log_announce_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->log_sync_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->log_min_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_log_announce_interval, &reqBuf_p, &rpcMsgSize);

  Put8(ds_p->current_log_annouce_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_log_sync_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_log_sync_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);

  Put8(ds_p->mgt_log_gptp_cap_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);

  Put8(ds_p->current_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_one_step_tx_oper, &reqBuf_p, &rpcMsgSize);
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
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetTimestampCorrectionPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetTimestampCorrectionPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_timestamp_correction_port_ds_t), &reqBuf_p, &rpcMsgSize);

  Put64(ds_p->egress_latency, &reqBuf_p, &rpcMsgSize);
  Put64(ds_p->ingress_latency, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetTimestampCorrectionPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_timestamp_correction_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetTimestampCorrectionPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_timestamp_correction_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetDescriptionPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_description_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetDescriptionPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_description_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPortStatisticsDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetPortStatisticsDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_port_statistics_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetExternalPortConfigPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    const TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetExternalPortConfigPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_external_port_config_port_ds_t), &reqBuf_p, &rpcMsgSize);
  Put32(ds_p->desired_state, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCGetExternalPortConfigPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_external_port_config_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetExternalPortConfigPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_external_port_config_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCGetCommonServicesPortDsNonBlocking(
    ccID_t ccId,
    uint32_t instanceIndex,
    uint16_t portIndex,
    TSN_ptp_common_services_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetCommonServicesPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(instanceIndex, &reqBuf_p, &rpcMsgSize);
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_common_services_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCGetCmldsDefaultDsNonBlocking(
    ccID_t ccId,
    TSN_ptp_cmlds_default_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetCmldsDefaultDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  Put32(sizeof(TSN_ptp_cmlds_default_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCSetCmldsLinkPortDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetCmldsLinkPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int32_t i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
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
  Put64(ds_p->mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put64(ds_p->delay_asymmetry, &reqBuf_p, &rpcMsgSize);
  Put64(ds_p->mean_link_delay_thresh, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < 4; i++) {
    Put64(ds_p->pdelay_truncated_timestamps[i], &reqBuf_p, &rpcMsgSize);
  }
  Put8(ds_p->domain_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->version_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->minor_version_number, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->allowed_lost_responses, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->allowed_faults, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->log_min_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_log_pdelay_req_interval, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_compute_rate_ratio, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->initial_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->current_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->mgt_compute_mean_link_delay, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  Put32(ds_p->scaled_neighbor_rate_ratio, &reqBuf_p, &rpcMsgSize);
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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetCmldsLinkPortDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetCmldsLinkPortDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_link_port_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetCmldsLinkPortStatisticsDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetCmldsLinkPortStatisticsDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_link_port_statistics_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetCmldsAsymmetryMeasurementModeDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpSetCmldsAsymmetryMeasurementModeDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t), &reqBuf_p, &rpcMsgSize);
  Put8(ds_p->enabled, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetCmldsAsymmetryMeasurementModeDsNonBlocking(
    ccID_t ccId,
    uint16_t portIndex,
    TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_TimeSync_WhatDataArray[CC_PtpGetCmldsAsymmetryMeasurementModeDs_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = ds_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(portIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_timeSyncServiceCode,
                       CC_TimeSync_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

// End Static Functions *******************************************************
