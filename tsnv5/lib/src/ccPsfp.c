/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h/ccSwitch.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h/ccPsfp.h"
#include "../h_stock/ccPsfpCommon.h"
#include "../h_stock/ccDebug.h"


#include "../h_stock/ccRouteLibrary.h"

// Static Function Prototypes *************************************************
static int32_t CCPSFPGetStatsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_psfpStatsFilterSdu_t *destFilterSdu_p,
    CC_psfpStatsGate_t *destGate_p,
    CC_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetStreamFilterIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPReturnStreamFilterIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPSetStreamFilterActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPRemoveStreamFilterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t filterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetStreamFilterStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    CC_streamFilterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetStreamGateIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPReturnStreamGateIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPSetStreamGateActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPRemoveStreamGateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t gateNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetStreamGateStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    CC_streamGateStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetStreamGateOperationalNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetFlowMeterIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPReturnFlowMeterIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPSetFlowMeterActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPRemoveFlowMeterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t meterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPGetFlowMeterStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    CC_flowMeterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPSetFlowMeterWaitTimeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t waitTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPDisableFlowMeterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCPSFPEnableFlowMeterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
 * Set Rx Filter Valid in sl_tbl_ae_access_2_return
 */
int32_t CCPSFPGetStats(
    CC_mac_t mac,
    CC_psfpStatsFilterSdu_t* destFilterSdu_p,
    CC_psfpStatsGate_t* destGate_p,
    CC_psfpStatsFilterMatchMeter_t* destFilterMatchMeter_p)
{
  return CCMxPSFPGetStats(DEFAULT_CC_DEVICE_ID,
                              mac,
                              destFilterSdu_p,
                              destGate_p,
                              destFilterMatchMeter_p);
}

int32_t CCPSFPGetStreamFilterIndex(
    uint8_t portMap)
{
  return CCMxPSFPGetStreamFilterIndex(DEFAULT_CC_DEVICE_ID,
                                          portMap);
}

int32_t CCPSFPReturnStreamFilterIndex(
    uint8_t idx,
    uint8_t portMap)
{
  return CCMxPSFPReturnStreamFilterIndex(DEFAULT_CC_DEVICE_ID,
                                             idx,
                                             portMap);
}

/**
 *
 */
int32_t CCPSFPSetStreamFilterActive(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p)
{
  return CCMxPSFPSetStreamFilterActive(DEFAULT_CC_DEVICE_ID,
                                           mac,
                                           streamFilterInstanceTable_p);
}

int32_t CCPSFPRemoveStreamFilter(CC_mac_t mac, uint32_t filterNum)
{
  return CCMxPSFPRemoveStreamFilter(DEFAULT_CC_DEVICE_ID, mac, filterNum);
}

/**
 * Get Stream Filter Status
 */
int32_t CCPSFPGetStreamFilterStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p,
    CC_streamFilterStatus_t* dest_p)
{
  return CCMxPSFPGetStreamFilterStatus(DEFAULT_CC_DEVICE_ID,
                                           mac,
                                           streamFilterInstanceTable_p,
                                           dest_p);
}

int32_t CCPSFPGetStreamGateIndex(
    uint8_t portMap)
{
  return CCMxPSFPGetStreamGateIndex(DEFAULT_CC_DEVICE_ID,
                                        portMap);
}

int32_t CCPSFPReturnStreamGateIndex(
    uint8_t idx,
    uint8_t portMap)
{
  return CCMxPSFPReturnStreamGateIndex(DEFAULT_CC_DEVICE_ID,
                                           idx,
                                           portMap);
}

/**
 * To initially populate interval octet maximum (IOM) and interval octet left (IOL) fields
 */
int32_t CCPSFPSetStreamGateActive(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p)
{
  return CCMxPSFPSetStreamGateActive(DEFAULT_CC_DEVICE_ID,
                                        mac,
                                        streamGateInstanceTable_p);
}

