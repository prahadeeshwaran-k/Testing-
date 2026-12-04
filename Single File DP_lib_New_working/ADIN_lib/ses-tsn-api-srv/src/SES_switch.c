/*
 * Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <endian.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SMP_eth_fork.h"
#include "SES_port_api.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"
#include "RPC_client_process.h"
#include "RPC_macros.h"

#include "SES_ROUTE_library.h"

#include "SES_codes.h"
#include "SES_debug.h"
#include "SES_event.h"
#include "SES_switch.h"
#include "SES_switch_common.h"
#include "SES_firmware_update.h"
#include "SES_firmware_update_internal.h"

#ifndef SIGNATURE_TYPE_PRODUCTION
#include "SES_development_signed_symbols.h"
#endif

#define SES_MAC_SIZE       (6)

/* Address of bootloader appInfo structure in the image buffer */
#define SES_BL_APP_INFO_ADDR          (0x2144)

/* Address of security version within local fw image */
#define SES_SEC_VERS_INFO_ADDR        (0x000C)

/* Define ethertypes for common extended static route helpers */
#define ETHERTYPE_IPV4                (0x0800)
#define ETHERTYPE_IPV6                (0x86DD)

#define UDP_PROTOCOL                  0x11

#define IPV6_ADDR_SIZE                16

#define NUM_ROWS(x)                   (sizeof(x)/sizeof(x[0]))

extern SES_subscription_t SES_registeredEvents_g[SES_maxEvents];

extern RPC_sem_t SES_txProtectionSem_g;
extern RPC_sem_t SES_eventProtectionSem_g;

static uint8_t initStatusFlag_g = false; //This holds initialization status

