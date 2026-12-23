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

#include "../h/ccPortApi.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccSmpEthFork.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"

#include "../h/ccLogicalMac.h"
#include "../h_stock/ccLogicalMacCommon.h"
#include "../h_stock/ccDebug.h"

#include "../h_stock/ccRouteLibrary.h"

// The size of CC_logicalMacConfig_t is fixed at 12 bytes
// to ensure consistency across 32-bit and 64-bit builds
#define CC_LOGICAL_MAC_CONFIG_SIZE  (12)

// Static Function Prototypes *************************************************
static int32_t CCAddLogicalMacNonBlocking(
    ccID_t ccId,
    CC_logicalMacConfig_t *logicalMacConfig_p,
    CC_logicalMacReturns_t *logicalMacReturns_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCDeleteLogicalMacNonBlocking(ccID_t ccId,
                                                 int8_t entryIndex,
                                                 uint8_t *entryMacAddress_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p);

static int32_t CCConfigureLogicalMacFrameNonBlocking(ccID_t ccId,
                                                         uint8_t *tempAddr_p,
                                                         CC_mac_t mac,
                                                         uint8_t useDeviceMac,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p);

static int32_t CCApplyForwardMaskNonBlocking(ccID_t ccId,
                                                 CC_mac_t mac,
                                                 uint8_t portMap,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCAddLogicalMac(CC_logicalMacConfig_t *logicalMacConfig_p,
                          CC_logicalMacReturns_t *logicalMacReturns_p)
{
  return CCMxAddLogicalMac(DEFAULT_CC_DEVICE_ID,
                              logicalMacConfig_p,
                              logicalMacReturns_p);
}

int32_t CCDeleteLogicalMac(int8_t entryIndex,
                             uint8_t *entryMacAddress_p)
{
  return CCMxDeleteLogicalMac(DEFAULT_CC_DEVICE_ID,
                                 entryIndex,
                                 entryMacAddress_p);
}

int32_t CCConfigureLogicalMacFrame(uint8_t *tempAddr_p,
                                     CC_mac_t mac,
                                     uint8_t useDeviceMac)
{
  return CCMxConfigureLogicalMacFrame(DEFAULT_CC_DEVICE_ID,
                                         tempAddr_p,
                                         mac,
                                         useDeviceMac);
}

int32_t CCApplyForwardMask(CC_mac_t mac, uint8_t portMap) {
  return CCMxApplyForwardMask(DEFAULT_CC_DEVICE_ID, mac, portMap);
}

int32_t CCMxAddLogicalMac(ccID_t ccId,
                             CC_logicalMacConfig_t *logicalMacConfig_p,
                             CC_logicalMacReturns_t *logicalMacReturns_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddLogicalMacNonBlocking(ccId,
                                      logicalMacConfig_p,
                                      logicalMacReturns_p,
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

int32_t CCMxDeleteLogicalMac(ccID_t ccId,
                                int8_t entryIndex,
                                uint8_t *entryMacAddress_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCDeleteLogicalMacNonBlocking(ccId,
                                         entryIndex,
                                         entryMacAddress_p,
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

int32_t CCMxConfigureLogicalMacFrame(ccID_t ccId,
                                        uint8_t *tempAddr_p,
                                        CC_mac_t mac,
                                        uint8_t useDeviceMac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCConfigureLogicalMacFrameNonBlocking(ccId,
                                                 tempAddr_p,
                                                 mac,
                                                 useDeviceMac,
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

int32_t CCMxApplyForwardMask(ccID_t ccId,
                                CC_mac_t mac,
                                uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCApplyForwardMaskNonBlocking(ccId,
                                         mac,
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

static int32_t CCAddLogicalMacNonBlocking(
    ccID_t ccId,
    CC_logicalMacConfig_t *logicalMacConfig_p,
    CC_logicalMacReturns_t *logicalMacReturns_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_LogicalMac_WhatDataArray[CC_AddLogicalMac_TargetOP_1];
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
    dataStore_p->argStore_p[0] = logicalMacReturns_p;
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

  /* CC_logicalMacConfig_t */
  Put32(CC_LOGICAL_MAC_CONFIG_SIZE, &reqBuf_p, &rpcMsgSize);
  PutMac(logicalMacConfig_p->logicalMac, &reqBuf_p, &rpcMsgSize);
  Put8(logicalMacConfig_p->portMap, &reqBuf_p, &rpcMsgSize);
  Put8(logicalMacConfig_p->deviceLinkPort, &reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad16(&reqBuf_p, &rpcMsgSize);
  /* CC_logicalMacReturns_t */
  Put32(sizeof(CC_logicalMacReturns_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_logicalMacServiceCode,
                       CC_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  if ((rv == CC_PORT_OK) &&
     (logicalMacConfig_p->rxLogicalMacCallback)) {
    /* Add callback for rx frames with logical mac address */
    CCRxStackProcessorFramesByMac(
      logicalMacConfig_p->logicalMac,
      (CC_rxCallback_tp)logicalMacConfig_p->rxLogicalMacCallback);
  }
  return rv;
}


static int32_t CCDeleteLogicalMacNonBlocking(ccID_t ccId,
                                                 int8_t entryIndex,
                                                 uint8_t *entryMacAddress_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_LogicalMac_WhatDataArray[CC_DeleteLogicalMac_TargetOP_1];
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

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore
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
  Put8(entryIndex, &reqBuf_p, &rpcMsgSize);
  PutMac(entryMacAddress_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_logicalMacServiceCode,
                       CC_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  if ((rv == CC_PORT_OK) &&
     (entryIndex >= 0)) {
    /* Add callback for rx frames with logical mac address */
    CCSmpForkRemoveMAC(entryMacAddress_p);
  }

  return rv;
}

static int32_t CCConfigureLogicalMacFrameNonBlocking(ccID_t ccId,
                                                         uint8_t *tempAddr_p,
                                                         CC_mac_t mac,
                                                         uint8_t useDeviceMac,
                                                         RPC_cbFunc_tp callback_fp,
                                                         RPC_sem_t semaphore,
                                                         int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_LogicalMac_WhatDataArray[CC_ConfigureLogicalMacFrame_TargetOP_1];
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

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore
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
  PutMac(tempAddr_p, &reqBuf_p, &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(useDeviceMac, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_logicalMacServiceCode,
                       CC_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCApplyForwardMaskNonBlocking(ccID_t ccId,
                                                 CC_mac_t mac,
                                                 uint8_t portMap,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_LogicalMac_WhatDataArray[CC_ApplyForwardMask_TargetOP_1];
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

    // no pointer args
    dataStore_p->numArgs = 0; // So nothing in argStore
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
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_logicalMacServiceCode,
                       CC_LogicalMac_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