int32_t CCPSFPRemoveStreamGate(CC_mac_t mac, uint32_t gateNum)
{
  return CCMxPSFPRemoveStreamGate(DEFAULT_CC_DEVICE_ID, mac, gateNum);
}

/**
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */
int32_t CCPSFPGetStreamGateStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p,
    CC_streamGateStatus_t* dest_p)
{
  return CCMxPSFPGetStreamGateStatus(DEFAULT_CC_DEVICE_ID,
                                         mac,
                                         streamGateInstanceTable_p,
                                         dest_p);
}

/**
*
*/
int32_t CCPSFPGetStreamGateOperational(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p)
{
  return CCMxPSFPGetStreamGateOperational(DEFAULT_CC_DEVICE_ID,
                                              portNumber,
                                              gateNum,
                                              gateParam_p);
}

int32_t CCPSFPGetFlowMeterIndex(
    uint8_t portMap)
{
  return CCMxPSFPGetFlowMeterIndex(DEFAULT_CC_DEVICE_ID,
                                       portMap);
}

int32_t CCPSFPReturnFlowMeterIndex(
    uint8_t idx,
    uint8_t portMap)
{
  return CCMxPSFPReturnFlowMeterIndex(DEFAULT_CC_DEVICE_ID,
                                          idx,
                                          portMap);
}

/**
 *
 */
int32_t CCPSFPSetFlowMeterActive(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p)
{
  return CCMxPSFPSetFlowMeterActive(DEFAULT_CC_DEVICE_ID,
                                        mac,
                                        flowMeterInstanceTable_p);
}

int32_t CCPSFPRemoveFlowMeter(CC_mac_t mac, uint32_t meterNum)
{
  return CCMxPSFPRemoveFlowMeter(DEFAULT_CC_DEVICE_ID, mac, meterNum);
}

/**
 *
 */
int32_t CCPSFPGetFlowMeterStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p,
    CC_flowMeterStatus_t* dest_p)
{
  return CCMxPSFPGetFlowMeterStatus(DEFAULT_CC_DEVICE_ID,
                                        mac,
                                        flowMeterInstanceTable_p,
                                        dest_p);
}

/**
 *
 */
int32_t CCPSFPSetFlowMeterWaitTime(CC_mac_t mac, uint32_t waitTime)
{
  return CCMxPSFPSetFlowMeterWaitTime(DEFAULT_CC_DEVICE_ID,
                                          mac,
                                          waitTime);
}

/**
 *
 */
int32_t CCPSFPDisableFlowMeter(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p)
{
  return CCMxPSFPDisableFlowMeter(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      flowMeterInstanceTable_p);
}

/**
 *
 */
int32_t CCPSFPEnableFlowMeter(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p)
{
  return CCMxPSFPEnableFlowMeter(DEFAULT_CC_DEVICE_ID,
                                     mac,
                                     flowMeterInstanceTable_p);
}

/**
 * Set Rx Filter Valid in sl_tbl_ae_access_2_return
 */
