/*
 * Copyright (c) 2022 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

// Includes *******************************************************************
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

#include "SES_psfp.h"
#include "SES_psfp_common.h"
#include "SES_debug.h"
#include "SES_switch.h"

#include "SES_ROUTE_library.h"

// Static Function Prototypes *************************************************
static int32_t SES_PSFP_GetStats_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_psfpStatsFilterSdu_t *destFilterSdu_p,
    SES_psfpStatsGate_t *destGate_p,
    SES_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetStreamFilterIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_ReturnStreamFilterIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_SetStreamFilterActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_RemoveStreamFilter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t filterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetStreamFilterStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    SES_streamFilterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetStreamGateIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_ReturnStreamGateIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_SetStreamGateActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_RemoveStreamGate_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t gateNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetStreamGateStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    SES_streamGateStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetStreamGateOperational_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetFlowMeterIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_ReturnFlowMeterIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_SetFlowMeterActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_RemoveFlowMeter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t meterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_GetFlowMeterStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    SES_flowMeterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_SetFlowMeterWaitTime_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t waitTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_DisableFlowMeter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_PSFP_EnableFlowMeter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
 * Set Rx Filter Valid in sl_tbl_ae_access_2_return
 */
int32_t SES_PSFP_GetStats(
    SES_mac_t mac,
    SES_psfpStatsFilterSdu_t* destFilterSdu_p,
    SES_psfpStatsGate_t* destGate_p,
    SES_psfpStatsFilterMatchMeter_t* destFilterMatchMeter_p)
{
  return SES_MX_PSFP_GetStats(DEFAULT_SES_DEVICE_ID,
                              mac,
                              destFilterSdu_p,
                              destGate_p,
                              destFilterMatchMeter_p);
}

int32_t SES_PSFP_GetStreamFilterIndex(
    uint8_t portMap)
{
  return SES_MX_PSFP_GetStreamFilterIndex(DEFAULT_SES_DEVICE_ID,
                                          portMap);
}

int32_t SES_PSFP_ReturnStreamFilterIndex(
    uint8_t idx,
    uint8_t portMap)
{
  return SES_MX_PSFP_ReturnStreamFilterIndex(DEFAULT_SES_DEVICE_ID,
                                             idx,
                                             portMap);
}

/**
 *
 */
int32_t SES_PSFP_SetStreamFilterActive(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p)
{
  return SES_MX_PSFP_SetStreamFilterActive(DEFAULT_SES_DEVICE_ID,
                                           mac,
                                           streamFilterInstanceTable_p);
}

int32_t SES_PSFP_RemoveStreamFilter(SES_mac_t mac, uint32_t filterNum)
{
  return SES_MX_PSFP_RemoveStreamFilter(DEFAULT_SES_DEVICE_ID, mac, filterNum);
}

/**
 * Get Stream Filter Status
 */
int32_t SES_PSFP_GetStreamFilterStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p,
    SES_streamFilterStatus_t* dest_p)
{
  return SES_MX_PSFP_GetStreamFilterStatus(DEFAULT_SES_DEVICE_ID,
                                           mac,
                                           streamFilterInstanceTable_p,
                                           dest_p);
}

int32_t SES_PSFP_GetStreamGateIndex(
    uint8_t portMap)
{
  return SES_MX_PSFP_GetStreamGateIndex(DEFAULT_SES_DEVICE_ID,
                                        portMap);
}

int32_t SES_PSFP_ReturnStreamGateIndex(
    uint8_t idx,
    uint8_t portMap)
{
  return SES_MX_PSFP_ReturnStreamGateIndex(DEFAULT_SES_DEVICE_ID,
                                           idx,
                                           portMap);
}

/**
 * To initially populate interval octet maximum (IOM) and interval octet left (IOL) fields
 */
int32_t SES_PSFP_SetStreamGateActive(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p)
{
  return SES_MX_PSFP_SetStreamGateActive(DEFAULT_SES_DEVICE_ID,
                                        mac,
                                        streamGateInstanceTable_p);
}

int32_t SES_PSFP_RemoveStreamGate(SES_mac_t mac, uint32_t gateNum)
{
  return SES_MX_PSFP_RemoveStreamGate(DEFAULT_SES_DEVICE_ID, mac, gateNum);
}

