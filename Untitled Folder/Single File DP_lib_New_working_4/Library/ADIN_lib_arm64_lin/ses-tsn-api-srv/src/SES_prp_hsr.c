/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
*/

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SES_debug.h"
#include "SES_port_api.h"
#include "SES_codes.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"

#include "RPC_macros.h"
#include "SES_prp_hsr.h"
#include "SES_prp_hsr_common.h"

#include "SES_ROUTE_library.h"

#define SES_BLOCK_TIMEOUT  (2500)

// Static Function Prototypes *************************************************
static int32_t SES_PrpStart_non_blocking(
    sesID_t sesId,
    bool danpDevice,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    uint32_t lreDupListResideMaxTime,
    MIB_PRP_HSR_statisticOptions_t statisticOptions,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_HsrStart_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    uint32_t lreDupListResideMaxTime,
    MIB_PRP_HSR_statisticOptions_t statisticOptions,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetLreMacAddress_non_blocking(
  sesID_t sesId,
  uint8_t* lreMacAddress_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetSupMacAddress_non_blocking(
  sesID_t sesId,
  uint8_t* supMacAddress_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_GetSupMacAddress_non_blocking(
  sesID_t sesId,
  uint8_t* supMacAddress_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLrePortAdminStateA_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_portAdminState_t lrePortAdminStateA,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLrePortAdminStateB_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_portAdminState_t lrePortAdminStateB,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreDuplicateDiscard_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreTransparentReception_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_transRecep_t lreTransparentReception,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreEvaluateSupervision_non_blocking(
  sesID_t sesId,
  bool lreEvaluateSupervision,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreNodesTableClear_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreProxyNodeTableClear_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreDupListResideMaxTime_non_blocking(
  sesID_t sesId,
  uint32_t lreDupListResideMaxTime,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetCutThroughForward_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_cutThrough_t cutThrough,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_AddVlanSupervisionFrame_non_blocking(
  sesID_t sesId,
  uint16_t portAVlanId,
  uint8_t portAVlanPcp,
  uint16_t portBVlanId,
  uint8_t portBVlanPcp,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_GetLreStatus_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_lreStatus_t* lreStatus_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_GetLreStatistics_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_lreStatistics_t* lreStatistics_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_ClearLreStatistics_non_blocking(
  sesID_t sesId,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_GetLreNodesEntry_non_blocking(
  sesID_t sesId,
  uint32_t entryIndex,
  MIB_PRP_HSR_lreNodesEntry_t* lreNodesEntry_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_GetLreProxyNodeEntry_non_blocking(
  sesID_t sesId,
  uint32_t entryIndex,
  MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_LreXmitFrame_non_blocking(
    sesID_t sesId,
    int32_t frameLength,
    void *frame_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetHwDuplicateMode_non_blocking(
  sesID_t sesId,
  SES_mac_t port,
  MIB_PRP_HSR_dupDiscard_t *duplMode_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_GetCutThroughForward_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_cutThrough_t* cutThrough_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_VerifyReduExecuting_non_blocking(
  sesID_t sesId,
  bool *executing_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p);

static int32_t SES_SetLreHsrMode_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_operatingMode_t hsrMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetHsrVlanId_non_blocking(
    sesID_t sesId,
    uint16_t hsrVlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetHsrVlanId_non_blocking(
    sesID_t sesId,
    uint16_t* hsrVlanId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************

int32_t SES_PrpStart(bool danpDevice,
                     MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                     MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                     uint8_t *lreMacAddress_p,
                     uint32_t lreDupListResideMaxTime,
                     MIB_PRP_HSR_statisticOptions_t statisticOptions)
{
  return SES_MX_PrpStart(DEFAULT_SES_DEVICE_ID,
                         danpDevice,
                         lrePorts_p,
                         rbInterlinkPorts_p,
                         lreMacAddress_p,
                         lreDupListResideMaxTime,
                         statisticOptions);
}

int32_t SES_HsrStart(MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
                     MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                     MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                     uint8_t *lreMacAddress_p,
                     uint32_t lreDupListResideMaxTime,
                     MIB_PRP_HSR_statisticOptions_t statisticOptions)
{
  return SES_MX_HsrStart(DEFAULT_SES_DEVICE_ID,
                         lreSwitchingEndNode,
                         lrePorts_p,
                         rbInterlinkPorts_p,
                         lreMacAddress_p,
                         lreDupListResideMaxTime,
                         statisticOptions);
}

int32_t SES_SetLreMacAddress(uint8_t *lreMacAddress_p)
{
  return SES_MX_SetLreMacAddress(DEFAULT_SES_DEVICE_ID, lreMacAddress_p);
}

int32_t SES_SetSupMacAddress(uint8_t *supMacAddress_p)
{
  return SES_MX_SetSupMacAddress(DEFAULT_SES_DEVICE_ID, supMacAddress_p);
}

int32_t SES_GetSupMacAddress(uint8_t *supMacAddress_p)
{
  return SES_MX_GetSupMacAddress(DEFAULT_SES_DEVICE_ID, supMacAddress_p);
}

int32_t SES_SetLrePortAdminStateA(
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA)
{
  return SES_MX_SetLrePortAdminStateA(DEFAULT_SES_DEVICE_ID,
                                      lrePortAdminStateA);
}

int32_t SES_SetLrePortAdminStateB(
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB)
{
  return SES_MX_SetLrePortAdminStateB(DEFAULT_SES_DEVICE_ID,
                                      lrePortAdminStateB);
}

int32_t SES_SetLreDuplicateDiscard(
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard)
{
  return SES_MX_SetLreDuplicateDiscard(DEFAULT_SES_DEVICE_ID,
                                       lreDuplicateDiscard);
}

int32_t SES_SetLreTransparentReception(
    MIB_PRP_HSR_transRecep_t lreTransparentReception)
{
  return SES_MX_SetLreTransparentReception(DEFAULT_SES_DEVICE_ID,
                                           lreTransparentReception);
}

int32_t SES_SetLreEvaluateSupervision(bool lreEvaluateSupervision)
{
  return SES_MX_SetLreEvaluateSupervision(DEFAULT_SES_DEVICE_ID,
                                          lreEvaluateSupervision);
}

int32_t SES_SetLreNodesTableClear(MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear)
{
  return SES_MX_SetLreNodesTableClear(DEFAULT_SES_DEVICE_ID,
                                      lreNodesTableClear);
}

int32_t SES_SetLreProxyNodeTableClear(MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr)
{
  return SES_MX_SetLreProxyNodeTableClear(DEFAULT_SES_DEVICE_ID,
                                          lreProxyNodeTblClr);
}

int32_t SES_SetLreDupListResideMaxTime(uint32_t lreDupListResideMaxTime)
{
  return SES_MX_SetLreDupListResideMaxTime(DEFAULT_SES_DEVICE_ID,
                                           lreDupListResideMaxTime);
}

int32_t SES_AddVlanSupervisionFrame(uint16_t portAVlanId,
                                    uint8_t portAVlanPcp,
                                    uint16_t portBVlanId,
                                    uint8_t portBVlanPcp)
{
  return SES_MX_AddVlanSupervisionFrame(DEFAULT_SES_DEVICE_ID,
                                        portAVlanId,
                                        portAVlanPcp,
                                        portBVlanId,
                                        portBVlanPcp);
}

int32_t SES_GetLreStatus(MIB_PRP_HSR_lreStatus_t *lreStatus_p)
{
  return SES_MX_GetLreStatus(DEFAULT_SES_DEVICE_ID, lreStatus_p);
}

int32_t SES_GetLreStatistics(MIB_PRP_HSR_lreStatistics_t *lreStatistics_p)
{
  return SES_MX_GetLreStatistics(DEFAULT_SES_DEVICE_ID, lreStatistics_p);
}

int32_t SES_ClearLreStatistics(void)
{
  return SES_MX_ClearLreStatistics(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_GetLreNodesEntry(uint32_t entryIndex,
                             MIB_PRP_HSR_lreNodesEntry_t *lreNodesEntry_p)
{
  return SES_MX_GetLreNodesEntry(DEFAULT_SES_DEVICE_ID,
                                 entryIndex,
                                 lreNodesEntry_p);
}

int32_t SES_GetLreProxyNodeEntry(uint32_t entryIndex,
                                 MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p)
{
  return SES_MX_GetLreProxyNodeEntry(DEFAULT_SES_DEVICE_ID,
                                     entryIndex,
                                     lreProxyNodeEntry_p);
}

int32_t SES_LreXmitFrame(int32_t frameLength, void *frame_p)
{
  return SES_MX_LreXmitFrame(DEFAULT_SES_DEVICE_ID, frameLength, frame_p);
}

int32_t SES_GetHwDuplicateMode(SES_mac_t port, MIB_PRP_HSR_dupDiscard_t *duplMode_p)
{
  return SES_MX_GetHwDuplicateMode(DEFAULT_SES_DEVICE_ID, port, duplMode_p);
}

int32_t SES_VerifyReduExecuting(bool *executing_p)
{
  return SES_MX_VerifyReduExecuting(DEFAULT_SES_DEVICE_ID, executing_p);
}

int32_t SES_SetCutThroughForward(MIB_PRP_HSR_cutThrough_t cutThrough)
{
  return SES_MX_SetCutThroughForward(DEFAULT_SES_DEVICE_ID, cutThrough);
}

int32_t SES_GetCutThroughForward( MIB_PRP_HSR_cutThrough_t *cutThrough_p)
{
  return SES_MX_GetCutThroughForward(DEFAULT_SES_DEVICE_ID, cutThrough_p);
}

int32_t SES_SetLreHsrMode(MIB_PRP_HSR_operatingMode_t hsrMode)
{
  return SES_MX_SetLreHsrMode(DEFAULT_SES_DEVICE_ID, hsrMode);
}

int32_t SES_SetHsrVlanId(uint16_t hsrVlanId)
{
  return SES_MX_SetHsrVlanId(DEFAULT_SES_DEVICE_ID, hsrVlanId);
}

int32_t SES_GetHsrVlanId(uint16_t* hsrVlanId_p)
{
  return SES_MX_GetHsrVlanId(DEFAULT_SES_DEVICE_ID, hsrVlanId_p);
}

int32_t SES_MX_PrpStart(
    sesID_t sesId,
    bool danpDevice,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t* lreMacAddress_p,
    uint32_t lreDupListResideMaxTime,
    MIB_PRP_HSR_statisticOptions_t statisticOptions)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_PrpStart_non_blocking(
     sesId,
     danpDevice,
     lrePorts_p,
     rbInterlinkPorts_p,
     lreMacAddress_p,
     lreDupListResideMaxTime,
     statisticOptions,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_HsrStart(
    sesID_t sesId,
    MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t* lreMacAddress_p,
    uint32_t lreDupListResideMaxTime,
    MIB_PRP_HSR_statisticOptions_t statisticOptions)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_HsrStart_non_blocking(
     sesId,
     lreSwitchingEndNode,
     lrePorts_p,
     rbInterlinkPorts_p,
     lreMacAddress_p,
     lreDupListResideMaxTime,
     statisticOptions,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreMacAddress(sesID_t sesId, uint8_t* lreMacAddress_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreMacAddress_non_blocking(
     sesId,
     lreMacAddress_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetSupMacAddress(sesID_t sesId, uint8_t* supMacAddress_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetSupMacAddress_non_blocking(
     sesId,
     supMacAddress_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_GetSupMacAddress(sesID_t sesId, uint8_t* supMacAddress_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetSupMacAddress_non_blocking(
     sesId,
     supMacAddress_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLrePortAdminStateA(
    sesID_t sesId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLrePortAdminStateA_non_blocking(
     sesId,
     lrePortAdminStateA,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLrePortAdminStateB(
    sesID_t sesId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLrePortAdminStateB_non_blocking(
     sesId,
     lrePortAdminStateB,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreDuplicateDiscard(
    sesID_t sesId,
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreDuplicateDiscard_non_blocking(
     sesId,
     lreDuplicateDiscard,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreTransparentReception(
    sesID_t sesId,
    MIB_PRP_HSR_transRecep_t lreTransparentReception)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreTransparentReception_non_blocking(
     sesId,
     lreTransparentReception,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreEvaluateSupervision(sesID_t sesId,
                                      bool lreEvaluateSupervision)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreEvaluateSupervision_non_blocking(
     sesId,
     lreEvaluateSupervision,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreNodesTableClear(
    sesID_t sesId,
    MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreNodesTableClear_non_blocking(
     sesId,
     lreNodesTableClear,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreProxyNodeTableClear(
  sesID_t sesId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreProxyNodeTableClear_non_blocking(
    sesId,
    lreProxyNodeTblClr,
    NULL,
    sem,
    &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreDupListResideMaxTime(sesID_t sesId,
                                       uint32_t lreDupListResideMaxTime)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreDupListResideMaxTime_non_blocking(
     sesId,
     lreDupListResideMaxTime,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_AddVlanSupervisionFrame(sesID_t sesId,
                                       uint16_t portAVlanId,
                                       uint8_t portAVlanPcp,
                                       uint16_t portBVlanId,
                                       uint8_t portBVlanPcp)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddVlanSupervisionFrame_non_blocking(sesId,
                                                portAVlanId,
                                                portAVlanPcp,
                                                portBVlanId,
                                                portBVlanPcp,
                                                NULL,
                                                sem,
                                                &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_GetLreStatus(sesID_t sesId, MIB_PRP_HSR_lreStatus_t* lreStatus_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLreStatus_non_blocking(
     sesId,
     lreStatus_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_GetLreStatistics(sesID_t sesId,
                             MIB_PRP_HSR_lreStatistics_t* lreStatistics_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLreStatistics_non_blocking(
     sesId,
     lreStatistics_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_ClearLreStatistics(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ClearLreStatistics_non_blocking(
    sesId,
    NULL,
    sem,
    &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_GetLreNodesEntry(sesID_t sesId,
                             uint32_t entryIndex,
                             MIB_PRP_HSR_lreNodesEntry_t* lreNodesEntry_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLreNodesEntry_non_blocking(
     sesId,
     entryIndex,
     lreNodesEntry_p,
     NULL,
     sem,
     &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_GetLreProxyNodeEntry(sesID_t sesId,
                                    uint32_t entryIndex,
                                    MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLreProxyNodeEntry_non_blocking(
    sesId,
    entryIndex,
    lreProxyNodeEntry_p,
    NULL,
    sem,
    &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_LreXmitFrame(sesID_t sesId, int32_t frameLength, void *frame_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_LreXmitFrame_non_blocking(
    sesId,
    frameLength,
    frame_p,
    NULL,
    sem,
    &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
    // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_GetHwDuplicateMode(sesID_t sesId,
                               SES_mac_t port,
                               MIB_PRP_HSR_dupDiscard_t *duplMode_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetHwDuplicateMode_non_blocking(
         sesId,
         port,
         duplMode_p,
         NULL,
         sem,
         &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_VerifyReduExecuting(sesID_t sesId, bool *executing_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_VerifyReduExecuting_non_blocking(
         sesId,
         executing_p,
         NULL,
         sem,
         &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetCutThroughForward(sesID_t sesId,
                                    MIB_PRP_HSR_cutThrough_t cutThrough)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetCutThroughForward_non_blocking(
         sesId,
         cutThrough,
         NULL,
         sem,
         &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_GetCutThroughForward(sesID_t sesId,
                                    MIB_PRP_HSR_cutThrough_t *cutThrough_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCutThroughForward_non_blocking(
         sesId,
         cutThrough_p,
         NULL,
         sem,
         &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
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

int32_t SES_MX_SetLreHsrMode(sesID_t sesId,
                             MIB_PRP_HSR_operatingMode_t hsrMode)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetLreHsrMode_non_blocking(sesId,
                                      hsrMode,
                                      NULL,
                                      sem,
                                      &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_SetHsrVlanId(sesID_t sesId,
                            uint16_t hsrVlanId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetHsrVlanId_non_blocking(sesId,
                                     hsrVlanId,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_GetHsrVlanId(sesID_t sesId,
                            uint16_t* hsrVlanId_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetHsrVlanId_non_blocking(sesId,
                                     hsrVlanId_p,
                                     NULL,
                                     sem,
                                     &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout/error
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

static int32_t SES_PrpStart_non_blocking(
    sesID_t sesId,
    bool danpDevice,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    uint32_t lreDupListResideMaxTime,
    MIB_PRP_HSR_statisticOptions_t statisticOptions,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_PrpStart_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode = MIB_PRP_HSR_prpNode;
  MIB_PRP_HSR_redundancyType_t redundancyType = MIB_PRP_HSR_prpMode1;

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
  Put32((uint32_t)redundancyType, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)danpDevice, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)lreSwitchingEndNode, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lrePorts_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(lrePorts_p->portA), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(lrePorts_p->portB), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(lrePorts_p->danPortC), &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_rbInterlinkPorts_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC1), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC2), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC3), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC4), &reqBuf_p, &rpcMsgSize);
  PutMac(lreMacAddress_p, &reqBuf_p, &rpcMsgSize);
  Put32(lreDupListResideMaxTime, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)statisticOptions, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_HsrStart_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
    MIB_PRP_HSR_lrePorts_t *lrePorts_p,
    MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
    uint8_t *lreMacAddress_p,
    uint32_t lreDupListResideMaxTime,
    MIB_PRP_HSR_statisticOptions_t statisticOptions,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_HsrStart_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  MIB_PRP_HSR_redundancyType_t redundancyType = MIB_PRP_HSR_hsr;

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
  Put32((uint32_t)redundancyType, &reqBuf_p, &rpcMsgSize);
  /* Set false as default to match the firmware side API arguments */
  Put32((uint32_t)false, &reqBuf_p, &rpcMsgSize); //danpDevice
  Put32((uint32_t)lreSwitchingEndNode, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lrePorts_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(lrePorts_p->portA), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(lrePorts_p->portB), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(lrePorts_p->danPortC), &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_rbInterlinkPorts_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC1), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC2), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC3), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)(rbInterlinkPorts_p->interlinkPortC4), &reqBuf_p, &rpcMsgSize);
  PutMac(lreMacAddress_p, &reqBuf_p, &rpcMsgSize);
  Put32(lreDupListResideMaxTime, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)statisticOptions, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLreMacAddress_non_blocking(
    sesID_t sesId,
    uint8_t* lreMacAddress_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreMacAddress_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  PutMac(lreMacAddress_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_SetSupMacAddress_non_blocking(
    sesID_t sesId,
    uint8_t* supMacAddress_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetSupMacAddress_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  PutMac(supMacAddress_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_GetSupMacAddress_non_blocking(
    sesID_t sesId,
    uint8_t* supMacAddress_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetSupMacAddress_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = supMacAddress_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((sizeof(uint8_t) * LRE_MAC_ADDR_LEN), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_SetLrePortAdminStateA_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLrePortAdminStateA_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)lrePortAdminStateA, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLrePortAdminStateB_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLrePortAdminStateB_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)lrePortAdminStateB, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLreDuplicateDiscard_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreDuplicateDiscard_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  Put32((uint32_t)lreDuplicateDiscard, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_SetCutThroughForward_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_cutThrough_t cutThrough,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetCutThroughForward_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)cutThrough, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_SetLreTransparentReception_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_transRecep_t lreTransparentReception,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreTransparentReception_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)lreTransparentReception, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLreEvaluateSupervision_non_blocking(
    sesID_t sesId,
    bool lreEvaluateSupervision,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreEvaluateSupervision_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)lreEvaluateSupervision, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLreNodesTableClear_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreNodesTableClear_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)lreNodesTableClear, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLreProxyNodeTableClear_non_blocking(
  sesID_t sesId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreProxyNodeTableClear_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)lreProxyNodeTblClr, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_SetLreDupListResideMaxTime_non_blocking(
    sesID_t sesId,
    uint32_t lreDupListResideMaxTime,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreDupListResideMaxTime_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(lreDupListResideMaxTime, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_AddVlanSupervisionFrame_non_blocking(
    sesID_t sesId,
    uint16_t portAVlanId,
    uint8_t portAVlanPcp,
    uint16_t portBVlanId,
    uint8_t portBVlanPcp,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_AddVlanSupervisionFrame_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // no pointer args
  dataStore_p->numArgs = 0; // So nothing in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put16(portAVlanId, &reqBuf_p, &rpcMsgSize);
  Put8(portAVlanPcp, &reqBuf_p, &rpcMsgSize);
  Put16(portBVlanId, &reqBuf_p, &rpcMsgSize);
  Put8(portBVlanPcp, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_GetLreStatus_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_lreStatus_t* lreStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetLreStatus_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = lreStatus_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(MIB_PRP_HSR_lreStatus_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_GetLreStatistics_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_lreStatistics_t* lreStatistics_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetLreStatistics_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = lreStatistics_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(MIB_PRP_HSR_lreStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_ClearLreStatistics_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_ClearLreStatistics_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}


static int32_t SES_GetLreNodesEntry_non_blocking(
    sesID_t sesId,
    uint32_t entryIndex,
    MIB_PRP_HSR_lreNodesEntry_t* lreNodesEntry_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetLreNodesEntry_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = lreNodesEntry_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(entryIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lreNodesEntry_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_GetLreProxyNodeEntry_non_blocking(
  sesID_t sesId,
  uint32_t entryIndex,
  MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetLreProxyNodeEntry_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // save pointer arg:
  dataStore_p->argStore_p[0] = lreProxyNodeEntry_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(entryIndex, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(MIB_PRP_HSR_lreProxyNodeEntry_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_LreXmitFrame_non_blocking(
    sesID_t sesId,
    int32_t frameLength,
    void *frame_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p;
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
  uint8_t *txBuf_p;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (frame_p == NULL)
    return RPC_ERROR;

  if (frameLength > SES_L2_MAX_LRE_FRAME_LENGTH)
    return SES_PARAM_ERROR;

  whatDataEntry_p = &SES_prpHsr_WhatDataArray[SES_LreXmitFrame_TargetOP_1];
  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  // no pointer arg:
  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)frameLength, &reqBuf_p, &rpcMsgSize);
  PutBv(frame_p, frameLength, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_GetHwDuplicateMode_non_blocking(
    sesID_t sesId,
    SES_mac_t port,
    MIB_PRP_HSR_dupDiscard_t *duplMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetHwDuplicateMode_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = duplMode_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)port, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_GetCutThroughForward_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_cutThrough_t* cutThrough_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetCutThroughForward_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = cutThrough_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(MIB_PRP_HSR_cutThrough_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
static int32_t SES_VerifyReduExecuting_non_blocking(
    sesID_t sesId,
    bool *executing_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_VerifyReduExecuting_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = executing_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_SetLreHsrMode_non_blocking(
    sesID_t sesId,
    MIB_PRP_HSR_operatingMode_t hsrMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetLreHsrMode_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  Put32((uint32_t)hsrMode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_SetHsrVlanId_non_blocking(
    sesID_t sesId,
    uint16_t hsrVlanId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_SetHsrVlanId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  Put32((uint32_t)hsrVlanId, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

static int32_t SES_GetHsrVlanId_non_blocking(
    sesID_t sesId,
    uint16_t* hsrVlanId_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_prpHsr_WhatDataArray[SES_GetHsrVlanId_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t* reqBuf_p;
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
  dataStore_p->argStore_p[0] = hsrVlanId_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32(sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_prpHsrServiceCode,
                       SES_PrpHsr_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}
