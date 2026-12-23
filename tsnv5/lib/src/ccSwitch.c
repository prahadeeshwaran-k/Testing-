/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "../h/ccPortApi.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"

#include "../h_stock/ccSmpServices.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccSmpEthFork.h"
#include "../h_stock/ccRpcDataTypes.h"
#include "../h_stock/ccRpcDefines.h"
#include "../h_stock/ccRpcClientProcess.h"
#include "../h_stock/ccRpcMacros.h"
#include "../h_stock/ccMxByteOrder.h"
#include "../h_stock/ccRouteLibrary.h"
#include "../h_stock/ccDebug.h"
#include "../h/ccEvent.h"
#include "../h_stock/ccSwitchCommon.h"
#include "../h/ccFirmwareUpdate.h"
#include "../h_stock/ccFirmwareUpdateInternal.h"

/* Force-link: 
 * are pulled transitively via ccApiSets.c -> RPC_supportedApiSets_g[]. */
#include "../h/ccStream.h"
#include "../h/ccScheduledTraffic.h"
#include "../h/ccSendList.h"
#include "../h/ccPsfp.h"
#include "../h/ccPrpHsr.h"
#include "../h/ccMrp.h"
#include "../h/ccIgmp.h"
#include "../h/ccVlan.h"
#include "../h/ccFrameApi.h"
#include "../h/ccFrer.h"
#include "../h/ccPreemption.h"
#include "../h/ccTimeSynchronization.h"
#include "../h/ccLogicalMac.h"
#include "../h/ccInterfaceManagement.h"


#ifndef SIGNATURE_TYPE_PRODUCTION
#include "../h_stock/CC_development_signed_symbols.h"
#endif

#define CC_MAC_SIZE       (6)

/* Address of bootloader appInfo structure in the image buffer */
#define CC_BL_APP_INFO_ADDR          (0x2144)

/* Address of security version within local fw image */
#define CC_SEC_VERS_INFO_ADDR        (0x000C)

/* Define ethertypes for common extended static route helpers */
#define ETHERTYPE_IPV4                (0x0800)
#define ETHERTYPE_IPV6                (0x86DD)

#define UDP_PROTOCOL                  0x11

#define IPV6_ADDR_SIZE                16

#define NUM_ROWS(x)                   (sizeof(x)/sizeof(x[0]))

extern CC_subscription_t g_ccRegisteredEvents[CC_maxEvents];

extern RPC_sem_t CC_txProtectionSem_g;
extern RPC_sem_t g_ccEventProtectionSem;

/*
 * Force-link dependency array for VxWorks VIP lazy-linker.
 * Referenced from Component Descriptor File (CDF) via:
 *   LINK_SYMS arrCCTsnLayerLink
 *
 * Transitive chain (via ccApiSets.c):
 *   arrCCTsnLayerLink -> 14 feature .c files -> ccApiSets.c -> all
 *   Data .c files (g_ccXxxDescData) -> all SMP callback .c files
 */
void *volatile arrCCTsnLayerLink[] = {
    (void *)CCAddStream,
    (void *)CCQbvGetGateParameters,
    (void *)CCSendListCreate,
    (void *)CCPSFPGetStats,
    (void *)CCPrpStart,
    (void *)CCMrpStart,
    (void *)CCIgmpEnable,
    (void *)CCSetVlanRxPcpMap,
    (void *)CCXmitFrame,
    (void *)CCTxPortSetTxXformEntry,
    (void *)CCPreemptSetSupport,
    (void *)CCPtpStart,
    (void *)CCAddLogicalMac,
    (void *)CCAddHwInterface,
};

static uint8_t initStatusFlag_g = false; //This holds initialization status


