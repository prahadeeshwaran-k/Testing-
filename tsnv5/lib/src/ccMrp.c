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
#include "../h_stock/ccSmpEthFork.h"
#include "../h/ccPortApi.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccMrp.h"
#include "../h_stock/ccMrpCommon.h"
#include "../h_stock/ccDebug.h"

#include "../h_stock/ccRouteLibrary.h"

// Static Function Prototypes *************************************************
static int32_t CCMrpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpGetInstanceConfigNonBlocking(
    ccID_t ccId,
    CC_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpSetInstanceConfigNonBlocking(
    ccID_t ccId,
    CC_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpGetRingPortInfoNonBlocking(
    ccID_t ccId,
    CC_mrpPortInfo_t *rPort1Info_p,
    CC_mrpPortInfo_t *rPort2Info_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpSetRingPortsNonBlocking(
    ccID_t ccId,
    CC_mac_t rPort1Mac,
    CC_mac_t rPort2Mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpGetBestManagerInfoNonBlocking(
    ccID_t ccId,
    CC_mrpManagerInfo_t *bstMgrInfo_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpGetDomainStatisticsNonBlocking(
    ccID_t ccId,
    CC_mrpStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpResetRoundTripDelaysNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpGetDomainErrorNonBlocking(
    ccID_t ccId,
    CC_mrpErrors_t *errors_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpClearDomainErrorNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpSetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpGetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCMrpVerifyEnabledNonBlocking(
    ccID_t ccId,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCMrpStart(void)
{
  return CCMxMrpStart(DEFAULT_CC_DEVICE_ID);
}

int32_t CCMrpGetInstanceConfig(CC_mrpInstanceInfo_t *config_p)
{
  return CCMxMrpGetInstanceConfig(DEFAULT_CC_DEVICE_ID, config_p);
}

int32_t CCMrpSetInstanceConfig(CC_mrpInstanceInfo_t *config_p)
{
  return CCMxMrpSetInstanceConfig(DEFAULT_CC_DEVICE_ID, config_p);
}

int32_t CCMrpResetRoundTripDelays(void)
{
  return CCMxMrpResetRoundTripDelays(DEFAULT_CC_DEVICE_ID);
}

int32_t CCMrpGetRingPortInfo(CC_mrpPortInfo_t *rPort1Info_p,
                               CC_mrpPortInfo_t *rPort2Info_p)
{
  return CCMxMrpGetRingPortInfo(DEFAULT_CC_DEVICE_ID,
                                   rPort1Info_p,
                                   rPort2Info_p);
}

int32_t CCMrpSetRingPorts(CC_mac_t rPort1Mac, CC_mac_t rPort2Mac)
{
  return CCMxMrpSetRingPorts(DEFAULT_CC_DEVICE_ID, rPort1Mac, rPort2Mac);
}

int32_t CCMrpGetBestManagerInfo(CC_mrpManagerInfo_t *bstMgrInfo_p)
{
  return CCMxMrpGetBestManagerInfo(DEFAULT_CC_DEVICE_ID, bstMgrInfo_p);
}

int32_t CCMrpGetDomainError(CC_mrpErrors_t *errors_p)
{
  return CCMxMrpGetDomainError(DEFAULT_CC_DEVICE_ID, errors_p);
}

int32_t CCMrpClearDomainError(void)
{
  return CCMxMrpClearDomainError(DEFAULT_CC_DEVICE_ID);
}

int32_t CCMrpGetDomainStatistics(CC_mrpStatistics_t *stats_p)
{
  return CCMxMrpGetDomainStatistics(DEFAULT_CC_DEVICE_ID, stats_p);
}

int32_t CCMrpSetXmitPriority(CC_mac_t mac, uint8_t xmitPriority)
{
  return CCMxMrpSetXmitPriority(DEFAULT_CC_DEVICE_ID, mac, xmitPriority);
}

int32_t CCMrpGetXmitPriority(CC_mac_t mac)
{
  return CCMxMrpGetXmitPriority(DEFAULT_CC_DEVICE_ID, mac);
}

int32_t CCMrpVerifyEnabled(bool *enabled_p)
{
  return CCMxMrpVerifyEnabled(DEFAULT_CC_DEVICE_ID, enabled_p);
}

int32_t CCMxMrpStart(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpStartNonBlocking(ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxMrpGetInstanceConfig(ccID_t ccId,
                                    CC_mrpInstanceInfo_t *config_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpGetInstanceConfigNonBlocking(ccId,
                                             config_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxMrpSetInstanceConfig(ccID_t ccId,
                                    CC_mrpInstanceInfo_t *config_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpSetInstanceConfigNonBlocking(ccId,
                                             config_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxMrpGetRingPortInfo(ccID_t ccId,
                                  CC_mrpPortInfo_t *rPort1Info_p,
                                  CC_mrpPortInfo_t *rPort2Info_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpGetRingPortInfoNonBlocking(ccId,
                                           rPort1Info_p,
                                           rPort2Info_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxMrpSetRingPorts(ccID_t ccId,
                               CC_mac_t rPort1Mac,
                               CC_mac_t rPort2Mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpSetRingPortsNonBlocking(ccId,
                                        rPort1Mac,
                                        rPort2Mac,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCMxMrpGetBestManagerInfo(ccID_t ccId,
                                     CC_mrpManagerInfo_t *bstMgrInfo_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpGetBestManagerInfoNonBlocking(ccId,
                                           bstMgrInfo_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCMxMrpGetDomainError(ccID_t ccId,
                                 CC_mrpErrors_t *errors_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpGetDomainErrorNonBlocking(ccId,
                                          errors_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCMxMrpGetDomainStatistics(ccID_t ccId,
                                      CC_mrpStatistics_t *stats_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpGetDomainStatisticsNonBlocking(ccId,
                                               stats_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCMxMrpClearDomainError(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpClearDomainErrorNonBlocking(ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCMxMrpResetRoundTripDelays(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpResetRoundTripDelaysNonBlocking(ccId,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;

}

int32_t CCMxMrpSetXmitPriority(ccID_t ccId,
                                  CC_mac_t mac,
                                  uint8_t xmitPriority)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpSetXmitPriorityNonBlocking(ccId,
                                           mac,
                                           xmitPriority,
                                           NULL,
                                           sem,
                                           &retVal );
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout/error
      retVal = CC_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxMrpGetXmitPriority(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpGetXmitPriorityNonBlocking(ccId,
                                           mac,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

int32_t CCMxMrpVerifyEnabled(ccID_t ccId,
                                bool *enabled_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCMrpVerifyEnabledNonBlocking(ccId,
                                         enabled_p,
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
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

// Static Functions ***********************************************************

static int32_t CCMrpStartNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpStart_TargetOP];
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

    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpGetInstanceConfigNonBlocking(
    ccID_t ccId,
    CC_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpGetInstanceConfig_TargetOP];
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
    dataStore_p->argStore_p[0] = config_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  /* CCInstanceInfoT */
  Put32(sizeof(CC_mrpInstanceInfo_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpSetInstanceConfigNonBlocking(
    ccID_t ccId,
    CC_mrpInstanceInfo_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpSetInstanceConfig_TargetOP];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint8_t i;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = config_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  /* CCInstanceInfoT */
  Put32(sizeof(CC_mrpInstanceInfo_t), &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < CC_MRP_OUI_SIZE; i++)
    Put8(config_p->oui[i], &reqBuf_p, &rpcMsgSize);
  for (i = 0; i < CC_MRP_DOMAIN_UUID_SIZE; i++)
    Put8(config_p->domainUUID[i], &reqBuf_p, &rpcMsgSize);
  Put8(config_p->reactOnLinkChange, &reqBuf_p, &rpcMsgSize);
  Put8(config_p->isBlockedSupported, &reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);
  Put16(config_p->priority, &reqBuf_p, &rpcMsgSize);
  Put16(config_p->domainVlanID, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  Put32(config_p->ringRole, &reqBuf_p, &rpcMsgSize);
  Put32(config_p->autoMgrActiveRole, &reqBuf_p, &rpcMsgSize);
  Put32(config_p->ringState, &reqBuf_p, &rpcMsgSize);
  Put32(config_p->recoveryRate, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCMrpGetRingPortInfoNonBlocking(
    ccID_t ccId,
    CC_mrpPortInfo_t *rPort1Info_p,
    CC_mrpPortInfo_t *rPort2Info_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpGetRingPortInfo_TargetOP];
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
    dataStore_p->argStore_p[0] = rPort1Info_p;
    dataStore_p->argStore_p[1] = rPort2Info_p;
    dataStore_p->numArgs = 2; // 2 pointers saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  /* CCPortT */
  Put32(sizeof(CC_mrpPortInfo_t), &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_mrpPortInfo_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpSetRingPortsNonBlocking(
    ccID_t ccId,
    CC_mac_t rPort1Mac,
    CC_mac_t rPort2Mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpSetRingPorts_TargetOP];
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
    dataStore_p->numArgs = 0; // no pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  Put32(rPort1Mac, &reqBuf_p, &rpcMsgSize);
  Put32(rPort2Mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpGetBestManagerInfoNonBlocking(
    ccID_t ccId,
    CC_mrpManagerInfo_t *bstMgrInfo_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpGetBestManagerInfo_TargetOP];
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
    dataStore_p->argStore_p[0] = bstMgrInfo_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  /* CCManagerInfoT */
  Put32(sizeof(CC_mrpManagerInfo_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpResetRoundTripDelaysNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpResetRoundTripDelays_TargetOP];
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
    dataStore_p->argStore_p[0] = NULL;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpGetDomainStatisticsNonBlocking(
    ccID_t ccId,
    CC_mrpStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpGetDomainStatistics_TargetOP];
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
    dataStore_p->argStore_p[0] = stats_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  /* CCStatisticsT */
  Put32(sizeof(CC_mrpStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCMrpGetDomainErrorNonBlocking(
    ccID_t ccId,
    CC_mrpErrors_t *errors_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpGetDomainError_TargetOP];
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
    dataStore_p->argStore_p[0] = errors_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  /* CCErrorsT */
  Put32(sizeof(CC_mrpErrors_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpClearDomainErrorNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpClearDomainError_TargetOP];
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
    dataStore_p->argStore_p[0] = NULL;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCMrpSetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t xmitPriority,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p )
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpSetXmitPriority_TargetOP];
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

    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf( reqBuf_p );
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId( ccId ), &reqBuf_p, &rpcMsgSize );
  Put32(mac, &reqBuf_p, &rpcMsgSize );
  Put8(xmitPriority, &reqBuf_p, &rpcMsgSize );

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p );
  return rv;
}

static int32_t CCMrpGetXmitPriorityNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p )
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpGetXmitPriority_TargetOP];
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

    dataStore_p->numArgs = 0;

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf( reqBuf_p );
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId( ccId ), &reqBuf_p, &rpcMsgSize );
  Put32(mac, &reqBuf_p, &rpcMsgSize );

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p );
  return rv;
}

static int32_t CCMrpVerifyEnabledNonBlocking(
    ccID_t ccId,
    bool *enabled_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCMRPWhatDataArray[CC_MrpVerifyEnabled_TargetOP];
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
    dataStore_p->argStore_p[0] = enabled_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore

    dataStore_p->proxyIndex = whatDataEntry_p->targetOp;
    dataStore_p->whatDataEntry_p = whatDataEntry_p;
    dataStore_p->callback_fp = callback_fp;
    dataStore_p->semaphore = semaphore;
    dataStore_p->retVal_p = retVal_p;
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_MRP_SERVICE_CODE,
                       CC_MRP_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

// End Static Functions ********************************************************
