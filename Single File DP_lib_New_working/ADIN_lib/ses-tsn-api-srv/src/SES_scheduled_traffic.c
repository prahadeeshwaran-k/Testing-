/*
 * Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <endian.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_scheduled_traffic.h"
#include "SES_scheduled_traffic_common.h"
#include "SES_debug.h"

// Static Function Prototypes *************************************************
static int32_t SES_QbvGetGateParameters_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t SES_QbvSetTrafficClassMap_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t SES_QbvSetQueueMaxSduTable_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t SES_QbvSetGateParameters_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t SES_QbvGetTrafficClassMap_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t SES_QbvGetQueueMaxSduTable_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_QbvGetStats_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    SES_qbvStats_t *qbvStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_QbvGetGateOperational_non_blocking(
  sesID_t sesId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p);
static int32_t SES_QbvClearStats_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_QbvGetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p)
{
  return SES_MX_QbvGetGateParameters(DEFAULT_SES_DEVICE_ID,
                                     portNumber,
                                     gateParam_p);
}

int32_t SES_QbvSetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p)
{
  return SES_MX_QbvSetTrafficClassMap(DEFAULT_SES_DEVICE_ID,
                                      portNumber,
                                      trafficClassMap_p);
}

int32_t SES_QbvSetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p)
{
  return SES_MX_QbvSetQueueMaxSduTable(DEFAULT_SES_DEVICE_ID,
                                       portNumber,
                                       queueMaxSduTable_p);
}

int32_t SES_QbvSetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p)
{
  return SES_MX_QbvSetGateParameters(DEFAULT_SES_DEVICE_ID,
                                     portNumber,
                                     gateParam_p);
}

int32_t SES_QbvGetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p)
{
  return SES_MX_QbvGetTrafficClassMap(DEFAULT_SES_DEVICE_ID,
                                      portNumber,
                                      trafficClassMap_p);
}

int32_t SES_QbvGetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p)
{
  return SES_MX_QbvGetQueueMaxSduTable(DEFAULT_SES_DEVICE_ID,
                                       portNumber,
                                       queueMaxSduTable_p);
}

int32_t SES_QbvGetStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    SES_qbvStats_t* qbvStats_p)
{
  return SES_MX_QbvGetStats(DEFAULT_SES_DEVICE_ID,
                            portNumber,
                            qbvStats_p);
}

int32_t SES_QbvGetGateOperational(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_oper_parameters_t *gateParam_p)
{
  return SES_MX_QbvGetGateOperational(DEFAULT_SES_DEVICE_ID,
    portNumber,
    gateParam_p);
}

int32_t SES_QbvClearStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber)
{
  return SES_MX_QbvClearStats(DEFAULT_SES_DEVICE_ID,
    portNumber);
}

int32_t SES_MX_QbvGetGateParameters(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvGetGateParameters_non_blocking(sesId,
                                             portNumber,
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
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && gateParam_p != NULL) {
    for (int i = 0; i < TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES; i++) {
      gateParam_p->admin_control_list[i].operation_name =
          (TSN_ieee802_dot1q_sched_operation_name_t)le32toh(
              (uint32_t)gateParam_p->admin_control_list[i].operation_name);
      gateParam_p->admin_control_list[i].time_interval_value =
          le32toh(gateParam_p->admin_control_list[i].time_interval_value);
      gateParam_p->admin_control_list[i].pad =
          le16toh(gateParam_p->admin_control_list[i].pad);
    }
    gateParam_p->admin_cycle_time.numerator =
        le32toh(gateParam_p->admin_cycle_time.numerator);
    gateParam_p->admin_cycle_time.denominator =
        le32toh(gateParam_p->admin_cycle_time.denominator);
    gateParam_p->admin_cycle_time.nanoseconds =
        le32toh(gateParam_p->admin_cycle_time.nanoseconds);
    gateParam_p->admin_cycle_time_extension =
        le32toh(gateParam_p->admin_cycle_time_extension);
    gateParam_p->admin_base_time.seconds =
        le64toh(gateParam_p->admin_base_time.seconds);
    gateParam_p->admin_base_time.nanoseconds =
        le32toh(gateParam_p->admin_base_time.nanoseconds);
    gateParam_p->admin_base_time.pad =
        le32toh(gateParam_p->admin_base_time.pad);
  }

  return retVal;
}

int32_t SES_MX_QbvSetTrafficClassMap(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvSetTrafficClassMap_non_blocking(sesId,
                                              portNumber,
                                              trafficClassMap_p,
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

int32_t SES_MX_QbvSetQueueMaxSduTable(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvSetQueueMaxSduTable_non_blocking(sesId,
                                               portNumber,
                                               queueMaxSduTable_p,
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

int32_t SES_MX_QbvSetGateParameters(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvSetGateParameters_non_blocking(sesId,
                                             portNumber,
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
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_QbvGetTrafficClassMap(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvGetTrafficClassMap_non_blocking(sesId,
                                              portNumber,
                                              trafficClassMap_p,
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

int32_t SES_MX_QbvGetQueueMaxSduTable(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvGetQueueMaxSduTable_non_blocking(sesId,
                                               portNumber,
                                               queueMaxSduTable_p,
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

  if (retVal == SES_PORT_OK && queueMaxSduTable_p != NULL) {
    for (int i = 0; i < TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES; i++) {
      queueMaxSduTable_p->queue_max_sdu[i] =
          le32toh(queueMaxSduTable_p->queue_max_sdu[i]);
    }
  }

  return retVal;
}

int32_t SES_MX_QbvGetStats(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    SES_qbvStats_t *qbvStats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvGetStats_non_blocking(sesId,
                                    portNumber,
                                    qbvStats_p,
                                    NULL,
                                    sem,
                                    &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem,
                                SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  }
  else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && qbvStats_p != NULL) {
    qbvStats_p->configChangeError = le32toh(qbvStats_p->configChangeError);
    for (int i = 0; i < TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES; i++) {
      qbvStats_p->transmissionOverrun[i] =
          le32toh(qbvStats_p->transmissionOverrun[i]);
    }
  }

  return retVal;
}

int32_t SES_MX_QbvGetGateOperational(
  sesID_t sesId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvGetGateOperational_non_blocking(sesId,
                                              portNumber,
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
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  if (retVal == SES_PORT_OK && gateParam_p != NULL) {
    for (int i = 0; i < TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES; i++) {
      gateParam_p->oper_control_list[i].operation_name =
          (TSN_ieee802_dot1q_sched_operation_name_t)le32toh(
              (uint32_t)gateParam_p->oper_control_list[i].operation_name);
      gateParam_p->oper_control_list[i].time_interval_value =
          le32toh(gateParam_p->oper_control_list[i].time_interval_value);
      gateParam_p->oper_control_list[i].pad =
          le16toh(gateParam_p->oper_control_list[i].pad);
    }
    gateParam_p->oper_cycle_time.numerator =
        le32toh(gateParam_p->oper_cycle_time.numerator);
    gateParam_p->oper_cycle_time.denominator =
        le32toh(gateParam_p->oper_cycle_time.denominator);
    gateParam_p->oper_cycle_time.nanoseconds =
        le32toh(gateParam_p->oper_cycle_time.nanoseconds);
    gateParam_p->oper_cycle_time_extension =
        le32toh(gateParam_p->oper_cycle_time_extension);
    gateParam_p->oper_base_time.seconds =
        le64toh(gateParam_p->oper_base_time.seconds);
    gateParam_p->oper_base_time.nanoseconds =
        le32toh(gateParam_p->oper_base_time.nanoseconds);
    gateParam_p->oper_base_time.pad =
        le32toh(gateParam_p->oper_base_time.pad);
    gateParam_p->config_change_time.seconds =
        le64toh(gateParam_p->config_change_time.seconds);
    gateParam_p->config_change_time.nanoseconds =
        le32toh(gateParam_p->config_change_time.nanoseconds);
    gateParam_p->config_change_time.pad =
        le32toh(gateParam_p->config_change_time.pad);
    gateParam_p->current_time.seconds =
        le64toh(gateParam_p->current_time.seconds);
    gateParam_p->current_time.nanoseconds =
        le32toh(gateParam_p->current_time.nanoseconds);
    gateParam_p->current_time.pad =
        le32toh(gateParam_p->current_time.pad);
  }

  return retVal;
}

int32_t SES_MX_QbvClearStats(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_QbvClearStats_non_blocking(sesId,
                                      portNumber,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem,
                                SES_PORT_BLOCK_TIMEOUT);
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

static int32_t SES_QbvGetGateParameters_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvGetGateParameters_TargetOP_1];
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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);
  /* TSN_ieee802_dot1q_sched_gate_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}


static int32_t SES_QbvSetTrafficClassMap_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvSetTrafficClassMap_TargetOP_1];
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

  // no pointer args:
  dataStore_p->numArgs = 0; // no pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_bridge_traffic_class_map_t is an array of uint8_t so OK */
  PutBv(trafficClassMap_p,
        sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_QbvSetQueueMaxSduTable_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvSetQueueMaxSduTable_TargetOP_1];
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

  // no pointer args:
  dataStore_p->numArgs = 0; // no pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_sched_queue_max_sdu_table_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES; i++) {
    Put32(queueMaxSduTable_p->queue_max_sdu[i], &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_QbvSetGateParameters_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvSetGateParameters_TargetOP_1];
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

  // no pointer args:
  dataStore_p->numArgs = 0; // no pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_sched_gate_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->gate_enabled, &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->config_change, &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->guard_band_gate_event, &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->guard_band_hold_event, &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->admin_gate_states, &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->pad[0], &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->pad[1], &reqBuf_p, &rpcMsgSize);
  Put8(gateParam_p->pad[2], &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES; i++) {
    Put32((uint32_t)gateParam_p->admin_control_list[i].operation_name, &reqBuf_p, &rpcMsgSize);
    Put32(gateParam_p->admin_control_list[i].time_interval_value, &reqBuf_p, &rpcMsgSize);
    Put8(gateParam_p->admin_control_list[i].gate_state_value, &reqBuf_p, &rpcMsgSize);
    Put8(gateParam_p->admin_control_list[i].tcu_state_value, &reqBuf_p, &rpcMsgSize);
    Put16(gateParam_p->admin_control_list[i].pad, &reqBuf_p, &rpcMsgSize);
  }
  Put32(gateParam_p->admin_cycle_time.numerator, &reqBuf_p, &rpcMsgSize);
  Put32(gateParam_p->admin_cycle_time.denominator, &reqBuf_p, &rpcMsgSize);
  Put32(gateParam_p->admin_cycle_time.nanoseconds, &reqBuf_p, &rpcMsgSize);  // used internally
  Put32(gateParam_p->admin_cycle_time_extension, &reqBuf_p, &rpcMsgSize);
  Put64(gateParam_p->admin_base_time.seconds, &reqBuf_p, &rpcMsgSize);
  Put32(gateParam_p->admin_base_time.nanoseconds, &reqBuf_p, &rpcMsgSize);
  Put32(gateParam_p->admin_base_time.pad, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_QbvGetTrafficClassMap_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvGetTrafficClassMap_TargetOP_1];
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
  dataStore_p->argStore_p[0] = trafficClassMap_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_bridge_traffic_class_map_t is an array of uint8_t so OK */
  PutBv(trafficClassMap_p,sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_QbvGetQueueMaxSduTable_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvGetQueueMaxSduTable_TargetOP_1];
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
  dataStore_p->argStore_p[0] = queueMaxSduTable_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_sched_queue_max_sdu_table_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_QbvGetStats_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    SES_qbvStats_t *qbvStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t *whatDataEntry_p =
      &SES_Scheduled_traffic_WhatDataArray[SES_QbvGetStats_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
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
  dataStore_p->argStore_p[0] = qbvStats_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_qbvStats_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_QbvGetGateOperational_non_blocking(
  sesID_t sesId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Scheduled_traffic_WhatDataArray[SES_QbvGetGateOperational_TargetOP_1];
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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);
  /* TSN_ieee802_dot1q_sched_gate_oper_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_gate_oper_parameters_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_QbvClearStats_non_blocking(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t *whatDataEntry_p =
      &SES_Scheduled_traffic_WhatDataArray[SES_QbvClearStats_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_scheduled_trafficServiceCode,
                       SES_Scheduled_traffic_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