// Static Function Prototypes *************************************************
static int32_t SES_GetLinkState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetMacAddress_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *addrBuf_p,
    int32_t len,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetMacAddress_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    const uint8_t *addrBuf_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPhyConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_phyConfig_t *phyConfig_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetLinkPartnerAutoNegStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t* partnerAutoNegStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetPhyConfig_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    const SES_phyConfig_t *phyConfig_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetPhyState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_phyAction_t phyCommand,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPhyState_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_phyAction_t *phyCommand_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPortMediaInterface_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_miiMode_t *miiInterface_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_InitializePorts_non_blocking(
    sesID_t sesId,
    uint32_t portCount,
    const SES_portInit_t *initializePorts_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetGpioDirection_non_blocking(
    sesID_t sesId,
    SES_gpioTimerSignal_t signal,
    const SES_gpioConfig_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetGpioOut_non_blocking(
    sesID_t sesId,
    SES_gpioTimerSignal_t signal,
    SES_gpioOutputLevel_t value,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetGpioTimerConfig_non_blocking(
    sesID_t sesId,
    SES_gpioTimerSignal_t signal,
    SES_gpioTimerConfig_t *config_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetGpioTimerConfig_non_blocking(
    sesID_t sesId,
    SES_gpioTimerSignal_t signal,
    const SES_gpioTimerConfig_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_ReadPhyReg_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t regAddr,
    uint16_t *data_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_WritePhyReg_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t regAddr,
    uint16_t data,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_MdioSetClockSpeed_non_blocking(
    sesID_t sesId,
    SES_mdioFreq_t speed,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetFirmwareInfo_non_blocking(
    sesID_t sesId,
    SES_appInfo_t *firmwareInfo_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_statistic_t *stat_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_ClearStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    const SES_statistic_t *stat_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_AddStaticTableEntry_non_blocking(
    sesID_t sesId,
    uint8_t *macAddr_p,
    uint16_t vlanId,
    uint8_t portMap,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_ReadStaticTableEntry_non_blocking(
    sesID_t sesId,
    int index,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t *vlanID_p,
    uint16_t *vlanMask_p,
    int *sourceEntry_p,
    int *override_p,
    int *sourceOverride_p,
    int *hsrOrPrpSupervisory_p,
    SES_dynTblLookup_t *lookupType_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *danp_p,
    int *cutThrough_p,
    int *syntTimestamp_p,
    int *localTimestamp_p,
    SES_dynTblSeqMgmt_t *sequenceMgmt_p,
    int32_t *rxSequenceSet_p,
    int32_t *transmitFilter_p,
    int32_t *receiveFilter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_AddStaticTableEntryEx_non_blocking(
    sesID_t sesId,
    uint8_t lookupPriority,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t vlanId,
    uint16_t vlanMask,
    uint8_t sourceEntry,
    uint8_t override,
    uint8_t sourceOverride,
    uint8_t hsrOrPrpSupervisory,
    SES_dynTblLookup_t lookupType,
    uint8_t portMap,
    uint8_t sendToAE,
    uint8_t danp,
    uint8_t cutThrough,
    uint8_t syntTimestamp,
    uint8_t localTimestamp,
    SES_dynTblSeqMgmt_t sequenceMgmt,
    int32_t rxSequenceSet,
    int32_t transmitFilter,
    int32_t receiveFilter,
    int32_t *index_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_RmStaticTableEntry_non_blocking(
    sesID_t sesId,
    uint8_t *macAddr_p,
    uint16_t vlanId,
    int32_t sourceEntry,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_RmStaticTableEntryByIndex_non_blocking(
    sesID_t sesId,
    int32_t index,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetDynamicTblAgeOutPeriod_non_blocking(
    sesID_t sesId,
    uint32_t ageOutMs,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetDynamicTblAgeOutPeriod_non_blocking(
    sesID_t sesId,
    uint32_t* ageOutMs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetDynTblEntryUsage_non_blocking(
    sesID_t sesId,
    uint16_t* entryCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetLearnMode_non_blocking(
    sesID_t sesId,
    SES_learningMode_t *mode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_ReadDynamicTable_non_blocking(
    sesID_t sesId,
    int startIndex,
    int lastIndex,
    SES_dynTblEntry_t *dynTblEntry_p,
    uint16_t *validEntries_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FlushDynamicTable_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_FlushDynamicTableEx_non_blocking(
    sesID_t sesId,
    bool all,
    uint8_t portMap,
    bool setAndOp,
    uint16_t vlanID,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetExtendedLookupEntryPortMap_non_blocking(
    sesID_t sesId,
    int routeNum,
    uint8_t portMap,
    bool sendToAe,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetExtendedLookupEntryPortMap_non_blocking(
    sesID_t sesId,
    uint32_t entryId,
    uint8_t *portMap_p,
    bool *sendToAe_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetExtLookupRule_non_blocking(
    sesID_t sesId,
    uint16_t ethertype,
    uint16_t *fieldOffsets_p,
    uint16_t *fieldSizes_p,
    int fieldCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_InstallExtLookupEntry_non_blocking(
    sesID_t sesId,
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

static int32_t SES_UninstallExtLookupEntry_non_blocking(
    sesID_t sesId,
    int extendedTableIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_RemoveExtLookupRule_non_blocking(
    sesID_t sesId,
    uint16_t ethertype,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetPhyDelays_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int16_t *rxDelay_p,
    int16_t *txDelay_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetInterfaces_non_blocking(
    sesID_t sesId,
    SES_interfaceDescriptor_t interfaceArray[],
    int32_t arrayLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SystemReset_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore);

static int32_t SES_GetMtuSize_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t *size_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetMtuSize_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint16_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetStoreAndForwardMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetStoreAndForwardMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetRxPortMinFrameLength_non_blocking(
    sesID_t sesId,
    SES_mac_t port,
    int32_t byteLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetUnicastMissReturn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *portMap_p,
    bool *sendToAe_p,
    bool *cutThrough_p,
    uint8_t *lookupDone_p,
    uint8_t *txFilter_p,
    bool *txFilterValid_p,
    uint8_t *rxFilter_p,
    bool *rxFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetUnicastMissReturn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t portMap,
    bool sendToAe,
    bool cutThrough,
    uint8_t lookupDone,
    uint8_t txFilter,
    bool txFilterValid,
    uint8_t rxFilter,
    bool rxFilterValid,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetMulticastMissReturn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *portMap_p,
    bool *sendToAe_p,
    bool *cutThrough_p,
    uint8_t *lookupDone_p,
    uint8_t *txFilter_p,
    bool *txFilterValid_p,
    uint8_t *rxFilter_p,
    bool *rxFilterValid_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetMulticastMissReturn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t portMap,
    bool sendToAe,
    bool cutThrough,
    uint8_t lookupDone,
    uint8_t txFilter,
    bool txFilterValid,
    uint8_t rxFilter,
    bool rxFilterValid,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_Set1588Timer_non_blocking(
    sesID_t sesId,
    SES_timer_t timer,
    uint32_t nsec,
    uint32_t sec,
    bool updateOnlyPortTimers,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetPortTimer_non_blocking(
    sesID_t sesId,
    SES_portTimer_t portTimer,
    SES_timer_t timer,
    uint32_t nsec,
    uint32_t sec,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetGpioDriveStrength_non_blocking(
    sesID_t sesId,
    SES_typeDriveSignal_t signalType,
    SES_gpioSignal_t signal,
    SES_driveStrength_t *strength_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetGpioDriveStrength_non_blocking(
    sesID_t sesId,
    SES_typeDriveSignal_t signalType,
    SES_gpioSignal_t signal,
    SES_driveStrength_t strength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetRxDelay_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_dllMode_t rxDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetTxDelay_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_dllMode_t txDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetRxDelay_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_dllMode_t *rxDelayMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetTxDelay_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_dllMode_t *txDelayMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetRxPortLookupMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t lookupMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetRxPortLookupMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *lookupMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_SetCutThroughMinByteCount_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t minByteCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetCutThroughMinByteCount_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *minByteCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_CheckSecurityVersion_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_UpdateSecurityVersion_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p);

static int32_t SES_GetExtendedStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_extendedStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_ClearExtendedStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    const SES_extendedStatistics_t* stat_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_SetBufferUsageNotificationLimit_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int32_t percentUtilization,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);

static int32_t SES_GetSoftwareInterfaceStatistics_non_blocking(
    sesID_t sesId,
    SES_ethStatistics_t *ethStats_p,
    SES_spiStatistics_t *spiStats_p,
    int32_t clearLocal,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p);
// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
*
*/
int32_t SES_Init(void)
{
  //RPC_sem_t rebootSem;
  int32_t retVal = SES_PORT_OK;
  uint8_t i = 0;

  /* Check if already initialized to avoid reinitialization */
  if (initStatusFlag_g == true) {
    return SES_PORT_ALREADY_INITIALIZED;
  }

  /* Initialize SES_registeredEvents_g for SES_maxEvents*/
  for (i = 0; i < SES_maxEvents; i++) {
    SES_registeredEvents_g[i].eventId = SES_lastEvent;
    SES_registeredEvents_g[i].subscriptions_p = NULL;
  }

  /* Create state protection semaphores for driver */
  if (SES_txProtectionSem_g == NULL) {
    SES_txProtectionSem_g = SES_PORT_CreateSemaphore(1, 1);
    if (SES_txProtectionSem_g == NULL)
      return SES_PORT_ERROR;
  }

  if (SES_eventProtectionSem_g == NULL) {
    SES_eventProtectionSem_g = SES_PORT_CreateSemaphore(1, 1);
    if (SES_eventProtectionSem_g == NULL)
      return SES_PORT_ERROR;
  }

#ifndef SIGNATURE_TYPE_PRODUCTION
  /* Move development signature data into standard symbol */
  SES_SetImageSignatureTypeToDev();
#endif

  retVal = SES_ROUTE_Init();
  if (retVal != SES_ROUTE_OK) {
    return (retVal);
  }

  retVal = SMP_Init();
  if ((retVal != SES_PORT_OK) && (retVal != SES_PORT_ALREADY_INITIALIZED)){
    return SES_PORT_ERROR;
  }

  retVal = SMP_ForkInit();
  if ((retVal != SES_PORT_OK) && (retVal != SMP_FORK_ALREADY_INITIALIZED)){
    return SES_PORT_ERROR;
  }

  retVal = RPC_InitApiSets();
  if ((retVal != SES_PORT_OK) && (retVal != SES_PORT_ALREADY_INITIALIZED)){
    return SES_PORT_ERROR;
  }

  retVal = SES_ImageTransferInit();
  if (retVal != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }

  /* If everything is OK, set the init flag to avoid reinitialization */
  if (retVal == SES_OK) {
    initStatusFlag_g = true;
  }

  return retVal;
}

/**
*
*/
int32_t SES_GetBootloaderFirmwareInfo(SES_appInfo_t* firmwareInfo_p,
                                      int32_t size)
{
  int8_t rv = SES_OK;

  if ((firmwareInfo_p == NULL) ||
    ((uint32_t)size < sizeof(SES_appInfo_t))) {
    DBG_ERROR("Invalid param\n");
    return SES_PARAM_ERROR;
  }

#ifndef LINK_FIRMWARE_ARRAY
#ifdef SIGNATURE_TYPE_PRODUCTION
  memcpy(firmwareInfo_p, &SES_bootloaderAppInfo_g, size);
#else
  memcpy(firmwareInfo_p, &SES_bootloaderAppInfoDev_g, size);
#endif
#else
  //copy the appInfo data from the image buffer
  memcpy(firmwareInfo_p,
         (SES_bootloader_g + SES_BL_APP_INFO_ADDR),
         (uint32_t)size);
#endif

  return rv;
}

/**
*
*/
int32_t SES_GetLinkState(SES_mac_t mac)
{
  return SES_MX_GetLinkState(DEFAULT_SES_DEVICE_ID, mac);
}

/**
*
*/
int32_t SES_GetMacAddress(SES_mac_t mac, uint8_t *addrBuf_p, int32_t len)
{
  return SES_MX_GetMacAddress(DEFAULT_SES_DEVICE_ID, mac, addrBuf_p, len);
}

/**
*
*/
int32_t SES_SetMacAddress(SES_mac_t mac, const uint8_t *addrBuf_p)
{
  return SES_MX_SetMacAddress(DEFAULT_SES_DEVICE_ID, mac, addrBuf_p);
}

/**
*
*/
int32_t SES_GetPhyConfig(SES_mac_t mac,
                         SES_phyConfig_t *phyConfig_p,
                         int32_t size)
{
  return SES_MX_GetPhyConfig(DEFAULT_SES_DEVICE_ID, mac, phyConfig_p, size);
}

/**
*
*/
int32_t SES_GetLinkPartnerAutoNegStatus(SES_mac_t mac,
                                        uint8_t* partnerAutoNegStatus_p)
{
  return SES_MX_GetLinkPartnerAutoNegStatus(DEFAULT_SES_DEVICE_ID,
                                            mac,
                                            partnerAutoNegStatus_p);
}

/**
*
*/
int32_t SES_SetPhyConfig(SES_mac_t mac, const SES_phyConfig_t *phyConfig_p)
{
  return SES_MX_SetPhyConfig(DEFAULT_SES_DEVICE_ID, mac, phyConfig_p);
}

/**
*
*/
int32_t SES_SetPhyState(SES_mac_t mac, SES_phyAction_t phyCommand)
{
  return SES_MX_SetPhyState(DEFAULT_SES_DEVICE_ID, mac, phyCommand);
}

/**
*
*/
int32_t SES_GetPhyState(SES_mac_t mac, SES_phyAction_t *phyCommand_p)
{
  return SES_MX_GetPhyState(DEFAULT_SES_DEVICE_ID, mac, phyCommand_p);
}

/**
*
*/
int32_t SES_GetPortMediaInterface(SES_mac_t mac,
                                  SES_miiMode_t *miiInterface_p)
{
  return SES_MX_GetPortMediaInterface(DEFAULT_SES_DEVICE_ID,
                                      mac,
                                      miiInterface_p);
}

/**
*
*/
int32_t SES_InitializePorts(uint32_t portCount,
                            const SES_portInit_t *initializePorts_p)
{
  return SES_MX_InitializePorts(DEFAULT_SES_DEVICE_ID,
                                portCount,
                                initializePorts_p);
}

/**
*
*/
int32_t SES_SetGpioDirection(SES_gpioTimerSignal_t signal,
                             const SES_gpioConfig_t *config_p)
{
  return SES_MX_SetGpioDirection(DEFAULT_SES_DEVICE_ID, signal, config_p);
}

/**
*
*/
int32_t SES_SetGpioOut(SES_gpioTimerSignal_t signal,
                       SES_gpioOutputLevel_t value)
{
  return SES_MX_SetGpioOut(DEFAULT_SES_DEVICE_ID, signal, value);
}

/**
*
*/
int32_t SES_GetGpioTimerConfig(SES_gpioTimerSignal_t signal,
                               SES_gpioTimerConfig_t *config_p,
                               int32_t size)
{
  return SES_MX_GetGpioTimerConfig(DEFAULT_SES_DEVICE_ID,
                                   signal,
                                   config_p,
                                   size);
}

/**
*
*/
int32_t SES_SetGpioTimerConfig(SES_gpioTimerSignal_t signal,
                               const SES_gpioTimerConfig_t *config_p)
{
  return SES_MX_SetGpioTimerConfig(DEFAULT_SES_DEVICE_ID, signal, config_p);
}

/**
*
*/
int32_t SES_ReadPhyReg(SES_mac_t mac, uint32_t regAddr, uint16_t *data_p)
{
  return SES_MX_ReadPhyReg(DEFAULT_SES_DEVICE_ID, mac, regAddr, data_p);
}

/**
*
*/
int32_t SES_WritePhyReg(SES_mac_t mac, uint32_t regAddr, uint16_t data)
{
  return SES_MX_WritePhyReg(DEFAULT_SES_DEVICE_ID, mac, regAddr, data);
}

/**
*
*/
int32_t SES_MdioSetClockSpeed(SES_mdioFreq_t speed)
{
  return SES_MX_MdioSetClockSpeed(DEFAULT_SES_DEVICE_ID, speed);
}

/**
*
*/
int32_t SES_GetFirmwareInfo(SES_appInfo_t *firmwareInfo_p, int32_t size)
{
  return SES_MX_GetFirmwareInfo(DEFAULT_SES_DEVICE_ID, firmwareInfo_p, size);
}

/**
*
*/
int32_t SES_GetStatistics(SES_mac_t mac, SES_statistic_t *stat_p, int32_t size)
{
  return SES_MX_GetStatistics(DEFAULT_SES_DEVICE_ID, mac, stat_p, size);
}

/**
*
*/
int32_t SES_ClearStatistics(SES_mac_t mac, const SES_statistic_t *stat_p)
{
  return SES_MX_ClearStatistics(DEFAULT_SES_DEVICE_ID, mac, stat_p);
}

/**
*
*/
int32_t SES_AddStaticTableEntry(uint8_t *macAddr_p,
                                uint16_t vlanId,
                                uint8_t portMap)
{
  return SES_MX_AddStaticTableEntry(DEFAULT_SES_DEVICE_ID,
                                    macAddr_p,
                                    vlanId,
                                    portMap);
}

/**
*
*/
int32_t SES_ReadStaticTableEntry(int index,
                                 uint8_t *macAddr_p,
                                 uint8_t *macMask_p,
                                 uint16_t *vlanID_p,
                                 uint16_t *vlanMask_p,
                                 int *sourceEntry_p,
                                 int *override_p,
                                 int *sourceOverride_p,
                                 int *hsrOrPrpSupervisory_p,
                                 SES_dynTblLookup_t *lookupType_p,
                                 uint8_t *portMap_p,
                                 int *sendToAE_p,
                                 int *danp_p,
                                 int *cutThrough_p,
                                 int *syntTimestamp_p,
                                 int *localTimestamp_p,
                                 SES_dynTblSeqMgmt_t *sequenceMgmt_p,
                                 int32_t *rxSequenceSet_p,
                                 int32_t *transmitFilter_p,
                                 int32_t *receiveFilter_p)
{
  return SES_MX_ReadStaticTableEntry(DEFAULT_SES_DEVICE_ID,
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
int32_t SES_AddStaticTableEntryEx(uint8_t lookupPriority,
                                  uint8_t *macAddr_p,
                                  uint8_t *macMask_p,
                                  uint16_t vlanId,
                                  uint16_t vlanMask,
                                  uint8_t sourceEntry,
                                  uint8_t override,
                                  uint8_t sourceOverride,
                                  uint8_t hsrOrPrpSupervisory,
                                  SES_dynTblLookup_t lookupType,
                                  uint8_t portMap,
                                  uint8_t sendToAE,
                                  uint8_t danp,
                                  uint8_t cutThrough,
                                  uint8_t syntTimestamp,
                                  uint8_t localTimestamp,
                                  SES_dynTblSeqMgmt_t sequenceMgmt,
                                  int32_t rxSequenceSet,
                                  int32_t transmitFilter,
                                  int32_t receiveFilter,
                                  int32_t *index_p)
{
  return SES_MX_AddStaticTableEntryEx(DEFAULT_SES_DEVICE_ID,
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
int32_t SES_RmStaticTableEntry(uint8_t *macAddr_p, uint16_t vlanId, int32_t sourceEntry)
{
  return SES_MX_RmStaticTableEntry(DEFAULT_SES_DEVICE_ID, macAddr_p, vlanId, sourceEntry);
}

/**
*
*/
int32_t SES_RmStaticTableEntryByIndex(int32_t index)
{
  return SES_MX_RmStaticTableEntryByIndex(DEFAULT_SES_DEVICE_ID, index);
}

/**
*
*/
int32_t SES_SetDynamicTblAgeOutPeriod(uint32_t ageOutMs)
{
  return SES_MX_SetDynamicTblAgeOutPeriod(DEFAULT_SES_DEVICE_ID, ageOutMs);
}

/**
 * Get the dynamic table age out period
 */
int32_t SES_GetDynamicTblAgeOutPeriod(uint32_t *ageOutMs_p)
{
  return SES_MX_GetDynamicTblAgeOutPeriod(DEFAULT_SES_DEVICE_ID, ageOutMs_p);
}

/**
*
*/
int32_t SES_ReadDynamicTable(int startIndex,
                             int lastIndex,
                             SES_dynTblEntry_t *dynTblEntry_p,
                             uint16_t *validEntries_p)
{
  return SES_MX_ReadDynamicTable(DEFAULT_SES_DEVICE_ID,
                                 startIndex,
                                 lastIndex,
                                 dynTblEntry_p,
                                 validEntries_p);
}

/**
*
*/
int32_t SES_FlushDynamicTable(void)
{
  return SES_MX_FlushDynamicTable(DEFAULT_SES_DEVICE_ID);
}

/**
*
*/
int32_t SES_FlushDynamicTableEx(bool all,
                                uint8_t portMap,
                                bool setAndOp,
                                uint16_t vlanID)
{
  return SES_MX_FlushDynamicTableEx(DEFAULT_SES_DEVICE_ID,
                                    all,
                                    portMap,
                                    setAndOp,
                                    vlanID);
}

int32_t SES_AddExtendedStaticRoute_Simple(uint16_t ethertype,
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
  return SES_MX_AddExtendedStaticRoute_Simple(DEFAULT_SES_DEVICE_ID,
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

int32_t SES_AddExtendedStaticRoute_IPv4TcpUdp(uint8_t dscp,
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
  return SES_MX_AddExtendedStaticRoute_IPv4TcpUdp(DEFAULT_SES_DEVICE_ID,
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

int32_t SES_AddExtendedStaticRoute_IPv6TcpUdp(uint8_t diffSer,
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
  return SES_MX_AddExtendedStaticRoute_IPv6TcpUdp(DEFAULT_SES_DEVICE_ID,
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

int32_t SES_SetExtendedLookupEntryPortMap(int routeNum, uint8_t portMap, bool sendToAe) {
  return SES_MX_SetExtendedLookupEntryPortMap(DEFAULT_SES_DEVICE_ID, routeNum, portMap, sendToAe);
}

int32_t SES_GetExtendedLookupEntryPortMap(uint32_t entryId, uint8_t *portMap_p, bool *sendToAe_p) {
  return SES_MX_GetExtendedLookupEntryPortMap(DEFAULT_SES_DEVICE_ID, entryId, portMap_p, sendToAe_p);
}

int32_t SES_SetExtLookupRule(uint16_t ethertype,
                             uint16_t *fieldOffsets_p,
                             uint16_t *fieldSizes_p,
                             int fieldCount)
{
  return SES_MX_SetExtLookupRule(DEFAULT_SES_DEVICE_ID,
                                 ethertype,
                                 fieldOffsets_p,
                                 fieldSizes_p,
                                 fieldCount);
}

int32_t SES_InstallExtLookupEntry(uint16_t ethertype,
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
  return SES_MX_InstallExtLookupEntry(DEFAULT_SES_DEVICE_ID,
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

int32_t SES_UninstallExtLookupEntry(int extendedTableIndex)
{
  return SES_MX_UninstallExtLookupEntry(DEFAULT_SES_DEVICE_ID,
                                        extendedTableIndex);
}

int32_t SES_RemoveExtLookupRule(uint16_t ethertype)
{
  return SES_MX_RemoveExtLookupRule(DEFAULT_SES_DEVICE_ID,
                                    ethertype);
}

/**
*
*/
int32_t SES_GetPhyDelays(SES_mac_t mac,
                         int16_t *rxDelay_p,
                         int16_t *txDelay_p)
{
  return SES_MX_GetPhyDelays(DEFAULT_SES_DEVICE_ID,
                             mac,
                             rxDelay_p,
                             txDelay_p);
}

/**
*
*/
int32_t SES_GetInterfaces(SES_interfaceDescriptor_t interfaceArray[],
                          int32_t arrayLength)
{
  return SES_MX_GetInterfaces(DEFAULT_SES_DEVICE_ID,
                              interfaceArray,
                              arrayLength);
}

/**
*  SES_SystemReset
*/
int32_t SES_SystemReset(void)
{
  return SES_MX_SystemReset(DEFAULT_SES_DEVICE_ID);
}

/**
*
*/
int32_t SES_GetMtuSize(SES_mac_t mac, uint16_t *size_p)
{
  return SES_MX_GetMtuSize(DEFAULT_SES_DEVICE_ID, mac, size_p);
}

/**
*
*/
int32_t SES_SetMtuSize(SES_mac_t mac, uint16_t size)
{
  return SES_MX_SetMtuSize(DEFAULT_SES_DEVICE_ID, mac, size);
}

/**
 * Get the Store-and-Forward Mask for a port
 */
int32_t SES_GetStoreAndForwardMask(SES_mac_t mac,
                                   SES_queueFrameSwitching_t *mask_p)
{
  return SES_MX_GetStoreAndForwardMask(DEFAULT_SES_DEVICE_ID, mac, mask_p);
}

/**
 * Set the Store-and-Forward Mask for a port
 */
int32_t SES_SetStoreAndForwardMask(SES_mac_t mac,
                                   SES_queueFrameSwitching_t *mask_p)
{
  return SES_MX_SetStoreAndForwardMask(DEFAULT_SES_DEVICE_ID, mac, mask_p);
}

/**
* Get the unicast miss return
*/
int32_t SES_GetUnicastMissReturn(SES_mac_t mac,
                                 uint8_t *portMap_p,
                                 bool *sendToAe_p,
                                 bool *cutThrough_p,
                                 uint8_t *lookupDone_p,
                                 uint8_t *txFilter_p,
                                 bool *txFilterValid_p,
                                 uint8_t *rxFilter_p,
                                 bool *rxFilterValid_p)
{
  return SES_MX_GetUnicastMissReturn(DEFAULT_SES_DEVICE_ID,
                                     mac,
                                     portMap_p,
                                     sendToAe_p,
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
int32_t SES_SetUnicastMissReturn(SES_mac_t mac,
                                 uint8_t portMap,
                                 bool sendToAe,
                                 bool cutThrough,
                                 uint8_t lookupDone,
                                 uint8_t txFilter,
                                 bool txFilterValid,
                                 uint8_t rxFilter,
                                 bool rxFilterValid)
{
  return SES_MX_SetUnicastMissReturn(DEFAULT_SES_DEVICE_ID,
                                     mac,
                                     portMap,
                                     sendToAe,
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
int32_t SES_GetMulticastMissReturn(SES_mac_t mac,
                                   uint8_t *portMap_p,
                                   bool *sendToAe_p,
                                   bool *cutThrough_p,
                                   uint8_t *lookupDone_p,
                                   uint8_t *txFilter_p,
                                   bool *txFilterValid_p,
                                   uint8_t *rxFilter_p,
                                   bool *rxFilterValid_p)
{
  return SES_MX_GetMulticastMissReturn(DEFAULT_SES_DEVICE_ID,
                                       mac,
                                       portMap_p,
                                       sendToAe_p,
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
int32_t SES_SetMulticastMissReturn(SES_mac_t mac,
                                   uint8_t portMap,
                                   bool sendToAe,
                                   bool cutThrough,
                                   uint8_t lookupDone,
                                   uint8_t txFilter,
                                   bool txFilterValid,
                                   uint8_t rxFilter,
                                   bool rxFilterValid)
{
  return SES_MX_SetMulticastMissReturn(DEFAULT_SES_DEVICE_ID,
                                       mac,
                                       portMap,
                                       sendToAe,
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
int32_t SES_GetDynTblEntryUsage(uint16_t *entryCount_p)
{
  return SES_MX_GetDynTblEntryUsage(DEFAULT_SES_DEVICE_ID, entryCount_p);
}

int32_t SES_GetLearnMode(SES_learningMode_t *mode_p)
{
  return SES_MX_GetLearnMode(DEFAULT_SES_DEVICE_ID, mode_p);
}

int32_t SES_SetRxPortMinFrameLength(
    SES_mac_t port,
    int32_t byteLength)
{
  return SES_MX_SetRxPortMinFrameLength(DEFAULT_SES_DEVICE_ID,
                                        port,
                                        byteLength);
}

int32_t SES_GetGpioDriveStrength(
    SES_typeDriveSignal_t signalType,
    SES_gpioSignal_t signal,
    SES_driveStrength_t *strength_p)
{
  return SES_MX_GetGpioDriveStrength(DEFAULT_SES_DEVICE_ID,
                                     signalType,
                                     signal,
                                     strength_p);
}

int32_t SES_SetGpioDriveStrength(
    SES_typeDriveSignal_t signalType,
    SES_gpioSignal_t signal,
    SES_driveStrength_t strength)
{
  return SES_MX_SetGpioDriveStrength(DEFAULT_SES_DEVICE_ID,
                                     signalType,
                                     signal,
                                     strength);
}

int32_t SES_SetRxDelay(SES_mac_t mac, SES_dllMode_t rxDelayMode)
{
  return SES_MX_SetRxDelay(DEFAULT_SES_DEVICE_ID,
                           mac,
                           rxDelayMode);
}

int32_t SES_SetTxDelay(SES_mac_t mac, SES_dllMode_t txDelayMode)
{
  return SES_MX_SetTxDelay(DEFAULT_SES_DEVICE_ID,
                           mac,
                           txDelayMode);
}

int32_t SES_GetRxDelay(SES_mac_t mac, SES_dllMode_t *rxDelayMode_p)
{
  return SES_MX_GetRxDelay(DEFAULT_SES_DEVICE_ID,
                           mac,
                           rxDelayMode_p);
}

int32_t SES_GetTxDelay(SES_mac_t mac, SES_dllMode_t *txDelayMode_p)
{
  return SES_MX_GetTxDelay(DEFAULT_SES_DEVICE_ID,
                           mac,
                           txDelayMode_p);
}

int32_t SES_SetRxPortLookupMode(SES_mac_t mac,
                                uint8_t lookupMode)
{
  return SES_MX_SetRxPortLookupMode(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    lookupMode);
}

int32_t SES_GetRxPortLookupMode(SES_mac_t mac,
                                uint8_t *lookupMode_p)
{
  return SES_MX_GetRxPortLookupMode(DEFAULT_SES_DEVICE_ID,
                                    mac,
                                    lookupMode_p);
}

int32_t SES_SetCutThroughMinByteCount(SES_mac_t mac,
                                      uint8_t minByteCount)
{
  return SES_MX_SetCutThroughMinByteCount(DEFAULT_SES_DEVICE_ID,
                                          mac,
                                          minByteCount);
}

int32_t SES_GetCutThroughMinByteCount(SES_mac_t mac,
                                      uint8_t *minByteCount_p)
{
  return SES_MX_GetCutThroughMinByteCount(DEFAULT_SES_DEVICE_ID,
                                          mac,
                                          minByteCount_p);
}

int32_t SES_CheckSecurityVersion(void)
{
  return SES_MX_CheckSecurityVersion(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_UpdateSecurityVersion(void)
{
  return SES_MX_UpdateSecurityVersion(DEFAULT_SES_DEVICE_ID);
}

int32_t SES_GetSecurityVersionInfo(uint32_t *versionInfo_p)
{
  if (versionInfo_p == NULL) {
    return SES_PARAM_ERROR;
  }

  #ifndef LINK_FIRMWARE_ARRAY
    *versionInfo_p = 0;
    return SES_UNKNOWN;
  #else
    memcpy(versionInfo_p,
           (SES_firmware_g + SES_SEC_VERS_INFO_ADDR),
           sizeof(uint32_t));
  #endif

  return SES_OK;
}

/**
 * Get the extended statistics for a port
 */
int32_t SES_GetExtendedStatistics(SES_mac_t mac,
                                  SES_extendedStatistics_t *stats_p)
{
  return SES_MX_GetExtendedStatistics(DEFAULT_SES_DEVICE_ID, mac, stats_p);
}

/**
 * Clear the extended statistics for a port
 */
int32_t SES_ClearExtendedStatistics(SES_mac_t mac,
                                    const SES_extendedStatistics_t* stat_p)
{
  return SES_MX_ClearExtendedStatistics(DEFAULT_SES_DEVICE_ID, mac, stat_p);
}

/**
 * Set the buffer usage notification limit for a port
 */
int32_t SES_SetBufferUsageNotificationLimit(SES_mac_t mac,
                                            int32_t percentUtilization)
{
  return SES_MX_SetBufferUsageNotificationLimit(DEFAULT_SES_DEVICE_ID,
                                                mac,
                                                percentUtilization);
}

/**
 * Get the Ethernet and SPI statistics and errors
 */
int32_t SES_GetSoftwareInterfaceStatistics(SES_ethStatistics_t *ethStats_p,
                                           SES_spiStatistics_t *spiStats_p,
                                           int32_t clearLocal)
{
  return SES_MX_GetSoftwareInterfaceStatistics(DEFAULT_SES_DEVICE_ID,
                                               ethStats_p,
                                               spiStats_p,
                                               clearLocal);
}

/**
*
*/
int32_t SES_MX_GetLinkState(sesID_t sesId, SES_mac_t mac)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLinkState_non_blocking(sesId,
                                     mac,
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
int32_t SES_MX_GetMacAddress(sesID_t sesId,
                             SES_mac_t mac,
                             uint8_t *addrBuf_p,
                             int32_t len)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetMacAddress_non_blocking(sesId,
                                      mac,
                                      addrBuf_p,
                                      len,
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
int32_t SES_MX_SetMacAddress(sesID_t sesId,
                             SES_mac_t mac,
                             const uint8_t *addrBuf_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t intfId = SES_ROUTE_GetInterfaceFromSesId(sesId);
  int32_t retVal = SES_PORT_ERROR;
  uint8_t prevDevMacAddr[6];

  if (intfId < SES_ROUTE_OK) {
    return intfId;
  }

  if (mac == SES_macPrimary) {
    // The primary MAC is updated, store the current device MAC address
    memcpy(prevDevMacAddr, SES_ROUTE_GetDeviceMac(sesId), SES_MAC_SIZE);
    // Add new filter entry
    rv = SES_ROUTE_UpdateFilter(intfId,
                                (uint8_t *)addrBuf_p,
                                0, // ethertype
                                SES_PORT_filterOperationAddSrcMac);
    if (rv != SES_ROUTE_OK) {
      return SES_PORT_ERROR;
    }
  }

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetMacAddress_non_blocking(sesId,
                                      mac,
                                      addrBuf_p,
                                      NULL,
                                      sem,
                                      &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_OK) {
      // success -- response message received
      if (mac == SES_macPrimary) {
        // Remove old filter entry only if the new MAC address is different
        if ((memcmp(addrBuf_p, prevDevMacAddr, SES_MAC_SIZE)) != 0) {
          rv = SES_ROUTE_UpdateFilter(intfId,
                                      prevDevMacAddr,
                                      0, // ethertype
                                      SES_PORT_filterOperationRemoveSrcMac);
          if (rv != SES_ROUTE_OK) {
            RPC_ReturnPoolSem(sem);
            return SES_PORT_ERROR;
          }
        }
        SES_ROUTE_SetDeviceMac(sesId,(uint8_t *)addrBuf_p);
      }
    } else if (rv == SES_PORT_TIMEOUT) {
      if (mac == SES_macPrimary) {
      // response timeout/error. Remove previously added filter entry
        rv = SES_ROUTE_UpdateFilter(intfId,
                                   (uint8_t *)addrBuf_p,
                                   0, // ethertype
                                   SES_PORT_filterOperationRemoveSrcMac);
        if (rv != SES_ROUTE_OK) {
          RPC_ReturnPoolSem(sem);
          return SES_PORT_ERROR;
        }
      }
      retVal = SES_PORT_TIMEOUT;
    }
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

/**
*
*/
int32_t SES_MX_GetPhyConfig(sesID_t sesId,
                            SES_mac_t mac,
                            SES_phyConfig_t *phyConfig_p,
                            int32_t size)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPhyConfig_non_blocking(sesId,
                                     mac,
                                     phyConfig_p,
                                     size,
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

  if (retVal == SES_OK && phyConfig_p != NULL) {
    uint32_t *u32 = (uint32_t *)phyConfig_p;
    size_t count = (size < (int32_t)sizeof(SES_phyConfig_t) ? (size_t)size : sizeof(SES_phyConfig_t)) / sizeof(uint32_t);
    for (size_t i = 0; i < count; i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;
}

/**
*
*/
int32_t SES_MX_GetLinkPartnerAutoNegStatus(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint8_t* partnerAutoNegStatus_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLinkPartnerAutoNegStatus_non_blocking(sesId,mac,
                                                    partnerAutoNegStatus_p,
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
int32_t SES_MX_SetPhyConfig(sesID_t sesId,
                            SES_mac_t mac,
                            const SES_phyConfig_t *phyConfig_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetPhyConfig_non_blocking(sesId,
                                     mac,
                                     phyConfig_p,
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
int32_t SES_MX_SetPhyState(sesID_t sesId,
                           SES_mac_t mac,
                           SES_phyAction_t phyCommand)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetPhyState_non_blocking(sesId,
                                    mac,
                                    phyCommand,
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
int32_t SES_MX_GetPhyState(sesID_t sesId,
                           SES_mac_t mac,
                           SES_phyAction_t *phyCommand_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPhyState_non_blocking(sesId,
                                    mac,
                                    phyCommand_p,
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
int32_t SES_MX_GetPortMediaInterface(sesID_t sesId,
                                     SES_mac_t mac,
                                     SES_miiMode_t *miiInterface_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPortMediaInterface_non_blocking(sesId,
                                              mac,
                                              miiInterface_p,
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
int32_t SES_MX_InitializePorts(sesID_t sesId,
                               uint32_t portCount,
                               const SES_portInit_t *initializePorts_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_InitializePorts_non_blocking(sesId,
                                        portCount,
                                        initializePorts_p,
                                        NULL,
                                        sem,
                                        &retVal);
  if (rv == RPC_OK) {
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
int32_t SES_MX_SetGpioDirection(sesID_t sesId,
                                SES_gpioTimerSignal_t signal,
                                const SES_gpioConfig_t *config_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetGpioDirection_non_blocking(sesId,
                                         signal,
                                         config_p,
                                         NULL,
                                         sem,
                                         &retVal);
  if (rv == RPC_OK) {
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
int32_t SES_MX_SetGpioOut(sesID_t sesId,
                          SES_gpioTimerSignal_t signal,
                          SES_gpioOutputLevel_t value)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetGpioOut_non_blocking(sesId,
                                   signal,
                                   value,
                                   NULL,
                                   sem,
                                   &retVal);
  if (rv == RPC_OK) {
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
int32_t SES_MX_GetGpioTimerConfig(sesID_t sesId,
                                  SES_gpioTimerSignal_t signal,
                                  SES_gpioTimerConfig_t *config_p,
                                  int32_t size)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetGpioTimerConfig_non_blocking(sesId,
                                           signal,
                                           config_p,
                                           size,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == RPC_OK) {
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

  if (retVal == SES_OK && config_p != NULL) {
    config_p->gpioConfig.state = (SES_gpioTimerstate_t)le32toh((uint32_t)config_p->gpioConfig.state);
    config_p->timerMode = (SES_timerMode_t)le32toh((uint32_t)config_p->timerMode);
    config_p->outputHighPulseWidth = le32toh(config_p->outputHighPulseWidth);
    config_p->outputLowPulseWidth = le32toh(config_p->outputLowPulseWidth);
    config_p->outputPhase = le32toh(config_p->outputPhase);
  }

  return retVal;
}

/**
*
*/
int32_t SES_MX_SetGpioTimerConfig(sesID_t sesId,
                                  SES_gpioTimerSignal_t signal,
                                  const SES_gpioTimerConfig_t *config_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetGpioTimerConfig_non_blocking(sesId,
                                           signal,
                                           config_p,
                                           NULL,
                                           sem,
                                           &retVal);
  if (rv == RPC_OK) {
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
int32_t SES_MX_ReadPhyReg(sesID_t sesId,
                          SES_mac_t mac,
                          uint32_t regAddr,
                          uint16_t *data_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReadPhyReg_non_blocking(sesId,
                                   mac,
                                   regAddr,
                                   data_p,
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
int32_t SES_MX_WritePhyReg(sesID_t sesId,
                           SES_mac_t mac,
                           uint32_t regAddr,
                           uint16_t data)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_WritePhyReg_non_blocking(sesId,
                                    mac,
                                    regAddr,
                                    data,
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
int32_t SES_MX_MdioSetClockSpeed(sesID_t sesId,
                                 SES_mdioFreq_t speed)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_MdioSetClockSpeed_non_blocking(sesId,
                                          speed,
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
int32_t SES_MX_GetFirmwareInfo(sesID_t sesId,
                               SES_appInfo_t *firmwareInfo_p,
                               int32_t size)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetFirmwareInfo_non_blocking(sesId,
                                        firmwareInfo_p,
                                        size,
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

  if (retVal == SES_OK && firmwareInfo_p != NULL) {
    firmwareInfo_p->appInfoVersion = le32toh(firmwareInfo_p->appInfoVersion);
    firmwareInfo_p->buildNumber = le32toh(firmwareInfo_p->buildNumber);
  }

  return retVal;
}

/**
*
*/
int32_t SES_MX_GetStatistics(sesID_t sesId,
                             SES_mac_t mac,
                             SES_statistic_t *stat_p,
                             int32_t size)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetStatistics_non_blocking(sesId,
                                      mac,
                                      stat_p,
                                      size,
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

  if (retVal == SES_OK && stat_p != NULL) {
    uint32_t *u32 = (uint32_t *)stat_p;
    size_t count = (size < (int32_t)sizeof(SES_statistic_t) ? (size_t)size : sizeof(SES_statistic_t)) / sizeof(uint32_t);
    for (size_t i = 0; i < count; i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;
}

/**
*
*/
int32_t SES_MX_ClearStatistics(sesID_t sesId,
                               SES_mac_t mac,
                               const SES_statistic_t *stat_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ClearStatistics_non_blocking(sesId,
                                        mac,
                                        stat_p,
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
int32_t SES_MX_AddStaticTableEntry(sesID_t sesId,
                                   uint8_t *macAddr_p,
                                   uint16_t vlanId,
                                   uint8_t portMap)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddStaticTableEntry_non_blocking(sesId,
                                            macAddr_p,
                                            vlanId,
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
*
*/
int32_t SES_MX_ReadStaticTableEntry(sesID_t sesId,
                                    int index,
                                    uint8_t *macAddr_p,
                                    uint8_t *macMask_p,
                                    uint16_t *vlanID_p,
                                    uint16_t *vlanMask_p,
                                    int *sourceEntry_p,
                                    int *override_p,
                                    int *sourceOverride_p,
                                    int *hsrOrPrpSupervisory_p,
                                    SES_dynTblLookup_t *lookupType_p,
                                    uint8_t *portMap_p,
                                    int *sendToAE_p,
                                    int *danp_p,
                                    int *cutThrough_p,
                                    int *syntTimestamp_p,
                                    int *localTimestamp_p,
                                    SES_dynTblSeqMgmt_t *sequenceMgmt_p,
                                    int32_t *rxSequenceSet_p,
                                    int32_t *transmitFilter_p,
                                    int32_t *receiveFilter_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReadStaticTableEntry_non_blocking(sesId,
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
int32_t SES_MX_AddStaticTableEntryEx(sesID_t sesId,
                                     uint8_t lookupPriority,
                                     uint8_t *macAddr_p,
                                     uint8_t *macMask_p,
                                     uint16_t vlanId,
                                     uint16_t vlanMask,
                                     uint8_t sourceEntry,
                                     uint8_t override,
                                     uint8_t sourceOverride,
                                     uint8_t hsrOrPrpSupervisory,
                                     SES_dynTblLookup_t lookupType,
                                     uint8_t portMap,
                                     uint8_t sendToAE,
                                     uint8_t danp,
                                     uint8_t cutThrough,
                                     uint8_t syntTimestamp,
                                     uint8_t localTimestamp,
                                     SES_dynTblSeqMgmt_t sequenceMgmt,
                                     int32_t rxSequenceSet,
                                     int32_t transmitFilter,
                                     int32_t receiveFilter,
                                     int32_t *index_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_AddStaticTableEntryEx_non_blocking(sesId,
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
int32_t SES_MX_RmStaticTableEntry(sesID_t sesId,
                                  uint8_t *macAddr_p,
                                  uint16_t vlanId,
                                  int32_t sourceEntry)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RmStaticTableEntry_non_blocking(sesId,
                                           macAddr_p,
                                           vlanId,
                                           sourceEntry,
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

/**
*
*/
int32_t SES_MX_RmStaticTableEntryByIndex(sesID_t sesId, int32_t index)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RmStaticTableEntryByIndex_non_blocking(sesId,
                                                  index,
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
int32_t SES_MX_SetDynamicTblAgeOutPeriod(sesID_t sesId, uint32_t ageOutMs)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetDynamicTblAgeOutPeriod_non_blocking(sesId,
                                                  ageOutMs,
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
 * Get the dynamic table age out period
 */
int32_t SES_MX_GetDynamicTblAgeOutPeriod(sesID_t sesId, uint32_t *ageOutMs_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetDynamicTblAgeOutPeriod_non_blocking(sesId,
                                                  ageOutMs_p,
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

int32_t SES_MX_GetDynTblEntryUsage(sesID_t sesId, uint16_t *entryCount_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetDynTblEntryUsage_non_blocking(sesId,
                                            entryCount_p,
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

int32_t SES_MX_GetLearnMode(sesID_t sesId, SES_learningMode_t *mode_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetLearnMode_non_blocking(sesId,
                                     mode_p,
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
int32_t SES_MX_ReadDynamicTable(sesID_t sesId,
                                int startIndex,
                                int lastIndex,
                                SES_dynTblEntry_t *dynTblEntry_p,
                                uint16_t *validEntries_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ReadDynamicTable_non_blocking(sesId,
                                         startIndex,
                                         lastIndex,
                                         dynTblEntry_p,
                                         validEntries_p,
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

  if (retVal == SES_OK && dynTblEntry_p != NULL && validEntries_p != NULL) {
    for (uint16_t i = 0; i < *validEntries_p; i++) {
      dynTblEntry_p[i].vlanID = le16toh(dynTblEntry_p[i].vlanID);
    }
  }

  return retVal;
}

/**
*
*/
int32_t SES_MX_FlushDynamicTable(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FlushDynamicTable_non_blocking(sesId,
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
int32_t SES_MX_FlushDynamicTableEx(sesID_t sesId,
                                   bool all,
                                   uint8_t portMap,
                                   bool setAndOp,
                                   uint16_t vlanID)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_FlushDynamicTableEx_non_blocking(sesId,
                                            all,
                                            portMap,
                                            setAndOp,
                                            vlanID,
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

/*
 * Add a simple extended static route
 */
int32_t SES_MX_AddExtendedStaticRoute_Simple(sesID_t sesId,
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
  int32_t rv;
  uint16_t offset = 0;
  uint16_t size = 14;

  rv = SES_MX_SetExtLookupRule(sesId,
                               ethertype,
                               &offset,
                               &size,
                               1);
  if ((rv == SES_EXT_RULE_ALREADY_INSTALLED) || (rv == SES_PORT_OK)) {
    rv = SES_MX_InstallExtLookupEntry(sesId,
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
int32_t SES_MX_AddExtendedStaticRoute_IPv4TcpUdp(sesID_t sesId,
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
  int32_t rv = 0;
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

  rv = SES_MX_InstallExtLookupEntry(sesId,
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
int32_t SES_MX_AddExtendedStaticRoute_IPv6TcpUdp(sesID_t sesId,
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
  int32_t rv = 0;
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

  rv = SES_MX_InstallExtLookupEntry(sesId,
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
int32_t SES_MX_SetExtendedLookupEntryPortMap(sesID_t sesId, int routeNum, uint8_t portMap, bool sendToAe)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetExtendedLookupEntryPortMap_non_blocking(sesId,
                                                      routeNum,
                                                      portMap,
                                                      sendToAe,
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
 * Get the port map for a previously-installed extended lookup entry
 */
int32_t SES_MX_GetExtendedLookupEntryPortMap(sesID_t sesId, uint32_t entryId, uint8_t *portMap_p, bool *sendToAe_p)
{
  int rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetExtendedLookupEntryPortMap_non_blocking(sesId,
                                                      entryId,
                                                      portMap_p,
                                                      sendToAe_p,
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
 * Set an extended lookup rule
 */
int32_t SES_MX_SetExtLookupRule(sesID_t sesId,
                                uint16_t ethertype,
                                uint16_t *fieldOffsets_p,
                                uint16_t *fieldSizes_p,
                                int fieldCount)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetExtLookupRule_non_blocking(sesId,
                                         ethertype,
                                         fieldOffsets_p,
                                         fieldSizes_p,
                                         fieldCount,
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
 * Install an extended table entry
 */
int32_t SES_MX_InstallExtLookupEntry(sesID_t sesId,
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
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_InstallExtLookupEntry_non_blocking(sesId,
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
 * Uninstall a previously-installed extended table entry
 */
int32_t SES_MX_UninstallExtLookupEntry(sesID_t sesId, int extendedTableIndex)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_UninstallExtLookupEntry_non_blocking(sesId,
                                                extendedTableIndex,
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
 * Remove a previously-installed extended lookup rule
 */
int32_t SES_MX_RemoveExtLookupRule(sesID_t sesId, uint16_t ethertype)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_RemoveExtLookupRule_non_blocking(sesId,
                                            ethertype,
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
int32_t SES_MX_GetPhyDelays(sesID_t sesId,
                            SES_mac_t mac,
                            int16_t *rxDelay_p,
                            int16_t *txDelay_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetPhyDelays_non_blocking(sesId,
                                     mac,
                                     rxDelay_p,
                                     txDelay_p,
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
int32_t SES_MX_GetInterfaces(sesID_t sesId,
                             SES_interfaceDescriptor_t interfaceArray[],
                             int32_t arrayLength)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetInterfaces_non_blocking(sesId,
                                      interfaceArray,
                                      arrayLength,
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

  if (retVal >= 0 && interfaceArray != NULL) {
    int32_t count = (retVal > 0 && retVal <= arrayLength) ? retVal : arrayLength;
    for (int32_t i = 0; i < count; i++) {
      interfaceArray[i].handle = (int32_t)le32toh((uint32_t)interfaceArray[i].handle);
      interfaceArray[i].identifier = le32toh(interfaceArray[i].identifier);
      interfaceArray[i].numPorts = le32toh(interfaceArray[i].numPorts);
    }
  }

  return retVal;
}

/**
*  SES_SystemReset
*/
int32_t SES_MX_SystemReset(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SystemReset_non_blocking(sesId,
                                    NULL,
                                    sem);
  if (rv == SES_PORT_OK) {
    // request message sent successfully
    rv = SES_PORT_WaitSemaphore(sem, SES_PORT_BLOCK_TIMEOUT);
    if (rv == SES_PORT_TIMEOUT) {
      // response timeout expected. SES can't respond while resetting.
      retVal = SES_PORT_OK;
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
int32_t SES_MX_GetMtuSize(sesID_t sesId, SES_mac_t mac, uint16_t *size_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetMtuSize_non_blocking(sesId,
                                   mac,
                                   size_p,
                                   NULL,
                                   sem,
                                   &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
int32_t SES_MX_SetMtuSize(sesID_t sesId, SES_mac_t mac, uint16_t size)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetMtuSize_non_blocking(sesId,
                                   mac,
                                   size,
                                   NULL,
                                   sem,
                                   &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
 * Get the Store-and-Forward Mask for a port
 */
int32_t SES_MX_GetStoreAndForwardMask(sesID_t sesId,
                                      SES_mac_t mac,
                                      SES_queueFrameSwitching_t *mask_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetStoreAndForwardMask_non_blocking(sesId,
                                               mac,
                                               mask_p,
                                               NULL,
                                               sem,
                                               &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
 * Set the Store-and-Forward Mask for a port
 */
int32_t SES_MX_SetStoreAndForwardMask(sesID_t sesId,
                                      SES_mac_t mac,
                                      SES_queueFrameSwitching_t *mask_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetStoreAndForwardMask_non_blocking(sesId,
                                               mac,
                                               mask_p,
                                               NULL,
                                               sem,
                                               &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
* Get Unicast miss configuration
*/
int32_t SES_MX_GetUnicastMissReturn(sesID_t sesId,
                                    SES_mac_t mac,
                                    uint8_t *portMap_p,
                                    bool *sendToAe_p,
                                    bool *cutThrough_p,
                                    uint8_t *lookupDone_p,
                                    uint8_t *txFilter_p,
                                    bool *txFilterValid_p,
                                    uint8_t *rxFilter_p,
                                    bool *rxFilterValid_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetUnicastMissReturn_non_blocking(sesId,
                                             mac,
                                             portMap_p,
                                             sendToAe_p,
                                             cutThrough_p,
                                             lookupDone_p,
                                             txFilter_p,
                                             txFilterValid_p,
                                             rxFilter_p,
                                             rxFilterValid_p,
                                             NULL,
                                             sem,
                                             &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
 * Set Unicast miss configuration
 */
int32_t SES_MX_SetUnicastMissReturn(sesID_t sesId,
                                    SES_mac_t mac,
                                    uint8_t portMap,
                                    bool sendToAe,
                                    bool cutThrough,
                                    uint8_t lookupDone,
                                    uint8_t txFilter,
                                    bool txFilterValid,
                                    uint8_t rxFilter,
                                    bool rxFilterValid)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetUnicastMissReturn_non_blocking(sesId,
                                             mac,
                                             portMap,
                                             sendToAe,
                                             cutThrough,
                                             lookupDone,
                                             txFilter,
                                             txFilterValid,
                                             rxFilter,
                                             rxFilterValid,
                                             NULL,
                                             sem,
                                             &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
* Get Multicast miss configuration
*/
int32_t SES_MX_GetMulticastMissReturn(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint8_t *portMap_p,
                                      bool *sendToAe_p,
                                      bool *cutThrough_p,
                                      uint8_t *lookupDone_p,
                                      uint8_t *txFilter_p,
                                      bool *txFilterValid_p,
                                      uint8_t *rxFilter_p,
                                      bool *rxFilterValid_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetMulticastMissReturn_non_blocking(sesId,
                                               mac,
                                               portMap_p,
                                               sendToAe_p,
                                               cutThrough_p,
                                               lookupDone_p,
                                               txFilter_p,
                                               txFilterValid_p,
                                               rxFilter_p,
                                               rxFilterValid_p,
                                               NULL,
                                               sem,
                                               &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
 * Set Multicast miss configuration
 */
int32_t SES_MX_SetMulticastMissReturn(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint8_t portMap,
                                      bool sendToAe,
                                      bool cutThrough,
                                      uint8_t lookupDone,
                                      uint8_t txFilter,
                                      bool txFilterValid,
                                      uint8_t rxFilter,
                                      bool rxFilterValid)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetMulticastMissReturn_non_blocking(sesId,
                                               mac,
                                               portMap,
                                               sendToAe,
                                               cutThrough,
                                               lookupDone,
                                               txFilter,
                                               txFilterValid,
                                               rxFilter,
                                               rxFilterValid,
                                               NULL,
                                               sem,
                                               &retVal);

  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

int32_t SES_MX_SetRxPortMinFrameLength(sesID_t sesId,
                                       SES_mac_t port,
                                       int32_t byteLength)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetRxPortMinFrameLength_non_blocking(sesId,
                                                port,
                                                byteLength,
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

int32_t SES_MX_SetPortTimer(sesID_t sesId,
                            SES_portTimer_t portTimer,
                            SES_timer_t timer,
                            uint32_t nsec,
                            uint32_t sec)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetPortTimer_non_blocking(sesId,
                                     portTimer,
                                     timer,
                                     nsec,
                                     sec,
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

int32_t SES_MX_Set1588Timer(sesID_t sesId,
                            SES_timer_t timer,
                            uint32_t nsec,
                            uint32_t sec,
                            bool updateOnlyPortTimers)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_Set1588Timer_non_blocking(sesId,
                                     timer,
                                     nsec,
                                     sec,
                                     updateOnlyPortTimers,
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

int32_t SES_MX_GetGpioDriveStrength(sesID_t sesId,
                                    SES_typeDriveSignal_t signalType,
                                    SES_gpioSignal_t signal,
                                    SES_driveStrength_t *strength_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetGpioDriveStrength_non_blocking(sesId,
                                             signalType,
                                             signal,
                                             strength_p,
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

int32_t SES_MX_SetGpioDriveStrength(sesID_t sesId,
                                    SES_typeDriveSignal_t signalType,
                                    SES_gpioSignal_t signal,
                                    SES_driveStrength_t strength)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetGpioDriveStrength_non_blocking(sesId,
                                             signalType,
                                             signal,
                                             strength,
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

int32_t SES_MX_SetRxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t rxDelayMode)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetRxDelay_non_blocking(sesId,
                                   mac,
                                   rxDelayMode,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_SetTxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t txDelayMode)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetTxDelay_non_blocking(sesId,
                                   mac,
                                   txDelayMode,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_GetRxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t *rxDelayMode_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetRxDelay_non_blocking(sesId,
                                   mac,
                                   rxDelayMode_p,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_GetTxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t *txDelayMode_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetTxDelay_non_blocking(sesId,
                                   mac,
                                   txDelayMode_p,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}
int32_t SES_MX_SetRxPortLookupMode(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t lookupMode)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetRxPortLookupMode_non_blocking(sesId,
                                            mac,
                                            lookupMode,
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

int32_t SES_MX_GetRxPortLookupMode(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t *lookupMode_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetRxPortLookupMode_non_blocking(sesId,
                                            mac,
                                            lookupMode_p,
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

int32_t SES_MX_SetCutThroughMinByteCount(sesID_t sesId,
                                         SES_mac_t mac,
                                         uint8_t minByteCount)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetCutThroughMinByteCount_non_blocking(sesId,
                                                  mac,
                                                  minByteCount,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_GetCutThroughMinByteCount(sesID_t sesId,
                                         SES_mac_t mac,
                                         uint8_t *minByteCount_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetCutThroughMinByteCount_non_blocking(sesId,
                                                  mac,
                                                  minByteCount_p,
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
  } else {
    retVal = rv;
  }

  RPC_ReturnPoolSem(sem);

  return retVal;
}

int32_t SES_MX_CheckSecurityVersion(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_CheckSecurityVersion_non_blocking(sesId,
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

int32_t SES_MX_UpdateSecurityVersion(sesID_t sesId)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_UpdateSecurityVersion_non_blocking(sesId,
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
 * Get the extended statistics for a port
 */
int32_t SES_MX_GetExtendedStatistics(sesID_t sesId,
                                     SES_mac_t mac,
                                     SES_extendedStatistics_t *stats_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetExtendedStatistics_non_blocking(sesId,
                                              mac,
                                              stats_p,
                                              NULL,
                                              sem,
                                              &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

  if (retVal == SES_OK && stats_p != NULL) {
    uint32_t *u32 = (uint32_t *)stats_p;
    for (size_t i = 0; i < sizeof(SES_extendedStatistics_t) / sizeof(uint32_t); i++) {
      u32[i] = le32toh(u32[i]);
    }
  }

  return retVal;
}

/**
 * Clear the extended statistics for a port
 */
int32_t SES_MX_ClearExtendedStatistics(sesID_t sesId,
                                       SES_mac_t mac,
                                       const SES_extendedStatistics_t* stat_p)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_ClearExtendedStatistics_non_blocking(sesId,
                                                mac,
                                                stat_p,
                                                NULL,
                                                sem,
                                                &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
 * Set the buffer usage notification limit for a port
 */
int32_t SES_MX_SetBufferUsageNotificationLimit(sesID_t sesId,
                                               SES_mac_t mac,
                                               int32_t percentUtilization)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_SetBufferUsageNotificationLimit_non_blocking(sesId,
                                                        mac,
                                                        percentUtilization,
                                                        NULL,
                                                        sem,
                                                        &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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
 * Get statistics for SPI and ETH
 */
int32_t SES_MX_GetSoftwareInterfaceStatistics(sesID_t sesId,
                                              SES_ethStatistics_t *ethStats_p,
                                              SES_spiStatistics_t *spiStats_p,
                                              int32_t clearLocal)
{
  int32_t rv = SES_PORT_OK;
  int32_t retVal = SES_PORT_ERROR;

  RPC_sem_t sem = RPC_ReservePoolSem();

  rv = SES_GetSoftwareInterfaceStatistics_non_blocking(sesId,
                                                       ethStats_p,
                                                       spiStats_p,
                                                       clearLocal,
                                                       NULL,
                                                       sem,
                                                       &retVal);
  if (rv == SES_PORT_OK) {
    // request message sent sucessfully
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

  if (retVal == SES_OK) {
    if (ethStats_p != NULL) {
      uint32_t *u32 = (uint32_t *)ethStats_p;
      for (size_t i = 0; i < sizeof(SES_ethStatistics_t) / sizeof(uint32_t); i++) {
        u32[i] = le32toh(u32[i]);
      }
    }
    if (spiStats_p != NULL) {
      uint32_t *u32 = (uint32_t *)spiStats_p;
      for (size_t i = 0; i < sizeof(SES_spiStatistics_t) / sizeof(uint32_t); i++) {
        u32[i] = le32toh(u32[i]);
      }
    }
  }

  return retVal;
}
// End Functions **************************************************************

// Static Functions ***********************************************************

/**
*
*/
static int32_t SES_GetLinkState_non_blocking(sesID_t sesId,
                                             SES_mac_t mac,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetLinkState_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetMacAddress_non_blocking(sesID_t sesId,
                                              SES_mac_t mac,
                                              uint8_t *addrBuf_p,
                                              int32_t len,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetMacAddress_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = (void*)addrBuf_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)len, &reqBuf_p, &rpcMsgSize);     // Field to tell the RPC code how big the response field is
  Put32((uint32_t)len, &reqBuf_p, &rpcMsgSize);     // Field to pass into the API function

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetMacAddress_non_blocking(sesID_t sesId,
                                              SES_mac_t mac,
                                              const uint8_t *addrBuf_p,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetMacAddress_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutMac(addrBuf_p, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPhyConfig_non_blocking(sesID_t sesId,
                                             SES_mac_t mac,
                                             SES_phyConfig_t *phyConfig_p,
                                             int32_t size,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetPhyConfig_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = phyConfig_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_phyConfig_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetLinkPartnerAutoNegStatus_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t* partnerAutoNegStatus_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetLinkPartnerAutoNegStatus_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = partnerAutoNegStatus_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetPhyConfig_non_blocking(sesID_t sesId,
                                             SES_mac_t mac,
                                             const SES_phyConfig_t *phyConfig_p,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetPhyConfig_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* SES_phyConfig_t */
  Put32((sizeof(SES_phyConfig_t)), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)phyConfig_p->type, &reqBuf_p, &rpcMsgSize);          /**< Ignored for SES_SetPhyConfig */
  Put32(phyConfig_p->autoNegEnable, &reqBuf_p, &rpcMsgSize); /**< Use this to Enable/Disable auto negotiation */
  Put32((uint32_t)phyConfig_p->speed, &reqBuf_p, &rpcMsgSize);         /**< Use this to force the speed on a phy */
  Put32((uint32_t)phyConfig_p->duplexMode, &reqBuf_p, &rpcMsgSize);    /**< Use this to force duplex mode on a phy */
  Put32((uint32_t)phyConfig_p->crossover, &reqBuf_p, &rpcMsgSize);     /**< Configure the MDI crossover settings */

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetPhyState_non_blocking(sesID_t sesId,
                                            SES_mac_t mac,
                                            SES_phyAction_t phyCommand,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetPhyState_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)phyCommand, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPhyState_non_blocking(sesID_t sesId,
                                            SES_mac_t mac,
                                            SES_phyAction_t *phyCommand_p,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetPhyState_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = phyCommand_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPortMediaInterface_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_miiMode_t *miiInterface_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetPortMediaInterface_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = miiInterface_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_InitializePorts_non_blocking(
    sesID_t sesId,
    uint32_t portCount,
    const SES_portInit_t *initializePorts_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_PortInitialize_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint32_t i;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32(portCount, &reqBuf_p, &rpcMsgSize);
  Put32((sizeof(SES_portInit_t)*6), &reqBuf_p, &rpcMsgSize); // Length to simulate PutBv
  for (i = 0; i < portCount; i++) {
    /* SES_portInit_t */
    Put32(initializePorts_p[i].enablePort, &reqBuf_p, &rpcMsgSize); /**< desired port&phy state at initialization */
    Put32((uint32_t)initializePorts_p[i].mii, &reqBuf_p, &rpcMsgSize);  /**< inform the port about media interface used */
    Put8(initializePorts_p[i].miiClkDelays.enableRxDelay, &reqBuf_p, &rpcMsgSize);  /**< configure the DLL delays, 0 = disabled, 1 = enabled (For RGMII interface only) */
    Put8(initializePorts_p[i].miiClkDelays.enableTxDelay, &reqBuf_p, &rpcMsgSize);  /**< configure the DLL delays, 0 = disabled, 1 = enabled (For RGMII interface only) */
    Put8(initializePorts_p[i].miiClkDelays.clkSelection, &reqBuf_p, &rpcMsgSize);    /**< configure clock selection, 0 = internal, 1 = external (For RMII interface only) */
    Put8(initializePorts_p[i].linkStatusPolarity, &reqBuf_p, &rpcMsgSize); /**< 1 = active low, 0 = active high */
    Put32((uint32_t)initializePorts_p[i].phyType, &reqBuf_p, &rpcMsgSize);  /**< inform the SES the PHY type used */
    Put8(initializePorts_p[i].phyConfig.autoNegEnable, &reqBuf_p, &rpcMsgSize); /**< Use this to Enable/Disable auto negotiation */
    Put8(initializePorts_p[i].phyConfig.phyPullupCtrl, &reqBuf_p, &rpcMsgSize); /**< 0 = internal, 1 = external */
    Put16(initializePorts_p[i].phyConfig.phyAddr, &reqBuf_p, &rpcMsgSize);  /**< inform the SES about phy address */
    Put32((uint32_t)initializePorts_p[i].phyConfig.speed, &reqBuf_p, &rpcMsgSize); /**< desired speed of phy/port at initialization */
    Put32((uint32_t)initializePorts_p[i].phyConfig.duplexMode, &reqBuf_p, &rpcMsgSize); /**< desired duplex mode of phy/port at initialization */
    Put32((uint32_t)initializePorts_p[i].phyConfig.crossover, &reqBuf_p, &rpcMsgSize); /**< desired cable config for phy at initialization */

  }

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetGpioDirection_non_blocking(sesID_t sesId,
                                                 SES_gpioTimerSignal_t signal,
                                                 const SES_gpioConfig_t *config_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int32_t rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetGpioDirection_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)signal, &reqBuf_p, &rpcMsgSize);

  /* SES_gpioConfig_t */
  Put32(8, &reqBuf_p, &rpcMsgSize); // Length to simulate PutBv
  Put32((uint32_t)config_p->state, &reqBuf_p, &rpcMsgSize);    /**< State of the timer/gpio */
  Put8(config_p->direction, &reqBuf_p, &rpcMsgSize); /**< Direction of the gpio pin*/
  PutPad16(&reqBuf_p, &rpcMsgSize);
  PutPad8(&reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetGpioOut_non_blocking(sesID_t sesId,
                                           SES_gpioTimerSignal_t signal,
                                           SES_gpioOutputLevel_t value,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetGpioOut_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)signal, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)value, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);
  return rv;
}

/**
*
*/
static int32_t SES_GetGpioTimerConfig_non_blocking(
    sesID_t sesId,
    SES_gpioTimerSignal_t signal,
    SES_gpioTimerConfig_t *config_p,
    int32_t size,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetGpioTimerConfig_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = config_p;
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
  Put32((uint32_t)signal, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetGpioTimerConfig_non_blocking(
    sesID_t sesId,
    SES_gpioTimerSignal_t signal,
    const SES_gpioTimerConfig_t *config_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetGpioTimerConfig_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)signal, &reqBuf_p, &rpcMsgSize);

  /* SES_gpioTimerConfig_t */
  Put32((sizeof(SES_gpioTimerConfig_t)), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)config_p->gpioConfig.state, &reqBuf_p, &rpcMsgSize);    /**< State of the timer/gpio */
  Put8(config_p->gpioConfig.direction, &reqBuf_p, &rpcMsgSize); /**< Direction of the gpio pin*/
  Put8(config_p->gpioConfig.pad[0], &reqBuf_p, &rpcMsgSize);
  Put8(config_p->gpioConfig.pad[1], &reqBuf_p, &rpcMsgSize);
  Put8(config_p->gpioConfig.pad[2], &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)config_p->timerMode, &reqBuf_p, &rpcMsgSize);           /**< Timer mode used for a pin */
  Put32(config_p->outputHighPulseWidth, &reqBuf_p, &rpcMsgSize);/**< High pulse-width time in nanoseconds */
  Put32(config_p->outputLowPulseWidth, &reqBuf_p, &rpcMsgSize); /**< Low pulse-width time in nanoseconds */
  Put32(config_p->outputPhase, &reqBuf_p, &rpcMsgSize);         /**< Output phase shift in nanoseconds */
  Put8(config_p->outputTimer, &reqBuf_p, &rpcMsgSize);          /**< Syntonized timer 0 or 1 */
  Put8(config_p->actualPinStatus, &reqBuf_p, &rpcMsgSize);      /**< Actual status of GPIO pin i.e. high/low */
  Put8(config_p->captureEdge, &reqBuf_p, &rpcMsgSize);          /**< Input capture on rising (1) or falling (0) edge */
  Put8(config_p->pad, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_ReadPhyReg_non_blocking(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint32_t regAddr,
                                           uint16_t *data_p,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_ReadPhyReg_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = data_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(regAddr, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_WritePhyReg_non_blocking(sesID_t sesId,
                                            SES_mac_t mac,
                                            uint32_t regAddr,
                                            uint16_t data,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore,
                                            int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_WritePhyReg_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(regAddr, &reqBuf_p, &rpcMsgSize);
  Put16(data, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_MdioSetClockSpeed_non_blocking(sesID_t sesId,
                                                  SES_mdioFreq_t speed,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_MdioSetClockSpeed_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)speed, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetFirmwareInfo_non_blocking(sesID_t sesId,
                                                SES_appInfo_t *firmwareInfo_p,
                                                int32_t size,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetFirmwareInfo_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = firmwareInfo_p;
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
  Put32(sizeof(SES_appInfo_t), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetStatistics_non_blocking(sesID_t sesId,
                                              SES_mac_t mac,
                                              SES_statistic_t *stat_p,
                                              int32_t size,
                                              RPC_cbFunc_tp callback_fp,
                                              RPC_sem_t semaphore,
                                              int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetStatistics_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = stat_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)size, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_statistic_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_ClearStatistics_non_blocking(sesID_t sesId,
                                                SES_mac_t mac,
                                                const SES_statistic_t *stat_p,
                                                RPC_cbFunc_tp callback_fp,
                                                RPC_sem_t semaphore,
                                                int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_ClearStatistics_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  /* SES_statistic_t */
  Put32(sizeof(SES_statistic_t), &reqBuf_p, &rpcMsgSize);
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
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_AddStaticTableEntry_non_blocking(sesID_t sesId,
                                                    uint8_t *macAddr_p,
                                                    uint16_t vlanId,
                                                    uint8_t portMap,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_AddStaticTableEntry_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  PutMac(macAddr_p, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_ReadStaticTableEntry_non_blocking(
    sesID_t sesId,
    int index,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t *vlanID_p,
    uint16_t *vlanMask_p,
    int *sourceEntry_p,
    int *override_p,
    int *sourceOverride_p,
    int *hsrOrPrpSupervisory_p,
    SES_dynTblLookup_t *lookupType_p,
    uint8_t *portMap_p,
    int *sendToAE_p,
    int *danp_p,
    int *cutThrough_p,
    int *syntTimestamp_p,
    int *localTimestamp_p,
    SES_dynTblSeqMgmt_t *sequenceMgmt_p,
    int32_t *rxSequenceSet_p,
    int32_t *transmitFilter_p,
    int32_t *receiveFilter_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_ReadStaticTableEntry_TargetOP_1];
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
  Put32((uint32_t)index, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_AddStaticTableEntryEx_non_blocking(
    sesID_t sesId,
    uint8_t lookupPriority,
    uint8_t *macAddr_p,
    uint8_t *macMask_p,
    uint16_t vlanId,
    uint16_t vlanMask,
    uint8_t sourceEntry,
    uint8_t override,
    uint8_t sourceOverride,
    uint8_t hsrOrPrpSupervisory,
    SES_dynTblLookup_t lookupType,
    uint8_t portMap,
    uint8_t sendToAE,
    uint8_t danp,
    uint8_t cutThrough,
    uint8_t syntTimestamp,
    uint8_t localTimestamp,
    SES_dynTblSeqMgmt_t sequenceMgmt,
    int32_t rxSequenceSet,
    int32_t transmitFilter,
    int32_t receiveFilter,
    int32_t *index_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_AddStaticTableEntryEx_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  uint8_t macMask[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 1;
  dataStore_p->argStore_p[0] = index_p;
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
  Put8(lookupPriority, &reqBuf_p, &rpcMsgSize);
  PutMac(macAddr_p, &reqBuf_p, &rpcMsgSize);
  PutMac(macMask_p ? macMask_p : macMask, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put16(vlanMask, &reqBuf_p, &rpcMsgSize);
  Put8(sourceEntry, &reqBuf_p, &rpcMsgSize);
  Put8(override, &reqBuf_p, &rpcMsgSize);
  Put8(sourceOverride, &reqBuf_p, &rpcMsgSize);
  Put8(hsrOrPrpSupervisory, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)lookupType, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(sendToAE, &reqBuf_p, &rpcMsgSize);
  Put8(danp, &reqBuf_p, &rpcMsgSize);
  Put8(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put8(syntTimestamp, &reqBuf_p, &rpcMsgSize);
  Put8(localTimestamp, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)sequenceMgmt, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)rxSequenceSet, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)transmitFilter, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)receiveFilter, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_RmStaticTableEntry_non_blocking(sesID_t sesId,
                                                   uint8_t *macAddr_p,
                                                   uint16_t vlanId,
                                                   int32_t sourceEntry,
                                                   RPC_cbFunc_tp callback_fp,
                                                   RPC_sem_t semaphore,
                                                   int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_RmStaticTableEntry_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  PutMac(macAddr_p, &reqBuf_p, &rpcMsgSize);
  Put16(vlanId, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)sourceEntry, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_RmStaticTableEntryByIndex_non_blocking(
    sesID_t sesId,
    int32_t index,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_RmStaticTableEntryByIndex_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)index, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetDynamicTblAgeOutPeriod_non_blocking(
    sesID_t sesId,
    uint32_t ageOutMs,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetDynamicTblAgeOutPeriod_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32(ageOutMs, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get the dynamic table age out period - Non-blocking RPC call
 */
static int32_t SES_GetDynamicTblAgeOutPeriod_non_blocking(
    sesID_t sesId,
    uint32_t *ageOutMs_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetDynamicTableEntry_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = ageOutMs_p;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetDynTblEntryUsage_non_blocking(
    sesID_t sesId,
    uint16_t *entryCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetDynTblEntryUsage_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = entryCount_p;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetLearnMode_non_blocking(
    sesID_t sesId,
    SES_learningMode_t *mode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetLearnMode_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = mode_p;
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_ReadDynamicTable_non_blocking(sesID_t sesId,
                                                 int startIndex,
                                                 int lastIndex,
                                                 SES_dynTblEntry_t *dynTblEntry_p,
                                                 uint16_t *validEntries_p,
                                                 RPC_cbFunc_tp callback_fp,
                                                 RPC_sem_t semaphore,
                                                 int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_ReadDynamicTable_TargetOP_1];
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

  /* save each pointer args */
  dataStore_p->argStore_p[0] = dynTblEntry_p;
  dataStore_p->argStore_p[1] = validEntries_p;
  dataStore_p->numArgs = 2; // 2 pointers saved in arg store...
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
  Put32((uint32_t)startIndex, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)lastIndex, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)((lastIndex+1)-startIndex) * sizeof(SES_dynTblEntry_t),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_FlushDynamicTable_non_blocking(sesID_t sesId,
                                                  RPC_cbFunc_tp callback_fp,
                                                  RPC_sem_t semaphore,
                                                  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_FlushDynamicTable_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_FlushDynamicTableEx_non_blocking(sesID_t sesId,
                                                    bool all,
                                                    uint8_t portMap,
                                                    bool setAndOp,
                                                    uint16_t vlanID,
                                                    RPC_cbFunc_tp callback_fp,
                                                    RPC_sem_t semaphore,
                                                    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_FlushDynamicTableEx_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put8(all, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(setAndOp, &reqBuf_p, &rpcMsgSize);
  Put16(vlanID, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_SetExtendedLookupEntryPortMap_non_blocking(
    sesID_t sesId,
    int routeNum,
    uint8_t portMap,
    bool sendToAe,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetExtendedLookupEntryPortMap_TargetOP_1];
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

  dataStore_p->numArgs = 0;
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
  Put32((uint32_t)routeNum, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(sendToAe, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetExtendedLookupEntryPortMap_non_blocking(
    sesID_t sesId,
    uint32_t entryId,
    uint8_t *portMap_p,
    bool *sendToAe_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int rv = RPC_ERROR;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetExtendedLookupEntryPortMap_TargetOP_1];
  uint32_t sequenceNumber = RPC_GetUniqueSequenceNumber();
  uint8_t *reqBuf_p = RPC_GetReqBuf();
  uint8_t *txBuf_p = reqBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize;

  if (reqBuf_p == NULL)
    return RPC_NO_REQ_BUFFERS;

  if ((callback_fp == NULL) && (semaphore == NULL))
    return RPC_ERROR;

  dataStore_p = RPC_ResponseDataStoreFindFirstFree();
  if (dataStore_p) {

    dataStore_p->argStore_p[0] = portMap_p;
    dataStore_p->argStore_p[1] = sendToAe_p; // Save pointer to AE bit
    dataStore_p->numArgs = 2; // 2 pointers saved in argStore

    RPC_SetDataStoreCommonFields(dataStore_p,
                                 sequenceNumber,
                                 whatDataEntry_p,
                                 callback_fp,
                                 semaphore,
                                 retVal_p);
  } else {
    // Failure: no response data store locations available
    RPC_ReturnReqBuf(reqBuf_p);
    return RPC_MEMORY_ERROR;
  }

  // put args into message
  rpcMsgSize = 0; // size starts at zero
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)entryId, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_SetExtLookupRule_non_blocking(
    sesID_t sesId,
    uint16_t ethertype,
    uint16_t *fieldOffsets_p,
    uint16_t *fieldSizes_p,
    int fieldCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetExtLookupRule_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (fieldCount > SES_MAX_EXT_STATIC_ROUTE_FIELDS)
    return SES_PARAM_ERROR;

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
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId), &reqBuf_p, &rpcMsgSize);
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  PutBv(fieldOffsets_p, fieldCount * (int32_t)(sizeof(uint16_t)), &reqBuf_p, &rpcMsgSize);
  PutBv(fieldSizes_p, fieldCount * (int32_t)(sizeof(uint16_t)), &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)fieldCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_InstallExtLookupEntry_non_blocking(
    sesID_t sesId,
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
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_InstallExtLookupEntry_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  uint8_t *txBuf_p;
  RPC_responseDataDescriptor_t* dataStore_p;
  int32_t rpcMsgSize = 0;
  int idx, fieldDataMaskSize;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  if (fieldCount > SES_MAX_EXT_STATIC_ROUTE_FIELDS)
    return SES_PARAM_ERROR;

  rv = RPC_GetReqBufAndRespDataStore(&sequenceNumber, &reqBuf_p, &dataStore_p);
  if (rv != RPC_OK) {
    return rv;
  }

  txBuf_p = reqBuf_p;

  dataStore_p->numArgs = 1;
  dataStore_p->argStore_p[0] = extendedTableIndex_p;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);
  // put args into message
  fieldDataMaskSize = 0;
  for (idx = 0; idx < fieldCount; idx++) {
    fieldDataMaskSize += fieldSizes_p[idx];
  }
  Put32((uint32_t)SES_ROUTE_GetRemoteInterfaceIdxFromSesId(sesId), &reqBuf_p, &rpcMsgSize);
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)fieldCount, &reqBuf_p, &rpcMsgSize);
  PutBv(fieldOffsets_p, fieldCount * (int32_t)(sizeof(uint16_t)), &reqBuf_p, &rpcMsgSize);
  PutBv(fieldSizes_p, fieldCount * (int32_t)(sizeof(uint16_t)), &reqBuf_p, &rpcMsgSize);
  PutBv(fieldData_p, fieldDataMaskSize, &reqBuf_p, &rpcMsgSize);
  PutBv(fieldMask_p, fieldDataMaskSize, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)txFilter, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)rxFilter, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)portMap, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)saveSyntonized, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)saveFreerunning, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)cutThrough, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)override, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)srcOverride, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)supervisory, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)seqRecovery, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)sequenceRecoveryMode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_UninstallExtLookupEntry_non_blocking(
    sesID_t sesId,
    int extendedTableIndex,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_UninstallExtLookupEntry_TargetOP_1];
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

  dataStore_p->numArgs = 0;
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
  Put32((uint32_t)extendedTableIndex, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_RemoveExtLookupRule_non_blocking(
    sesID_t sesId,
    uint16_t ethertype,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_RemoveExtLookupRule_TargetOP_1];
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

  dataStore_p->numArgs = 0;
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
  Put16(ethertype, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetPhyDelays_non_blocking(sesID_t sesId,
                                             SES_mac_t mac,
                                             int16_t *rxDelay_p,
                                             int16_t *txDelay_p,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetPhyDelays_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = rxDelay_p;
  dataStore_p->argStore_p[1] = txDelay_p;
  dataStore_p->numArgs = 2; // 1 pointer saved in argStore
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetInterfaces_non_blocking(
    sesID_t sesId,
    SES_interfaceDescriptor_t interfaceArray[],
    int32_t arrayLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetInterfaces_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = interfaceArray;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // put args into message
  Put32((sizeof(SES_interfaceDescriptor_t) * SES_MAX_INTERFACES),
        &reqBuf_p,
        &rpcMsgSize);
  Put32((uint32_t)arrayLength, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*  SES_SystemReset_non_blocking
*/
static int32_t SES_SystemReset_non_blocking(sesID_t sesId,
                                            RPC_cbFunc_tp callback_fp,
                                            RPC_sem_t semaphore)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SystemReset_TargetOP_1];
  uint32_t sequenceNumber;
  uint8_t *reqBuf_p;
  int32_t rpcMsgSize = 0;

  if ((callback_fp == NULL) && (semaphore == NULL)) {
    return RPC_ERROR;
  }

  reqBuf_p = RPC_GetReqBuf();
  if (reqBuf_p == NULL) {
    return RPC_NO_REQ_BUFFERS;
  }

  sequenceNumber = RPC_GetUniqueSequenceNumber();

  // Response datastore is not needed since no response is expected for
  // system reset

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       reqBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_GetMtuSize_non_blocking(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint16_t *size_p,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetMtuSize_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = size_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
*
*/
static int32_t SES_SetMtuSize_non_blocking(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint16_t size,
                                           RPC_cbFunc_tp callback_fp,
                                           RPC_sem_t semaphore,
                                           int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetMtuSize_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put16(size, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_GetStoreAndForwardMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetStoreAndForwardMask_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = mask_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_queueFrameSwitching_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 *
 */
static int32_t SES_SetStoreAndForwardMask_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_queueFrameSwitching_t *mask_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetStoreAndForwardMask_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)mask_p,
    (sizeof(SES_queueFrameSwitching_t)),
    &reqBuf_p,
    &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetRxPortMinFrameLength_non_blocking(
    sesID_t sesId,
    SES_mac_t port,
    int32_t byteLength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetRxPortMinFrameLength_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)byteLength, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetUnicastMissReturn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *portMap_p,
    bool *sendToAe_p,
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
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetUnicastMissReturn_TargetOP_1];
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

  dataStore_p->argStore_p[0] = (void*)portMap_p;
  dataStore_p->argStore_p[1] = (void*)sendToAe_p;
  dataStore_p->argStore_p[2] = (void*)cutThrough_p;
  dataStore_p->argStore_p[3] = (void*)lookupDone_p;
  dataStore_p->argStore_p[4] = (void*)txFilter_p;
  dataStore_p->argStore_p[5] = (void*)txFilterValid_p;
  dataStore_p->argStore_p[6] = (void*)rxFilter_p;
  dataStore_p->argStore_p[7] = (void*)rxFilterValid_p;
  dataStore_p->numArgs = 8; // 8 pointer saved in argStore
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetUnicastMissReturn_non_blocking(
  sesID_t sesId,
  SES_mac_t mac,
  uint8_t portMap,
  bool sendToAe,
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
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetUnicastMissReturn_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(sendToAe, &reqBuf_p, &rpcMsgSize);
  Put8(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put8(lookupDone, &reqBuf_p, &rpcMsgSize);
  Put8(txFilter, &reqBuf_p, &rpcMsgSize);
  Put8(txFilterValid, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilter, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilterValid, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetMulticastMissReturn_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *portMap_p,
    bool *sendToAe_p,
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
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetMulticastMissReturn_TargetOP_1];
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

  dataStore_p->argStore_p[0] = (void*)portMap_p;
  dataStore_p->argStore_p[1] = (void*)sendToAe_p;
  dataStore_p->argStore_p[2] = (void*)cutThrough_p;
  dataStore_p->argStore_p[3] = (void*)lookupDone_p;
  dataStore_p->argStore_p[4] = (void*)txFilter_p;
  dataStore_p->argStore_p[5] = (void*)txFilterValid_p;
  dataStore_p->argStore_p[6] = (void*)rxFilter_p;
  dataStore_p->argStore_p[7] = (void*)rxFilterValid_p;
  dataStore_p->numArgs = 8; // 8 pointer saved in argStore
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetMulticastMissReturn_non_blocking(
  sesID_t sesId,
  SES_mac_t mac,
  uint8_t portMap,
  bool sendToAe,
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
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetMulticastMissReturn_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(portMap, &reqBuf_p, &rpcMsgSize);
  Put8(sendToAe, &reqBuf_p, &rpcMsgSize);
  Put8(cutThrough, &reqBuf_p, &rpcMsgSize);
  Put8(lookupDone, &reqBuf_p, &rpcMsgSize);
  Put8(txFilter, &reqBuf_p, &rpcMsgSize);
  Put8(txFilterValid, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilter, &reqBuf_p, &rpcMsgSize);
  Put8(rxFilterValid, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetPortTimer_non_blocking(sesID_t sesId,
                                             SES_portTimer_t portTimer,
                                             SES_timer_t timer,
                                             uint32_t nsec,
                                             uint32_t sec,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetPortTimer_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)portTimer, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)timer, &reqBuf_p, &rpcMsgSize);
  Put32(nsec, &reqBuf_p, &rpcMsgSize);
  Put32(sec, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_Set1588Timer_non_blocking(sesID_t sesId,
                                             SES_timer_t timer,
                                             uint32_t nsec,
                                             uint32_t sec,
                                             bool updateOnlyPortTimers,
                                             RPC_cbFunc_tp callback_fp,
                                             RPC_sem_t semaphore,
                                             int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_Set1588Timer_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)timer, &reqBuf_p, &rpcMsgSize);
  Put32(nsec, &reqBuf_p, &rpcMsgSize);
  Put32(sec, &reqBuf_p, &rpcMsgSize);
  Put8(updateOnlyPortTimers, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetGpioDriveStrength_non_blocking(
    sesID_t sesId,
    SES_typeDriveSignal_t signalType,
    SES_gpioSignal_t signal,
    SES_driveStrength_t *strength_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetGpioDriveStrength_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->argStore_p[0] = strength_p;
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
  Put32((uint32_t)signalType, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)signal, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetGpioDriveStrength_non_blocking(
    sesID_t sesId,
    SES_typeDriveSignal_t signalType,
    SES_gpioSignal_t signal,
    SES_driveStrength_t strength,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetGpioDriveStrength_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)signalType, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)signal, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)strength, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetRxDelay_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_dllMode_t rxDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetRxDelay_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)rxDelayMode, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetTxDelay_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_dllMode_t txDelayMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetTxDelay_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)txDelayMode, &reqBuf_p, &rpcMsgSize);
  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetRxDelay_non_blocking(
  sesID_t sesId,
  SES_mac_t mac,
  SES_dllMode_t *rxDelayMode_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetRxDelay_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->argStore_p[0] = rxDelayMode_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_dllMode_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetTxDelay_non_blocking(
  sesID_t sesId,
  SES_mac_t mac,
  SES_dllMode_t *txDelayMode_p,
  RPC_cbFunc_tp callback_fp,
  RPC_sem_t semaphore,
  int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetTxDelay_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->argStore_p[0] = txDelayMode_p;
  dataStore_p->numArgs = 1; // 1 pointer saved in argStore...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_dllMode_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetRxPortLookupMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t lookupMode,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetRxPortLookupMode_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(lookupMode, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetRxPortLookupMode_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *lookupMode_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetRxPortLookupMode_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = lookupMode_p;
  dataStore_p->numArgs = 1; // 1 variable in response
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_SetCutThroughMinByteCount_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t minByteCount,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetCutThroughMinByteCount_TargetOP_1];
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

  dataStore_p->numArgs = 0;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put8(minByteCount, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetCutThroughMinByteCount_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    uint8_t *minByteCount_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetCutThroughMinByteCount_TargetOP_1];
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

  dataStore_p->numArgs = 1;
  dataStore_p->argStore_p[0] = minByteCount_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_CheckSecurityVersion_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_ChkSecurityVersion_TargetOP_1];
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

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_UpdateSecurityVersion_non_blocking(
    sesID_t sesId,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t* retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_UpdSecurityVersion_TargetOP_1];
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

  dataStore_p->numArgs = 0;
  RPC_SetDataStoreCommonFields(dataStore_p,
                               sequenceNumber,
                               whatDataEntry_p,
                               callback_fp,
                               semaphore,
                               retVal_p);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Get the extended statistics for a port
 */
static int32_t SES_GetExtendedStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    SES_extendedStatistics_t *stats_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetExtendedStatistics_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = stats_p;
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_extendedStatistics_t), &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Clear the extended statistics for a port
 */
static int32_t SES_ClearExtendedStatistics_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    const SES_extendedStatistics_t* stat_p,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_ClearExtendedStatistics_TargetOP_1];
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


  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...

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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  PutBv((void *)stat_p,
        (sizeof(SES_extendedStatistics_t)),
        &reqBuf_p,
        &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

/**
 * Set the buffer usage notification limit for a port
 */
static int32_t SES_SetBufferUsageNotificationLimit_non_blocking(
    sesID_t sesId,
    SES_mac_t mac,
    int32_t percentUtilization,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_SetBufferUsageNotificationLimit_TargetOP_1];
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

  /* no pointer args */
  dataStore_p->numArgs = 0; // so nothing in arg store...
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
  Put32((uint32_t)mac, &reqBuf_p, &rpcMsgSize);
  Put32((uint32_t)percentUtilization, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}

static int32_t SES_GetSoftwareInterfaceStatistics_non_blocking(
    sesID_t sesId,
    SES_ethStatistics_t *ethStats_p,
    SES_spiStatistics_t *spiStats_p,
    int32_t clearLocal,
    RPC_cbFunc_tp callback_fp,
    RPC_sem_t semaphore,
    int32_t *retVal_p)
{
  int32_t rv;
  const RPC_whatData_t* whatDataEntry_p =
    &SES_Switch_WhatDataArray[SES_GetSoftwareInterfaceStatistics_TargetOP_1];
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

  // save each pointer arg:
  dataStore_p->argStore_p[0] = ethStats_p;
  dataStore_p->argStore_p[1] = spiStats_p;
  dataStore_p->numArgs = 2; // 1 pointer saved in argStore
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
  Put32(sizeof(SES_ethStatistics_t), &reqBuf_p, &rpcMsgSize);
  Put32(sizeof(SES_spiStatistics_t), &reqBuf_p, &rpcMsgSize);
  Put32((int32_t)clearLocal, &reqBuf_p, &rpcMsgSize);

  // send request message:
  rv = RPC_SendRequest(sesId,
                       SES_switchServiceCode,
                       SES_Switch_TargetID,
                       whatDataEntry_p->targetOp,
                       sequenceNumber,
                       rpcMsgSize,
                       txBuf_p);

  return rv;
}
// End Static Functions *******************************************************