/**
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */
int32_t SES_PSFP_GetStreamGateStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p,
    SES_streamGateStatus_t* dest_p)
{
  return SES_MX_PSFP_GetStreamGateStatus(DEFAULT_SES_DEVICE_ID,
                                         mac,
                                         streamGateInstanceTable_p,
                                         dest_p);
}

/**
*
*/
int32_t SES_PSFP_GetStreamGateOperational(
    SES_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p)
{
  return SES_MX_PSFP_GetStreamGateOperational(DEFAULT_SES_DEVICE_ID,
                                              mac,
                                              gateNum,
                                              gateParam_p);
}

int32_t SES_PSFP_GetFlowMeterIndex(
    uint8_t portMap)
{
  return SES_MX_PSFP_GetFlowMeterIndex(DEFAULT_SES_DEVICE_ID,
                                       portMap);
}

int32_t SES_PSFP_ReturnFlowMeterIndex(
    uint8_t idx,
    uint8_t portMap)
{
  return SES_MX_PSFP_ReturnFlowMeterIndex(DEFAULT_SES_DEVICE_ID,
                                          idx,
                                          portMap);
}

/**
 *
 */
int32_t SES_PSFP_SetFlowMeterActive(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p)
{
  return SES_MX_PSFP_SetFlowMeterActive(DEFAULT_SES_DEVICE_ID,
                                        mac,
                                        flowMeterInstanceTable_p);
}

int32_t SES_PSFP_RemoveFlowMeter(SES_mac_t mac, uint32_t meterNum)
{
  return SES_MX_PSFP_RemoveFlowMeter(DEFAULT_SES_DEVICE_ID, mac, meterNum);
}

/**
 *
 */
int32_t SES_PSFP_GetFlowMeterStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p,
    SES_flowMeterStatus_t* dest_p)
{
  return SES_MX_PSFP_GetFlowMeterStatus(DEFAULT_SES_DEVICE_ID,
                                        mac,
                                        flowMeterInstanceTable_p,
                                        dest_p);
}

/**
 *
 */
int32_t SES_PSFP_SetFlowMeterWaitTime(SES_mac_t mac, uint32_t waitTime)
{
  return SES_MX_PSFP_SetFlowMeterWaitTime(DEFAULT_SES_DEVICE_ID,
                                          mac,
                                          waitTime);
}

/**
 *
 */
int32_t SES_PSFP_DisableFlowMeter(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p)
{
  return SES_MX_PSFP_DisableFlowMeter(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      flowMeterInstanceTable_p);
}

/**
 *
 */
int32_t SES_PSFP_EnableFlowMeter(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p)
{
  return SES_MX_PSFP_EnableFlowMeter(DEFAULT_SES_DEVICE_ID,
                                     mac,
                                     flowMeterInstanceTable_p);
}

/**
 * Set Rx Filter Valid in sl_tbl_ae_access_2_return
 */