// Static Function Prototypes *************************************************
static int32_t CCGetLinkStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetMacAddressNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *addrBuf_p,
    int32_t len,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetMacAddressNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    const uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPhyConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_phyConfig_t *phyConfig_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetLinkPartnerAutoNegStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t* partnerAutoNegStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetPhyConfigNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    const CC_phyConfig_t *phyConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetPhyStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_phyAction_t phyCommand,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPhyStateNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_phyAction_t *phyCommand_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPortMediaInterfaceNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_miiMode_t *miiInterface_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCInitializePortsNonBlocking(
    ccID_t ccId,
    uint32_t portCount,
    const CC_portInit_t *initializePorts_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetGpioDirectionNonBlocking(
    ccID_t ccId,
    CC_gpioTimerSignal_t signal,
    const CC_gpioConfig_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetGpioOutNonBlocking(
    ccID_t ccId,
    CC_gpioTimerSignal_t signal,
    CC_gpioOutputLevel_t value,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetGpioTimerConfigNonBlocking(
    ccID_t ccId,
    CC_gpioTimerSignal_t signal,
    CC_gpioTimerConfig_t *config_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetGpioTimerConfigNonBlocking(
    ccID_t ccId,
    CC_gpioTimerSignal_t signal,
    const CC_gpioTimerConfig_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCReadPhyRegNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t regAddr,
    uint16_t *data_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCWritePhyRegNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint32_t regAddr,
    uint16_t data,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetFirmwareInfoNonBlocking(
    ccID_t ccId,
    CC_appInfo_t *firmwareInfo_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_statistic_t *stat_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCClearStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    const CC_statistic_t *stat_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCAddStaticTableEntryNonBlocking(
    ccID_t ccId,
    uint8_t *macAddr_p,
    uint16_t vlanId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCReadStaticTableEntryNonBlocking(
    ccID_t ccId,
    int index,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t *vlanID_p,
    uint16_t *vlanMask_p,
    int *sourceEntry_p,
    int *override_p,
    int *sourceOverride_p,
    int *hsrOrPrpSupervisory_p,
    CC_dynTblLookup_t *lookupType_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *danp_p,
    int *cutThrough_p,
    int *syntTimestamp_p,
    int *localTimestamp_p,
    CC_dynTblSeqMgmt_t *sequenceMgmt_p,
    int *rxSequenceSet_p,
    int *transmitFilter_p,
    int *receiveFilter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCAddStaticTableEntryExNonBlocking(
    ccID_t ccId,
    uint8_t lookupPriority,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t vlanId,
    uint16_t vlanMask,
    uint8_t sourceEntry,
    uint8_t override,
    uint8_t sourceOverride,
    uint8_t hsrOrPrpSupervisory,
    CC_dynTblLookup_t lookupType,
    uint8_t portMap,
    uint8_t sendToAE,
    uint8_t danp,
    uint8_t cutThrough,
    uint8_t syntTimestamp,
    uint8_t localTimestamp,
    CC_dynTblSeqMgmt_t sequenceMgmt,
    int rxSequenceSet,
    int transmitFilter,
    int receiveFilter,
    int32_t *index_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCRmStaticTableEntryNonBlocking(
    ccID_t ccId,
    uint8_t *macAddr_p,
    uint16_t vlanId,
    int32_t sourceEntry,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCRmStaticTableEntryByIndexNonBlocking(
    ccID_t ccId,
    int32_t index,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetDynamicTblAgeOutPeriodNonBlocking(
    ccID_t ccId,
    uint32_t ageOutMs,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetDynamicTblAgeOutPeriodNonBlocking(
    ccID_t ccId,
    uint32_t* ageOutMs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetDynTblEntryUsageNonBlocking(
    ccID_t ccId,
    uint16_t* entryCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetLearnModeNonBlocking(
    ccID_t ccId,
    CC_learningMode_t *mode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCReadDynamicTableNonBlocking(
    ccID_t ccId,
    int startIndex,
    int lastIndex,
    CC_dynTblEntry_t *dynTblEntry_p,
    uint16_t *validEntries_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFlushDynamicTableNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCFlushDynamicTableExNonBlocking(
    ccID_t ccId,
    bool all,
    uint8_t portMap,
    bool setAndOp,
    uint16_t vlanID,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetExtendedLookupEntryPortMapNonBlocking(
    ccID_t ccId,
    int routeNum,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetExtLookupRuleNonBlocking(
    ccID_t ccId,
    uint16_t ethertype,
    uint16_t *fieldOffsets_p,
    uint16_t *fieldSizes_p,
    int fieldCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCInstallExtLookupEntryNonBlocking(
    ccID_t ccId,
    uint16_t ethertype,
    int fieldCount,
    uint16_t *fieldOffsets_p,
    uint16_t *fieldSizes_p,
    uint8_t *fieldData_p,
    uint8_t *fieldMask_p,
    int txFilter,
    int rxFilter,
    int portMap,
    int saveSyntonized,
    int saveFreerunning,
    int cutThrough,
    int override,
    int srcOverride,
    int supervisory,
    int seqRecovery,
    int sequenceRecoveryMode,
    int *extendedTableIndex_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCUninstallExtLookupEntryNonBlocking(
    ccID_t ccId,
    int extendedTableIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCRemoveExtLookupRuleNonBlocking(
    ccID_t ccId,
    uint16_t ethertype,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetPhyDelaysNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int16_t *rxDelay_p,
    int16_t *txDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetInterfacesNonBlocking(
    ccID_t ccId,
    CC_interfaceDescriptor_t interfaceArray[],
    int32_t arrayLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSystemResetNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetMtuSizeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *size_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetMtuSizeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetStoreAndForwardMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetStoreAndForwardMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetRxPortMinFrameLengthNonBlocking(
    ccID_t ccId,
    CC_mac_t port,
    int32_t byteLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetUnicastMissReturnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *portMap_p,
    bool *cutThrough_p,
    uint8_t *lookupDone_p,
    uint8_t *txFilter_p,
    bool *txFilterValid_p,
    uint8_t *rxFilter_p,
    bool *rxFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetUnicastMissReturnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t portMap,
    bool cutThrough,
    uint8_t lookupDone,
    uint8_t txFilter,
    bool txFilterValid,
    uint8_t rxFilter,
    bool rxFilterValid,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetMulticastMissReturnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *portMap_p,
    bool *cutThrough_p,
    uint8_t *lookupDone_p,
    uint8_t *txFilter_p,
    bool *txFilterValid_p,
    uint8_t *rxFilter_p,
    bool *rxFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetMulticastMissReturnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t portMap,
    bool cutThrough,
    uint8_t lookupDone,
    uint8_t txFilter,
    bool txFilterValid,
    uint8_t rxFilter,
    bool rxFilterValid,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSet1588TimerNonBlocking(
    ccID_t ccId,
    CC_timer_t timer,
    uint32_t nsec,
    uint32_t sec,
    bool updateOnlyPortTimers,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetPortTimerNonBlocking(
    ccID_t ccId,
    CC_portTimer_t portTimer,
    CC_timer_t timer,
    uint32_t nsec,
    uint32_t sec,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetGpioDriveStrengthNonBlocking(
    ccID_t ccId,
    CC_typeDriveSignal_t signalType,
    CC_gpioSignal_t signal,
    CC_driveStrength_t *strength_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetGpioDriveStrengthNonBlocking(
    ccID_t ccId,
    CC_typeDriveSignal_t signalType,
    CC_gpioSignal_t signal,
    CC_driveStrength_t strength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetRxDelayNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_dllMode_t rxDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetTxDelayNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_dllMode_t txDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetRxDelayNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_dllMode_t *rxDelayMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCGetTxDelayNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_dllMode_t *txDelayMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetRxPortLookupModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t lookupMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetRxPortLookupModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *lookupMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCSetCutThroughMinByteCountNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t minByteCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetCutThroughMinByteCountNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *minByteCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCCheckSecurityVersionNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCUpdateSecurityVersionNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t CCGetExtendedStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_extendedStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCClearExtendedStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    const CC_extendedStatistics_t* stat_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t CCSetBufferUsageNotificationLimitNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int32_t percentUtilization,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
*
*/
int32_t CCInit(void)
{
  //RPC_sem_t rebootSem;
  int32_t retVal = CC_PORT_OK;
  uint8_t i = 0;

  /* Check if already initialized to avoid reinitialization */
#if 1
  if (initStatusFlag_g == true) {
    return CC_PORT_OK;
  }
#endif
  
  /* Initialize g_ccRegisteredEvents for CC_maxEvents */
  for (i = 0; i < CC_maxEvents; i++) {
    g_ccRegisteredEvents[i].eventId = CC_lastEvent;
    g_ccRegisteredEvents[i].subscriptions_p = NULL;
  }

  /* Create state protection semaphores for driver */
  if (CC_txProtectionSem_g == NULL) {
    CC_txProtectionSem_g = CCPortCreateSemaphore(1, 1);
    if (CC_txProtectionSem_g == NULL)
    {
    	printf("\n\tLevel -1 ");
      return CC_PORT_ERROR;
    }
  }

  if (g_ccEventProtectionSem == NULL) {
    g_ccEventProtectionSem = CCPortCreateSemaphore(1, 1);
    if (g_ccEventProtectionSem == NULL)
    {
    	printf("\n\tLevel -2 ");
      return CC_PORT_ERROR;
    }
  }

#ifndef SIGNATURE_TYPE_PRODUCTION
  /* Move development signature data into standard symbol */
  CC_SetImageSignatureTypeToDev();
#endif

  retVal = CCRouteInit();
  if (retVal != CC_ROUTE_OK) {
	  printf("\n\tLevel -3 ");
    return (retVal);
  }

  retVal = CCSmpInit();
  if ((retVal != CC_PORT_OK) && (retVal != CC_PORT_ALREADY_INITIALIZED)){
	  printf("\n\tLevel -4 ");
    return CC_PORT_ERROR;
  }

  retVal = CCSmpForkInit();
  if ((retVal != CC_PORT_OK) && (retVal != SMP_FORK_ALREADY_INITIALIZED)){
	  printf("\n\tLevel -5 ");
	  return CC_PORT_ERROR;
  }

  retVal = CCRpcInitApiSets();
  if ((retVal != CC_PORT_OK) && (retVal != CC_PORT_ALREADY_INITIALIZED)){
	  printf("\n\tLevel -6 ");
	  return CC_PORT_ERROR;
  }

  retVal = CCImageTransferInit();
  if (retVal != CC_PORT_OK) {
	  printf("\n\tLevel -7 ");
    return CC_PORT_ERROR;
  }

  /* If everything is OK, set the init flag to avoid reinitialization */
  if (retVal == CC_OK) {
    initStatusFlag_g = true;
  }

  return retVal;
}

/**
*
*/
int32_t CCGetBootloaderFirmwareInfo(CC_appInfo_t* firmwareInfo_p,
                                      int32_t size)
{
  int8_t rv = CC_OK;

  if ((firmwareInfo_p == NULL) || (size < (int32_t)sizeof(CC_appInfo_t))) {
    DBG_ERROR("Invalid param\n");
    return CC_PARAM_ERROR;
  }

#ifndef LINK_FIRMWARE_ARRAY
#ifdef SIGNATURE_TYPE_PRODUCTION
  memcpy(firmwareInfo_p, &g_ccBootloaderAppInfo, sizeof(*firmwareInfo_p));
#else
  memcpy(firmwareInfo_p, &g_ccBootloaderAppInfoDev, sizeof(*firmwareInfo_p));
#endif
#else
  if (g_ccBootloaderLength < CC_BL_APP_INFO_ADDR + sizeof(*firmwareInfo_p))
    return CC_ERROR;
  memcpy(firmwareInfo_p, &g_ccBootloader[CC_BL_APP_INFO_ADDR], sizeof(*firmwareInfo_p));
  CCMxDecodeAppInfo(firmwareInfo_p);
#endif

  return rv;
}

/**
*
*/
int32_t CCGetLinkState(CC_mac_t mac)
{
  return CCMxGetLinkState(DEFAULT_CC_DEVICE_ID, mac);
}

/**
*
*/
int32_t CCGetMacAddress(CC_mac_t mac, uint8_t *addrBuf_p, int32_t len)
{
  return CCMxGetMacAddress(DEFAULT_CC_DEVICE_ID, mac, addrBuf_p, len);
}

/**
*
*/
int32_t CCSetMacAddress(CC_mac_t mac, const uint8_t *addrBuf_p)
{
  return CCMxSetMacAddress(DEFAULT_CC_DEVICE_ID, mac, addrBuf_p);
}

/**
*
*/
int32_t CCGetPhyConfig(CC_mac_t mac,
                         CC_phyConfig_t *phyConfig_p,
                         int32_t size)
{
  return CCMxGetPhyConfig(DEFAULT_CC_DEVICE_ID, mac, phyConfig_p, size);
}

/**
*
*/
int32_t CCGetLinkPartnerAutoNegStatus(CC_mac_t mac,
                                        uint8_t* partnerAutoNegStatus_p)
{
  return CCMxGetLinkPartnerAutoNegStatus(DEFAULT_CC_DEVICE_ID,
                                            mac,
                                            partnerAutoNegStatus_p);
}

/**
*
*/
int32_t CCSetPhyConfig(CC_mac_t mac, const CC_phyConfig_t *phyConfig_p)
{
  return CCMxSetPhyConfig(DEFAULT_CC_DEVICE_ID, mac, phyConfig_p);
}

/**
*
*/
int32_t CCSetPhyState(CC_mac_t mac, CC_phyAction_t phyCommand)
{
  return CCMxSetPhyState(DEFAULT_CC_DEVICE_ID, mac, phyCommand);
}

/**
*
*/
int32_t CCGetPhyState(CC_mac_t mac, CC_phyAction_t *phyCommand_p)
{
  return CCMxGetPhyState(DEFAULT_CC_DEVICE_ID, mac, phyCommand_p);
}

/**
*
*/
int32_t CCGetPortMediaInterface(CC_mac_t mac,
                                  CC_miiMode_t *miiInterface_p)
{
  return CCMxGetPortMediaInterface(DEFAULT_CC_DEVICE_ID,
                                      mac,
                                      miiInterface_p);
}

/**
*
*/
int32_t CCInitializePorts(uint32_t portCount, const CC_portInit_t *initializePorts_p)
{
  return CCMxInitializePorts(DEFAULT_CC_DEVICE_ID,
                                portCount,
                                initializePorts_p);
}

/**
*
*/
int32_t CCSetGpioDirection(CC_gpioTimerSignal_t signal,
                             const CC_gpioConfig_t *config_p)
{
  return CCMxSetGpioDirection(DEFAULT_CC_DEVICE_ID, signal, config_p);
}

/**
*
*/
int32_t CCSetGpioOut(CC_gpioTimerSignal_t signal,
                       CC_gpioOutputLevel_t value)
{
  return CCMxSetGpioOut(DEFAULT_CC_DEVICE_ID, signal, value);
}

/**
*
*/
int32_t CCGetGpioTimerConfig(CC_gpioTimerSignal_t signal,
                               CC_gpioTimerConfig_t *config_p,
                               int32_t size)
{
  return CCMxGetGpioTimerConfig(DEFAULT_CC_DEVICE_ID,
                                   signal,
                                   config_p,
                                   size);
}

/**
*
*/
int32_t CCSetGpioTimerConfig(CC_gpioTimerSignal_t signal,
                               const CC_gpioTimerConfig_t *config_p)
{
  return CCMxSetGpioTimerConfig(DEFAULT_CC_DEVICE_ID, signal, config_p);
}

/**
*
*/
int32_t CCReadPhyReg(CC_mac_t mac, uint32_t regAddr, uint16_t *data_p)
{
  return CCMxReadPhyReg(DEFAULT_CC_DEVICE_ID, mac, regAddr, data_p);
}

/**
*
*/
int32_t CCWritePhyReg(CC_mac_t mac, uint32_t regAddr, uint16_t data)
{
  return CCMxWritePhyReg(DEFAULT_CC_DEVICE_ID, mac, regAddr, data);
}

/**
*
*/
int32_t CCGetFirmwareInfo(CC_appInfo_t *firmwareInfo_p, int32_t size)
{
  return CCMxGetFirmwareInfo(DEFAULT_CC_DEVICE_ID, firmwareInfo_p, size);
}

/**
*
*/
int32_t CCGetStatistics(CC_mac_t mac, CC_statistic_t *stat_p, int32_t size)
{
  return CCMxGetStatistics(DEFAULT_CC_DEVICE_ID, mac, stat_p, size);
}

/**
*
*/
int32_t CCClearStatistics(CC_mac_t mac, const CC_statistic_t *stat_p)
{
  return CCMxClearStatistics(DEFAULT_CC_DEVICE_ID, mac, stat_p);
}

/**
*
*/
int32_t CCAddStaticTableEntry(uint8_t *macAddr_p,
                                uint16_t vlanId,
                                uint8_t portMap)
{
  return CCMxAddStaticTableEntry(DEFAULT_CC_DEVICE_ID,
                                    macAddr_p,
                                    vlanId,
                                    portMap);
}

/**
*
*/
int32_t CCReadStaticTableEntry(int index,
                                 uint8_t *macAddr_p,
                                 uint8_t *macMask_p,
                                 uint16_t *vlanID_p,
                                 uint16_t *vlanMask_p,
                                 int *sourceEntry_p,
                                 int *override_p,
                                 int *sourceOverride_p,
                                 int *hsrOrPrpSupervisory_p,
                                 CC_dynTblLookup_t *lookupType_p,
                                 uint8_t *portMap_p,
                                 int *sendToAE_p,
                                 int *danp_p,
                                 int *cutThrough_p,
                                 int *syntTimestamp_p,
                                 int *localTimestamp_p,
                                 CC_dynTblSeqMgmt_t *sequenceMgmt_p,
                                 int *rxSequenceSet_p,
                                 int *transmitFilter_p,
                                 int *receiveFilter_p)
{
  return CCMxReadStaticTableEntry(DEFAULT_CC_DEVICE_ID,
                                     index,
                                     macAddr_p,
                                     macMask_p,
                                     vlanID_p,
                                     vlanMask_p,
                                     sourceEntry_p,
                                     override_p,
                                     sourceOverride_p,
                                     hsrOrPrpSupervisory_p,
                                     lookupType_p,
                                     portMap_p,
                                     sendToAE_p,
                                     danp_p,
                                     cutThrough_p,
                                     syntTimestamp_p,
                                     localTimestamp_p,
                                     sequenceMgmt_p,
                                     rxSequenceSet_p,
                                     transmitFilter_p,
                                     receiveFilter_p);
}

/**
*
*/
int32_t CCAddStaticTableEntryEx(uint8_t lookupPriority,
                                  uint8_t *macAddr_p,
                                  uint8_t *macMask_p,
                                  uint16_t vlanId,
                                  uint16_t vlanMask,
                                  uint8_t sourceEntry,
                                  uint8_t override,
                                  uint8_t sourceOverride,
                                  uint8_t hsrOrPrpSupervisory,
                                  CC_dynTblLookup_t lookupType,
                                  uint8_t portMap,
                                  uint8_t sendToAE,
                                  uint8_t danp,
                                  uint8_t cutThrough,
                                  uint8_t syntTimestamp,
                                  uint8_t localTimestamp,
                                  CC_dynTblSeqMgmt_t sequenceMgmt,
                                  int rxSequenceSet,
                                  int transmitFilter,
                                  int receiveFilter,
                                  int32_t *index_p)
{
  return CCMxAddStaticTableEntryEx(DEFAULT_CC_DEVICE_ID,
                                      lookupPriority,
                                      macAddr_p,
                                      macMask_p,
                                      vlanId,
                                      vlanMask,
                                      sourceEntry,
                                      override,
                                      sourceOverride,
                                      hsrOrPrpSupervisory,
                                      lookupType,
                                      portMap,
                                      sendToAE,
                                      danp,
                                      cutThrough,
                                      syntTimestamp,
                                      localTimestamp,
                                      sequenceMgmt,
                                      rxSequenceSet,
                                      transmitFilter,
                                      receiveFilter,
                                      index_p);
}

/**
*
*/
int32_t CCRmStaticTableEntry(uint8_t *macAddr_p, uint16_t vlanId, int32_t sourceEntry)
{
  return CCMxRmStaticTableEntry(DEFAULT_CC_DEVICE_ID, macAddr_p, vlanId, sourceEntry);
}

/**
*
*/
int32_t CCRmStaticTableEntryByIndex(int32_t index)
{
  return CCMxRmStaticTableEntryByIndex(DEFAULT_CC_DEVICE_ID, index);
}

/**
*
*/
int32_t CCSetDynamicTblAgeOutPeriod(uint32_t ageOutMs)
{
  return CCMxSetDynamicTblAgeOutPeriod(DEFAULT_CC_DEVICE_ID, ageOutMs);
}

/**
 * Get the dynamic table age out period
 */
int32_t CCGetDynamicTblAgeOutPeriod(uint32_t *ageOutMs_p)
{
  return CCMxGetDynamicTblAgeOutPeriod(DEFAULT_CC_DEVICE_ID, ageOutMs_p);
}

/**
*
*/
int32_t CCReadDynamicTable(int startIndex,
                             int lastIndex,
                             CC_dynTblEntry_t *dynTblEntry_p,
                             uint16_t *validEntries_p)
{
  return CCMxReadDynamicTable(DEFAULT_CC_DEVICE_ID,
                                 startIndex,
                                 lastIndex,
                                 dynTblEntry_p,
                                 validEntries_p);
}

/**
*
*/
int32_t CCFlushDynamicTable(void)
{
  return CCMxFlushDynamicTable(DEFAULT_CC_DEVICE_ID);
}

/**
*
*/
int32_t CCFlushDynamicTableEx(bool all,
                                uint8_t portMap,
                                bool setAndOp,
                                uint16_t vlanID)
{
  return CCMxFlushDynamicTableEx(DEFAULT_CC_DEVICE_ID,
                                    all,
                                    portMap,
                                    setAndOp,
                                    vlanID);
}

int32_t CCAddExtendedStaticRouteSimple(uint16_t ethertype,
                                          uint8_t *data_p,
                                          uint8_t *mask_p,
                                          int txFilter,
                                          int rxFilter,
                                          int portMap,
                                          int saveSyntonized,
                                          int saveFreerunning,
                                          int cutThrough,
                                          int override,
                                          int srcOverride,
                                          int supervisory,
                                          int seqRecovery,
                                          int sequenceRecoveryMode,
                                          int *routeNum_p)
{
  return CCMxAddExtendedStaticRouteSimple(DEFAULT_CC_DEVICE_ID,
                                              ethertype,
                                              data_p,
                                              mask_p,
                                              txFilter,
                                              rxFilter,
                                              portMap,
                                              saveSyntonized,
                                              saveFreerunning,
                                              cutThrough,
                                              override,
                                              srcOverride,
                                              supervisory,
                                              seqRecovery,
                                              sequenceRecoveryMode,
                                              routeNum_p);
}

int32_t CCAddExtendedStaticRouteIPv4TcpUdp(uint8_t dscp,
                                              uint8_t nextProto,
                                              uint32_t srcIpAddr,
                                              uint32_t dstIpAddr,
                                              uint16_t srcPort,
                                              uint16_t dstPort,
                                              int txFilter,
                                              int rxFilter,
                                              int portMap,
                                              int saveSyntonized,
                                              int saveFreerunning,
                                              int cutThrough,
                                              int override,
                                              int srcOverride,
                                              int supervisory,
                                              int seqRecovery,
                                              int sequenceRecoveryMode,
                                              int *routeNum_p)
{
  return CCMxAddExtendedStaticRouteIPv4TcpUdp(DEFAULT_CC_DEVICE_ID,
                                                  dscp,
                                                  nextProto,
                                                  srcIpAddr,
                                                  dstIpAddr,
                                                  srcPort,
                                                  dstPort,
                                                  txFilter,
                                                  rxFilter,
                                                  portMap,
                                                  saveSyntonized,
                                                  saveFreerunning,
                                                  cutThrough,
                                                  override,
                                                  srcOverride,
                                                  supervisory,
                                                  seqRecovery,
                                                  sequenceRecoveryMode,
                                                  routeNum_p);
}

int32_t CCAddExtendedStaticRouteIPv6TcpUdp(uint8_t diffSer,
                                              uint8_t nextHeader,
                                              uint8_t *srcIpAddr_p,
                                              uint8_t *dstIpAddr_p,
                                              uint16_t srcPort,
                                              uint16_t dstPort,
                                              int txFilter,
                                              int rxFilter,
                                              int portMap,
                                              int saveSyntonized,
                                              int saveFreerunning,
                                              int cutThrough,
                                              int override,
                                              int srcOverride,
                                              int supervisory,
                                              int seqRecovery,
                                              int sequenceRecoveryMode,
                                              int *routeNum_p)
{
  return CCMxAddExtendedStaticRouteIPv6TcpUdp(DEFAULT_CC_DEVICE_ID,
                                                  diffSer,
                                                  nextHeader,
                                                  srcIpAddr_p,
                                                  dstIpAddr_p,
                                                  srcPort,
                                                  dstPort,
                                                  txFilter,
                                                  rxFilter,
                                                  portMap,
                                                  saveSyntonized,
                                                  saveFreerunning,
                                                  cutThrough,
                                                  override,
                                                  srcOverride,
                                                  supervisory,
                                                  seqRecovery,
                                                  sequenceRecoveryMode,
                                                  routeNum_p);
}

int32_t CCSetExtendedLookupEntryPortMap(int routeNum, uint8_t portMap) {
  return CCMxSetExtendedLookupEntryPortMap(DEFAULT_CC_DEVICE_ID, routeNum, portMap);
}

int32_t CCSetExtLookupRule(uint16_t ethertype,
                             uint16_t *fieldOffsets_p,
                             uint16_t *fieldSizes_p,
                             int fieldCount)
{
  return CCMxSetExtLookupRule(DEFAULT_CC_DEVICE_ID,
                                 ethertype,
                                 fieldOffsets_p,
                                 fieldSizes_p,
                                 fieldCount);
}

int32_t CCInstallExtLookupEntry(uint16_t ethertype,
                                  int fieldCount,
                                  uint16_t *fieldOffsets_p,
                                  uint16_t *fieldSizes_p,
                                  uint8_t *fieldData_p,
                                  uint8_t *fieldMask_p,
                                  int txFilter,
                                  int rxFilter,
                                  int portMap,
                                  int saveSyntonized,
                                  int saveFreerunning,
                                  int cutThrough,
                                  int override,
                                  int srcOverride,
                                  int supervisory,
                                  int seqRecovery,
                                  int sequenceRecoveryMode,
                                  int *extendedTableIndex_p)
{
  return CCMxInstallExtLookupEntry(DEFAULT_CC_DEVICE_ID,
                                      ethertype,
                                      fieldCount,
                                      fieldOffsets_p,
                                      fieldSizes_p,
                                      fieldData_p,
                                      fieldMask_p,
                                      txFilter,
                                      rxFilter,
                                      portMap,
                                      saveSyntonized,
                                      saveFreerunning,
                                      cutThrough,
                                      override,
                                      srcOverride,
                                      supervisory,
                                      seqRecovery,
                                      sequenceRecoveryMode,
                                      extendedTableIndex_p);
}

int32_t CCUninstallExtLookupEntry(int extendedTableIndex)
{
  return CCMxUninstallExtLookupEntry(DEFAULT_CC_DEVICE_ID,
                                        extendedTableIndex);
}

int32_t CCRemoveExtLookupRule(uint16_t ethertype)
{
  return CCMxRemoveExtLookupRule(DEFAULT_CC_DEVICE_ID,
                                    ethertype);
}

/**
*
*/
int32_t CCGetPhyDelays(CC_mac_t mac,
                         int16_t *rxDelay_p,
                         int16_t *txDelay_p)
{
  return CCMxGetPhyDelays(DEFAULT_CC_DEVICE_ID,
                             mac,
                             rxDelay_p,
                             txDelay_p);
}

/**
*
*/
int32_t CCGetInterfaces(CC_interfaceDescriptor_t interfaceArray[],
                          int32_t arrayLength)
{
  return CCMxGetInterfaces(DEFAULT_CC_DEVICE_ID,
                              interfaceArray,
                              arrayLength);
}

/**
*  CCSystemReset
*/
int32_t CCSystemReset(void)
{
  return CCMxSystemReset(DEFAULT_CC_DEVICE_ID);
}

/**
*
*/
int32_t CCGetMtuSize(CC_mac_t mac, uint16_t *size_p)
{
  return CCMxGetMtuSize(DEFAULT_CC_DEVICE_ID, mac, size_p);
}

/**
*
*/
int32_t CCSetMtuSize(CC_mac_t mac, uint16_t size)
{
  return CCMxSetMtuSize(DEFAULT_CC_DEVICE_ID, mac, size);
}

/**
 * Get the Store-and-Forward Mask for a port
 */
int32_t CCGetStoreAndForwardMask(CC_mac_t mac,
                                   CC_queueFrameSwitching_t *mask_p)
{
  return CCMxGetStoreAndForwardMask(DEFAULT_CC_DEVICE_ID, mac, mask_p);
}

/**
 * Set the Store-and-Forward Mask for a port
 */
int32_t CCSetStoreAndForwardMask(CC_mac_t mac,
                                   CC_queueFrameSwitching_t *mask_p)
{
  return CCMxSetStoreAndForwardMask(DEFAULT_CC_DEVICE_ID, mac, mask_p);
}

/**
* Get the unicast miss return
*/
int32_t CCGetUnicastMissReturn(CC_mac_t mac,
                                 uint16_t *portMap_p,
                                 bool *cutThrough_p,
                                 uint8_t *lookupDone_p,
                                 uint8_t *txFilter_p,
                                 bool *txFilterValid_p,
                                 uint8_t *rxFilter_p,
                                 bool *rxFilterValid_p)
{
  return CCMxGetUnicastMissReturn(DEFAULT_CC_DEVICE_ID,
                                     mac,
                                     portMap_p,
                                     cutThrough_p,
                                     lookupDone_p,
                                     txFilter_p,
                                     txFilterValid_p,
                                     rxFilter_p,
                                     rxFilterValid_p);
}

/**
* Set the unicast miss return
*/
int32_t CCSetUnicastMissReturn(CC_mac_t mac,
                                 uint16_t portMap,
                                 bool cutThrough,
                                 uint8_t lookupDone,
                                 uint8_t txFilter,
                                 bool txFilterValid,
                                 uint8_t rxFilter,
                                 bool rxFilterValid)
{
  return CCMxSetUnicastMissReturn(DEFAULT_CC_DEVICE_ID,
                                     mac,
                                     portMap,
                                     cutThrough,
                                     lookupDone,
                                     txFilter,
                                     txFilterValid,
                                     rxFilter,
                                     rxFilterValid);
}

/**
* Get the multicast miss return
*/
int32_t CCGetMulticastMissReturn(CC_mac_t mac,
                                   uint16_t *portMap_p,
                                   bool *cutThrough_p,
                                   uint8_t *lookupDone_p,
                                   uint8_t *txFilter_p,
                                   bool *txFilterValid_p,
                                   uint8_t *rxFilter_p,
                                   bool *rxFilterValid_p)
{
  return CCMxGetMulticastMissReturn(DEFAULT_CC_DEVICE_ID,
                                       mac,
                                       portMap_p,
                                       cutThrough_p,
                                       lookupDone_p,
                                       txFilter_p,
                                       txFilterValid_p,
                                       rxFilter_p,
                                       rxFilterValid_p);
}

/**
* Set the multicast miss return
*/
int32_t CCSetMulticastMissReturn(CC_mac_t mac,
                                   uint16_t portMap,
                                   bool cutThrough,
                                   uint8_t lookupDone,
                                   uint8_t txFilter,
                                   bool txFilterValid,
                                   uint8_t rxFilter,
                                   bool rxFilterValid)
{
  return CCMxSetMulticastMissReturn(DEFAULT_CC_DEVICE_ID,
                                       mac,
                                       portMap,
                                       cutThrough,
                                       lookupDone,
                                       txFilter,
                                       txFilterValid,
                                       rxFilter,
                                       rxFilterValid);
}

/**
 * Get the dynamic table entries count
 */
int32_t CCGetDynTblEntryUsage(uint16_t *entryCount_p)
{
  return CCMxGetDynTblEntryUsage(DEFAULT_CC_DEVICE_ID, entryCount_p);
}

int32_t CCGetLearnMode(CC_learningMode_t *mode_p)
{
  return CCMxGetLearnMode(DEFAULT_CC_DEVICE_ID, mode_p);
}

int32_t CCSetRxPortMinFrameLength(
    CC_mac_t port,
    int32_t byteLength)
{
  return CCMxSetRxPortMinFrameLength(DEFAULT_CC_DEVICE_ID,
                                        port,
                                        byteLength);
}

int32_t CCGetGpioDriveStrength(
    CC_typeDriveSignal_t signalType,
    CC_gpioSignal_t signal,
    CC_driveStrength_t *strength_p)
{
  return CCMxGetGpioDriveStrength(DEFAULT_CC_DEVICE_ID,
                                     signalType,
                                     signal,
                                     strength_p);
}

int32_t CCSetGpioDriveStrength(
    CC_typeDriveSignal_t signalType,
    CC_gpioSignal_t signal,
	CC_driveStrength_t strength)
{
  return CCMxSetGpioDriveStrength(DEFAULT_CC_DEVICE_ID,
                                     signalType,
                                     signal,
                                     strength);
}

int32_t CCSetRxDelay(CC_mac_t mac, CC_dllMode_t rxDelayMode)
{
  return CCMxSetRxDelay(DEFAULT_CC_DEVICE_ID,
                           mac,
                           rxDelayMode);
}

int32_t CCSetTxDelay(CC_mac_t mac, CC_dllMode_t txDelayMode)
{
  return CCMxSetTxDelay(DEFAULT_CC_DEVICE_ID,
                           mac,
                           txDelayMode);
}

int32_t CCGetRxDelay(CC_mac_t mac, CC_dllMode_t *rxDelayMode_p)
{
  return CCMxGetRxDelay(DEFAULT_CC_DEVICE_ID,
                           mac,
                           rxDelayMode_p);
}

int32_t CCGetTxDelay(CC_mac_t mac, CC_dllMode_t *txDelayMode_p)
{
  return CCMxGetTxDelay(DEFAULT_CC_DEVICE_ID,
                           mac,
                           txDelayMode_p);
}

int32_t CCSetRxPortLookupMode(CC_mac_t mac,
                                uint8_t lookupMode)
{
  return CCMxSetRxPortLookupMode(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    lookupMode);
}

int32_t CCGetRxPortLookupMode(CC_mac_t mac,
                                uint8_t *lookupMode_p)
{
  return CCMxGetRxPortLookupMode(DEFAULT_CC_DEVICE_ID,
                                    mac,
                                    lookupMode_p);
}

int32_t CCSetCutThroughMinByteCount(CC_mac_t mac,
                                      uint8_t minByteCount)
{
  return CCMxSetCutThroughMinByteCount(DEFAULT_CC_DEVICE_ID,
                                          mac,
                                          minByteCount);
}

int32_t CCGetCutThroughMinByteCount(CC_mac_t mac,
                                      uint8_t *minByteCount_p)
{
  return CCMxGetCutThroughMinByteCount(DEFAULT_CC_DEVICE_ID,
                                          mac,
                                          minByteCount_p);
}

int32_t CCCheckSecurityVersion(void)
{
  return CCMxCheckSecurityVersion(DEFAULT_CC_DEVICE_ID);
}

int32_t CCUpdateSecurityVersion(void)
{
  return CCMxUpdateSecurityVersion(DEFAULT_CC_DEVICE_ID);
}

int32_t CCGetSecurityVersionInfo(uint32_t *versionInfo_p)
{
  return CCMxGetSecurityVersionInfo(versionInfo_p);
}

int32_t CCMxGetSecurityVersionInfo(uint32_t *versionInfo_p)
{
  if (versionInfo_p == NULL) {
    return CC_PARAM_ERROR;
  }

  #ifndef LINK_FIRMWARE_ARRAY
    *versionInfo_p = 0;
    return CC_UNKNOWN;
  #else
    if (g_ccFirmwareLength < CC_SEC_VERS_INFO_ADDR + sizeof(*versionInfo_p))
      return CC_ERROR;
    uint8_t *version = &g_ccFirmware[CC_SEC_VERS_INFO_ADDR];
    *versionInfo_p = Pull32(&version);
  #endif

  return CC_OK;
}

/**
 * Get the extended statistics for a port
 */
int32_t CCGetExtendedStatistics(CC_mac_t mac,
                                  CC_extendedStatistics_t *stats_p)
{
  return CCMxGetExtendedStatistics(DEFAULT_CC_DEVICE_ID, mac, stats_p);
}

/**
 * Clear the extended statistics for a port
 */
int32_t CCClearExtendedStatistics(CC_mac_t mac,
                                    const CC_extendedStatistics_t* stat_p)
{
  return CCMxClearExtendedStatistics(DEFAULT_CC_DEVICE_ID, mac, stat_p);
}

/**
 * Set the buffer usage notification limit for a port
 */
int32_t CCSetBufferUsageNotificationLimit(CC_mac_t mac,
                                            int32_t percentUtilization)
{
  return CCMxSetBufferUsageNotificationLimit(DEFAULT_CC_DEVICE_ID,
                                                mac,
                                                percentUtilization);
}

/**
*
*/
int32_t CCMxGetLinkState(ccID_t ccId, CC_mac_t mac)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLinkStateNonBlocking(ccId,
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
int32_t CCMxGetMacAddress(ccID_t ccId,
                             CC_mac_t mac,
                             uint8_t *addrBuf_p,
                             int32_t len)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetMacAddressNonBlocking(ccId,
                                      mac,
                                      addrBuf_p,
                                      len,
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
int32_t CCMxSetMacAddress(ccID_t ccId,
                             CC_mac_t mac,
                             const uint8_t *addrBuf_p)
{
  int rv = CC_PORT_OK;
  int intfId = CCRouteGetInterfaceFromSesId(ccId);
  int32_t retVal = CC_PORT_ERROR;
  uint8_t prevDevMacAddr[6];

  if (intfId < CC_ROUTE_OK) {
    return intfId;
  }

	if (mac == CC_macPrimary) {
    // The primary MAC is updated, store the current device MAC address
    memcpy(prevDevMacAddr, CCRouteGetDeviceMac(ccId), CC_MAC_SIZE);
    // Add new filter entry
    rv = CCRouteUpdateFilter(intfId,
                                (uint8_t *)addrBuf_p,
                                0, // ethertype
                                CC_PORT_filterOperationAddSrcMac);
    if (rv != CC_ROUTE_OK) {
      return CC_PORT_ERROR;
    }
  }

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetMacAddressNonBlocking(ccId,
                                      mac,
                                      addrBuf_p,
                                      NULL,
                                      sem,
                                      &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_OK) {
      // success -- response message received
      if (mac == CC_macPrimary) {
        // Remove old filter entry only if the new MAC address is different
        if ((memcmp(addrBuf_p, prevDevMacAddr, CC_MAC_SIZE)) != 0) {
          rv = CCRouteUpdateFilter(intfId,
                                      prevDevMacAddr,
                                      0, // ethertype
                                      CC_PORT_filterOperationRemoveSrcMac);
          if (rv != CC_ROUTE_OK) {
            CCRpcReturnPoolSem(sem);
            return CC_PORT_ERROR;
          }
        }
        CCRouteSetDeviceMac(ccId,(uint8_t *)addrBuf_p);
      }
    } else if (rv == CC_PORT_TIMEOUT) {
      if (mac == CC_macPrimary) {
      // response timeout/error. Remove previously added filter entry
        rv = CCRouteUpdateFilter(intfId,
                                   (uint8_t *)addrBuf_p,
                                   0, // ethertype
                                   CC_PORT_filterOperationRemoveSrcMac);
        if (rv != CC_ROUTE_OK) {
          CCRpcReturnPoolSem(sem);
          return CC_PORT_ERROR;
        }
      }
      retVal = CC_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  CCRpcReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
int32_t CCMxGetPhyConfig(ccID_t ccId,
                            CC_mac_t mac,
                            CC_phyConfig_t *phyConfig_p,
                            int32_t size)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  if (phyConfig_p == NULL || size < (int32_t)sizeof(*phyConfig_p))
    return CC_PORT_INVALID_PARAM;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPhyConfigNonBlocking(ccId,
                                     mac,
                                     phyConfig_p,
                                     size,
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

  if (retVal == CC_PORT_OK) {
    phyConfig_p->type = _SWAP32(phyConfig_p->type);
    phyConfig_p->autoNegEnable = _SWAP32(phyConfig_p->autoNegEnable);
    phyConfig_p->speed = _SWAP32(phyConfig_p->speed);
    phyConfig_p->duplexMode = _SWAP32(phyConfig_p->duplexMode);
    phyConfig_p->crossover = _SWAP32(phyConfig_p->crossover);
  }
  return retVal;
}

/**
*
*/
int32_t CCMxGetLinkPartnerAutoNegStatus(ccID_t ccId,
                                           CC_mac_t mac,
                                           uint8_t* partnerAutoNegStatus_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLinkPartnerAutoNegStatusNonBlocking(ccId,mac,
                                                    partnerAutoNegStatus_p,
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
int32_t CCMxSetPhyConfig(ccID_t ccId,
                            CC_mac_t mac,
                            const CC_phyConfig_t *phyConfig_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetPhyConfigNonBlocking(ccId,
                                     mac,
                                     phyConfig_p,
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
int32_t CCMxSetPhyState(ccID_t ccId,
                           CC_mac_t mac,
                           CC_phyAction_t phyCommand)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetPhyStateNonBlocking(ccId,
                                    mac,
                                    phyCommand,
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
int32_t CCMxGetPhyState(ccID_t ccId,
                           CC_mac_t mac,
                           CC_phyAction_t *phyCommand_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPhyStateNonBlocking(ccId,
                                    mac,
                                    phyCommand_p,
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
int32_t CCMxGetPortMediaInterface(ccID_t ccId,
                                     CC_mac_t mac,
                                     CC_miiMode_t *miiInterface_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPortMediaInterfaceNonBlocking(ccId,
                                              mac,
                                              miiInterface_p,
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
int32_t CCMxInitializePorts(ccID_t ccId,
                               uint32_t portCount,
                               const CC_portInit_t *initializePorts_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCInitializePortsNonBlocking(ccId,
                                        portCount,
                                        initializePorts_p,
                                        NULL,
                                        sem,
                                        &retVal);
  if (rv == RPC_OK) {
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
int32_t CCMxSetGpioDirection(ccID_t ccId,
                                CC_gpioTimerSignal_t signal,
                                const CC_gpioConfig_t *config_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetGpioDirectionNonBlocking(ccId,
                                         signal,
                                         config_p,
                                         NULL,
                                         sem,
                                         &retVal);
  if (rv == RPC_OK) {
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
int32_t CCMxSetGpioOut(ccID_t ccId,
                          CC_gpioTimerSignal_t signal,
                          CC_gpioOutputLevel_t value)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetGpioOutNonBlocking(ccId,
                                   signal,
                                   value,
                                   NULL,
                                   sem,
                                   &retVal);
  if (rv == RPC_OK) {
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
int32_t CCMxGetGpioTimerConfig(ccID_t ccId,
                                  CC_gpioTimerSignal_t signal,
                                  CC_gpioTimerConfig_t *config_p,
                                  int32_t size)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  if (config_p == NULL || size < (int32_t)sizeof(*config_p))
    return CC_PORT_INVALID_PARAM;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetGpioTimerConfigNonBlocking(ccId,
                                           signal,
                                           config_p,
                                           size,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == RPC_OK) {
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

  if (retVal == CC_PORT_OK) {
    config_p->gpioConfig.state = _SWAP32(config_p->gpioConfig.state);
    config_p->timerMode = _SWAP32(config_p->timerMode);
    config_p->outputHighPulseWidth = _SWAP32(config_p->outputHighPulseWidth);
    config_p->outputLowPulseWidth = _SWAP32(config_p->outputLowPulseWidth);
    config_p->outputPhase = _SWAP32(config_p->outputPhase);
  }
  return retVal;
}

/**
*
*/
int32_t CCMxSetGpioTimerConfig(ccID_t ccId,
                                  CC_gpioTimerSignal_t signal,
                                  const CC_gpioTimerConfig_t *config_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetGpioTimerConfigNonBlocking(ccId,
                                           signal,
                                           config_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == RPC_OK) {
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
int32_t CCMxReadPhyReg(ccID_t ccId,
                          CC_mac_t mac,
                          uint32_t regAddr,
                          uint16_t *data_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReadPhyRegNonBlocking(ccId,
                                   mac,
                                   regAddr,
                                   data_p,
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
int32_t CCMxWritePhyReg(ccID_t ccId,
                           CC_mac_t mac,
                           uint32_t regAddr,
                           uint16_t data)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCWritePhyRegNonBlocking(ccId,
                                    mac,
                                    regAddr,
                                    data,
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
int32_t CCMxGetFirmwareInfo(ccID_t ccId,
                               CC_appInfo_t *firmwareInfo_p,
                               int32_t size)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  if (firmwareInfo_p == NULL || size < (int32_t)sizeof(*firmwareInfo_p))
    return CC_PORT_INVALID_PARAM;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetFirmwareInfoNonBlocking(ccId,
                                        firmwareInfo_p,
                                        size,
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

  if (retVal == CC_PORT_OK) {
    CCMxDecodeAppInfo(firmwareInfo_p);
  }
  return retVal;
}

/**
*
*/
int32_t CCMxGetStatistics(ccID_t ccId,
                             CC_mac_t mac,
                             CC_statistic_t *stat_p,
                             int32_t size)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  if (stat_p == NULL || size < (int32_t)sizeof(*stat_p))
    return CC_PORT_INVALID_PARAM;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetStatisticsNonBlocking(ccId,
                                      mac,
                                      stat_p,
                                      size,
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

  if (retVal == CC_PORT_OK) {
    CCMxDecodeCounters32(stat_p, sizeof(*stat_p));
  }
  return retVal;
}

/**
*
*/
int32_t CCMxClearStatistics(ccID_t ccId,
                               CC_mac_t mac,
                               const CC_statistic_t *stat_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCClearStatisticsNonBlocking(ccId,
                                        mac,
                                        stat_p,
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
int32_t CCMxAddStaticTableEntry(ccID_t ccId,
                                   uint8_t *macAddr_p,
                                   uint16_t vlanId,
                                   uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddStaticTableEntryNonBlocking(ccId,
                                            macAddr_p,
                                            vlanId,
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
*
*/
int32_t CCMxReadStaticTableEntry(ccID_t ccId,
                                    int index,
                                    uint8_t *macAddr_p,
                                    uint8_t *macMask_p,
                                    uint16_t *vlanID_p,
                                    uint16_t *vlanMask_p,
                                    int *sourceEntry_p,
                                    int *override_p,
                                    int *sourceOverride_p,
                                    int *hsrOrPrpSupervisory_p,
                                    CC_dynTblLookup_t *lookupType_p,
                                    uint8_t *portMap_p,
                                    int *sendToAE_p,
                                    int *danp_p,
                                    int *cutThrough_p,
                                    int *syntTimestamp_p,
                                    int *localTimestamp_p,
                                    CC_dynTblSeqMgmt_t *sequenceMgmt_p,
                                    int *rxSequenceSet_p,
                                    int *transmitFilter_p,
                                    int *receiveFilter_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReadStaticTableEntryNonBlocking(ccId,
                                             index,
                                             macAddr_p,
                                             macMask_p,
                                             vlanID_p,
                                             vlanMask_p,
                                             sourceEntry_p,
                                             override_p,
                                             sourceOverride_p,
                                             hsrOrPrpSupervisory_p,
                                             lookupType_p,
                                             portMap_p,
                                             sendToAE_p,
                                             danp_p,
                                             cutThrough_p,
                                             syntTimestamp_p,
                                             localTimestamp_p,
                                             sequenceMgmt_p,
                                             rxSequenceSet_p,
                                             transmitFilter_p,
                                             receiveFilter_p,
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
int32_t CCMxAddStaticTableEntryEx(ccID_t ccId,
                                     uint8_t lookupPriority,
                                     uint8_t *macAddr_p,
                                     uint8_t *macMask_p,
                                     uint16_t vlanId,
                                     uint16_t vlanMask,
                                     uint8_t sourceEntry,
                                     uint8_t override,
                                     uint8_t sourceOverride,
                                     uint8_t hsrOrPrpSupervisory,
                                     CC_dynTblLookup_t lookupType,
                                     uint8_t portMap,
                                     uint8_t sendToAE,
                                     uint8_t danp,
                                     uint8_t cutThrough,
                                     uint8_t syntTimestamp,
                                     uint8_t localTimestamp,
                                     CC_dynTblSeqMgmt_t sequenceMgmt,
                                     int rxSequenceSet,
                                     int transmitFilter,
                                     int receiveFilter,
                                     int32_t *index_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCAddStaticTableEntryExNonBlocking(ccId,
                                              lookupPriority,
                                              macAddr_p,
                                              macMask_p,
                                              vlanId,
                                              vlanMask,
                                              sourceEntry,
                                              override,
                                              sourceOverride,
                                              hsrOrPrpSupervisory,
                                              lookupType,
                                              portMap,
                                              sendToAE,
                                              danp,
                                              cutThrough,
                                              syntTimestamp,
                                              localTimestamp,
                                              sequenceMgmt,
                                              rxSequenceSet,
                                              transmitFilter,
                                              receiveFilter,
                                              index_p,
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
int32_t CCMxRmStaticTableEntry(ccID_t ccId,
                                  uint8_t *macAddr_p,
                                  uint16_t vlanId,
                                  int32_t sourceEntry)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRmStaticTableEntryNonBlocking(ccId,
                                           macAddr_p,
                                           vlanId,
                                           sourceEntry,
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

/**
*
*/
int32_t CCMxRmStaticTableEntryByIndex(ccID_t ccId, int32_t index)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRmStaticTableEntryByIndexNonBlocking(ccId,
                                                  index,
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
int32_t CCMxSetDynamicTblAgeOutPeriod(ccID_t ccId, uint32_t ageOutMs)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetDynamicTblAgeOutPeriodNonBlocking(ccId,
                                                  ageOutMs,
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
 * Get the dynamic table age out period
 */
int32_t CCMxGetDynamicTblAgeOutPeriod(ccID_t ccId, uint32_t *ageOutMs_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetDynamicTblAgeOutPeriodNonBlocking(ccId,
                                                  ageOutMs_p,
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

int32_t CCMxGetDynTblEntryUsage(ccID_t ccId, uint16_t *entryCount_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetDynTblEntryUsageNonBlocking(ccId,
                                            entryCount_p,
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

int32_t CCMxGetLearnMode(ccID_t ccId, CC_learningMode_t *mode_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetLearnModeNonBlocking(ccId,
                                     mode_p,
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
int32_t CCMxReadDynamicTable(ccID_t ccId,
                                int startIndex,
                                int lastIndex,
                                CC_dynTblEntry_t *dynTblEntry_p,
                                uint16_t *validEntries_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCReadDynamicTableNonBlocking(ccId,
                                         startIndex,
                                         lastIndex,
                                         dynTblEntry_p,
                                         validEntries_p,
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
int32_t CCMxFlushDynamicTable(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFlushDynamicTableNonBlocking(ccId,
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
int32_t CCMxFlushDynamicTableEx(ccID_t ccId,
                                   bool all,
                                   uint8_t portMap,
                                   bool setAndOp,
                                   uint16_t vlanID)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCFlushDynamicTableExNonBlocking(ccId,
                                            all,
                                            portMap,
                                            setAndOp,
                                            vlanID,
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

/*
 * Add a simple extended static route
 */
int32_t CCMxAddExtendedStaticRouteSimple(ccID_t ccId,
                                             uint16_t ethertype,
                                             uint8_t *data_p,
                                             uint8_t *mask_p,
                                             int txFilter,
                                             int rxFilter,
                                             int portMap,
                                             int saveSyntonized,
                                             int saveFreerunning,
                                             int cutThrough,
                                             int override,
                                             int srcOverride,
                                             int supervisory,
                                             int seqRecovery,
                                             int sequenceRecoveryMode,
                                             int *routeNum_p)
{
  int rv;
  uint16_t offset = 0;
  uint16_t size = 14;

  rv = CCMxSetExtLookupRule(ccId,
                               ethertype,
                               &offset,
                               &size,
                               1);
  if ((rv == CC_EXT_RULE_ALREADY_INSTALLED) || (rv == CC_PORT_OK)) {
    rv = CCMxInstallExtLookupEntry(ccId,
                                      ethertype,
                                      1,
                                      &offset,
                                      &size,
                                      data_p,
                                      mask_p,
                                      txFilter,
                                      rxFilter,
                                      portMap,
                                      saveSyntonized,
                                      saveFreerunning,
                                      cutThrough,
                                      override,
                                      srcOverride,
                                      supervisory,
                                      seqRecovery,
                                      sequenceRecoveryMode,
                                      routeNum_p);
  }

  return rv;
}

/*
 * Add a TCP or UDP IPv4 extended static route
 */
int32_t CCMxAddExtendedStaticRouteIPv4TcpUdp(ccID_t ccId,
                                                 uint8_t dscp,
                                                 uint8_t nextProto,
                                                 uint32_t srcIpAddr,
                                                 uint32_t dstIpAddr,
                                                 uint16_t srcPort,
                                                 uint16_t dstPort,
                                                 int txFilter,
                                                 int rxFilter,
                                                 int portMap,
                                                 int saveSyntonized,
                                                 int saveFreerunning,
                                                 int cutThrough,
                                                 int override,
                                                 int srcOverride,
                                                 int supervisory,
                                                 int seqRecovery,
                                                 int sequenceRecoveryMode,
                                                 int *routeNum_p)
{
  int rv = 0;
  int fieldCount;

  uint16_t offsets[] = {  1,          // DSCP
                          9,          // Next protocol
                         12,          // Source IP address and destination IP address
                         20,          // Source port number and destination port number
                         28};         // IPv4 UDP data inspect

  uint16_t sizes[] = { 1,             // DSCP
                       1,             // Next protocol
                       8,             // Source IP address and destination IP address
                       4,             // Source port number and destination port number
                       7};            // IPv4 UDP data inspect

  uint8_t data[] = { (uint8_t)(dscp << 2),                                              // DSCP
                     nextProto,                                              // Next protocol
                     (uint8_t)(srcIpAddr >> 24), (uint8_t)(srcIpAddr >> 16), // Source IP address
                     (uint8_t)(srcIpAddr >> 8), (uint8_t)(srcIpAddr),
                     (uint8_t)(dstIpAddr >> 24), (uint8_t)(dstIpAddr >> 16), // Destination IP address
                     (uint8_t)(dstIpAddr >> 8), (uint8_t)(dstIpAddr),
                     (uint8_t)(srcPort >> 8), (uint8_t)(srcPort),            // Source port number
                     (uint8_t)(dstPort >> 8), (uint8_t)(dstPort),            // Destination port number
                     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };             // IPv4 UDP data inspect

  uint8_t mask[] = { 0xFC,                                       // DSCP
                     0xFF,                                       // Next protocol
                     0xFF, 0xFF, 0xFF, 0xFF,                     // Source IP address
                     0xFF, 0xFF, 0xFF, 0xFF,                     // Destination IP address
                     0xFF, 0xFF,                                 // Source port number
                     0xFF, 0xFF,                                 // Destination port number
                     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // IPv4 UDP data inspect

  fieldCount = NUM_ROWS(offsets);

  rv = CCMxInstallExtLookupEntry(ccId,
                                    ETHERTYPE_IPV4,
                                    fieldCount,
                                    offsets,
                                    sizes,
                                    data,
                                    mask,
                                    txFilter,
                                    rxFilter,
                                    portMap,
                                    saveSyntonized,
                                    saveFreerunning,
                                    cutThrough,
                                    override,
                                    srcOverride,
                                    supervisory,
                                    seqRecovery,
                                    sequenceRecoveryMode,
                                    routeNum_p);

  return rv;
}

/*
 * Add a TCP or UDP IPv6 extended static route
 */
int32_t CCMxAddExtendedStaticRouteIPv6TcpUdp(ccID_t ccId,
                                                 uint8_t diffSer,
                                                 uint8_t nextHeader,
                                                 uint8_t *srcIpAddr_p,
                                                 uint8_t *dstIpAddr_p,
                                                 uint16_t srcPort,
                                                 uint16_t dstPort,
                                                 int txFilter,
                                                 int rxFilter,
                                                 int portMap,
                                                 int saveSyntonized,
                                                 int saveFreerunning,
                                                 int cutThrough,
                                                 int override,
                                                 int srcOverride,
                                                 int supervisory,
                                                 int seqRecovery,
                                                 int sequenceRecoveryMode,
                                                 int *routeNum_p)
{
  int rv = 0;
  int fieldCount;

  uint16_t offsets[] = {  0,          // Differentiated services
                          6,          // Next header
                          8,          // Source IP address
                         24,          // Destination IP address
                         40,          // Source port number and destination port number
                         48,          // IPv6 UDP data inspect
                         60 };        // IPv6 TCP data inspect

  uint16_t sizes[] = { 2,             // Differentiated services
                       1,             // Next header
                       16,            // Source IP address
                       16,            // Destination IP address
                       4,             // Source port number and destination port number
                       8,             // IPv6 UDP data inspect
                       9 };           // IPv6 TCP data inspect

  uint8_t data[2 + 1 + IPV6_ADDR_SIZE + IPV6_ADDR_SIZE + 2 + 2 + 17];
  uint8_t mask[] = { 0x0F, 0xC0,                 // Differentiated services
                     0xFF,                       // Next protocol
                     0xFF, 0xFF, 0xFF, 0xFF,     // Source IP address
                     0xFF, 0xFF, 0xFF, 0xFF,
                     0xFF, 0xFF, 0xFF, 0xFF,
                     0xFF, 0xFF, 0xFF, 0xFF,
                     0xFF, 0xFF, 0xFF, 0xFF,     // Destination IP address
                     0xFF, 0xFF, 0xFF, 0xFF,
                     0xFF, 0xFF, 0xFF, 0xFF,
                     0xFF, 0xFF, 0xFF, 0xFF,
                     0xFF, 0xFF, 0xFF, 0xFF,     // Source port number and destination port number
                     0x00, 0x00, 0x00, 0x00,     // IPv6 UDP data inspect
                     0x00, 0x00, 0x00, 0x00,
                     0x00, 0x00, 0x00, 0x00,     // IPv6 TCP data inspect
                     0x00, 0x00, 0x00, 0x00, 0x00 };

  // Copy DS and next header data
  data[0] = (uint8_t)(diffSer >> 2);
  data[1] = (uint8_t)(diffSer << 6);
  data[2] = nextHeader;

  // Copy IP addresses and port numbers into data array
  memcpy(&data[3], srcIpAddr_p, IPV6_ADDR_SIZE);
  memcpy(&data[3 + IPV6_ADDR_SIZE], dstIpAddr_p, IPV6_ADDR_SIZE);

  // Copy port numbers into data array
  data[3 + IPV6_ADDR_SIZE + IPV6_ADDR_SIZE] = (uint8_t)(srcPort >> 8);
  data[3 + IPV6_ADDR_SIZE + IPV6_ADDR_SIZE + 1] = (uint8_t)srcPort;
  data[3 + IPV6_ADDR_SIZE + IPV6_ADDR_SIZE + 2] = (uint8_t)(dstPort >> 8);
  data[3 + IPV6_ADDR_SIZE + IPV6_ADDR_SIZE + 3] = (uint8_t)dstPort;

  fieldCount = NUM_ROWS(offsets);

  rv = CCMxInstallExtLookupEntry(ccId,
                                    ETHERTYPE_IPV6,
                                    fieldCount,
                                    offsets,
                                    sizes,
                                    data,
                                    mask,
                                    txFilter,
                                    rxFilter,
                                    portMap,
                                    saveSyntonized,
                                    saveFreerunning,
                                    cutThrough,
                                    override,
                                    srcOverride,
                                    supervisory,
                                    seqRecovery,
                                    sequenceRecoveryMode,
                                    routeNum_p);

  return rv;
}

/**
 * Set the port map for a previously-installed extended lookup entry
 */
int32_t CCMxSetExtendedLookupEntryPortMap(ccID_t ccId, int routeNum, uint8_t portMap)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetExtendedLookupEntryPortMapNonBlocking(ccId,
                                                      routeNum,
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
 * Set an extended lookup rule
 */
int32_t CCMxSetExtLookupRule(ccID_t ccId,
                                uint16_t ethertype,
                                uint16_t *fieldOffsets_p,
                                uint16_t *fieldSizes_p,
                                int fieldCount)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetExtLookupRuleNonBlocking(ccId,
                                         ethertype,
                                         fieldOffsets_p,
                                         fieldSizes_p,
                                         fieldCount,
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
 * Install an extended table entry
 */
int32_t CCMxInstallExtLookupEntry(ccID_t ccId,
                                     uint16_t ethertype,
                                     int fieldCount,
                                     uint16_t *fieldOffsets_p,
                                     uint16_t *fieldSizes_p,
                                     uint8_t *fieldData_p,
                                     uint8_t *fieldMask_p,
                                     int txFilter,
                                     int rxFilter,
                                     int portMap,
                                     int saveSyntonized,
                                     int saveFreerunning,
                                     int cutThrough,
                                     int override,
                                     int srcOverride,
                                     int supervisory,
                                     int seqRecovery,
                                     int sequenceRecoveryMode,
                                     int *extendedTableIndex_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCInstallExtLookupEntryNonBlocking(ccId,
                                              ethertype,
                                              fieldCount,
                                              fieldOffsets_p,
                                              fieldSizes_p,
                                              fieldData_p,
                                              fieldMask_p,
                                              txFilter,
                                              rxFilter,
                                              portMap,
                                              saveSyntonized,
                                              saveFreerunning,
                                              cutThrough,
                                              override,
                                              srcOverride,
                                              supervisory,
                                              seqRecovery,
                                              sequenceRecoveryMode,
                                              extendedTableIndex_p,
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
 * Uninstall a previously-installed extended table entry
 */
int32_t CCMxUninstallExtLookupEntry(ccID_t ccId, int extendedTableIndex)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCUninstallExtLookupEntryNonBlocking(ccId,
                                                extendedTableIndex,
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
 * Remove a previously-installed extended lookup rule
 */
int32_t CCMxRemoveExtLookupRule(ccID_t ccId, uint16_t ethertype)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCRemoveExtLookupRuleNonBlocking(ccId,
                                            ethertype,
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
int32_t CCMxGetPhyDelays(ccID_t ccId,
                            CC_mac_t mac,
                            int16_t *rxDelay_p,
                            int16_t *txDelay_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetPhyDelaysNonBlocking(ccId,
                                     mac,
                                     rxDelay_p,
                                     txDelay_p,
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
int32_t CCMxGetInterfaces(ccID_t ccId,
                             CC_interfaceDescriptor_t interfaceArray[],
                             int32_t arrayLength)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetInterfacesNonBlocking(ccId,
                                      interfaceArray,
                                      arrayLength,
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

  /* This API returns the number of descriptors on success. */
  if (retVal > 0 && interfaceArray != NULL) {
    if (retVal > arrayLength || retVal > CC_MAX_INTERFACES)
      return CC_PORT_ERROR;
    for (int32_t i = 0; i < retVal; ++i) {
      interfaceArray[i].handle = (int32_t)_SWAP32((uint32_t)interfaceArray[i].handle);
      interfaceArray[i].identifier = _SWAP32(interfaceArray[i].identifier);
      interfaceArray[i].numPorts = _SWAP32(interfaceArray[i].numPorts);
    }
  }
  return retVal;
}

/**
*  CCSystemReset
*/
int32_t CCMxSystemReset(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSystemResetNonBlocking(ccId,
                                    NULL,
                                    sem,
                                    &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent successfully
    rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
    if (rv == CC_PORT_TIMEOUT) {
      // response timeout expected. SES can't respond while resetting.
      retVal = CC_PORT_OK;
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
int32_t CCMxGetMtuSize(ccID_t ccId, CC_mac_t mac, uint16_t *size_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetMtuSizeNonBlocking(ccId,
                                   mac,
                                   size_p,
                                   NULL,
                                   sem,
                                   &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
int32_t CCMxSetMtuSize(ccID_t ccId, CC_mac_t mac, uint16_t size)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetMtuSizeNonBlocking(ccId,
                                   mac,
                                   size,
                                   NULL,
                                   sem,
                                   &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
 * Get the Store-and-Forward Mask for a port
 */
int32_t CCMxGetStoreAndForwardMask(ccID_t ccId,
                                      CC_mac_t mac,
                                      CC_queueFrameSwitching_t *mask_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetStoreAndForwardMaskNonBlocking(ccId,
                                               mac,
                                               mask_p,
                                               NULL,
                                               sem,
                                               &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
 * Set the Store-and-Forward Mask for a port
 */
int32_t CCMxSetStoreAndForwardMask(ccID_t ccId,
                                      CC_mac_t mac,
                                      CC_queueFrameSwitching_t *mask_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetStoreAndForwardMaskNonBlocking(ccId,
                                               mac,
                                               mask_p,
                                               NULL,
                                               sem,
                                               &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
* Get Unicast miss configuration
*/
int32_t CCMxGetUnicastMissReturn(ccID_t ccId,
                                    CC_mac_t mac,
                                    uint16_t *portMap_p,
                                    bool *cutThrough_p,
                                    uint8_t *lookupDone_p,
                                    uint8_t *txFilter_p,
                                    bool *txFilterValid_p,
                                    uint8_t *rxFilter_p,
                                    bool *rxFilterValid_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetUnicastMissReturnNonBlocking(ccId,
                                             mac,
                                             portMap_p,
                                             cutThrough_p,
                                             lookupDone_p,
                                             txFilter_p,
                                             txFilterValid_p,
                                             rxFilter_p,
                                             rxFilterValid_p,
                                             NULL,
                                             sem,
                                             &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
 * Set Unicast miss configuration
 */
int32_t CCMxSetUnicastMissReturn(ccID_t ccId,
                                    CC_mac_t mac,
                                    uint16_t portMap,
                                    bool cutThrough,
                                    uint8_t lookupDone,
                                    uint8_t txFilter,
                                    bool txFilterValid,
                                    uint8_t rxFilter,
                                    bool rxFilterValid)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetUnicastMissReturnNonBlocking(ccId,
                                             mac,
                                             portMap,
                                             cutThrough,
                                             lookupDone,
                                             txFilter,
                                             txFilterValid,
                                             rxFilter,
                                             rxFilterValid,
                                             NULL,
                                             sem,
                                             &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
* Get Multicast miss configuration
*/
int32_t CCMxGetMulticastMissReturn(ccID_t ccId,
                                      CC_mac_t mac,
                                      uint16_t *portMap_p,
                                      bool *cutThrough_p,
                                      uint8_t *lookupDone_p,
                                      uint8_t *txFilter_p,
                                      bool *txFilterValid_p,
                                      uint8_t *rxFilter_p,
                                      bool *rxFilterValid_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetMulticastMissReturnNonBlocking(ccId,
                                               mac,
                                               portMap_p,
                                               cutThrough_p,
                                               lookupDone_p,
                                               txFilter_p,
                                               txFilterValid_p,
                                               rxFilter_p,
                                               rxFilterValid_p,
                                               NULL,
                                               sem,
                                               &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
 * Set Multicast miss configuration
 */
int32_t CCMxSetMulticastMissReturn(ccID_t ccId,
                                      CC_mac_t mac,
                                      uint16_t portMap,
                                      bool cutThrough,
                                      uint8_t lookupDone,
                                      uint8_t txFilter,
                                      bool txFilterValid,
                                      uint8_t rxFilter,
                                      bool rxFilterValid)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetMulticastMissReturnNonBlocking(ccId,
                                               mac,
                                               portMap,
                                               cutThrough,
                                               lookupDone,
                                               txFilter,
                                               txFilterValid,
                                               rxFilter,
                                               rxFilterValid,
                                               NULL,
                                               sem,
                                               &retVal);

  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

int32_t CCMxSetRxPortMinFrameLength(ccID_t ccId,
                                       CC_mac_t port,
                                       int32_t byteLength)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetRxPortMinFrameLengthNonBlocking(ccId,
                                                port,
                                                byteLength,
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

int32_t CCMxSetPortTimer(ccID_t ccId,
                            CC_portTimer_t portTimer,
                            CC_timer_t timer,
                            uint32_t nsec,
                            uint32_t sec)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetPortTimerNonBlocking(ccId,
                                     portTimer,
                                     timer,
                                     nsec,
                                     sec,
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

int32_t CCMxSet1588Timer(ccID_t ccId,
                            CC_timer_t timer,
                            uint32_t nsec,
                            uint32_t sec,
                            bool updateOnlyPortTimers)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSet1588TimerNonBlocking(ccId,
                                     timer,
                                     nsec,
                                     sec,
                                     updateOnlyPortTimers,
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

int32_t CCMxGetGpioDriveStrength(ccID_t ccId,
                                    CC_typeDriveSignal_t signalType,
                                    CC_gpioSignal_t signal,
                                    CC_driveStrength_t *strength_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetGpioDriveStrengthNonBlocking(ccId,
                                             signalType,
                                             signal,
                                             strength_p,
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

int32_t CCMxSetGpioDriveStrength(ccID_t ccId,
                                    CC_typeDriveSignal_t signalType,
                                    CC_gpioSignal_t signal,
                                    CC_driveStrength_t strength)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetGpioDriveStrengthNonBlocking(ccId,
                                             signalType,
                                             signal,
                                             strength,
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

int32_t CCMxSetRxDelay(ccID_t ccId,
                          CC_mac_t mac,
                          CC_dllMode_t rxDelayMode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetRxDelayNonBlocking(ccId,
                                   mac,
                                   rxDelayMode,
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

int32_t CCMxSetTxDelay(ccID_t ccId,
                          CC_mac_t mac,
                          CC_dllMode_t txDelayMode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetTxDelayNonBlocking(ccId,
                                   mac,
                                   txDelayMode,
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

int32_t CCMxGetRxDelay(ccID_t ccId,
                          CC_mac_t mac,
                          CC_dllMode_t *rxDelayMode_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetRxDelayNonBlocking(ccId,
                                   mac,
                                   rxDelayMode_p,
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

int32_t CCMxGetTxDelay(ccID_t ccId,
                          CC_mac_t mac,
                          CC_dllMode_t *txDelayMode_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetTxDelayNonBlocking(ccId,
                                   mac,
                                   txDelayMode_p,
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
int32_t CCMxSetRxPortLookupMode(ccID_t ccId,
                                   CC_mac_t mac,
                                   uint8_t lookupMode)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetRxPortLookupModeNonBlocking(ccId,
                                            mac,
                                            lookupMode,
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

int32_t CCMxGetRxPortLookupMode(ccID_t ccId,
                                   CC_mac_t mac,
                                   uint8_t *lookupMode_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetRxPortLookupModeNonBlocking(ccId,
                                            mac,
                                            lookupMode_p,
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

int32_t CCMxSetCutThroughMinByteCount(ccID_t ccId,
                                         CC_mac_t mac,
                                         uint8_t minByteCount)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetCutThroughMinByteCountNonBlocking(ccId,
                                                  mac,
                                                  minByteCount,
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

int32_t CCMxGetCutThroughMinByteCount(ccID_t ccId,
                                         CC_mac_t mac,
                                         uint8_t *minByteCount_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetCutThroughMinByteCountNonBlocking(ccId,
                                                  mac,
                                                  minByteCount_p,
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

int32_t CCMxCheckSecurityVersion(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCCheckSecurityVersionNonBlocking(ccId,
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

int32_t CCMxUpdateSecurityVersion(ccID_t ccId)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCUpdateSecurityVersionNonBlocking(ccId,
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
 * Get the extended statistics for a port
 */
int32_t CCMxGetExtendedStatistics(ccID_t ccId,
                                     CC_mac_t mac,
                                     CC_extendedStatistics_t *stats_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCGetExtendedStatisticsNonBlocking(ccId,
                                              mac,
                                              stats_p,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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

  if (retVal == CC_PORT_OK && stats_p != NULL) {
    CCMxDecodeCounters32(stats_p, sizeof(*stats_p));
  }
  return retVal;
}

/**
 * Clear the extended statistics for a port
 */
int32_t CCMxClearExtendedStatistics(ccID_t ccId,
                                       CC_mac_t mac,
                                       const CC_extendedStatistics_t* stat_p)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCClearExtendedStatisticsNonBlocking(ccId,
                                                mac,
                                                stat_p,
                                                NULL,
                                                sem,
                                                &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
 * Set the buffer usage notification limit for a port
 */
int32_t CCMxSetBufferUsageNotificationLimit(ccID_t ccId,
                                               CC_mac_t mac,
                                               int32_t percentUtilization)
{
  int rv = CC_PORT_OK;
  int32_t retVal = CC_PORT_ERROR;

  RPC_sem_t sem = CCRpcReservePoolSem();

  rv = CCSetBufferUsageNotificationLimitNonBlocking(ccId,
                                                        mac,
                                                        percentUtilization,
                                                        NULL,
                                                        sem,
                                                        &retVal);
  if (rv == CC_PORT_OK) {
    // request message sent sucessfully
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
static int32_t CCGetLinkStateNonBlocking(ccID_t ccId,
                                             CC_mac_t mac,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetLinkState_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetMacAddressNonBlocking(ccID_t ccId,
                                              CC_mac_t mac,
                                              uint8_t *addrBuf_p,
                                              int32_t len,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetMacAddress_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = (void*)addrBuf_p;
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
  Put32(len, &reqBuf_p, &rpcMsgSize);     // Field to tell the RPC code how big the response field is
  Put32(len, &reqBuf_p, &rpcMsgSize);     // Field to pass into the API function

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetMacAddressNonBlocking(ccID_t ccId,
                                              CC_mac_t mac,
                                              const uint8_t *addrBuf_p,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetMacAddress_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutMac(addrBuf_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPhyConfigNonBlocking(ccID_t ccId,
                                             CC_mac_t mac,
                                             CC_phyConfig_t *phyConfig_p,
                                             int32_t size,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetPhyConfig_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = phyConfig_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_phyConfig_t), &reqBuf_p, &rpcMsgSize);
  Put32(size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetLinkPartnerAutoNegStatusNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t* partnerAutoNegStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetLinkPartnerAutoNegStatus_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = partnerAutoNegStatus_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetPhyConfigNonBlocking(ccID_t ccId,
                                             CC_mac_t mac,
                                             const CC_phyConfig_t *phyConfig_p,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetPhyConfig_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  /* CC_phyConfig_t */
  Put32((sizeof(CC_phyConfig_t)), &reqBuf_p, &rpcMsgSize);
  Put32(phyConfig_p->type, &reqBuf_p, &rpcMsgSize);          /**< Ignored for CCSetPhyConfig */
  Put32(phyConfig_p->autoNegEnable, &reqBuf_p, &rpcMsgSize); /**< Use this to Enable/Disable auto negotiation */
  Put32(phyConfig_p->speed, &reqBuf_p, &rpcMsgSize);         /**< Use this to force the speed on a phy */
  Put32(phyConfig_p->duplexMode, &reqBuf_p, &rpcMsgSize);    /**< Use this to force duplex mode on a phy */
  Put32(phyConfig_p->crossover, &reqBuf_p, &rpcMsgSize);     /**< Configure the MDI crossover settings */

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetPhyStateNonBlocking(ccID_t ccId,
                                            CC_mac_t mac,
                                            CC_phyAction_t phyCommand,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetPhyState_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(phyCommand, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPhyStateNonBlocking(ccID_t ccId,
                                            CC_mac_t mac,
                                            CC_phyAction_t *phyCommand_p,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetPhyState_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = phyCommand_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPortMediaInterfaceNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_miiMode_t *miiInterface_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetPortMediaInterface_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = miiInterface_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCInitializePortsNonBlocking(
    ccID_t ccId,
    uint32_t portCount,
    const CC_portInit_t *initializePorts_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CC_PortInitialize_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint32_t i;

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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(portCount, &reqBuf_p, &rpcMsgSize);
  Put32((sizeof(CC_portInit_t)*6), &reqBuf_p, &rpcMsgSize); // Length to simulate PutBv
  for (i = 0; i < portCount; i++) {
    /* CC_portInit_t */
    Put32(initializePorts_p[i].enablePort, &reqBuf_p, &rpcMsgSize); /**< desired port&phy state at initialization */
    Put32(initializePorts_p[i].mii, &reqBuf_p, &rpcMsgSize);  /**< inform the port about media interface used */
    Put8(initializePorts_p[i].miiClkDelays.enableRxDelay, &reqBuf_p, &rpcMsgSize);  /**< configure the DLL delays, 0 = disabled, 1 = enabled (For RGMII interface only) */
    Put8(initializePorts_p[i].miiClkDelays.enableTxDelay, &reqBuf_p, &rpcMsgSize);  /**< configure the DLL delays, 0 = disabled, 1 = enabled (For RGMII interface only) */
    Put8(initializePorts_p[i].miiClkDelays.clkSelection, &reqBuf_p, &rpcMsgSize);    /**< configure clock selection, 0 = internal, 1 = external (For RMII interface only) */
    Put8(initializePorts_p[i].linkStatusPolarity, &reqBuf_p, &rpcMsgSize); /**< 1 = active low, 0 = active high */
    Put32(initializePorts_p[i].phyType, &reqBuf_p, &rpcMsgSize);  /**< inform the SES the PHY type used */
    Put8(initializePorts_p[i].phyConfig.autoNegEnable, &reqBuf_p, &rpcMsgSize); /**< Use this to Enable/Disable auto negotiation */
    Put8(initializePorts_p[i].phyConfig.phyPullupCtrl, &reqBuf_p, &rpcMsgSize); /**< 0 = internal, 1 = external */
    Put16(initializePorts_p[i].phyConfig.phyAddr, &reqBuf_p, &rpcMsgSize);  /**< inform the SES about phy address */
    Put32(initializePorts_p[i].phyConfig.speed, &reqBuf_p, &rpcMsgSize); /**< desired speed of phy/port at initialization */
    Put32(initializePorts_p[i].phyConfig.duplexMode, &reqBuf_p, &rpcMsgSize); /**< desired duplex mode of phy/port at initialization */
    Put32(initializePorts_p[i].phyConfig.crossover, &reqBuf_p, &rpcMsgSize); /**< desired cable config for phy at initialization */

  }

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetGpioDirectionNonBlocking(ccID_t ccId,
                                                 CC_gpioTimerSignal_t signal,
                                                 const CC_gpioConfig_t *config_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetGpioDirection_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(signal, &reqBuf_p, &rpcMsgSize);

  /* CC_gpioConfig_t */
  Put32(8, &reqBuf_p, &rpcMsgSize); // Length to simulate PutBv
  Put32(config_p->state, &reqBuf_p, &rpcMsgSize);    /**< State of the timer/gpio */
  Put8(config_p->direction, &reqBuf_p, &rpcMsgSize); /**< Direction of the gpio pin*/
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetGpioOutNonBlocking(ccID_t ccId,
                                           CC_gpioTimerSignal_t signal,
                                           CC_gpioOutputLevel_t value,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetGpioOut_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(signal, &reqBuf_p, &rpcMsgSize);
  Put32(value, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

/**
*
*/
static int32_t CCGetGpioTimerConfigNonBlocking(
    ccID_t ccId,
    CC_gpioTimerSignal_t signal,
    CC_gpioTimerConfig_t *config_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetGpioTimerConfig_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = config_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(signal, &reqBuf_p, &rpcMsgSize);
  Put32(size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetGpioTimerConfigNonBlocking(
    ccID_t ccId,
    CC_gpioTimerSignal_t signal,
    const CC_gpioTimerConfig_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetGpioTimerConfig_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(signal, &reqBuf_p, &rpcMsgSize);

  /* CC_gpioTimerConfig_t */
  Put32((sizeof(CC_gpioTimerConfig_t)), &reqBuf_p, &rpcMsgSize);
  Put32(config_p->gpioConfig.state, &reqBuf_p, &rpcMsgSize);    /**< State of the timer/gpio */
  Put8(config_p->gpioConfig.direction, &reqBuf_p, &rpcMsgSize); /**< Direction of the gpio pin*/
  Put8(config_p->gpioConfig.pad[0], &reqBuf_p, &rpcMsgSize);
  Put8(config_p->gpioConfig.pad[1], &reqBuf_p, &rpcMsgSize);
  Put8(config_p->gpioConfig.pad[2], &reqBuf_p, &rpcMsgSize);
  Put32(config_p->timerMode, &reqBuf_p, &rpcMsgSize);           /**< Timer mode used for a pin */
  Put32(config_p->outputHighPulseWidth, &reqBuf_p, &rpcMsgSize);/**< High pulse-width time in nanoseconds */
  Put32(config_p->outputLowPulseWidth, &reqBuf_p, &rpcMsgSize); /**< Low pulse-width time in nanoseconds */
  Put32(config_p->outputPhase, &reqBuf_p, &rpcMsgSize);         /**< Output phase shift in nanoseconds */
  Put8(config_p->outputTimer, &reqBuf_p, &rpcMsgSize);          /**< Syntonized timer 0 or 1 */
  Put8(config_p->actualPinStatus, &reqBuf_p, &rpcMsgSize);      /**< Actual status of GPIO pin i.e. high/low */
  Put8(config_p->captureEdge, &reqBuf_p, &rpcMsgSize);          /**< Input capture on rising (1) or falling (0) edge */
  Put8(config_p->pad, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCReadPhyRegNonBlocking(ccID_t ccId,
                                           CC_mac_t mac,
                                           uint32_t regAddr,
                                           uint16_t *data_p,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCReadPhyReg_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = data_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(regAddr, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCWritePhyRegNonBlocking(ccID_t ccId,
                                            CC_mac_t mac,
                                            uint32_t regAddr,
                                            uint16_t data,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCWritePhyReg_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(regAddr, &reqBuf_p, &rpcMsgSize);
  Put16(data, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetFirmwareInfoNonBlocking(ccID_t ccId,
                                                CC_appInfo_t *firmwareInfo_p,
                                                int32_t size,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetFirmwareInfo_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = firmwareInfo_p;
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
  Put32(sizeof(CC_appInfo_t), &reqBuf_p, &rpcMsgSize);
  Put32(size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetStatisticsNonBlocking(ccID_t ccId,
                                              CC_mac_t mac,
                                              CC_statistic_t *stat_p,
                                              int32_t size,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetStatistics_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = stat_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(size, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_statistic_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCClearStatisticsNonBlocking(ccID_t ccId,
                                                CC_mac_t mac,
                                                const CC_statistic_t *stat_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCClearStatistics_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  /* CC_statistic_t */
  Put32(sizeof(CC_statistic_t), &reqBuf_p, &rpcMsgSize);
  Put32(stat_p->rxByte, &reqBuf_p, &rpcMsgSize);        /**< Bytes received */
  Put32(stat_p->rxUnicast, &reqBuf_p, &rpcMsgSize);     /**< Unicast packets received */
  Put32(stat_p->rxBroadcast, &reqBuf_p, &rpcMsgSize);   /**< Broadcast packets received */
  Put32(stat_p->rxMulticast, &reqBuf_p, &rpcMsgSize);   /**< Multicast packets received */
  Put32(stat_p->rxAlignError, &reqBuf_p, &rpcMsgSize);  /**< Frames received with alignment error */
  Put32(stat_p->rxFcsError, &reqBuf_p, &rpcMsgSize);    /**< Frames received with CRC/FCS error */
  Put32(stat_p->rxLargeError, &reqBuf_p, &rpcMsgSize);  /**< Frames received with large frame error */
  Put32(stat_p->rxMacError, &reqBuf_p, &rpcMsgSize);    /**< Frames with RX MAC errors */
  Put32(stat_p->txByte, &reqBuf_p, &rpcMsgSize);        /**< Bytes transmitted */
  Put32(stat_p->txUnicast, &reqBuf_p, &rpcMsgSize);     /**< Unicast packets transmitted */
  Put32(stat_p->txBroadcast, &reqBuf_p, &rpcMsgSize);   /**< Broadcast packets transmitted */
  Put32(stat_p->txMulticast, &reqBuf_p, &rpcMsgSize);   /**< Multicast packets transmitted */
  Put32(stat_p->txSingleColl, &reqBuf_p, &rpcMsgSize);  /**< Frames transmitted after single collision */
  Put32(stat_p->txMultiColl, &reqBuf_p, &rpcMsgSize);   /**< Frames transmitted after multiple collisions */
  Put32(stat_p->txExcessColl, &reqBuf_p, &rpcMsgSize);  /**< Frames dropped after excessive collisions */
  Put32(stat_p->txLateColl, &reqBuf_p, &rpcMsgSize);    /**< Frames with a collision after 512 bits */
  Put32(stat_p->txDeferred, &reqBuf_p, &rpcMsgSize);    /**< Frames delayed by traffic */
  Put32(stat_p->txMacError, &reqBuf_p, &rpcMsgSize);    /**< Frames with TX MAC errors */

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCAddStaticTableEntryNonBlocking(ccID_t ccId,
                                                    uint8_t *macAddr_p,
                                                    uint16_t vlanId,
                                                    uint8_t portMap,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCAddStaticTableEntry_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  PutMac(macAddr_p, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCReadStaticTableEntryNonBlocking(
    ccID_t ccId,
    int index,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t *vlanID_p,
    uint16_t *vlanMask_p,
    int *sourceEntry_p,
    int *override_p,
    int *sourceOverride_p,
    int *hsrOrPrpSupervisory_p,
    CC_dynTblLookup_t *lookupType_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *danp_p,
    int *cutThrough_p,
    int *syntTimestamp_p,
    int *localTimestamp_p,
    CC_dynTblSeqMgmt_t *sequenceMgmt_p,
    int *rxSequenceSet_p,
    int *transmitFilter_p,
    int *receiveFilter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCReadStaticTableEntry_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = macAddr_p;
    dataStore_p->argStore_p[1] = macMask_p;
    dataStore_p->argStore_p[2] = vlanID_p;
    dataStore_p->argStore_p[3] = vlanMask_p;
    dataStore_p->argStore_p[4] = sourceEntry_p;
    dataStore_p->argStore_p[5] = override_p;
    dataStore_p->argStore_p[6] = sourceOverride_p;
    dataStore_p->argStore_p[7] = hsrOrPrpSupervisory_p;
    dataStore_p->argStore_p[8] = lookupType_p;
    dataStore_p->argStore_p[9] = portMap_p;
    dataStore_p->argStore_p[10] = sendToAE_p;
    dataStore_p->argStore_p[11] = danp_p;
    dataStore_p->argStore_p[12] = cutThrough_p;
    dataStore_p->argStore_p[13] = syntTimestamp_p;
    dataStore_p->argStore_p[14] = localTimestamp_p;
    dataStore_p->argStore_p[15] = sequenceMgmt_p;
    dataStore_p->argStore_p[16] = rxSequenceSet_p;
    dataStore_p->argStore_p[17] = transmitFilter_p;
    dataStore_p->argStore_p[18] = receiveFilter_p;
    dataStore_p->numArgs = 19;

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
  Put32(index, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCAddStaticTableEntryExNonBlocking(
    ccID_t ccId,
    uint8_t lookupPriority,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t vlanId,
    uint16_t vlanMask,
    uint8_t sourceEntry,
    uint8_t override,
    uint8_t sourceOverride,
    uint8_t hsrOrPrpSupervisory,
    CC_dynTblLookup_t lookupType,
    uint8_t portMap,
    uint8_t sendToAE,
    uint8_t danp,
    uint8_t cutThrough,
    uint8_t syntTimestamp,
    uint8_t localTimestamp,
    CC_dynTblSeqMgmt_t sequenceMgmt,
    int rxSequenceSet,
    int transmitFilter,
    int receiveFilter,
    int32_t *index_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCAddStaticTableEntryEx_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  uint8_t macMask[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    dataStore_p->numArgs = 1;
    dataStore_p->argStore_p[0] = index_p;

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
  Put8(lookupPriority, &reqBuf_p, &rpcMsgSize);
  PutMac(macAddr_p, &reqBuf_p, &rpcMsgSize);
  PutMac(macMask_p ? macMask_p : macMask, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put16(vlanMask, &reqBuf_p, &rpcMsgSize);
  Put8(sourceEntry, &reqBuf_p, &rpcMsgSize);
  Put8(override, &reqBuf_p, &rpcMsgSize);
  Put8(sourceOverride, &reqBuf_p, &rpcMsgSize);
  Put8(hsrOrPrpSupervisory, &reqBuf_p, &rpcMsgSize);
  Put32(lookupType, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(sendToAE, &reqBuf_p, &rpcMsgSize);
  Put8(danp, &reqBuf_p, &rpcMsgSize);
  Put8(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put8(syntTimestamp, &reqBuf_p, &rpcMsgSize);
  Put8(localTimestamp, &reqBuf_p, &rpcMsgSize);
  Put32(sequenceMgmt, &reqBuf_p, &rpcMsgSize);
  Put32(rxSequenceSet, &reqBuf_p, &rpcMsgSize);
  Put32(transmitFilter, &reqBuf_p, &rpcMsgSize);
  Put32(receiveFilter, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCRmStaticTableEntryNonBlocking(ccID_t ccId,
                                                   uint8_t *macAddr_p,
                                                   uint16_t vlanId,
                                                   int32_t sourceEntry,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCRmStaticTableEntry_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  PutMac(macAddr_p, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put32(sourceEntry, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCRmStaticTableEntryByIndexNonBlocking(
    ccID_t ccId,
    int32_t index,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCRmStaticTableEntryByIndex_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(index, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetDynamicTblAgeOutPeriodNonBlocking(
    ccID_t ccId,
    uint32_t ageOutMs,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetDynamicTblAgeOutPeriod_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(ageOutMs, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get the dynamic table age out period - Non-blocking RPC call
 */
static int32_t CCGetDynamicTblAgeOutPeriodNonBlocking(
    ccID_t ccId,
    uint32_t *ageOutMs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CC_GetDynamicTableEntry_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = ageOutMs_p;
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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetDynTblEntryUsageNonBlocking(
    ccID_t ccId,
    uint16_t *entryCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetDynTblEntryUsage_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = entryCount_p;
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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetLearnModeNonBlocking(
    ccID_t ccId,
    CC_learningMode_t *mode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetLearnMode_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = mode_p;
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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCReadDynamicTableNonBlocking(ccID_t ccId,
                                                 int startIndex,
                                                 int lastIndex,
                                                 CC_dynTblEntry_t *dynTblEntry_p,
                                                 uint16_t *validEntries_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCReadDynamicTable_TargetOP_1];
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

    /* save each pointer args */
    dataStore_p->argStore_p[0] = dynTblEntry_p;
    dataStore_p->argStore_p[1] = validEntries_p;
    dataStore_p->numArgs = 2; // 2 pointers saved in arg store...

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
  Put32(startIndex, &reqBuf_p, &rpcMsgSize);
  Put32(lastIndex, &reqBuf_p, &rpcMsgSize);
  Put32(((lastIndex+1)-startIndex) * sizeof(CC_dynTblEntry_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCFlushDynamicTableNonBlocking(ccID_t ccId,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCFlushDynamicTable_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCFlushDynamicTableExNonBlocking(ccID_t ccId,
                                                    bool all,
                                                    uint8_t portMap,
                                                    bool setAndOp,
                                                    uint16_t vlanID,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCFlushDynamicTableEx_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put8(all, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(setAndOp, &reqBuf_p, &rpcMsgSize);
  Put16(vlanID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCSetExtendedLookupEntryPortMapNonBlocking(
    ccID_t ccId,
    int routeNum,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetExtendedLookupEntryPortMap_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);
  Put32(routeNum, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCSetExtLookupRuleNonBlocking(
    ccID_t ccId,
    uint16_t ethertype,
    uint16_t *fieldOffsets_p,
    uint16_t *fieldSizes_p,
    int fieldCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetExtLookupRule_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (fieldCount > CC_MAX_EXT_STATIC_ROUTE_FIELDS)
    return CC_PARAM_ERROR;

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
    return RPC_MEMORY_ERROR;
  }

  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  PutBv(fieldOffsets_p, fieldCount * sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  PutBv(fieldSizes_p, fieldCount * sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  Put32(fieldCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCInstallExtLookupEntryNonBlocking(
    ccID_t ccId,
    uint16_t ethertype,
    int fieldCount,
    uint16_t *fieldOffsets_p,
    uint16_t *fieldSizes_p,
    uint8_t *fieldData_p,
    uint8_t *fieldMask_p,
    int txFilter,
    int rxFilter,
    int portMap,
    int saveSyntonized,
    int saveFreerunning,
    int cutThrough,
    int override,
    int srcOverride,
    int supervisory,
    int seqRecovery,
    int sequenceRecoveryMode,
    int *extendedTableIndex_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCInstallExtLookupEntry_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int idx, fieldDataMaskSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  if (fieldCount > CC_MAX_EXT_STATIC_ROUTE_FIELDS)
    return CC_PARAM_ERROR;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    dataStore_p->numArgs = 1;
    dataStore_p->argStore_p[0] = extendedTableIndex_p;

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
  fieldDataMaskSize = 0;
  for (idx = 0; idx < fieldCount; idx++) {
    fieldDataMaskSize += fieldSizes_p[idx];
  }
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  Put32(fieldCount, &reqBuf_p, &rpcMsgSize);
  PutBv(fieldOffsets_p, fieldCount * sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  PutBv(fieldSizes_p, fieldCount * sizeof(uint16_t), &reqBuf_p, &rpcMsgSize);
  PutBv(fieldData_p, fieldDataMaskSize, &reqBuf_p, &rpcMsgSize);
  PutBv(fieldMask_p, fieldDataMaskSize, &reqBuf_p, &rpcMsgSize);
  Put32(txFilter, &reqBuf_p, &rpcMsgSize);
  Put32(rxFilter, &reqBuf_p, &rpcMsgSize);
  Put32(portMap, &reqBuf_p, &rpcMsgSize);
  Put32(saveSyntonized, &reqBuf_p, &rpcMsgSize);
  Put32(saveFreerunning, &reqBuf_p, &rpcMsgSize);
  Put32(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put32(override, &reqBuf_p, &rpcMsgSize);
  Put32(srcOverride, &reqBuf_p, &rpcMsgSize);
  Put32(supervisory, &reqBuf_p, &rpcMsgSize);
  Put32(seqRecovery, &reqBuf_p, &rpcMsgSize);
  Put32(sequenceRecoveryMode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCUninstallExtLookupEntryNonBlocking(
    ccID_t ccId,
    int extendedTableIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCUninstallExtLookupEntry_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);
  Put32(extendedTableIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCRemoveExtLookupRuleNonBlocking(
    ccID_t ccId,
    uint16_t ethertype,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCRemoveExtLookupRule_TargetOP_1];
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
  }
  else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId), &reqBuf_p, &rpcMsgSize);
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetPhyDelaysNonBlocking(ccID_t ccId,
                                             CC_mac_t mac,
                                             int16_t *rxDelay_p,
                                             int16_t *txDelay_p,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetPhyDelays_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = rxDelay_p;
    dataStore_p->argStore_p[1] = txDelay_p;
    dataStore_p->numArgs = 2; // 1 pointer saved in argStore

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetInterfacesNonBlocking(
    ccID_t ccId,
    CC_interfaceDescriptor_t interfaceArray[],
    int32_t arrayLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetInterfaces_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = interfaceArray;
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
  Put32((sizeof(CC_interfaceDescriptor_t) * CC_MAX_INTERFACES),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(arrayLength, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*  CCSystemResetNonBlocking
*/
static int32_t CCSystemResetNonBlocking(ccID_t ccId,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSystemReset_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  //RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  // put args into message
  rpcMsgSize = 0; // size starts at zero

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCGetMtuSizeNonBlocking(ccID_t ccId,
                                           CC_mac_t mac,
                                           uint16_t *size_p,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetMtuSize_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = size_p;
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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t CCSetMtuSizeNonBlocking(ccID_t ccId,
                                           CC_mac_t mac,
                                           uint16_t size,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetMtuSize_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCGetStoreAndForwardMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetStoreAndForwardMask_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = mask_p;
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
  Put32(sizeof(CC_queueFrameSwitching_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t CCSetStoreAndForwardMaskNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetStoreAndForwardMask_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)mask_p,
    (sizeof(CC_queueFrameSwitching_t)),
    &reqBuf_p,
    &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetRxPortMinFrameLengthNonBlocking(
    ccID_t ccId,
    CC_mac_t port,
    int32_t byteLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetRxPortMinFrameLength_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(port, &reqBuf_p, &rpcMsgSize);
  Put32(byteLength, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetUnicastMissReturnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *portMap_p,
    bool *cutThrough_p,
    uint8_t *lookupDone_p,
    uint8_t *txFilter_p,
    bool *txFilterValid_p,
    uint8_t *rxFilter_p,
    bool *rxFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetUnicastMissReturn_TargetOP_1];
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

    dataStore_p->argStore_p[0] = (void*)portMap_p;
    dataStore_p->argStore_p[1] = (void*)cutThrough_p;
    dataStore_p->argStore_p[2] = (void*)lookupDone_p;
    dataStore_p->argStore_p[3] = (void*)txFilter_p;
    dataStore_p->argStore_p[4] = (void*)txFilterValid_p;
    dataStore_p->argStore_p[5] = (void*)rxFilter_p;
    dataStore_p->argStore_p[6] = (void*)rxFilterValid_p;
    dataStore_p->numArgs = 7; // 7 pointer saved in argStore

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
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetUnicastMissReturnNonBlocking(
  ccID_t ccId,
  CC_mac_t mac,
  uint16_t portMap,
  bool cutThrough,
  uint8_t lookupDone,
  uint8_t txFilter,
  bool txFilterValid,
  uint8_t rxFilter,
  bool rxFilterValid,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetUnicastMissReturn_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put8(lookupDone, &reqBuf_p, &rpcMsgSize);
  Put8(txFilter, &reqBuf_p, &rpcMsgSize);
  Put8(txFilterValid, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilter, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilterValid, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetMulticastMissReturnNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint16_t *portMap_p,
    bool *cutThrough_p,
    uint8_t *lookupDone_p,
    uint8_t *txFilter_p,
    bool *txFilterValid_p,
    uint8_t *rxFilter_p,
    bool *rxFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetMulticastMissReturn_TargetOP_1];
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

    dataStore_p->argStore_p[0] = (void*)portMap_p;
    dataStore_p->argStore_p[1] = (void*)cutThrough_p;
    dataStore_p->argStore_p[2] = (void*)lookupDone_p;
    dataStore_p->argStore_p[3] = (void*)txFilter_p;
    dataStore_p->argStore_p[4] = (void*)txFilterValid_p;
    dataStore_p->argStore_p[5] = (void*)rxFilter_p;
    dataStore_p->argStore_p[6] = (void*)rxFilterValid_p;
    dataStore_p->numArgs = 7; // 7 pointer saved in argStore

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
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetMulticastMissReturnNonBlocking(
  ccID_t ccId,
  CC_mac_t mac,
  uint16_t portMap,
  bool cutThrough,
  uint8_t lookupDone,
  uint8_t txFilter,
  bool txFilterValid,
  uint8_t rxFilter,
  bool rxFilterValid,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetMulticastMissReturn_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put16(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put8(lookupDone, &reqBuf_p, &rpcMsgSize);
  Put8(txFilter, &reqBuf_p, &rpcMsgSize);
  Put8(txFilterValid, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilter, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilterValid, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetPortTimerNonBlocking(ccID_t ccId,
                                             CC_portTimer_t portTimer,
                                             CC_timer_t timer,
                                             uint32_t nsec,
                                             uint32_t sec,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetPortTimer_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(portTimer, &reqBuf_p, &rpcMsgSize);
  Put32(timer, &reqBuf_p, &rpcMsgSize);
  Put32(nsec, &reqBuf_p, &rpcMsgSize);
  Put32(sec, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSet1588TimerNonBlocking(ccID_t ccId,
                                             CC_timer_t timer,
                                             uint32_t nsec,
                                             uint32_t sec,
                                             bool updateOnlyPortTimers,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CC_Set1588Timer_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(timer, &reqBuf_p, &rpcMsgSize);
  Put32(nsec, &reqBuf_p, &rpcMsgSize);
  Put32(sec, &reqBuf_p, &rpcMsgSize);
  Put8(updateOnlyPortTimers, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetGpioDriveStrengthNonBlocking(
    ccID_t ccId,
    CC_typeDriveSignal_t signalType,
    CC_gpioSignal_t signal,
    CC_driveStrength_t *strength_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetGpioDriveStrength_TargetOP_1];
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
    dataStore_p->argStore_p[0] = strength_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(signalType, &reqBuf_p, &rpcMsgSize);
  Put32(signal, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetGpioDriveStrengthNonBlocking(
    ccID_t ccId,
    CC_typeDriveSignal_t signalType,
    CC_gpioSignal_t signal,
    CC_driveStrength_t strength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetGpioDriveStrength_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(signalType, &reqBuf_p, &rpcMsgSize);
  Put32(signal, &reqBuf_p, &rpcMsgSize);
  Put32(strength, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetRxDelayNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_dllMode_t rxDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetRxDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL)  {
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;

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
  } else {
    CCRpcReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)rxDelayMode, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetTxDelayNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_dllMode_t txDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetTxDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL)  {
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;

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
  } else {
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
  Put32((uint32_t)txDelayMode, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetRxDelayNonBlocking(
  ccID_t ccId,
  CC_mac_t mac,
  CC_dllMode_t *rxDelayMode_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetRxDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL)  {
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->argStore_p[0] = rxDelayMode_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore...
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_dllMode_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetTxDelayNonBlocking(
  ccID_t ccId,
  CC_mac_t mac,
  CC_dllMode_t *txDelayMode_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetTxDelay_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL)  {
    return RPC_NO_REQ_BUFFERS;
  }
  uint8_t *txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;

    /* no pointer args */
    dataStore_p->argStore_p[0] = txDelayMode_p;
    dataStore_p->numArgs = 1; // 1 pointer saved in argStore...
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(CC_dllMode_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetRxPortLookupModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t lookupMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetRxPortLookupMode_TargetOP_1];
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
  } else {
    // Failure: no response data store locations available
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(lookupMode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetRxPortLookupModeNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *lookupMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetRxPortLookupMode_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = lookupMode_p;
    dataStore_p->numArgs = 1; // 1 variable in response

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCSetCutThroughMinByteCountNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t minByteCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetCutThroughMinByteCount_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put8(minByteCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCGetCutThroughMinByteCountNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    uint8_t *minByteCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetCutThroughMinByteCount_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

  dataStore_p = CCRpcResponseDataStoreFindFirstFree();
  if (dataStore_p) {
    dataStore_p->sequenceNumber = sequenceNumber;
    dataStore_p->valid = 1;
    dataStore_p->numArgs = 1;
    dataStore_p->argStore_p[0] = minByteCount_p;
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
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCCheckSecurityVersionNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CC_ChkSecurityVersion_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t CCUpdateSecurityVersionNonBlocking(
    ccID_t ccId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;
  int rv = RPC_ERROR;

  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CC_UpdSecurityVersion_TargetOP_1];
  int sequenceNumber = CCRpcGetUniqueSequenceNumber();
  uint8_t *reqBuf_p = CCRpcGetReqBuf();

  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  uint8_t *txBuf_p = reqBuf_p;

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

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get the extended statistics for a port
 */
static int32_t CCGetExtendedStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    CC_extendedStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCGetExtendedStatistics_TargetOP_1];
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

    // save each pointer arg:
    dataStore_p->argStore_p[0] = stats_p;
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
  Put32(sizeof(CC_extendedStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Clear the extended statistics for a port
 */
static int32_t CCClearExtendedStatisticsNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    const CC_extendedStatistics_t* stat_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCClearExtendedStatistics_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)stat_p,
        (sizeof(CC_extendedStatistics_t)),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Set the buffer usage notification limit for a port
 */
static int32_t CCSetBufferUsageNotificationLimitNonBlocking(
    ccID_t ccId,
    CC_mac_t mac,
    int32_t percentUtilization,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &CC_Switch_WhatDataArray[CCSetBufferUsageNotificationLimit_TargetOP_1];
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
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32(CCRouteGetRemoteInterfaceIdxFromSesId(ccId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32(mac, &reqBuf_p, &rpcMsgSize);
  Put32(percentUtilization, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = CCRpcSendRequest(ccId,
                       CC_switchServiceCode,
                       CC_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