int32_t CCMxPSFPGetStats(
    ccID_t ccId,
    CC_mac_t mac,
    CC_psfpStatsFilterSdu_t *destFilterSdu_p,
    CC_psfpStatsGate_t *destGate_p,
    CC_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetStatsNonBlocking(ccId,
                                      mac,
                                      destFilterSdu_p,
                                      destGate_p,
                                      destFilterMatchMeter_p,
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

int32_t CCMxPSFPGetStreamFilterIndex(
    ccID_t ccId,
    uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetStreamFilterIndexNonBlocking(ccId,
                                                  portMap,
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

int32_t CCMxPSFPReturnStreamFilterIndex(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPReturnStreamFilterIndexNonBlocking(ccId,
                                                     idx,
                                                     portMap,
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

int32_t CCMxPSFPSetStreamFilterActive(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPSetStreamFilterActiveNonBlocking(ccId,
                                                   mac,
                                                   streamFilterInstanceTable_p,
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

int32_t CCMxPSFPRemoveStreamFilter(ccID_t ccId, CC_mac_t mac, uint32_t filterNum)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPRemoveStreamFilterNonBlocking(ccId,
                                                mac,
                                                filterNum,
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
 * Get Stream Filter Status
 */
int32_t CCMxPSFPGetStreamFilterStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    CC_streamFilterStatus_t *dest_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetStreamFilterStatusNonBlocking(ccId,
                                                   mac,
                                                   streamFilterInstanceTable_p,
                                                   dest_p,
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

int32_t CCMxPSFPGetStreamGateIndex(
    ccID_t ccId,
    uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetStreamGateIndexNonBlocking(ccId,
                                                portMap,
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

int32_t CCMxPSFPReturnStreamGateIndex(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPReturnStreamGateIndexNonBlocking(ccId,
                                                    idx,
                                                    portMap,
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
 * To initially populate interval octet maximum (IOM) and interval octet left (IOL) fields
 */
int32_t CCMxPSFPSetStreamGateActive(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPSetStreamGateActiveNonBlocking(ccId,
                                                 mac,
                                                 streamGateInstanceTable_p,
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

int32_t CCMxPSFPRemoveStreamGate(ccID_t ccId, CC_mac_t mac, uint32_t gateNum)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPRemoveStreamGateNonBlocking(ccId,
                                              mac,
                                              gateNum,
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
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */
int32_t CCMxPSFPGetStreamGateStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    CC_streamGateStatus_t *dest_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetStreamGateStatusNonBlocking(ccId,
                                                 mac,
                                                 streamGateInstanceTable_p,
                                                 dest_p,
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
int32_t CCMxPSFPGetStreamGateOperational(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetStreamGateOperationalNonBlocking(ccId,
                                                      portNumber,
                                                      gateNum,
                                                      gateParam_p,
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
    retVal =  rv;
  }
  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxPSFPGetFlowMeterIndex(
    ccID_t ccId,
    uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;
  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetFlowMeterIndexNonBlocking(ccId,
                                               portMap,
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
    retVal =  rv;
  }
  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxPSFPReturnFlowMeterIndex(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;
  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPReturnFlowMeterIndexNonBlocking(ccId,
                                                  idx,
                                                  portMap,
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
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */
int32_t CCMxPSFPSetFlowMeterActive(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPSetFlowMeterActiveNonBlocking(ccId,
                                                mac,
                                                flowMeterInstanceTable_p,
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

int32_t CCMxPSFPRemoveFlowMeter(ccID_t ccId, CC_mac_t mac, uint32_t meterNum)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPRemoveFlowMeterNonBlocking(ccId,
                                             mac,
                                             meterNum,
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
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */
int32_t CCMxPSFPGetFlowMeterStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    CC_flowMeterStatus_t *dest_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPGetFlowMeterStatusNonBlocking(ccId,
                                                mac,
                                                flowMeterInstanceTable_p,
                                                dest_p,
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
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */

int32_t CCMxPSFPSetFlowMeterWaitTime(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t waitTime)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPSetFlowMeterWaitTimeNonBlocking(ccId,
                                                  mac,
                                                  waitTime,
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
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */
int32_t CCMxPSFPDisableFlowMeter(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPDisableFlowMeterNonBlocking(ccId,
                                              mac,
                                              flowMeterInstanceTable_p,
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
 * Abstracts CCDRVRxPortGetStreamGateStatus()
 */
int32_t CCMxPSFPEnableFlowMeter(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPSFPEnableFlowMeterNonBlocking(ccId,
                                             mac,
                                             flowMeterInstanceTable_p,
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

// End Functions **************************************************************

// Static Functions ***********************************************************
/**
 *
 */
static int32_t CCPSFPGetStatsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_psfpStatsFilterSdu_t *destFilterSdu_p,
    CC_psfpStatsGate_t *destGate_p,
    CC_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetStatsTargetOP_1];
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
    dataStore_p->argStore_p[0] = destFilterSdu_p;
    dataStore_p->argStore_p[1] = destGate_p;
    dataStore_p->argStore_p[2] = destFilterMatchMeter_p;
    dataStore_p->numArgs = 3; // 3 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_psfpStatsFilterSdu_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(sizeof(CC_psfpStatsGate_t),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(sizeof(CC_psfpStatsFilterMatchMeter_t),
        &reqBuf_p,
        &rpcMsgSize);


  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t CCPSFPGetStreamFilterIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetStreamFilterIndexTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t CCPSFPReturnStreamFilterIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPReturnStreamFilterIndexTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPSetStreamFilterActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPSetStreamFilterActiveTargetOP_1];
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
    dataStore_p->numArgs = 0; //not expecting return data

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPSFPRemoveStreamFilterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t filterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPRemoveStreamFilterTargetOP_1];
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(filterNum, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPGetStreamFilterStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    CC_streamFilterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetStreamFilterStatusTargetOP_1];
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
    dataStore_p->argStore_p[0] = dest_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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

  /* CC_streamFilterStatus_t */
  Put32(sizeof(CC_streamFilterStatus_t), &reqBuf_p, &rpcMsgSize);
  Put8(dest_p->valid, &reqBuf_p, &rpcMsgSize);
  Put8(dest_p->blocked, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t CCPSFPGetStreamGateIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetStreamGateIndexTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
/**
*
*/
static int32_t CCPSFPReturnStreamGateIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPReturnStreamGateIndexTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPSetStreamGateActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPSetStreamGateActiveTargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->numArgs = 0; //not expecting return data

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPSFPRemoveStreamGateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t gateNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPRemoveStreamGateTargetOP_1];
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(gateNum, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPGetStreamGateStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    CC_streamGateStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetStreamGateStatusTargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = dest_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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

  /* CC_streamGateStatus_t */
  Put32(sizeof(CC_streamGateStatus_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPGetStreamGateOperationalNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetStreamGateOperationalTargetOP_1];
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
    dataStore_p->argStore_p[0] = gateParam_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(gateNum, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_stream_gate_oper_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_stream_gate_oper_parameters_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPGetFlowMeterIndexNonBlocking(
    ccID_t ccId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetFlowMeterIndexTargetOP_1];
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPReturnFlowMeterIndexNonBlocking(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPReturnFlowMeterIndexTargetOP_1];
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(idx, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

    return rv;
}

/**
 *
 */
static int32_t CCPSFPSetFlowMeterActiveNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPSetFlowMeterActiveTargetOP_1];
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
    dataStore_p->numArgs = 0; //not expecting return data

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCPSFPRemoveFlowMeterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t meterNum,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPRemoveFlowMeterTargetOP_1];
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(meterNum, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPGetFlowMeterStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    CC_flowMeterStatus_t *dest_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPGetFlowMeterStatusTargetOP_1];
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
    dataStore_p->argStore_p[0] = dest_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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

  /* CC_flowMeterStatus_t */
  Put32(sizeof(CC_flowMeterStatus_t), &reqBuf_p, &rpcMsgSize);
  Put32(dest_p->enabled, &reqBuf_p, &rpcMsgSize);         /**< Meter enabled status */
  Put32(dest_p->bucketCommitted, &reqBuf_p, &rpcMsgSize); /**< Commit bucket token count */
  Put32(dest_p->bucketExtended, &reqBuf_p, &rpcMsgSize);  /**< Excess bucket token count */

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPSetFlowMeterWaitTimeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t waitTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPSetFlowMeterWaitTimeTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(waitTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCPSFPDisableFlowMeterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPDisableFlowMeterTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}


/**
 *
 */
static int32_t CCPSFPEnableFlowMeterNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPsfpWhatDataArray[CCPSFPEnableFlowMeterTargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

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
  rv = CCRpcSendRequest(ccId,
                       CC_PSFP_SERVICE_CODE,
                       CC_PSFP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

// End Static Functions ***********************************************************
