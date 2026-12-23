/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 *
*/

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccScheduledTraffic.h"
#include "../h_stock/ccScheduledTrafficCommon.h"
#include "../h_stock/ccDebug.h"

// Static Function Prototypes *************************************************
static int32_t CCQbvGetGateParametersNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t CCQbvSetTrafficClassMapNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t CCQbvSetQueueMaxSduTableNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t CCQbvSetGateParametersNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t CCQbvGetTrafficClassMapNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);


static int32_t CCQbvGetQueueMaxSduTableNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCQbvGetStatsNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    CC_qbvStats_t *qbvStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCQbvGetGateOperationalNonBlocking(
  ccID_t ccId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p);
static int32_t CCQbvClearStatsNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCQbvGetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p)
{
  return CCMxQbvGetGateParameters(DEFAULT_CC_DEVICE_ID,
                                     portNumber,
                                     gateParam_p);
}

int32_t CCQbvSetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p)
{
  return CCMxQbvSetTrafficClassMap(DEFAULT_CC_DEVICE_ID,
                                      portNumber,
                                      trafficClassMap_p);
}

int32_t CCQbvSetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p)
{
  return CCMxQbvSetQueueMaxSduTable(DEFAULT_CC_DEVICE_ID,
                                       portNumber,
                                       queueMaxSduTable_p);
}

int32_t CCQbvSetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p)
{
  return CCMxQbvSetGateParameters(DEFAULT_CC_DEVICE_ID,
                                     portNumber,
                                     gateParam_p);
}

int32_t CCQbvGetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p)
{
  return CCMxQbvGetTrafficClassMap(DEFAULT_CC_DEVICE_ID,
                                      portNumber,
                                      trafficClassMap_p);
}

int32_t CCQbvGetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p)
{
  return CCMxQbvGetQueueMaxSduTable(DEFAULT_CC_DEVICE_ID,
                                       portNumber,
                                       queueMaxSduTable_p);
}

int32_t CCQbvGetStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    CC_qbvStats_t* qbvStats_p)
{
  return CCMxQbvGetStats(DEFAULT_CC_DEVICE_ID,
                            portNumber,
                            qbvStats_p);
}

int32_t CCQbvGetGateOperational(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_oper_parameters_t *gateParam_p)
{
  return CCMxQbvGetGateOperational(DEFAULT_CC_DEVICE_ID,
    portNumber,
    gateParam_p);
}

int32_t CCQbvClearStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber)
{
  return CCMxQbvClearStats(DEFAULT_CC_DEVICE_ID,
    portNumber);
}

int32_t CCMxQbvGetGateParameters(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvGetGateParametersNonBlocking(ccId,
                                             portNumber,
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
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxQbvSetTrafficClassMap(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvSetTrafficClassMapNonBlocking(ccId,
                                              portNumber,
                                              trafficClassMap_p,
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

int32_t CCMxQbvSetQueueMaxSduTable(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvSetQueueMaxSduTableNonBlocking(ccId,
                                               portNumber,
                                               queueMaxSduTable_p,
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

int32_t CCMxQbvSetGateParameters(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvSetGateParametersNonBlocking(ccId,
                                             portNumber,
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
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxQbvGetTrafficClassMap(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvGetTrafficClassMapNonBlocking(ccId,
                                              portNumber,
                                              trafficClassMap_p,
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

int32_t CCMxQbvGetQueueMaxSduTable(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvGetQueueMaxSduTableNonBlocking(ccId,
                                               portNumber,
                                               queueMaxSduTable_p,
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

int32_t CCMxQbvGetStats(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    CC_qbvStats_t *qbvStats_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvGetStatsNonBlocking(ccId,
                                    portNumber,
                                    qbvStats_p,
                                    NULL,
                                    sem,
                                    &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem,
                                CC_PORT_BLOCK_TIMEOUT);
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

int32_t CCMxQbvGetGateOperational(
  ccID_t ccId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvGetGateOperationalNonBlocking(ccId,
                                              portNumber,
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
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxQbvClearStats(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCQbvClearStatsNonBlocking(ccId,
                                      portNumber,
                                      NULL,
                                      sem,
                                      &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem,
                                CC_PORT_BLOCK_TIMEOUT);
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

static int32_t CCQbvGetGateParametersNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvGetGateParameters_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);
  /* TSN_ieee802_dot1q_sched_gate_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}


static int32_t CCQbvSetTrafficClassMapNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvSetTrafficClassMap_TargetOP_1];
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

    // no pointer args:
    dataStore_p->numArgs = 0; // no pointer saved in argStore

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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_bridge_traffic_class_map_t is an array of uint8_t so OK */
  PutBv(trafficClassMap_p,sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCQbvSetQueueMaxSduTableNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvSetQueueMaxSduTable_TargetOP_1];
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

    // no pointer args:
    dataStore_p->numArgs = 0; // no pointer saved in argStore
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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_sched_queue_max_sdu_table_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES; i++) {
    Put32(queueMaxSduTable_p->queue_max_sdu[i], &reqBuf_p, &rpcMsgSize);
  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCQbvSetGateParametersNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvSetGateParameters_TargetOP_1];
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

    // no pointer args:
    dataStore_p->numArgs = 0; // no pointer saved in argStore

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
    Put32(gateParam_p->admin_control_list[i].operation_name, &reqBuf_p, &rpcMsgSize);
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
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCQbvGetTrafficClassMapNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvGetTrafficClassMap_TargetOP_1];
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
    dataStore_p->argStore_p[0] = trafficClassMap_p;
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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_bridge_traffic_class_map_t is an array of uint8_t so OK */
  PutBv(trafficClassMap_p,sizeof(TSN_ieee802_dot1q_bridge_traffic_class_map_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCQbvGetQueueMaxSduTableNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvGetQueueMaxSduTable_TargetOP_1];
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
    dataStore_p->argStore_p[0] = queueMaxSduTable_p;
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
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  /* TSN_ieee802_dot1q_sched_queue_max_sdu_table_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_queue_max_sdu_table_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCQbvGetStatsNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    CC_qbvStats_t *qbvStats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t *whatDataEntry_p =
      &CCScheduledTrafficWhatDataArray[CC_QbvGetStats_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = qbvStats_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_qbvStats_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCQbvGetGateOperationalNonBlocking(
  ccID_t ccId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCScheduledTrafficWhatDataArray[CC_QbvGetGateOperational_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);
  /* TSN_ieee802_dot1q_sched_gate_oper_parameters_t */
  Put32(sizeof(TSN_ieee802_dot1q_sched_gate_oper_parameters_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
    CC_SCHEDULED_TRAFFIC_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);

  return rv;
}

static int32_t CCQbvClearStatsNonBlocking(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t *whatDataEntry_p =
      &CCScheduledTrafficWhatDataArray[CC_QbvClearStats_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t *dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(portNumber, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_SCHEDULED_TRAFFIC_SERVICE_CODE,
                       CC_SCHEDULED_TRAFFIC_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