int32_t SES_MX_PSFP_GetStats(
    sesID_t sesId,
    SES_mac_t mac,
    SES_psfpStatsFilterSdu_t *destFilterSdu_p,
    SES_psfpStatsGate_t *destGate_p,
    SES_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetStats_non_blocking(sesId,
                                      mac,
                                      destFilterSdu_p,
                                      destGate_p,
                                      destFilterMatchMeter_p,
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

int32_t SES_MX_PSFP_GetStreamFilterIndex(
    sesID_t sesId,
    uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetStreamFilterIndex_non_blocking(sesId,
                                                  portMap,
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

int32_t SES_MX_PSFP_ReturnStreamFilterIndex(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_ReturnStreamFilterIndex_non_blocking(sesId,
                                                     idx,
                                                     portMap,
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

int32_t SES_MX_PSFP_SetStreamFilterActive(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_SetStreamFilterActive_non_blocking(sesId,
                                                   mac,
                                                   streamFilterInstanceTable_p,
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

int32_t SES_MX_PSFP_RemoveStreamFilter(sesID_t sesId, SES_mac_t mac, uint32_t filterNum)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_RemoveStreamFilter_non_blocking(sesId,
                                                mac,
                                                filterNum,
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
 * Get Stream Filter Status
 */
int32_t SES_MX_PSFP_GetStreamFilterStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    SES_streamFilterStatus_t *dest_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetStreamFilterStatus_non_blocking(sesId,
                                                   mac,
                                                   streamFilterInstanceTable_p,
                                                   dest_p,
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

int32_t SES_MX_PSFP_GetStreamGateIndex(
    sesID_t sesId,
    uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetStreamGateIndex_non_blocking(sesId,
                                                portMap,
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

int32_t SES_MX_PSFP_ReturnStreamGateIndex(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_ReturnStreamGateIndex_non_blocking(sesId,
                                                    idx,
                                                    portMap,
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
 * To initially populate interval octet maximum (IOM) and interval octet left (IOL) fields
 */
int32_t SES_MX_PSFP_SetStreamGateActive(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_SetStreamGateActive_non_blocking(sesId,
                                                 mac,
                                                 streamGateInstanceTable_p,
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

int32_t SES_MX_PSFP_RemoveStreamGate(sesID_t sesId, SES_mac_t mac, uint32_t gateNum)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_RemoveStreamGate_non_blocking(sesId,
                                              mac,
                                              gateNum,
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
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */
int32_t SES_MX_PSFP_GetStreamGateStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    SES_streamGateStatus_t *dest_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetStreamGateStatus_non_blocking(sesId,
                                                 mac,
                                                 streamGateInstanceTable_p,
                                                 dest_p,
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
int32_t SES_MX_PSFP_GetStreamGateOperational(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetStreamGateOperational_non_blocking(sesId,
                                                      mac,
                                                      gateNum,
                                                      gateParam_p,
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
    retVal =  rv;
  }
  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_PSFP_GetFlowMeterIndex(
    sesID_t sesId,
    uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;
  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetFlowMeterIndex_non_blocking(sesId,
                                               portMap,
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
    retVal =  rv;
  }
  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_PSFP_ReturnFlowMeterIndex(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;
  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_ReturnFlowMeterIndex_non_blocking(sesId,
                                                  idx,
                                                  portMap,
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
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */
int32_t SES_MX_PSFP_SetFlowMeterActive(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_SetFlowMeterActive_non_blocking(sesId,
                                                mac,
                                                flowMeterInstanceTable_p,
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

int32_t SES_MX_PSFP_RemoveFlowMeter(sesID_t sesId, SES_mac_t mac, uint32_t meterNum)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_RemoveFlowMeter_non_blocking(sesId,
                                             mac,
                                             meterNum,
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
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */
int32_t SES_MX_PSFP_GetFlowMeterStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    SES_flowMeterStatus_t *dest_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_GetFlowMeterStatus_non_blocking(sesId,
                                                mac,
                                                flowMeterInstanceTable_p,
                                                dest_p,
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
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */

int32_t SES_MX_PSFP_SetFlowMeterWaitTime(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t waitTime)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_SetFlowMeterWaitTime_non_blocking(sesId,
                                                  mac,
                                                  waitTime,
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
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */
int32_t SES_MX_PSFP_DisableFlowMeter(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_DisableFlowMeter_non_blocking(sesId,
                                              mac,
                                              flowMeterInstanceTable_p,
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
 * Abstracts SES_DRV_RxPortGetStreamGateStatus()
 */
int32_t SES_MX_PSFP_EnableFlowMeter(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PSFP_EnableFlowMeter_non_blocking(sesId,
                                             mac,
                                             flowMeterInstanceTable_p,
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

// End Functions **************************************************************

// Static Functions ***********************************************************
/**
 *
 */
static int32_t SES_PSFP_GetStats_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_psfpStatsFilterSdu_t *destFilterSdu_p,
    SES_psfpStatsGate_t *destGate_p,
    SES_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetStats_TargetOP_1];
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
  dataStore_p->argStore_p[0] = destFilterSdu_p;
  dataStore_p->argStore_p[1] = destGate_p;
  dataStore_p->argStore_p[2] = destFilterMatchMeter_p;
  dataStore_p->numArgs = 3; // 3 pointers saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_psfpStatsFilterSdu_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(sizeof(SES_psfpStatsGate_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(sizeof(SES_psfpStatsFilterMatchMeter_t),
        &reqBuf_p,
        &rpcMsgSize);


  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t SES_PSFP_GetStreamFilterIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetStreamFilterIndex_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t SES_PSFP_ReturnStreamFilterIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_ReturnStreamFilterIndex_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_SetStreamFilterActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_SetStreamFilterActive_TargetOP_1];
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
  dataStore_p->numArgs = 0; //not expecting return data
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->stream_filter_instance_id,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->stream_handle_spec.stream_handle,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->priority_spec_type.priority_spec,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->max_sdu_size, &reqBuf_p, &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->stream_blocked_due_to_oversize_frame_enabled,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->stream_blocked_due_to_oversize_frame,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->stream_gate_ref, &reqBuf_p, &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->flow_meter_ref, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PSFP_RemoveStreamFilter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t filterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_RemoveStreamFilter_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(filterNum, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_GetStreamFilterStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    SES_streamFilterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetStreamFilterStatus_TargetOP_1];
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
  dataStore_p->argStore_p[0] = dest_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->stream_filter_instance_id,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->stream_handle_spec.stream_handle,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->priority_spec_type.priority_spec,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamFilterInstanceTable_p->max_sdu_size, &reqBuf_p, &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->stream_blocked_due_to_oversize_frame_enabled,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->stream_blocked_due_to_oversize_frame,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->stream_gate_ref, &reqBuf_p, &rpcMsgSize);
  Put8(streamFilterInstanceTable_p->flow_meter_ref, &reqBuf_p, &rpcMsgSize);

  /* SES_streamFilterStatus_t */
  Put32(sizeof(SES_streamFilterStatus_t), &reqBuf_p, &rpcMsgSize);
  Put8(dest_p->valid, &reqBuf_p, &rpcMsgSize);
  Put8(dest_p->blocked, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t SES_PSFP_GetStreamGateIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetStreamGateIndex_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t SES_PSFP_ReturnStreamGateIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_ReturnStreamGateIndex_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_SetStreamGateActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_SetStreamGateActive_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->numArgs = 0; //not expecting return data
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->stream_gate_instance_id, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_enable, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->config_change, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_invalid_rx_enable,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_invalid_rx,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_octets_exceeded_enable,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_octets_exceeded,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->admin_gate_states, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->admin_ipv, &reqBuf_p, &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_control_list_length, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_STATES; i++) {
    Put32(streamGateInstanceTable_p->admin_control_list[i].time_interval_value,
          &reqBuf_p,
          &rpcMsgSize);
    Put32(streamGateInstanceTable_p->admin_control_list[i].interval_octet_max,
          &reqBuf_p,
          &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].gate_state_value,
          &reqBuf_p,
          &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].ipv_spec,
         &reqBuf_p,
         &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].octet_interval_enable,
          &reqBuf_p,
          &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].pad,
          &reqBuf_p,
          &rpcMsgSize);
  }
  Put32(streamGateInstanceTable_p->admin_cycle_time.numerator,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_cycle_time.denominator,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_cycle_time.nanoseconds,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_cycle_time_extension,
        &reqBuf_p,
        &rpcMsgSize);
  Put64(streamGateInstanceTable_p->admin_base_time.seconds,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_base_time.nanoseconds,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_base_time.pad, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PSFP_RemoveStreamGate_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t gateNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_RemoveStreamGate_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(gateNum, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_GetStreamGateStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    SES_streamGateStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetStreamGateStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = dest_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->stream_gate_instance_id, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_enable, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->config_change, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_invalid_rx_enable,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_invalid_rx,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_octets_exceeded_enable,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->gate_closed_due_to_octets_exceeded,
       &reqBuf_p,
       &rpcMsgSize);
  Put8(streamGateInstanceTable_p->admin_gate_states, &reqBuf_p, &rpcMsgSize);
  Put8(streamGateInstanceTable_p->admin_ipv, &reqBuf_p, &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_control_list_length, &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_STATES; i++) {
    Put32(streamGateInstanceTable_p->admin_control_list[i].time_interval_value,
          &reqBuf_p,
          &rpcMsgSize);
    Put32(streamGateInstanceTable_p->admin_control_list[i].interval_octet_max,
          &reqBuf_p,
          &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].gate_state_value,
         &reqBuf_p,
         &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].ipv_spec,
         &reqBuf_p,
         &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].octet_interval_enable,
          &reqBuf_p,
          &rpcMsgSize);
    Put8(streamGateInstanceTable_p->admin_control_list[i].pad,
          &reqBuf_p,
          &rpcMsgSize);
  }
  Put32(streamGateInstanceTable_p->admin_cycle_time.numerator,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_cycle_time.denominator,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_cycle_time.nanoseconds,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_cycle_time_extension,
        &reqBuf_p,
        &rpcMsgSize);
  Put64(streamGateInstanceTable_p->admin_base_time.seconds,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_base_time.nanoseconds,
        &reqBuf_p,
        &rpcMsgSize);
  Put32(streamGateInstanceTable_p->admin_base_time.pad, 
        &reqBuf_p, 
        &rpcMsgSize);

  /* SES_streamGateStatus_t */
  Put32(sizeof(SES_streamGateStatus_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_GetStreamGateOperational_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetStreamGateOperational_TargetOP_1];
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
  dataStore_p->argStore_p[0] = gateParam_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(gateNum, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_stream_gate_oper_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_stream_gate_oper_parameters_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_GetFlowMeterIndex_non_blocking(
    sesID_t sesId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetFlowMeterIndex_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_ReturnFlowMeterIndex_non_blocking(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_ReturnFlowMeterIndex_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

    return rv;
}

/**
 *
 */
static int32_t SES_PSFP_SetFlowMeterActive_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_SetFlowMeterActive_TargetOP_1];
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
  dataStore_p->numArgs = 0; //not expecting return data
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(flowMeterInstanceTable_p->flow_meter_instance_id, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->committed_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->comitted_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->commit_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->coupling_flag, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->color_mode, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->service_frame_color, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->drop_on_yellow, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red_enable, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_PSFP_RemoveFlowMeter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t meterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_RemoveFlowMeter_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(meterNum, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_GetFlowMeterStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    SES_flowMeterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_GetFlowMeterStatus_TargetOP_1];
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
  dataStore_p->argStore_p[0] = dest_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(flowMeterInstanceTable_p->flow_meter_instance_id, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->committed_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->comitted_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->commit_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->coupling_flag, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->color_mode, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->service_frame_color, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->drop_on_yellow, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red_enable, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  /* SES_flowMeterStatus_t */
  Put32(sizeof(SES_flowMeterStatus_t), &reqBuf_p, &rpcMsgSize);
  Put32(dest_p->enabled, &reqBuf_p, &rpcMsgSize);         /**< Meter enabled status */
  Put32(dest_p->bucketCommitted, &reqBuf_p, &rpcMsgSize); /**< Commit bucket token count */
  Put32(dest_p->bucketExtended, &reqBuf_p, &rpcMsgSize);  /**< Excess bucket token count */

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_SetFlowMeterWaitTime_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t waitTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_SetFlowMeterWaitTime_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(waitTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_PSFP_DisableFlowMeter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_DisableFlowMeter_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(flowMeterInstanceTable_p->flow_meter_instance_id, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->committed_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->comitted_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->commit_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->coupling_flag, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->color_mode, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->drop_on_yellow, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red_enable, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->service_frame_color, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}


/**
 *
 */
static int32_t SES_PSFP_EnableFlowMeter_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Psfp_WhatDataArray[SES_PSFP_EnableFlowMeter_TargetOP_1];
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
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t )SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t */
  Put32(sizeof(TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(flowMeterInstanceTable_p->flow_meter_instance_id, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->committed_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->comitted_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_information_rate, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_burst_size, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->commit_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->excess_bucket_tokens, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->coupling_flag, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->color_mode, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->drop_on_yellow, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red_enable, &reqBuf_p, &rpcMsgSize);
  Put8(flowMeterInstanceTable_p->mark_all_frames_red, &reqBuf_p, &rpcMsgSize);
  Put16(flowMeterInstanceTable_p->service_frame_color, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_psfpServiceCode,
                       SES_Psfp_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

// End Static Functions ***********************************************************
