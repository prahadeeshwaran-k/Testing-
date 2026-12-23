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
#include "../h_stock/ccDebug.h"
#include "../h/ccPortApi.h"
#include "../h/ccCodes.h"

#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"

#include "../h_stock/ccRpcMacros.h"
#include "../h/ccPrpHsr.h"
#include "../h_stock/ccPrpHsrCommon.h"

#include "../h_stock/ccRouteLibrary.h"

/* Uses CC_PORT_BLOCK_TIMEOUT from port library */

// Static Function Prototypes *************************************************
static int32_t CCPrpStartNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_redundancyType_t redundancyType,
    bool danpDevice,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    int32_t lreDupListResideMaxTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCHsrStartNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_redundancyType_t redundancyType,
    MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    int32_t lreDupListResideMaxTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetLreMacAddressNonBlocking(
  ccID_t ccId,
  uint8_t* lreMacAddress_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetSupMacAddressNonBlocking(
  ccID_t ccId,
  uint8_t* supMacAddress_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCGetSupMacAddressNonBlocking(
  ccID_t ccId,
  uint8_t* supMacAddress_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLrePortAdminStateANonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_portAdminState_t lrePortAdminStateA,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLrePortAdminStateBNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_portAdminState_t lrePortAdminStateB,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreDuplicateDiscardNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreTransparentReceptionNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_transRecep_t lreTransparentReception,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreEvaluateSupervisionNonBlocking(
  ccID_t ccId,
  bool lreEvaluateSupervision,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreNodesTableClearNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreProxyNodeTableClearNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreDupListResideMaxTimeNonBlocking(
  ccID_t ccId,
  int32_t lreDupListResideMaxTime,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetCutThroughForwardNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_cutThrough_t cutThrough,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCAddVlanSupervisionFrameNonBlocking(
  ccID_t ccId,
  uint16_t portAVlanId,
  uint8_t portAVlanPcp,
  uint16_t portBVlanId,
  uint8_t portBVlanPcp,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCGetLreStatusNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_lreStatus_t* lreStatus_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCGetLreStatisticsNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_lreStatistics_t* lreStatistics_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCClearLreStatisticsNonBlocking(
  ccID_t ccId,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCGetLreNodesEntryNonBlocking(
  ccID_t ccId,
  uint32_t entryIndex,
  MIB_PRP_HSR_lreNodesEntry_t* lreNodesEntry_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCGetLreProxyNodeEntryNonBlocking(
  ccID_t ccId,
  uint32_t entryIndex,
  MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCLreXmitFrameNonBlocking(
    ccID_t ccId,
    int32_t frameLength,
    void *frame_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetHwDuplicateModeNonBlocking(
  ccID_t ccId,
  CC_mac_t port,
  MIB_PRP_HSR_dupDiscard_t *duplMode_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCGetCutThroughForwardNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_cutThrough_t* cutThrough_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCVerifyReduExecutingNonBlocking(
  ccID_t ccId,
  bool *executing_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t CCSetLreHsrModeNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_operatingMode_t hsrMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetHsrVlanIdNonBlocking(
    ccID_t ccId,
    uint16_t hsrVlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetHsrVlanIdNonBlocking(
    ccID_t ccId,
    uint16_t* hsrVlanId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t CCPrpStart(MIB_PRP_HSR_redundancyType_t redundancyType,
                     bool danpDevice,
                     MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                     MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                     uint8_t *lreMacAddress_p,
                     int32_t lreDupListResideMaxTime)
{
  if (redundancyType != MIB_PRP_HSR_prpMode1) {
    return CC_PARAM_ERROR;
  }

  return CCMxPrpStart(DEFAULT_CC_DEVICE_ID,
                         redundancyType,
                         danpDevice,
                         lrePorts_p,
                         rbInterlinkPorts_p,
                         lreMacAddress_p,
                         lreDupListResideMaxTime);
}

int32_t CCHsrStart(MIB_PRP_HSR_redundancyType_t redundancyType,
                     MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
                     MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                     MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                     uint8_t *lreMacAddress_p,
                     int32_t lreDupListResideMaxTime)
{
  return CCMxHsrStart(DEFAULT_CC_DEVICE_ID,
                         redundancyType,
                         lreSwitchingEndNode,
                         lrePorts_p,
                         rbInterlinkPorts_p,
                         lreMacAddress_p,
                         lreDupListResideMaxTime);
}

int32_t CCSetLreMacAddress(uint8_t *lreMacAddress_p)
{
  return CCMxSetLreMacAddress(DEFAULT_CC_DEVICE_ID, lreMacAddress_p);
}

int32_t CCSetSupMacAddress(uint8_t *supMacAddress_p)
{
  return CCMxSetSupMacAddress(DEFAULT_CC_DEVICE_ID, supMacAddress_p);
}

int32_t CCGetSupMacAddress(uint8_t *supMacAddress_p)
{
  return CCMxGetSupMacAddress(DEFAULT_CC_DEVICE_ID, supMacAddress_p);
}

int32_t CCSetLrePortAdminStateA(
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA)
{
  return CCMxSetLrePortAdminStateA(DEFAULT_CC_DEVICE_ID,
                                      lrePortAdminStateA);
}

int32_t CCSetLrePortAdminStateB(
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB)
{
  return CCMxSetLrePortAdminStateB(DEFAULT_CC_DEVICE_ID,
                                      lrePortAdminStateB);
}

int32_t CCSetLreDuplicateDiscard(
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard)
{
  return CCMxSetLreDuplicateDiscard(DEFAULT_CC_DEVICE_ID,
                                       lreDuplicateDiscard);
}

int32_t CCSetLreTransparentReception(
    MIB_PRP_HSR_transRecep_t lreTransparentReception)
{
  return CCMxSetLreTransparentReception(DEFAULT_CC_DEVICE_ID,
                                           lreTransparentReception);
}

int32_t CCSetLreEvaluateSupervision(bool lreEvaluateSupervision)
{
  return CCMxSetLreEvaluateSupervision(DEFAULT_CC_DEVICE_ID,
                                          lreEvaluateSupervision);
}

int32_t CCSetLreNodesTableClear(MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear)
{
  return CCMxSetLreNodesTableClear(DEFAULT_CC_DEVICE_ID,
                                      lreNodesTableClear);
}

int32_t CCSetLreProxyNodeTableClear(MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr)
{
  return CCMxSetLreProxyNodeTableClear(DEFAULT_CC_DEVICE_ID,
                                          lreProxyNodeTblClr);
}

int32_t CCSetLreDupListResideMaxTime(int32_t lreDupListResideMaxTime)
{
  return CCMxSetLreDupListResideMaxTime(DEFAULT_CC_DEVICE_ID,
                                           lreDupListResideMaxTime);
}

int32_t CCAddVlanSupervisionFrame(uint16_t portAVlanId,
                                    uint8_t portAVlanPcp,
                                    uint16_t portBVlanId,
                                    uint8_t portBVlanPcp)
{
  return CCMxAddVlanSupervisionFrame(DEFAULT_CC_DEVICE_ID,
                                        portAVlanId,
                                        portAVlanPcp,
                                        portBVlanId,
                                        portBVlanPcp);
}

int32_t CCGetLreStatus(MIB_PRP_HSR_lreStatus_t *lreStatus_p)
{
  return CCMxGetLreStatus(DEFAULT_CC_DEVICE_ID, lreStatus_p);
}

int32_t CCGetLreStatistics(MIB_PRP_HSR_lreStatistics_t *lreStatistics_p)
{
  return CCMxGetLreStatistics(DEFAULT_CC_DEVICE_ID, lreStatistics_p);
}

int32_t CCClearLreStatistics(void)
{
  return CCMxClearLreStatistics(DEFAULT_CC_DEVICE_ID);
}

int32_t CCGetLreNodesEntry(uint32_t entryIndex,
                             MIB_PRP_HSR_lreNodesEntry_t *lreNodesEntry_p)
{
  return CCMxGetLreNodesEntry(DEFAULT_CC_DEVICE_ID,
                                 entryIndex,
                                 lreNodesEntry_p);
}

int32_t CCGetLreProxyNodeEntry(uint32_t entryIndex,
                                 MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p)
{
  return CCMxGetLreProxyNodeEntry(DEFAULT_CC_DEVICE_ID,
                                     entryIndex,
                                     lreProxyNodeEntry_p);
}

int32_t CCLreXmitFrame(int32_t frameLength, void *frame_p)
{
  return CCMxLreXmitFrame(DEFAULT_CC_DEVICE_ID, frameLength, frame_p);
}

int32_t CCGetHwDuplicateMode(CC_mac_t port, MIB_PRP_HSR_dupDiscard_t *duplMode_p)
{
  return CCMxGetHwDuplicateMode(DEFAULT_CC_DEVICE_ID, port, duplMode_p);
}

int32_t CCVerifyReduExecuting(bool *executing_p)
{
  return CCMxVerifyReduExecuting(DEFAULT_CC_DEVICE_ID, executing_p);
}

int32_t CCSetCutThroughForward(MIB_PRP_HSR_cutThrough_t cutThrough)
{
  return CCMxSetCutThroughForward(DEFAULT_CC_DEVICE_ID, cutThrough);
}

int32_t CCGetCutThroughForward( MIB_PRP_HSR_cutThrough_t *cutThrough_p)
{
  return CCMxGetCutThroughForward(DEFAULT_CC_DEVICE_ID, cutThrough_p);
}

int32_t CCSetLreHsrMode(MIB_PRP_HSR_operatingMode_t hsrMode)
{
  return CCMxSetLreHsrMode(DEFAULT_CC_DEVICE_ID, hsrMode);
}

int32_t CCSetHsrVlanId(uint16_t hsrVlanId)
{
  return CCMxSetHsrVlanId(DEFAULT_CC_DEVICE_ID, hsrVlanId);
}

int32_t CCGetHsrVlanId(uint16_t* hsrVlanId_p)
{
  return CCMxGetHsrVlanId(DEFAULT_CC_DEVICE_ID, hsrVlanId_p);
}

int32_t CCMxPrpStart(
    ccID_t ccId,
    MIB_PRP_HSR_redundancyType_t redundancyType,
    bool danpDevice,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t* lreMacAddress_p,
    int32_t lreDupListResideMaxTime)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCPrpStartNonBlocking(
     ccId,
     redundancyType,
     danpDevice,
     lrePorts_p,
     rbInterlinkPorts_p,
     lreMacAddress_p,
     lreDupListResideMaxTime,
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

int32_t CCMxHsrStart(
    ccID_t ccId,
    MIB_PRP_HSR_redundancyType_t redundancyType,
    MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t* lreMacAddress_p,
    int32_t lreDupListResideMaxTime)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCHsrStartNonBlocking(
     ccId,
     redundancyType,
     lreSwitchingEndNode,
     lrePorts_p,
     rbInterlinkPorts_p,
     lreMacAddress_p,
     lreDupListResideMaxTime,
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

int32_t CCMxSetLreMacAddress(ccID_t ccId, uint8_t* lreMacAddress_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreMacAddressNonBlocking(
     ccId,
     lreMacAddress_p,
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

int32_t CCMxSetSupMacAddress(ccID_t ccId, uint8_t* supMacAddress_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetSupMacAddressNonBlocking(
     ccId,
     supMacAddress_p,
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

int32_t CCMxGetSupMacAddress(ccID_t ccId, uint8_t* supMacAddress_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetSupMacAddressNonBlocking(
     ccId,
     supMacAddress_p,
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

int32_t CCMxSetLrePortAdminStateA(
    ccID_t ccId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLrePortAdminStateANonBlocking(
     ccId,
     lrePortAdminStateA,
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

int32_t CCMxSetLrePortAdminStateB(
    ccID_t ccId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLrePortAdminStateBNonBlocking(
     ccId,
     lrePortAdminStateB,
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

int32_t CCMxSetLreDuplicateDiscard(
    ccID_t ccId,
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreDuplicateDiscardNonBlocking(
     ccId,
     lreDuplicateDiscard,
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

int32_t CCMxSetLreTransparentReception(
    ccID_t ccId,
    MIB_PRP_HSR_transRecep_t lreTransparentReception)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreTransparentReceptionNonBlocking(
     ccId,
     lreTransparentReception,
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

int32_t CCMxSetLreEvaluateSupervision(ccID_t ccId,
                                      bool lreEvaluateSupervision)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreEvaluateSupervisionNonBlocking(
     ccId,
     lreEvaluateSupervision,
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

int32_t CCMxSetLreNodesTableClear(
    ccID_t ccId,
    MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreNodesTableClearNonBlocking(
     ccId,
     lreNodesTableClear,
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

int32_t CCMxSetLreProxyNodeTableClear(
  ccID_t ccId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreProxyNodeTableClearNonBlocking(
    ccId,
    lreProxyNodeTblClr,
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

int32_t CCMxSetLreDupListResideMaxTime(ccID_t ccId,
                                       int32_t lreDupListResideMaxTime)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreDupListResideMaxTimeNonBlocking(
     ccId,
     lreDupListResideMaxTime,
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

int32_t CCMxAddVlanSupervisionFrame(ccID_t ccId,
                                       uint16_t portAVlanId,
                                       uint8_t portAVlanPcp,
                                       uint16_t portBVlanId,
                                       uint8_t portBVlanPcp)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddVlanSupervisionFrameNonBlocking(ccId,
                                                portAVlanId,
                                                portAVlanPcp,
                                                portBVlanId,
                                                portBVlanPcp,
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

int32_t CCMxGetLreStatus(ccID_t ccId, MIB_PRP_HSR_lreStatus_t* lreStatus_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLreStatusNonBlocking(
     ccId,
     lreStatus_p,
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

int32_t CCMxGetLreStatistics(ccID_t ccId,
                             MIB_PRP_HSR_lreStatistics_t* lreStatistics_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLreStatisticsNonBlocking(
     ccId,
     lreStatistics_p,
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

int32_t CCMxClearLreStatistics(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCClearLreStatisticsNonBlocking(
    ccId,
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

int32_t CCMxGetLreNodesEntry(ccID_t ccId,
                             uint32_t entryIndex,
                             MIB_PRP_HSR_lreNodesEntry_t* lreNodesEntry_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLreNodesEntryNonBlocking(
     ccId,
     entryIndex,
     lreNodesEntry_p,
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

int32_t CCMxGetLreProxyNodeEntry(ccID_t ccId,
                                    uint32_t entryIndex,
                                    MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLreProxyNodeEntryNonBlocking(
    ccId,
    entryIndex,
    lreProxyNodeEntry_p,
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

int32_t CCMxLreXmitFrame(ccID_t ccId, int32_t frameLength, void *frame_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCLreXmitFrameNonBlocking(
    ccId,
    frameLength,
    frame_p,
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

int32_t CCMxGetHwDuplicateMode(ccID_t ccId,
                               CC_mac_t port,
                               MIB_PRP_HSR_dupDiscard_t *duplMode_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetHwDuplicateModeNonBlocking(
         ccId,
         port,
         duplMode_p,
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

int32_t CCMxVerifyReduExecuting(ccID_t ccId, bool *executing_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCVerifyReduExecutingNonBlocking(
         ccId,
         executing_p,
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

int32_t CCMxSetCutThroughForward(ccID_t ccId,
                                    MIB_PRP_HSR_cutThrough_t cutThrough)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetCutThroughForwardNonBlocking(
         ccId,
         cutThrough,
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

int32_t CCMxGetCutThroughForward(ccID_t ccId,
                                    MIB_PRP_HSR_cutThrough_t *cutThrough_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCutThroughForwardNonBlocking(
         ccId,
         cutThrough_p,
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

int32_t CCMxSetLreHsrMode(ccID_t ccId,
                             MIB_PRP_HSR_operatingMode_t hsrMode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetLreHsrModeNonBlocking(ccId,
                                      hsrMode,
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

int32_t CCMxSetHsrVlanId(ccID_t ccId,
                            uint16_t hsrVlanId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetHsrVlanIdNonBlocking(ccId,
                                     hsrVlanId,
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

int32_t CCMxGetHsrVlanId(ccID_t ccId,
                            uint16_t* hsrVlanId_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetHsrVlanIdNonBlocking(ccId,
                                     hsrVlanId_p,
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

static int32_t CCPrpStartNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_redundancyType_t redundancyType,
    bool danpDevice,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    int32_t lreDupListResideMaxTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_PrpStart_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode = MIB_PRP_HSR_prpNode;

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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)redundancyType, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)danpDevice, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)lreSwitchingEndNode, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lrePorts_t), &reqBuf_p, &rpcMsgSize);
  Put32(lrePorts_p->portA, &reqBuf_p, &rpcMsgSize);
  Put32(lrePorts_p->portB, &reqBuf_p, &rpcMsgSize);
  Put32(lrePorts_p->danPortC, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_rbInterlinkPorts_t), &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC1, &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC2, &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC3, &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC4, &reqBuf_p, &rpcMsgSize);
  PutMac(lreMacAddress_p, &reqBuf_p, &rpcMsgSize);
  Put32(lreDupListResideMaxTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCHsrStartNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_redundancyType_t redundancyType,
    MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    int32_t lreDupListResideMaxTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_HsrStart_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)redundancyType, &reqBuf_p, &rpcMsgSize);
  /* Set false as default to match the firmware side API arguments */
  Put32((uint32_t)false, &reqBuf_p, &rpcMsgSize); //danpDevice
  Put32((uint32_t)lreSwitchingEndNode, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lrePorts_t), &reqBuf_p, &rpcMsgSize);
  Put32(lrePorts_p->portA, &reqBuf_p, &rpcMsgSize);
  Put32(lrePorts_p->portB, &reqBuf_p, &rpcMsgSize);
  Put32(lrePorts_p->danPortC, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_rbInterlinkPorts_t), &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC1, &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC2, &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC3, &reqBuf_p, &rpcMsgSize);
  Put32(rbInterlinkPorts_p->interlinkPortC4, &reqBuf_p, &rpcMsgSize);
  PutMac(lreMacAddress_p, &reqBuf_p, &rpcMsgSize);
  Put32(lreDupListResideMaxTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCSetLreMacAddressNonBlocking(
    ccID_t ccId,
    uint8_t* lreMacAddress_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreMacAddress_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  PutMac(lreMacAddress_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCSetSupMacAddressNonBlocking(
    ccID_t ccId,
    uint8_t* supMacAddress_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetSupMacAddress_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  PutMac(supMacAddress_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCGetSupMacAddressNonBlocking(
    ccID_t ccId,
    uint8_t* supMacAddress_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetSupMacAddress_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = supMacAddress_p;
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
  Put32((sizeof(uint8_t) * LRE_MAC_ADDR_LEN), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCSetLrePortAdminStateANonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLrePortAdminStateA_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)lrePortAdminStateA, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCSetLrePortAdminStateBNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLrePortAdminStateB_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)lrePortAdminStateB, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCSetLreDuplicateDiscardNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreDuplicateDiscard_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)lreDuplicateDiscard, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCSetCutThroughForwardNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_cutThrough_t cutThrough,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetCutThroughForward_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)cutThrough, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCSetLreTransparentReceptionNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_transRecep_t lreTransparentReception,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreTransparentReception_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)lreTransparentReception, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCSetLreEvaluateSupervisionNonBlocking(
    ccID_t ccId,
    bool lreEvaluateSupervision,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreEvaluateSupervision_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)lreEvaluateSupervision, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCSetLreNodesTableClearNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreNodesTableClear_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32((uint32_t)lreNodesTableClear, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCSetLreProxyNodeTableClearNonBlocking(
  ccID_t ccId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreProxyNodeTableClear_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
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
  Put32((uint32_t)lreProxyNodeTblClr, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_PRP_HSR_SERVICE_CODE,
    CC_PRP_HSR_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);
  return rv;
}


static int32_t CCSetLreDupListResideMaxTimeNonBlocking(
    ccID_t ccId,
    int32_t lreDupListResideMaxTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreDupListResideMaxTime_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  Put32(lreDupListResideMaxTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCAddVlanSupervisionFrameNonBlocking(
    ccID_t ccId,
    uint16_t portAVlanId,
    uint8_t portAVlanPcp,
    uint16_t portBVlanId,
    uint8_t portBVlanPcp,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_AddVlanSupervisionFrame_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put16(portAVlanId, &reqBuf_p, &rpcMsgSize);
  Put8(portAVlanPcp, &reqBuf_p, &rpcMsgSize);
  Put16(portBVlanId, &reqBuf_p, &rpcMsgSize);
  Put8(portBVlanPcp, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCGetLreStatusNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_lreStatus_t* lreStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetLreStatus_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = lreStatus_p;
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
  Put32(sizeof(MIB_PRP_HSR_lreStatus_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCGetLreStatisticsNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_lreStatistics_t* lreStatistics_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetLreStatistics_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = lreStatistics_p;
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
  Put32(sizeof(MIB_PRP_HSR_lreStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCClearLreStatisticsNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_ClearLreStatistics_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t CCGetLreNodesEntryNonBlocking(
    ccID_t ccId,
    uint32_t entryIndex,
    MIB_PRP_HSR_lreNodesEntry_t* lreNodesEntry_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetLreNodesEntry_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = lreNodesEntry_p;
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
  Put32(entryIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lreNodesEntry_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCGetLreProxyNodeEntryNonBlocking(
  ccID_t ccId,
  uint32_t entryIndex,
  MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetLreProxyNodeEntry_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = lreProxyNodeEntry_p;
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
  Put32(entryIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lreProxyNodeEntry_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
    CC_PRP_HSR_SERVICE_CODE,
    CC_PRP_HSR_TARGET_ID,
    whatDataEntry_p->targetOp,
    sequenceNumber,
    rpcMsgSize,
    txBuf_p);
  return rv;
}

static int32_t CCLreXmitFrameNonBlocking(
    ccID_t ccId,
    int32_t frameLength,
    void *frame_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (frame_p == NULL)
    return RPC_ERROR;

  if (frameLength > CCL2MAXLREFRAMELENGTH)
    return CC_PARAM_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
       &CCPrpHsrWhatDataArray[CC_LreXmitFrame_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;
  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // no pointer arg:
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
  Put32(frameLength, &reqBuf_p, &rpcMsgSize);
  PutBv(frame_p, frameLength, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCGetHwDuplicateModeNonBlocking(
    ccID_t ccId,
    CC_mac_t port,
    MIB_PRP_HSR_dupDiscard_t *duplMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetHwDuplicateMode_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = duplMode_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);
  Put32(port, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCGetCutThroughForwardNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_cutThrough_t* cutThrough_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetCutThroughForward_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = cutThrough_p;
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
  Put32(sizeof(MIB_PRP_HSR_cutThrough_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
static int32_t CCVerifyReduExecutingNonBlocking(
    ccID_t ccId,
    bool *executing_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_VerifyReduExecuting_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = executing_p;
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

  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCSetLreHsrModeNonBlocking(
    ccID_t ccId,
    MIB_PRP_HSR_operatingMode_t hsrMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetLreHsrMode_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)hsrMode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCSetHsrVlanIdNonBlocking(
    ccID_t ccId,
    uint16_t hsrVlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_SetHsrVlanId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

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
  }
  else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)hsrVlanId, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t CCGetHsrVlanIdNonBlocking(
    ccID_t ccId,
    uint16_t* hsrVlanId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CCPrpHsrWhatDataArray[CC_GetHsrVlanId_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t* reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    // save pointer arg:
    dataStore_p->argStore_p[0] = hsrVlanId_p;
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
  Put32(sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_PRP_HSR_SERVICE_CODE,
                       CC_PRP_HSR_TARGET_ID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
