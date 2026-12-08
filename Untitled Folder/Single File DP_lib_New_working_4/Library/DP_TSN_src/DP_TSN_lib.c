/*
 * Copyright (c) 2024 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */
/**
 * @file DP_TSN_lib.c
 * @author Not recorded in source
 * @date Original creation date not recorded in source
 * @brief Implements the DP TSN switch API using SES.
 * @par Company name, address, email, phone and fax
 * Original file metadata is not recorded in source.
 */

#include "DP_TSN_lib.h"
#include "TSN.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>
#include <time.h>

#define DP_TSN_MAC_TEXT_LENGTH 17U
#define DP_TSN_HEX_RADIX 16
#define DP_TSN_MAX_VLAN_ID 4094U
#define DP_TSN_MAX_PRIORITY 7U
#define DP_TSN_ALL_VLAN_PORTS 0x0FFFU
#define DP_TSN_PORT_MASK ((UINT32_C(1) << DP_TSN_MAX_PORTS) - UINT32_C(1))
#define DP_TSN_PTP_INTERVAL_SCALE INT64_C(65536)
#define DP_TSN_NANOSECONDS_PER_SECOND UINT32_C(1000000000)
#define DP_TSN_SPI_GPIO_SPEC_CAPACITY 259U
#define DP_TSN_FRER_DEFAULT_HISTORY_LENGTH 5U
#define DP_TSN_FRER_DEFAULT_RESET_TIMEOUT UINT32_C(65535)
#define DP_TSN_FW_REBOOT_WAIT_NS 600000000L
#define DP_TSN_FW_REBOOT_CHECK_COUNT 3U
#define DP_TSN_PPS_GPIO_INPUT 1U
#define DP_TSN_PPS_RISING_EDGE 1U
#define DP_TSN_PREEMPT_MAX_FRAGMENT_SETTING 3
#define DP_TSN_PREEMPT_MAX_VERIFY_MS 128U
#define DP_TSN_FRER_NO_DYNAMIC_ENTRY (-1)
#define DP_TSN_FRER_UPSTREAM_PRIORITY 1U
#define DP_TSN_FRER_NO_SPLIT_PORT UINT8_MAX

/* First byte encodes the node type plus one. Zero marks an unused record. */
#define DP_TSN_FRER_DESCRIPTOR_OFFSET 1U
#define DP_TSN_FRER_STREAM_OFFSET \
    (DP_TSN_FRER_DESCRIPTOR_OFFSET + sizeof(TSN_ieee802Dot1cbFrer_t))

_Static_assert(DP_TSN_FRER_STREAM_OFFSET + sizeof(TSN_ieee802Dot1cbStream_t)
                   <= DP_TSN_FRER_REMOVAL_DATA_SIZE,
               "DP FRER removal data must hold both SES descriptors");

/**
 * @fn DP_TSN_SelectFirstError
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Return the first failed status or the result of the next
 * operation.
 */
static int32_t DP_TSN_SelectFirstError(int32_t in_iFirstStatus, int32_t in_iNextStatus)
{
  return in_iFirstStatus != DP_TSN_OK ? in_iFirstStatus : in_iNextStatus;
}

/**
 * @fn DP_TSN_DecodeHexDigit
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Decode a hexadecimal character or return an invalid-digit result.
 */
static int DP_TSN_DecodeHexDigit(char in_cDigit)
{
    int iValue = -1;

    if ((in_cDigit >= '0') && (in_cDigit <= '9')) {
        iValue = in_cDigit - '0';
    } else if ((in_cDigit >= 'A') && (in_cDigit <= 'F')) {
        iValue = in_cDigit - 'A' + 10;
    } else if ((in_cDigit >= 'a') && (in_cDigit <= 'f')) {
        iValue = in_cDigit - 'a' + 10;
    } else {
        /* Leave the invalid-digit result set. */
    }

    return iValue;
}

/**
 * @fn DP_TSN_GetBoundedStringLength
 * @author Not recorded in source
 * @par Global variables affected
 * None.
 * @par Created date
 * 2026-12-05
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * Use ISO C throughout this file.
 * @brief Count characters up to a terminator or the supplied limit.
 */
static size_t DP_TSN_GetBoundedStringLength(const char *in_pkcText,
                                           size_t in_uCapacity)
{
    size_t uLength = 0U;

    while ((uLength < in_uCapacity) && (in_pkcText[uLength] != '\0')) {
        ++uLength;
    }

    return uLength;
}

/**
 * @fn DP_TSN_ParseMacAddress
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Parse a bounded Ethernet MAC string without modifying the input.
 */
static int32_t DP_TSN_ParseMacAddress(const char *in_pkcMac,
                                     size_t in_uCapacity,
                                     uint8_t out_arrucMac[DP_TSN_MAC_LEN])
{
    uint8_t arrucParsedMac[DP_TSN_MAC_LEN] = {0};
    size_t uOffset = 0U;

    if (DP_TSN_GetBoundedStringLength(in_pkcMac, in_uCapacity) != DP_TSN_MAC_TEXT_LENGTH) {
        return DP_TSN_PARAM_ERROR;
    }

    /* Validate every octet before publishing the parsed address. */
    for (size_t uOctet = 0U; uOctet < DP_TSN_MAC_LEN; ++uOctet) {
        int iHigh = DP_TSN_DecodeHexDigit(in_pkcMac[uOffset]);
        int iLow = DP_TSN_DecodeHexDigit(in_pkcMac[uOffset + 1U]);

        if ((iHigh < 0) || (iLow < 0) ||
            ((uOctet + 1U < DP_TSN_MAC_LEN) &&
             (in_pkcMac[uOffset + 2U] != ':'))) {
            return DP_TSN_PARAM_ERROR;
        }
        arrucParsedMac[uOctet] = (uint8_t)((iHigh * DP_TSN_HEX_RADIX) + iLow);
        uOffset += 3U;
    }

    memcpy(out_arrucMac, arrucParsedMac, sizeof(arrucParsedMac));
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_IsPortMac
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Check whether a MAC selector identifies a physical port.
 */
static bool DP_TSN_IsPortMac(DP_TSN_mac_t in_ePort)
{
    return (in_ePort >= DP_TSN_macPort0) && (in_ePort <= DP_TSN_macPort5);
}

/**
 * @fn DP_TSN_IsVlanPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Check a VLAN port selector, including the legacy zero alias.
 */
static bool DP_TSN_IsVlanPort(DP_TSN_mac_t in_ePort)
{
    return (in_ePort == DP_TSN_macPrimary) || DP_TSN_IsPortMac(in_ePort);
}

/**
 * @fn DP_TSN_Init
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Register the SES transport and switch, then initialize physical
 * ports.
 */
int32_t DP_TSN_Init(S_DP_TSN_Init_t *in_out_pstConfig)
{
    TSN_Init stSetup = {0};
    void *pInterfaceParams = NULL;
    int32_t iStatus = DP_TSN_OK;

    if ((in_out_pstConfig == NULL) ||
        (in_out_pstConfig->ucPortCount > DP_TSN_MAX_PORTS)) {
        return DP_TSN_PARAM_ERROR;
    }

    /* Select and validate the transport before opening any SES resources. */
    if (in_out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_SPI) {
        const DP_TSN_PortSpidevInitParams_t *pkSpi = &in_out_pstConfig->stSpiInitParams;

        if ((pkSpi->pSpiDevice == NULL) || (pkSpi->pGpioPin == NULL) ||
            (pkSpi->pSpiDevice[0] == '\0') || (pkSpi->pGpioPin[0] == '\0') ||
            (pkSpi->uiSpeed == 0U) ||
            (((int)pkSpi->eSpiMode != SES_PORT_SPI_singleMode) &&
             ((int)pkSpi->eSpiMode != SES_PORT_SPI_dualMode) &&
             ((int)pkSpi->eSpiMode != SES_PORT_SPI_quadMode)) ||
            (DP_TSN_GetBoundedStringLength(pkSpi->pGpioPin, DP_TSN_SPI_GPIO_SPEC_CAPACITY) ==
             DP_TSN_SPI_GPIO_SPEC_CAPACITY)) {
            return DP_TSN_PARAM_ERROR;
        }

        stSetup.spiInitParams.spiDevice = pkSpi->pSpiDevice;
        stSetup.spiInitParams.gpioPin = pkSpi->pGpioPin;
        stSetup.spiInitParams.speed = pkSpi->uiSpeed;
        stSetup.spiInitParams.spiMode = (SES_PORT_SPI_mode_t)pkSpi->eSpiMode;
        pInterfaceParams = &stSetup.spiInitParams;
        stSetup.driverFunctions.init_p = &SES_PORT_SPI_Init;
        stSetup.driverFunctions.release_p = &SES_PORT_SPI_Release;
        stSetup.driverFunctions.sendMessage_p = &SES_PORT_SPI_SendMessage;
    } else if (in_out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_ETH) {
        iStatus = DP_TSN_ParseMacAddress(in_out_pstConfig->stEthInitParams.szHostMac,
                                        sizeof(in_out_pstConfig->stEthInitParams.szHostMac),
                                        stSetup.arrUcHostMac);
        if (iStatus != DP_TSN_OK) {
            return iStatus;
        }

        pInterfaceParams = stSetup.arrUcHostMac;
        stSetup.driverFunctions.init_p = &SES_PORT_ETH_Init;
        stSetup.driverFunctions.release_p = &SES_PORT_ETH_Release;
        stSetup.driverFunctions.sendMessage_p = &SES_PORT_ETH_SendMessage;
        stSetup.driverFunctions.updateFilter_p = &SES_PORT_ETH_UpdateFilter;
    } else {
        return DP_TSN_UNSUPPORTED_INTERFACE;
    }

    _Static_assert(sizeof(DP_TSN_PortInit_t) == sizeof(SES_portInit_t),
                   "DP and SES port configuration sizes must agree");

    memcpy(stSetup.primaryMac, in_out_pstConfig->arrUcPrimaryMac, DP_TSN_MAC_LEN);
    stSetup.portCount = in_out_pstConfig->ucPortCount;
    memcpy(stSetup.initializePorts_p, in_out_pstConfig->arrStInitializePorts,
           sizeof(stSetup.initializePorts_p[0]) * stSetup.portCount);

    iStatus = SES_Init();
    if (iStatus != SES_OK) {
        return iStatus;
    }

    /* Attach the physical interface before registering the switch. */
    iStatus = SES_AddHwInterface(pInterfaceParams, &stSetup.driverFunctions,
                                 &stSetup.interfaceId);
    if (iStatus != SES_OK) {
        return iStatus;
    }

    iStatus = SES_AddDevice(stSetup.interfaceId, stSetup.primaryMac, &stSetup.deviceId);
    if (iStatus != SES_OK) {
        int32_t iCleanupStatus = SES_RemoveHwInterface(stSetup.interfaceId);

        return (iCleanupStatus == SES_OK) ? iStatus : iCleanupStatus;
    }

    iStatus = SES_InitializePorts(stSetup.portCount, stSetup.initializePorts_p);
    for (uint8_t ucPort = 0U; (iStatus == SES_OK) && (ucPort < stSetup.portCount); ++ucPort) {
        if (stSetup.initializePorts_p[ucPort].phyType == SES_phyADIN1300) {
            iStatus = SES_SetGpioDriveStrength(SES_portDriveStrength,
                                              (SES_gpioSignal_t)ucPort,
                                              SES_driveStrengthHigh);
        }
    }
    if (iStatus != SES_OK) {
        int32_t iCleanupStatus = SES_RemoveDevice(stSetup.deviceId);

        if (iCleanupStatus != SES_OK) {
            return iCleanupStatus;
        }

        iCleanupStatus = SES_RemoveHwInterface(stSetup.interfaceId);
        return (iCleanupStatus == SES_OK) ? iStatus : iCleanupStatus;
    }

    in_out_pstConfig->iDeviceId = stSetup.deviceId;
    in_out_pstConfig->iInterfaceId = stSetup.interfaceId;
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_DeInit
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Detach the switch and its host interface.
 */
int32_t DP_TSN_DeInit(S_DP_TSN_Init_t *in_pSetup) {
  if (in_pSetup == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  if (((in_pSetup->iDeviceId != DP_TSN_UNASSIGNED_ID) &&
       ((in_pSetup->iDeviceId < 0) || (in_pSetup->iDeviceId >= SES_MAX_DEVICES))) ||
      (in_pSetup->iInterfaceId < DP_TSN_UNASSIGNED_ID)) {
    return DP_TSN_PARAM_ERROR;
  }

  if (in_pSetup->iDeviceId != DP_TSN_UNASSIGNED_ID) {
    int32_t iStatus = SES_RemoveDevice((sesID_t)in_pSetup->iDeviceId);

    if (iStatus != SES_OK) {
      return iStatus;
    }
    in_pSetup->iDeviceId = DP_TSN_UNASSIGNED_ID;
  }

  if (in_pSetup->iInterfaceId != DP_TSN_UNASSIGNED_ID) {
    int32_t iStatus = SES_RemoveHwInterface(in_pSetup->iInterfaceId);
    if (iStatus != SES_OK) {
      return iStatus;
    }
    in_pSetup->iInterfaceId = DP_TSN_UNASSIGNED_ID;
  }
  return DP_TSN_OK;
}

/**
 * @fn DP_TSN_Reset
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Reset the switch. The caller discards its FRER records on
 * success.
 */
int32_t DP_TSN_Reset(void) {
  return SES_SystemReset();
}

/**
 * @fn DP_TSN_GetFirmwareVersion
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read device firmware information into the public result
 * structure.
 */
int32_t DP_TSN_GetFirmwareVersion(S_DP_TSN_AppInfo_t *out_sAppInfo) {
  int iStatus = 0;
  SES_appInfo_t stAppInfo = {0};

  if (out_sAppInfo == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  if (sizeof(S_DP_TSN_AppInfo_t) != sizeof(SES_appInfo_t)) {
    return DP_TSN_VERSION_ERROR;
  }

  iStatus = SES_GetFirmwareInfo(&stAppInfo, sizeof(stAppInfo));
  if (iStatus != SES_OK) {
    return iStatus;
  }
  memcpy(out_sAppInfo, &stAppInfo, sizeof(S_DP_TSN_AppInfo_t));
  return DP_TSN_OK;
}

/**
 * @fn DP_TSN_GetLinkState
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read the link state of a zero-based physical switch port.
 */
int32_t DP_TSN_GetLinkState(uint8_t in_ucPort) {
  if (in_ucPort >= DP_TSN_MAX_PORTS) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_GetLinkState((SES_mac_t)(SES_macPort0 + in_ucPort));
}

/**
 * @fn DP_TSN_GetPortStatus
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read switch counters for one physical MAC port.
 */
int32_t DP_TSN_GetPortStatus(DP_TSN_mac_t in_ePort,
                             S_DP_TSN_PortStatistic_t *out_sPortStats) {
  SES_statistic_t stPortStats = {0};

  if (sizeof(S_DP_TSN_PortStatistic_t) != sizeof(SES_statistic_t)) {
    return DP_TSN_VERSION_ERROR;
  }
  if ((out_sPortStats == NULL) ||
      !DP_TSN_IsPortMac(in_ePort)) {
    return DP_TSN_PARAM_ERROR;
  }

  SES_mac_t eTargetPort = (SES_mac_t)in_ePort;
  int32_t iStatus = SES_GetStatistics(eTargetPort, &stPortStats, sizeof(stPortStats));
  if (iStatus != SES_OK) {
    return iStatus;
  }

  memcpy(out_sPortStats, &stPortStats, sizeof(*out_sPortStats));
  return DP_TSN_OK;
}

/**
 * @fn DP_TSN_PTP_Init
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Create and configure an Ethernet PTP instance and its ports.
 */
// int32_t DP_TSN_PTP_Init(const S_DP_TSN_PtpConfig *in_pConfig,
//                         uint32_t *out_puiInstanceIndex) {
//   if ((in_pConfig == NULL) || (out_puiInstanceIndex == NULL) ||
//       (in_pConfig->m_usNumberPtpPorts == 0U) ||
//       (in_pConfig->m_usNumberPtpPorts > DP_TSN_MAX_PORTS)) {
//     return DP_TSN_PARAM_ERROR;
//   }

//   int iInstanceType = in_pConfig->m_iInstanceType;
//   int iDelayMechanism = in_pConfig->m_iDelayMechanism;

//   if ((iInstanceType < TSN_ptp_instance_type_oc) ||
//       (iInstanceType > TSN_ptp_instance_type_ptp_relay) ||
//       ((iDelayMechanism != TSN_ptp_delay_mechanism_e2e) &&
//        (iDelayMechanism != TSN_ptp_delay_mechanism_p2p) &&
//        (iDelayMechanism != TSN_ptp_delay_mechanism_special) &&
//        (iDelayMechanism != TSN_ptp_delay_mechanism_no_mechanism))) {
//     return DP_TSN_PARAM_ERROR;
//   }

//   uint16_t usPortCount = in_pConfig->m_usNumberPtpPorts;
//   uint16_t arrusLinkPorts[DP_TSN_MAX_PORTS] = {0};
//   for (uint16_t usPortIndex = 0; usPortIndex < usPortCount; ++usPortIndex) {
//     uint16_t usLinkPort = in_pConfig->m_arrusLinkPortNumber[usPortIndex];
//     if ((usLinkPort == 0U) || (usLinkPort > DP_TSN_MAX_PORTS)) {
//       return DP_TSN_PARAM_ERROR;
//     }
//     arrusLinkPorts[usPortIndex] = usLinkPort;
//   }

//   int32_t iStatus = SES_PtpStart();
//   if ((iStatus != SES_OK) && (iStatus != SES_ALREADY_INITIALIZED)) {
//     return iStatus;
//   }

//   TSN_ptp_instance_type_t eInstanceType = (TSN_ptp_instance_type_t)iInstanceType;
//   TSN_ptp_init_instance_ds_t stInstance = {
//       .transport_type = ptp_ethernet,
//       .clock_number = 0,
//       .domain_number = in_pConfig->m_ucDomainNumber
//   };
//   memcpy(stInstance.clock_identity, in_pConfig->m_arrucSwitchMac, DP_TSN_MAC_LEN);

//   uint32_t uiInstanceIndex = 0;

//   iStatus = SES_PtpCreatePtpInstance(eInstanceType, usPortCount, arrusLinkPorts,
//                                 &stInstance, &uiInstanceIndex);
//   if (iStatus != SES_OK) {
//     return iStatus;
//   }

//   TSN_ptp_default_ds_t stDefaultDataset = {0};

//   iStatus = SES_PtpGetDefaultDs(uiInstanceIndex, &stDefaultDataset);
//   if (iStatus == SES_OK) {
//     stDefaultDataset.instance_type = eInstanceType;
//     stDefaultDataset.instance_enable = true;
//     if ((eInstanceType != TSN_ptp_instance_type_e2e_tc) &&
//         (eInstanceType != TSN_ptp_instance_type_p2p_tc)) {
//       stDefaultDataset.priority1 = in_pConfig->m_ucPriority1;
//       stDefaultDataset.priority2 = in_pConfig->m_ucPriority2;
//     }
//     if (eInstanceType == TSN_ptp_instance_type_ptp_relay) {
//       stDefaultDataset.gm_capable = false;
//     }
//     iStatus = SES_PtpSetDefaultDs(uiInstanceIndex, &stDefaultDataset);
//   }

//   for (uint16_t usPortIndex = 0; (iStatus == SES_OK) && (usPortIndex < usPortCount); ++usPortIndex) {
//     TSN_ptp_port_ds_t stPortDataset = {0};

//     iStatus = SES_PtpGetPortDs(uiInstanceIndex, usPortIndex, &stPortDataset);
//     if (iStatus != SES_OK) {
//       break;
//     }
//     stPortDataset.delay_mechanism = (TSN_ptp_delay_mechanism_t)iDelayMechanism;
//     stPortDataset.port_enable = true;
//     iStatus = SES_PtpSetPortDs(uiInstanceIndex, usPortIndex, &stPortDataset);
//     if (iStatus != SES_OK) {
//       break;
//     }

//     int16_t siRxDelay = 0;
//     int16_t siTxDelay = 0;
//     /* Applying a PHY correction is optional when SES cannot read it. */
//     if (SES_GetPhyDelays((SES_mac_t)arrusLinkPorts[usPortIndex], &siRxDelay, &siTxDelay) == SES_OK) {
//       TSN_ptp_timestamp_correction_port_ds_t stCorrection = {
//           .egress_latency = siTxDelay,
//           .ingress_latency = siRxDelay
//       };
//       iStatus = SES_PtpSetTimestampCorrectionPortDs(uiInstanceIndex, usPortIndex, &stCorrection);
//     }
//   }

//   if (iStatus != SES_OK) {
//     int32_t iCleanupStatus = SES_PtpDeletePtpInstance(uiInstanceIndex);

//     return (iCleanupStatus == SES_OK) ? iStatus : iCleanupStatus;
//   }

//   *out_puiInstanceIndex = uiInstanceIndex;
//   return DP_TSN_OK;
// }

int32_t DP_TSN_PTP_Init(const S_DP_TSN_PtpConfig *in_pConfig,
                        uint32_t *out_puiInstanceIndex) {
 printf("[DP_TSN_PTP_Init] ENTER: pConfig=%p, outIdx=%p\n", (const void *)in_pConfig, (void *)out_puiInstanceIndex);
printf("in ptp_init\n");
  if ((in_pConfig == NULL) || (out_puiInstanceIndex == NULL) ||
      (in_pConfig->m_usNumberPtpPorts == 0U) ||
      (in_pConfig->m_usNumberPtpPorts > DP_TSN_MAX_PORTS)) {
    printf("[DP_TSN_PTP_Init] EXIT: DP_TSN_PARAM_ERROR (NULL check or port count invalid)\n");
    return DP_TSN_PARAM_ERROR;
  }

  int iInstanceType = in_pConfig->m_iInstanceType;
  int iDelayMechanism = in_pConfig->m_iDelayMechanism;
  printf("[DP_TSN_PTP_Init] InstanceType=%d, DelayMechanism=%d, PortCount=%u, DomainNum=%u\n",
         iInstanceType, iDelayMechanism, in_pConfig->m_usNumberPtpPorts, in_pConfig->m_ucDomainNumber);

  if ((iInstanceType < TSN_ptp_instance_type_oc) ||
      (iInstanceType > TSN_ptp_instance_type_ptp_relay) ||
      ((iDelayMechanism != TSN_ptp_delay_mechanism_e2e) &&
       (iDelayMechanism != TSN_ptp_delay_mechanism_p2p) &&
       (iDelayMechanism != TSN_ptp_delay_mechanism_special) &&
       (iDelayMechanism != TSN_ptp_delay_mechanism_no_mechanism))) {
    printf("[DP_TSN_PTP_Init] EXIT: DP_TSN_PARAM_ERROR (invalid instance type or delay mechanism)\n");
    return DP_TSN_PARAM_ERROR;
  }

  uint16_t usPortCount = in_pConfig->m_usNumberPtpPorts;
  uint16_t arrusLinkPorts[DP_TSN_MAX_PORTS] = {0};
  for (uint16_t usPortIndex = 0; usPortIndex < usPortCount; ++usPortIndex) {
    uint16_t usLinkPort = in_pConfig->m_arrusLinkPortNumber[usPortIndex];
    if ((usLinkPort == 0U) || (usLinkPort > DP_TSN_MAX_PORTS)) {
      printf("[DP_TSN_PTP_Init] EXIT: DP_TSN_PARAM_ERROR (link port %u out of range at index %u)\n",
             usLinkPort, usPortIndex);
      return DP_TSN_PARAM_ERROR;
    }
    arrusLinkPorts[usPortIndex] = usLinkPort;
    printf("[DP_TSN_PTP_Init] LinkPort[%u] = %u\n", usPortIndex, usLinkPort);
  }

  int32_t iStatus = SES_PtpStart();
  printf("[DP_TSN_PTP_Init] SES_PtpStart() returned %d\n", iStatus);
  if ((iStatus != SES_OK) && (iStatus != SES_ALREADY_INITIALIZED)) {
    printf("[DP_TSN_PTP_Init] EXIT: SES_PtpStart failed with status %d\n", iStatus);
    return iStatus;
  }

  TSN_ptp_instance_type_t eInstanceType = (TSN_ptp_instance_type_t)iInstanceType;

  /* Initialize CMLDS for PTP Relay or P2P delay mechanism */
  if ((eInstanceType == TSN_ptp_instance_type_ptp_relay) ||
      (iDelayMechanism == TSN_ptp_delay_mechanism_p2p)) {
    TSN_ptp_init_cmlds_ds_t stCmlds = {0};
    memcpy(stCmlds.clock_identity, in_pConfig->m_arrucSwitchMac, DP_TSN_MAC_LEN);
    stCmlds.clock_identity[6] = 0xFF;
    stCmlds.clock_identity[7] = 0xFF;
    printf("[DP_TSN_PTP_Init] Initializing CMLDS for relay/p2p mode\n");
    iStatus = SES_PtpInitCmlds(&stCmlds);
    printf("[DP_TSN_PTP_Init] SES_PtpInitCmlds() returned %d\n", iStatus);
    /* CMLDS init failure is not fatal - continue anyway */
  }

  TSN_ptp_init_instance_ds_t stInstance = {
      .transport_type = ptp_ethernet,
      .clock_number = 0,
      .domain_number = in_pConfig->m_ucDomainNumber
  };
  memcpy(stInstance.clock_identity, in_pConfig->m_arrucSwitchMac, DP_TSN_MAC_LEN);

  uint32_t uiInstanceIndex = 0;

  iStatus = SES_PtpCreatePtpInstance(eInstanceType, usPortCount, arrusLinkPorts,
                                &stInstance, &uiInstanceIndex);
  printf("[DP_TSN_PTP_Init] SES_PtpCreatePtpInstance() returned %d, instanceIndex=%u\n", iStatus, uiInstanceIndex);
  if (iStatus != SES_OK) {
    printf("[DP_TSN_PTP_Init] EXIT: PTP instance creation failed\n");
    return iStatus;
  }

  TSN_ptp_default_ds_t stDefaultDataset = {0};

  iStatus = SES_PtpGetDefaultDs(uiInstanceIndex, &stDefaultDataset);
  printf("[DP_TSN_PTP_Init] SES_PtpGetDefaultDs() returned %d\n", iStatus);
  if (iStatus == SES_OK) {
    stDefaultDataset.instance_type = eInstanceType;
    stDefaultDataset.instance_enable = true;
    if ((eInstanceType != TSN_ptp_instance_type_e2e_tc) &&
        (eInstanceType != TSN_ptp_instance_type_p2p_tc)) {
      stDefaultDataset.priority1 = in_pConfig->m_ucPriority1;
      stDefaultDataset.priority2 = in_pConfig->m_ucPriority2;
    }
    if (eInstanceType == TSN_ptp_instance_type_ptp_relay) {
      stDefaultDataset.gm_capable = false;
    }
    iStatus = SES_PtpSetDefaultDs(uiInstanceIndex, &stDefaultDataset);
    printf("[DP_TSN_PTP_Init] SES_PtpSetDefaultDs() returned %d\n", iStatus);
  }

  for (uint16_t usPortIndex = 0; (iStatus == SES_OK) && (usPortIndex < usPortCount); ++usPortIndex) {
    TSN_ptp_port_ds_t stPortDataset = {0};

    iStatus = SES_PtpGetPortDs(uiInstanceIndex, usPortIndex, &stPortDataset);
    printf("[DP_TSN_PTP_Init] SES_PtpGetPortDs(instance=%u, port=%u) returned %d\n",
           uiInstanceIndex, usPortIndex, iStatus);
    if (iStatus != SES_OK) {
      break;
    }
    stPortDataset.delay_mechanism = (TSN_ptp_delay_mechanism_t)iDelayMechanism;
    stPortDataset.port_enable = true;
    iStatus = SES_PtpSetPortDs(uiInstanceIndex, usPortIndex, &stPortDataset);
    printf("[DP_TSN_PTP_Init] SES_PtpSetPortDs(instance=%u, port=%u) returned %d\n",
           uiInstanceIndex, usPortIndex, iStatus);
    if (iStatus != SES_OK) {
      break;
    }

    int16_t siRxDelay = 0;
    int16_t siTxDelay = 0;
    /* Applying a PHY correction is optional when SES cannot read it. */
    if (SES_GetPhyDelays((SES_mac_t)arrusLinkPorts[usPortIndex], &siRxDelay, &siTxDelay) == SES_OK) {
      printf("[DP_TSN_PTP_Init] PHY delay port %u: rx=%d, tx=%d\n", usPortIndex, siRxDelay, siTxDelay);
      TSN_ptp_timestamp_correction_port_ds_t stCorrection = {
          .egress_latency = siTxDelay,
          .ingress_latency = siRxDelay
      };
      int32_t correctionStatus = SES_PtpSetTimestampCorrectionPortDs(uiInstanceIndex, usPortIndex, &stCorrection);
      printf("[DP_TSN_PTP_Init] SES_PtpSetTimestampCorrectionPortDs(port=%u) returned %d\n",
             usPortIndex, correctionStatus);
      /* Timestamp correction failure is non-fatal - continue with next port */
    } else {
      printf("[DP_TSN_PTP_Init] SES_GetPhyDelays failed for port %u, skipping correction\n", usPortIndex);
    }
  }

  if (iStatus != SES_OK) {
    int32_t iCleanupStatus = SES_PtpDeletePtpInstance(uiInstanceIndex);
    printf("[DP_TSN_PTP_Init] Init failed, cleaned up instance %u (cleanup status=%d)\n",
           uiInstanceIndex, iCleanupStatus);
    return (iCleanupStatus == SES_OK) ? iStatus : iCleanupStatus;
  }

  *out_puiInstanceIndex = uiInstanceIndex;
  printf("[DP_TSN_PTP_Init] EXIT: SUCCESS, instanceIndex=%u\n", uiInstanceIndex);
  return DP_TSN_OK;
    }


/**
 * @fn DP_TSN_PTP_DeInit
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Delete the PTP instance identified by the supplied index.
 */
int32_t DP_TSN_PTP_DeInit(uint32_t in_uiInstanceIndex) {
  return SES_PtpDeletePtpInstance(in_uiInstanceIndex);
}

/**
 * @fn DP_TSN_PTP_GetInstanceCount
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Return the number of PTP instances reported by SES.
 */
int32_t DP_TSN_PTP_GetInstanceCount(uint32_t *out_puiInstanceCount) {
  if (out_puiInstanceCount == NULL) {
    return DP_TSN_PARAM_ERROR;
  }
  return SES_PtpGetNumberPtpInstances(out_puiInstanceCount);
}

/**
 * @fn DP_TSN_PTP_Status
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read PTP port state, grandmaster identity, and available clock
 * offset.
 */
int32_t DP_TSN_PTP_Status(uint32_t in_uiInstanceIndex,
                           S_DP_TSN_PtpStatusReport *out_psReport) {
  TSN_ptp_default_ds_t stDefaultDataset = {0};
  TSN_ptp_port_ds_t stPortDataset = {0};
  TSN_ptp_parent_ds_t stParentDataset = {0};
  int iPortIndex = 0;
  int32_t iStatus = 0;

  if (out_psReport == NULL) {
    return DP_TSN_PARAM_ERROR;
  }
  memset(out_psReport, 0, sizeof(*out_psReport));

  iStatus = SES_PtpGetDefaultDs(in_uiInstanceIndex, &stDefaultDataset);
  if (iStatus != SES_OK) {
    return iStatus;
  }
  out_psReport->m_iNumPorts = stDefaultDataset.number_ports;

  if (out_psReport->m_iNumPorts > DP_TSN_MAX_PORTS) {
    out_psReport->m_iNumPorts = DP_TSN_MAX_PORTS;
  }

  iStatus = SES_PtpGetParentDs(in_uiInstanceIndex, &stParentDataset);
  if (iStatus != SES_OK) {
    return iStatus;
  }

  for (iPortIndex = 0; iPortIndex < out_psReport->m_iNumPorts; iPortIndex++) {
    iStatus = SES_PtpGetPortDs(in_uiInstanceIndex, (uint16_t)iPortIndex, &stPortDataset);
    if (iStatus != SES_OK) {
      return iStatus;
    }

    out_psReport->m_arrsPorts[iPortIndex].m_iPortIndex = iPortIndex;
    out_psReport->m_arrsPorts[iPortIndex].m_iPortState = stPortDataset.port_state;
    out_psReport->m_arrsPorts[iPortIndex].m_ucAsCapable = stPortDataset.as_capable;
    out_psReport->m_arrsPorts[iPortIndex].m_ucSyncLocked = stPortDataset.sync_locked;
    out_psReport->m_arrsPorts[iPortIndex].m_liMeanLinkDelayNs =
        stPortDataset.mean_link_delay / DP_TSN_PTP_INTERVAL_SCALE;

    memcpy(out_psReport->m_arrsPorts[iPortIndex].m_arrucGrandmasterMac,
           stParentDataset.grandmaster_identity, DP_TSN_MAC_LEN);
  }

  /* Offset availability is independent of the port-status read. */
  TSN_ptp_current_ds_t stCurrentDataset = {0};

  int32_t currentDsStatus = SES_PtpGetCurrentDs(in_uiInstanceIndex, &stCurrentDataset);
  printf("[DP_TSN_PTP_Status] SES_PtpGetCurrentDs(instance=%u) returned %d\n",
         in_uiInstanceIndex, currentDsStatus);
  if (currentDsStatus == SES_OK) {
    printf("[DP_TSN_PTP_Status] offset_from_master raw=%lld\n",
           (long long)stCurrentDataset.offset_from_master);
    /* PTP TimeInterval values use units of 2^-16 nanoseconds. */
    out_psReport->m_dMasterOffsetNs = (double)stCurrentDataset.offset_from_master / (double)DP_TSN_PTP_INTERVAL_SCALE;
    out_psReport->m_bMasterOffsetAvailable = true;
  } else {
    printf("[DP_TSN_PTP_Status] GetCurrentDs failed, offset not available\n");
  }

  return DP_TSN_OK;
}

/**
 * @fn DP_TSN_PTP_GetSwitchTime
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read the clock and time properties for the selected instance.
 */
int32_t DP_TSN_PTP_GetSwitchTime(uint32_t in_uiInstanceIndex,
                                 S_DP_TSN_SwitchTime_t *out_psTime) {
  TSN_ptp_default_ds_t stDefaultDataset = {0};
  int32_t iStatus = 0;

  if (out_psTime == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  memset(out_psTime, 0, sizeof(*out_psTime));
  iStatus = SES_PtpGetDefaultDs(in_uiInstanceIndex, &stDefaultDataset);
  if (iStatus != SES_OK) {
    return iStatus;
  }

  out_psTime->m_ullSeconds = stDefaultDataset.current_time.seconds;
  out_psTime->m_uiNanoseconds = stDefaultDataset.current_time.nanoseconds;
  out_psTime->m_iCurrentUtcOffset = stDefaultDataset.current_utc_offset;
  out_psTime->m_ucCurrentUtcOffsetValid =
      (uint8_t)stDefaultDataset.current_utc_offset_valid;
  out_psTime->m_ucPtpTimescale = (uint8_t)stDefaultDataset.ptp_timescale;
  out_psTime->m_ucTimeTraceable = (uint8_t)stDefaultDataset.time_traceable;
  out_psTime->m_ucFrequencyTraceable =
      (uint8_t)stDefaultDataset.frequency_traceable;

  return DP_TSN_OK;
}

/**
 * @fn DP_TSN_PTP_DiagnosticPulse_Enable
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Enable the switch PTP diagnostic pulse.
 */
int32_t DP_TSN_PTP_DiagnosticPulse_Enable(void) {
  return SES_TimeEnableDiagPulse();
}

/**
 * @fn DP_TSN_PTP_DiagnosticPulse_Disable
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Disable the switch PTP diagnostic pulse.
 */
int32_t DP_TSN_PTP_DiagnosticPulse_Disable(void) {
  return SES_TimeDisableDiagPulse();
}

/**
 * @fn DP_TSN_PPS_InputCapture_Init
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set the selected GPIO timer pin to rising-edge PPS capture.
 */
int32_t DP_TSN_PPS_InputCapture_Init(int32_t in_iGpioTimerPin) {
  SES_gpioTimerSignal_t eCaptureSignal = (SES_gpioTimerSignal_t)in_iGpioTimerPin;
  SES_gpioTimerConfig_t stCaptureConfig = {0};
  int32_t iStatus = 0;

  if ((in_iGpioTimerPin < DP_gpio0) || (in_iGpioTimerPin >= DP_gpioInvalid)) {
    return DP_TSN_PARAM_ERROR;
  }

  memset(&stCaptureConfig, 0, sizeof(stCaptureConfig));
  iStatus = SES_GetGpioTimerConfig(eCaptureSignal, &stCaptureConfig, sizeof(stCaptureConfig));
  if (iStatus != SES_OK) {
    return iStatus;
  }

  stCaptureConfig.gpioConfig.state = SES_gpioTimerEnabled;
  stCaptureConfig.gpioConfig.direction = DP_TSN_PPS_GPIO_INPUT;
  stCaptureConfig.timerMode = SES_timerModeCaptureIn; /* Capture In mode */
  stCaptureConfig.captureEdge = DP_TSN_PPS_RISING_EDGE;

  iStatus = SES_SetGpioTimerConfig(eCaptureSignal, &stCaptureConfig);
  return iStatus;
}

/**
 * @fn DP_TSN_PPS_Timer_Event_Register
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Subscribe a typed callback to SES input capture events.
 */
int32_t DP_TSN_PPS_Timer_Event_Register(DP_TSN_PpsEventCallback_t in_pfCallback) {
  if (in_pfCallback == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_SubscribeEvent(SES_inputCaptureEvent, in_pfCallback);
}

/**
 * @fn DP_TSN_SetGpioDirection
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set the direction and enable state of the selected GPIO.
 */
int32_t DP_TSN_SetGpioDirection(DP_TSN_gpioTimerSignal_t in_ePin,
                                const DP_TSN_gpioConfig_t *in_pkGpioConfig)
{
    SES_gpioConfig_t stGpioConfig = {0};

    if ((in_pkGpioConfig == NULL) || (in_ePin < DP_gpio0) ||
        (in_ePin >= DP_gpioInvalid) ||
        ((in_pkGpioConfig->m_iState != DP_gpioTimerDisabled) &&
         (in_pkGpioConfig->m_iState != DP_gpioTimerEnabled)) ||
        (in_pkGpioConfig->m_ucDirection > 1U)) {
        return DP_TSN_PARAM_ERROR;
    }

    stGpioConfig.state = (SES_gpioTimerstate_t)in_pkGpioConfig->m_iState;
    stGpioConfig.direction = in_pkGpioConfig->m_ucDirection;
    return SES_SetGpioDirection((SES_gpioTimerSignal_t)in_ePin, &stGpioConfig);
}

/**
 * @fn DP_TSN_SetGpioOut
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set or clear the output state of the selected GPIO.
 */
int32_t DP_TSN_SetGpioOut(DP_TSN_gpioTimerSignal_t in_ePin,
                          DP_TSN_GpioOutState_t in_eState)
{
    if ((in_ePin < DP_gpio0) || (in_ePin >= DP_gpioInvalid) ||
        ((in_eState != DP_clearOutput) && (in_eState != DP_setOutput))) {
        return DP_TSN_PARAM_ERROR;
    }

    return SES_SetGpioOut((SES_gpioTimerSignal_t)in_ePin,
                           (in_eState == DP_setOutput) ? SES_setOutput : SES_clearOutput);
}

/**
 * @fn DP_TSN_MapVlanPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Convert a VLAN API port selector to the corresponding SES MAC.
 */
static SES_mac_t DP_TSN_MapVlanPort(DP_TSN_mac_t in_ePort) {
  /* Keep the VLAN configuration API's legacy mapping of 0 to in_ePort 0. */
  return (in_ePort == DP_TSN_macPrimary) ? SES_macPort0 : (SES_mac_t)in_ePort;
}

/**
 * @fn DP_TSN_SetVlanMode
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set VLAN learning and forwarding modes for the requested VID.
 */
int32_t DP_TSN_SetVlanMode(uint16_t in_usVid, uint16_t in_usMap) {
  if ((in_usVid == 0U) || (in_usVid > DP_TSN_MAX_VLAN_ID) || (in_usMap > DP_TSN_ALL_VLAN_PORTS)) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_SetVlanMode(in_usVid, in_usMap);
}

/**
 * @fn DP_TSN_ResetVlanPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Reset VLAN membership configuration for one port.
 */
int32_t DP_TSN_ResetVlanPort(DP_TSN_mac_t in_targetPort) {
  if (!DP_TSN_IsVlanPort(in_targetPort)) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_ResetVlanPort(DP_TSN_MapVlanPort(in_targetPort));
}

/**
 * @fn DP_TSN_GetVlanStatus
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Report VLAN forwarding mode and port type with separate read
 * statuses.
 */
int32_t DP_TSN_GetVlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId,
                            S_DP_TSN_Vlan_Status_t *out_psVlanStatus) {
  if ((out_psVlanStatus == NULL) || !DP_TSN_IsPortMac(in_targetPort) ||
      (in_targetVlanId == 0U) || (in_targetVlanId > DP_TSN_MAX_VLAN_ID)) {
    return DP_TSN_PARAM_ERROR;
  }

  SES_mac_t ePort = (SES_mac_t)in_targetPort;
  SES_vlanMode_t eVlanMode = SES_vlanNoLearn_NoForward;
  SES_vlanPortType_t eVlanType = SES_vlanNotMember;

  /* Both statuses are part of the public partial-report contract. */
  out_psVlanStatus->mode_rv = SES_GetVlanPortMode(ePort, in_targetVlanId, &eVlanMode);
  out_psVlanStatus->type_rv = SES_GetVlanPortType(ePort, &eVlanType);
  out_psVlanStatus->mode = (int32_t)eVlanMode;
  out_psVlanStatus->type = (int32_t)eVlanType;
  return out_psVlanStatus->mode_rv != DP_TSN_OK
      ? out_psVlanStatus->mode_rv : out_psVlanStatus->type_rv;
}

/**
 * @fn DP_TSN_SetVlanPortMode
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set the learning and forwarding mode for one port and VID.
 */
int32_t DP_TSN_SetVlanPortMode(DP_TSN_mac_t in_targetPort, uint16_t in_usVid,
                              DP_TSN_VlanMode_t in_eMode) {
  if (!DP_TSN_IsVlanPort(in_targetPort) || (in_usVid == 0U) ||
      (in_usVid > DP_TSN_MAX_VLAN_ID) || (in_eMode < DP_TSN_VLAN_NO_LEARN_NO_FORWARD) ||
      (in_eMode > DP_TSN_VLAN_LEARN_FORWARD)) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_SetVlanPortMode(DP_TSN_MapVlanPort(in_targetPort),
                            in_usVid, (SES_vlanMode_t)in_eMode);
}

/**
 * @fn DP_TSN_SetVlanPortModeAll
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set the VLAN mode across the specified port configuration.
 */
int32_t DP_TSN_SetVlanPortModeAll(DP_TSN_mac_t in_targetPort, DP_TSN_VlanMode_t in_eMode) {
  if (!DP_TSN_IsVlanPort(in_targetPort) || (in_eMode < DP_TSN_VLAN_NO_LEARN_NO_FORWARD) ||
      (in_eMode > DP_TSN_VLAN_LEARN_FORWARD)) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_SetVlanPortModeAll(DP_TSN_MapVlanPort(in_targetPort), (SES_vlanMode_t)in_eMode);
}

/**
 * @fn DP_TSN_SetVlanPortType
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Set VLAN membership type and priority for the VID range.
 */
int32_t DP_TSN_SetVlanPortType(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart,
                              uint16_t in_usVidEnd, uint8_t in_ucPcp,
                              DP_TSN_VlanPortType_t in_eType) {
  if (!DP_TSN_IsVlanPort(in_targetPort) || (in_eType < DP_TSN_VLAN_NOT_MEMBER) ||
      (in_eType > DP_TSN_VLAN_TRUNK) || (in_ucPcp > DP_TSN_MAX_PRIORITY) ||
      (in_usVidStart > in_usVidEnd) || (in_usVidEnd > DP_TSN_MAX_VLAN_ID) ||
      ((in_eType != DP_TSN_VLAN_NOT_MEMBER) && (in_usVidStart == 0U))) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_SetVlanPortType(DP_TSN_MapVlanPort(in_targetPort),
                            in_usVidStart, in_usVidEnd, in_ucPcp, (SES_vlanPortType_t)in_eType);
}

/**
 * @fn DP_TSN_ConfigureAccessPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Configure one VID as the access VLAN for the selected port.
 */
int32_t DP_TSN_ConfigureAccessPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVid,
                                 uint8_t in_ucPcp) {
  return DP_TSN_SetVlanPortType(in_targetPort, in_usVid, in_usVid, in_ucPcp, DP_TSN_VLAN_ACCESS);
}

/**
 * @fn DP_TSN_ConfigureTrunkPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Configure the inclusive trunk VID range for the selected port.
 */
int32_t DP_TSN_ConfigureTrunkPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart,
                                uint16_t in_usVidEnd, uint8_t in_ucPcp) {
  return DP_TSN_SetVlanPortType(in_targetPort, in_usVidStart, in_usVidEnd, in_ucPcp, DP_TSN_VLAN_TRUNK);
}

/**
 * @fn DP_TSN_GetVlanForwardingList
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Fill the caller-owned forwarding list of documented capacity.
 */
int32_t DP_TSN_GetVlanForwardingList(DP_TSN_mac_t in_targetPort, uint16_t out_ausVidList[],
                                   uint16_t *out_pusVidCount) {
  if ((out_ausVidList == NULL) || (out_pusVidCount == NULL) || !DP_TSN_IsVlanPort(in_targetPort)) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_GetVlanForwardingList(DP_TSN_MapVlanPort(in_targetPort),
                                  out_ausVidList, out_pusVidCount);
}

/**
 * @fn DP_TSN_ConfigureFrerNode
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Translate one FRER node configuration into SES stream
 * descriptors.
 */
static int32_t DP_TSN_ConfigureFrerNode(const S_DP_TSN_FrerConfig *in_pkConfig,
                                      S_DP_TSN_FrerStreamData *out_pstStream)
{
    if ((in_pkConfig->m_uiNodeType > DP_TSN_FRER_NODE_RELAY) ||
        (in_pkConfig->m_uiStreamIdType < TSN_nullStream) ||
        (in_pkConfig->m_uiStreamIdType > TSN_maskAndMatch) ||
        (in_pkConfig->m_usVlan > DP_TSN_MAX_VLAN_ID) ||
        (in_pkConfig->m_uiTagged > TSN_all) ||
        ((in_pkConfig->m_uiEgressPortMap & ~DP_TSN_PORT_MASK) != 0U) ||
        ((in_pkConfig->m_uiStreamIdType == TSN_dmacVlan) &&
         (in_pkConfig->m_usVlanUp > DP_TSN_MAX_VLAN_ID)) ||
        ((in_pkConfig->m_uiStreamIdType == TSN_ip) &&
         (in_pkConfig->m_uiNextProtocol > TSN_sctp)) ||
        ((in_pkConfig->m_uiStreamIdType == TSN_maskAndMatch) &&
         (in_pkConfig->m_usMsduMaskLength > sizeof(in_pkConfig->m_arrucMsduMask))) ||
        ((in_pkConfig->m_uiNodeType == DP_TSN_FRER_NODE_TALKER) &&
         (in_pkConfig->m_ucIngressSplitPort >= DP_TSN_MAX_PORTS) &&
         (in_pkConfig->m_ucIngressSplitPort != DP_TSN_FRER_NO_SPLIT_PORT))) {
        return SES_PARAM_ERROR;
    }

    int32_t iStatus = SES_OK;
    TSN_ieee802Dot1cbFrer_t stFrer = {0};
    TSN_ieee802Dot1cbStream_t stStream = {0};
    TSN_ieee802Dot1cbMaskAndMatch_t stMaskMatch = {0};

    memset(&stFrer, 0, sizeof(TSN_ieee802Dot1cbFrer_t));
    memset(&stStream, 0, sizeof(TSN_ieee802Dot1cbStream_t));
    memset(&stMaskMatch, 0, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t));

    // 1. Configure VLAN Forwarding Mode (Learn & Forward on all ports)
    if (in_pkConfig->m_usVlan > 0) {
        iStatus = DP_TSN_SetVlanMode(in_pkConfig->m_usVlan, DP_TSN_ALL_VLAN_PORTS);
        if (iStatus != SES_OK) {
            return iStatus;
        }
    }
    if ((in_pkConfig->m_uiStreamIdType == TSN_dmacVlan) && (in_pkConfig->m_usVlanUp > 0U)) {
        iStatus = DP_TSN_SetVlanMode(in_pkConfig->m_usVlanUp, DP_TSN_ALL_VLAN_PORTS);
        if (iStatus != SES_OK) {
            return iStatus;
        }
    }

    // 2. Map stream identification types
    TSN_vlanTagIdentificationType_t eTagType = (in_pkConfig->m_uiTagged > 0)
        ? (TSN_vlanTagIdentificationType_t)in_pkConfig->m_uiTagged
        : TSN_tagged;

    stStream.TSN_streamIdentity.identificationType = (TSN_streamIdFunction_t)in_pkConfig->m_uiStreamIdType;

    switch (in_pkConfig->m_uiStreamIdType) {

        case TSN_nullStream:
            stStream.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.TSN_identificationTtype.typeNumber =
                TSN_nullStream;
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.destinationMac, in_pkConfig->m_arrucDestMac, DP_TSN_MAC_LEN);
            stStream.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.tagged =
                eTagType;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.vlan = in_pkConfig->m_usVlan;
            break;

        case TSN_smacVlan:
            stStream.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.TSN_identificationTtype.typeNumber =
                TSN_smacVlan;
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.sourceMac, in_pkConfig->m_arrucSourceMac, DP_TSN_MAC_LEN);
            stStream.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.tagged =
                eTagType;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.vlan = in_pkConfig->m_usVlan;
            break;

        case TSN_dmacVlan:
            stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_identificationTtype.typeNumber =
                TSN_dmacVlan;
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.destinationMac, in_pkConfig->m_arrucActiveDestMacDown, DP_TSN_MAC_LEN);
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.destinationMac, in_pkConfig->m_arrucActiveDestMacUp, DP_TSN_MAC_LEN);
            stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.tagged =
                eTagType;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.tagged =
                eTagType;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.vlan = in_pkConfig->m_usVlan;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.vlan = in_pkConfig->m_usVlanUp;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.priority = DP_TSN_FRER_UPSTREAM_PRIORITY;
            break;

        case TSN_ip:
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.TSN_identificationTtype.typeNumber =
                TSN_ip;
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationMac, in_pkConfig->m_arrucDestMac, DP_TSN_MAC_LEN);
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.tagged =
                eTagType;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.vlan = in_pkConfig->m_usVlan;
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipSource.TSN_ipv4Address,
                   in_pkConfig->m_arrucSourceIp, sizeof(in_pkConfig->m_arrucSourceIp));
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipDestination.TSN_ipv4Address,
                   in_pkConfig->m_arrucDestIp, sizeof(in_pkConfig->m_arrucDestIp));
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.dscp = 0x00;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.nextProtocol =
                (TSN_nextProtocol_t)in_pkConfig->m_uiNextProtocol;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.sourcePort = in_pkConfig->m_usSourcePort;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationPort = in_pkConfig->m_usDestPort;
            stStream.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipv4 = true;
            break;

        case TSN_maskAndMatch:
            stStream.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.TSN_identificationTtype.typeNumber =
                TSN_maskAndMatch;
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMask, in_pkConfig->m_arrucSourceMacMask, DP_TSN_MAC_LEN);
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMask, in_pkConfig->m_arrucDestMacMask, DP_TSN_MAC_LEN);
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMatch, in_pkConfig->m_arrucSourceMac, DP_TSN_MAC_LEN);
            memcpy(stStream.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMatch, in_pkConfig->m_arrucDestMac, DP_TSN_MAC_LEN);
            stStream.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.msduMaskLength = in_pkConfig->m_usMsduMaskLength;

            memcpy(stMaskMatch.msduMask, in_pkConfig->m_arrucMsduMask,
                   sizeof(in_pkConfig->m_arrucMsduMask));
            memcpy(stMaskMatch.msduMatch, in_pkConfig->m_arrucMsduMatch,
                   sizeof(in_pkConfig->m_arrucMsduMatch));
            break;

        default:
            iStatus = DP_TSN_PARAM_ERROR;
            break;
    }
    if (iStatus != SES_OK) {
        return iStatus;
    }

    // 3. Hardware Egress Mapping (Common to all roles)
    stStream.portMap = (uint8_t)in_pkConfig->m_uiEgressPortMap;
    stStream.TSN_HardwareTableIndices.dynTblIdx[0] = DP_TSN_FRER_NO_DYNAMIC_ENTRY;
    stStream.TSN_HardwareTableIndices.dynTblIdx[1] = DP_TSN_FRER_NO_DYNAMIC_ENTRY;
    stStream.TSN_HardwareTableIndices.exTblruleId = DP_TSN_FRER_NO_DYNAMIC_ENTRY;
    stStream.useStreamtable = false;
    stStream.usedCnt = 0;

    // Reset Table Indices for FRER parameters
    stFrer.TSN_HardwareTableIndices.individualRecoveryTblIdx = UINT8_MAX;
    stFrer.TSN_HardwareTableIndices.sequenceGenerationTblIdx = UINT8_MAX;
    stFrer.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = UINT8_MAX;
    stFrer.TSN_HardwareTableIndices.txTransformTblIdx = UINT8_MAX;

    /* Listener and relay use the same sequence-recovery parameters. */
    if (in_pkConfig->m_uiNodeType != DP_TSN_FRER_NODE_TALKER) {
        stFrer.TSN_sequenceRecovery.algorithm = TSN_vector;
        stFrer.TSN_sequenceRecovery.historyLength = (in_pkConfig->m_usHistoryLength > 0U)
            ? in_pkConfig->m_usHistoryLength : DP_TSN_FRER_DEFAULT_HISTORY_LENGTH;
        stFrer.TSN_sequenceRecovery.resetTimeout = (in_pkConfig->m_uiResetTimeout > 0U)
            ? in_pkConfig->m_uiResetTimeout : DP_TSN_FRER_DEFAULT_RESET_TIMEOUT;
        stFrer.TSN_sequenceRecovery.takeNoSequence = (in_pkConfig->m_ucTakeNoSequence != 0U);
        stFrer.TSN_streamSplit.port = DP_TSN_FRER_NO_SPLIT_PORT;
    }

    switch (in_pkConfig->m_uiNodeType) {
        case DP_TSN_FRER_NODE_TALKER:
            stFrer.TSN_streamSplit.port = in_pkConfig->m_ucIngressSplitPort;
            iStatus = SES_FrerConfigureTalkerProxyForStream(&stFrer, &stStream, &stMaskMatch);
            break;
        case DP_TSN_FRER_NODE_LISTENER:
            iStatus = SES_FrerConfigureListenerProxyForStream(&stFrer, &stStream, &stMaskMatch);
            break;
        case DP_TSN_FRER_NODE_RELAY:
            stFrer.TagOperation = TSN_relayRemoveTag;
            iStatus = SES_FrerConfigureRelaySystemForStream(&stFrer, &stStream, &stMaskMatch);
            break;
        default:
            iStatus = DP_TSN_PARAM_ERROR;
            break;
    }

    if (iStatus == SES_OK) {
        out_pstStream->StreamIndex =
            (in_pkConfig->m_uiNodeType == DP_TSN_FRER_NODE_TALKER)
            ? stFrer.TSN_HardwareTableIndices.sequenceGenerationTblIdx
            : stFrer.TSN_HardwareTableIndices.sequenceRecoveryTblIdx;

        /* Save the descriptors returned by SES in the caller's record. */
        out_pstStream->m_arrucRemovalData[0] = (uint8_t)(in_pkConfig->m_uiNodeType + 1U);
        memcpy(&out_pstStream->m_arrucRemovalData[DP_TSN_FRER_DESCRIPTOR_OFFSET],
               &stFrer, sizeof(stFrer));
        memcpy(&out_pstStream->m_arrucRemovalData[DP_TSN_FRER_STREAM_OFFSET],
               &stStream, sizeof(stStream));
    }
    return iStatus;
}

/**
 * @fn DP_TSN_FRER_Init
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Configure a batch and fill the caller's FRER stream records.
 */
int32_t DP_TSN_FRER_Init(const S_DP_TSN_FrerConfig in_arrsConfig[],
                        uint32_t in_uiNumOfNode,
                        S_DP_TSN_FrerStreamData in_out_arrstStreams[])
{
    if ((in_arrsConfig == NULL) || (in_out_arrstStreams == NULL) ||
        (in_uiNumOfNode == 0U)) {
        return DP_TSN_PARAM_ERROR;
    }

    /* Reject any attempt to overwrite a live removal record. */
    for (uint32_t uiNode = 0U; uiNode < in_uiNumOfNode; ++uiNode) {
        if (in_out_arrstStreams[uiNode].m_arrucRemovalData[0] != 0U) {
            return DP_TSN_PARAM_ERROR;
        }
    }

    for (uint32_t uiNode = 0U; uiNode < in_uiNumOfNode; ++uiNode) {
        in_out_arrstStreams[uiNode].StreamIndex = -1;
    }

    /* Successful records belong to the caller even if a later step fails. */
    for (uint32_t uiNode = 0U; uiNode < in_uiNumOfNode; ++uiNode) {
        int32_t iStatus = DP_TSN_ConfigureFrerNode(&in_arrsConfig[uiNode],
                                                   &in_out_arrstStreams[uiNode]);

        if (iStatus != SES_OK) {
            return iStatus;
        }
    }

    return SES_FlushDynamicTable();
}

/**
 * @fn DP_TSN_FRER_Remove
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * Use caller-owned removal records.
 * @brief Remove the SES stream described by the caller's record.
 */
int32_t DP_TSN_FRER_Remove(S_DP_TSN_FrerStreamData *in_out_pstStream)
{
    if (in_out_pstStream == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    uint8_t ucRole = in_out_pstStream->m_arrucRemovalData[0];

    if ((ucRole == 0U) || (ucRole > DP_TSN_FRER_NODE_RELAY + 1U) ||
        (in_out_pstStream->StreamIndex < 0)) {
        return DP_TSN_PARAM_ERROR;
    }

    /* SES can overwrite its parameters. Keep the original for retries. */
    TSN_ieee802Dot1cbFrer_t stFrer = {0};
    TSN_ieee802Dot1cbStream_t stStream = {0};
    int32_t iStatus = DP_TSN_PARAM_ERROR;

    memcpy(&stFrer,
           &in_out_pstStream->m_arrucRemovalData[DP_TSN_FRER_DESCRIPTOR_OFFSET],
           sizeof(stFrer));
    memcpy(&stStream,
           &in_out_pstStream->m_arrucRemovalData[DP_TSN_FRER_STREAM_OFFSET],
           sizeof(stStream));

    switch (ucRole - 1U) {
        case DP_TSN_FRER_NODE_TALKER:
            iStatus = SES_FrerRemoveTalkerProxyForStream(&stFrer, &stStream);
            break;
        case DP_TSN_FRER_NODE_LISTENER:
            iStatus = SES_FrerRemoveListenerProxyForStream(&stFrer, &stStream);
            break;
        case DP_TSN_FRER_NODE_RELAY:
            iStatus = SES_FrerRemoveRelaySystemForStream(&stFrer, &stStream);
            break;
        default:
            iStatus = DP_TSN_PARAM_ERROR;
            break;
    }

    if (iStatus == SES_OK) {
        memset(in_out_pstStream->m_arrucRemovalData, 0,
               sizeof(in_out_pstStream->m_arrucRemovalData));
        in_out_pstStream->StreamIndex = -1;
    }

    return iStatus;
}

/**
 * @fn DP_TSN_FRER_Status
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read recovery statistics independently for each physical MAC
 * port.
 */
int32_t DP_TSN_FRER_Status(uint32_t in_kuiListenerFrerTableIndex,
                          S_DP_TSN_FRER_Status *out_pDpStruct)
{
    int32_t iFirstError = DP_TSN_OK;

    if (out_pDpStruct == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    memset(out_pDpStruct, 0, sizeof(*out_pDpStruct));
    if (in_kuiListenerFrerTableIndex > UINT8_MAX) {
        return DP_TSN_PARAM_ERROR;
    }
    out_pDpStruct->ucNumPortsPopulated = DP_TSN_MAX_PORTS;

    /* Report each port independently, keeping the first transport error. */
    for (uint8_t ucPort = 0U; ucPort < DP_TSN_MAX_PORTS; ++ucPort) {
        uint8_t ucRecoveryIndex = (uint8_t)in_kuiListenerFrerTableIndex;
        SES_mac_t ePort = (SES_mac_t)(SES_macPort0 + ucPort);
        TSN_frerPerPortPerStreamLessStatistics_t stShortStats = {0};
        TSN_frerPerPortPerStreamFullStatistics_t stFullStats = {0};
        int32_t iStatus = SES_FrerGetSequenceRecoveryStatistics(ePort, 1,
                              &ucRecoveryIndex, &stShortStats, false);

        if (iStatus == SES_OK) {
            iStatus = SES_FrerGetSequenceRecoveryStatistics(ePort, 1,
                          &ucRecoveryIndex, &stFullStats, true);
        }

        out_pDpStruct->arrPortStats[ucPort].ucPort = ucPort;
        out_pDpStruct->arrPortStats[ucPort].uiStreams = in_kuiListenerFrerTableIndex;
        out_pDpStruct->arrPortStats[ucPort].iReadStatus = iStatus;

        if (iStatus != SES_OK) {
            iFirstError = DP_TSN_SelectFirstError(iFirstError, iStatus);
            continue;
        }

        out_pDpStruct->arrPortStats[ucPort].ullPassedPkts = stShortStats.rxPassedPkts;
        out_pDpStruct->arrPortStats[ucPort].ullDiscardedPkts = stShortStats.rxDiscardedPkts;
        out_pDpStruct->arrPortStats[ucPort].ullOutOfOrderPkts = stFullStats.rxOutOfOrderPkts;
        out_pDpStruct->arrPortStats[ucPort].ullLostPkts = stFullStats.rxLostPkts;
        out_pDpStruct->arrPortStats[ucPort].ullTaglessPkts = stFullStats.rxTaglessPkts;
        out_pDpStruct->arrPortStats[ucPort].ullResets = stFullStats.rxResets;
        out_pDpStruct->arrPortStats[ucPort].ullEncoderErrPkts = stFullStats.encodeErroredPkts;
    }

    return iFirstError;
}

/**
 * @fn DP_TSN_MapFrerPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Translate a validated topology port into the corresponding SES
 * MAC.
 */
static SES_mac_t DP_TSN_MapFrerPort(uint8_t in_ucPort) {
    if (in_ucPort < DP_TSN_MAX_PORTS) {
        return (SES_mac_t)(SES_macPort0 + in_ucPort);
    }
    return (SES_mac_t)in_ucPort;
}

/**
 * @fn DP_TSN_FRER_UnicastMulticast
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Apply unicast and multicast miss-return masks for selected ports.
 */
int32_t DP_TSN_FRER_UnicastMulticast(const S_DP_TSN_FRER_UnicastMulticast_Rule *in_pkRules,
                                    uint8_t in_ucRuleCount)
{
    if ((in_pkRules == NULL) || (in_ucRuleCount == 0U)) {
        return DP_TSN_PARAM_ERROR;
    }

    for (uint8_t ucRuleIndex = 0U; ucRuleIndex < in_ucRuleCount; ++ucRuleIndex) {
        if ((in_pkRules[ucRuleIndex].ucSourcePort > DP_TSN_macPort5) ||
            ((in_pkRules[ucRuleIndex].ucBlockedPortMask & ~DP_TSN_PORT_MASK) != 0U)) {
            return DP_TSN_PARAM_ERROR;
        }
    }

    for (uint8_t ucRuleIndex = 0U; ucRuleIndex < in_ucRuleCount; ++ucRuleIndex) {
        uint8_t ucPortMap = 0U;
        bool bSendToAe = false;
        bool bCutThrough = false;
        uint8_t ucLookupDone = 0U;
        uint8_t ucTxFilter = 0U;
        bool bTxFilterValid = false;
        uint8_t ucRxFilter = 0U;
        bool bRxFilterValid = false;
        SES_mac_t eCurrentPort = DP_TSN_MapFrerPort(in_pkRules[ucRuleIndex].ucSourcePort);
        uint8_t ucBlockMask = in_pkRules[ucRuleIndex].ucBlockedPortMask;

        int32_t iStatus = SES_GetUnicastMissReturn(eCurrentPort, &ucPortMap, &bSendToAe, &bCutThrough, &ucLookupDone,
                                      &ucTxFilter, &bTxFilterValid, &ucRxFilter, &bRxFilterValid);
        if (iStatus != SES_OK) {
            return iStatus;
        }
        iStatus = SES_SetUnicastMissReturn(eCurrentPort, ucPortMap & ~ucBlockMask, bSendToAe, bCutThrough,
                                      ucLookupDone, ucTxFilter, bTxFilterValid, ucRxFilter, bRxFilterValid);
        if (iStatus != SES_OK) {
            return iStatus;
        }

        iStatus = SES_GetMulticastMissReturn(eCurrentPort, &ucPortMap, &bSendToAe, &bCutThrough, &ucLookupDone,
                                        &ucTxFilter, &bTxFilterValid, &ucRxFilter, &bRxFilterValid);
        if (iStatus != SES_OK) {
            return iStatus;
        }
        iStatus = SES_SetMulticastMissReturn(eCurrentPort, ucPortMap & ~ucBlockMask, bSendToAe, bCutThrough,
                                        ucLookupDone, ucTxFilter, bTxFilterValid, ucRxFilter, bRxFilterValid);
        if (iStatus != SES_OK) {
            return iStatus;
        }
    }

    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_ConfigurePreemptionPort
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Stage preemption parameters for one port and stop on error.
 */
static int32_t DP_TSN_ConfigurePreemptionPort(const S_DP_TSN_PreemptionConfig_t *in_pkConfig)
{
    SES_mac_t eMac = (SES_mac_t)in_pkConfig->m_iPortMac;
    int32_t iStatus = SES_PREEMPT_SetSupport(eMac, in_pkConfig->m_ucSupport != 0U);

    if (iStatus != SES_OK) {
        return iStatus;
    }
    iStatus = SES_PREEMPT_SetIgnorePeer(eMac, in_pkConfig->m_ucIgnorePeer != 0U);
    if (iStatus != SES_OK) {
        return iStatus;
    }
    iStatus = SES_PREEMPT_SetMinFragmentSize(eMac, in_pkConfig->m_iMinFragmentSize);
    if (iStatus != SES_OK) {
        return iStatus;
    }
    iStatus = SES_PREEMPT_SetVerifyPeriod(eMac, in_pkConfig->m_ucVerifyPeriod);
    if (iStatus != SES_OK) {
        return iStatus;
    }
    iStatus = SES_PREEMPT_SetVerifyDisable(eMac, in_pkConfig->m_ucVerifyDisable != 0U);
    if (iStatus != SES_OK) {
        return iStatus;
    }

    return SES_PREEMPT_SetExpressQueueMask(eMac, in_pkConfig->m_ucExpressQueueMask);
}

/**
 * @fn DP_TSN_Set_Preemption
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Validate and stage the whole preemption batch before applying it.
 */
int32_t DP_TSN_Set_Preemption(S_DP_TSN_PreemptionConfig_t *in_psPreemptionConfig)
{
    if (in_psPreemptionConfig == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    /* Validate the whole batch before staging any port settings. */
    for (uint8_t ucPort = 0U; ucPort < DP_TSN_MAX_PORTS; ++ucPort) {
        const S_DP_TSN_PreemptionConfig_t *pkConfig = &in_psPreemptionConfig[ucPort];

        if ((pkConfig->m_iPortMac < DP_TSN_macPort0) ||
            (pkConfig->m_iPortMac > DP_TSN_macPort5) ||
            (pkConfig->m_iMinFragmentSize < 0) ||
            (pkConfig->m_iMinFragmentSize > DP_TSN_PREEMPT_MAX_FRAGMENT_SETTING) ||
            (pkConfig->m_ucVerifyPeriod == 0U) ||
            (pkConfig->m_ucVerifyPeriod > DP_TSN_PREEMPT_MAX_VERIFY_MS)) {
            return DP_TSN_PARAM_ERROR;
        }
    }

    /* A failed setter must leave the staged batch unapplied. */
    for (uint8_t ucPort = 0U; ucPort < DP_TSN_MAX_PORTS; ++ucPort) {
        int32_t iStatus = DP_TSN_ConfigurePreemptionPort(&in_psPreemptionConfig[ucPort]);

        if (iStatus != SES_OK) {
            return iStatus;
        }
    }

    return SES_PREEMPT_ProcessSettings();
}

/**
 * @fn DP_TSN_Disable_Preemption
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Disable preemption support and apply the port settings.
 */
int32_t DP_TSN_Disable_Preemption(DP_TSN_mac_t in_ePort)
{
    if (!DP_TSN_IsPortMac(in_ePort)) {
        return DP_TSN_PARAM_ERROR;
    }

    int32_t iStatus = SES_PREEMPT_SetSupport((SES_mac_t)in_ePort, false);

    if (iStatus != SES_OK) {
        return iStatus;
    }

    return SES_PREEMPT_ProcessSettings();
}

/**
 * @fn DP_TSN_Get_PreemptionStatus
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read preemption configuration and counters for one physical port.
 */
int32_t DP_TSN_Get_PreemptionStatus(DP_TSN_mac_t in_ePort, S_DP_TSN_PreemptionStatus_t *out_pPreemptionStatus) {
    int32_t iStatus = 0;
    SES_preemptionStats_t stStatus = {0};
    if (out_pPreemptionStatus == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    memset(out_pPreemptionStatus, 0, sizeof(*out_pPreemptionStatus));
    if (!DP_TSN_IsPortMac(in_ePort)) {
        return DP_TSN_PARAM_ERROR;
    }

    iStatus = SES_PREEMPT_CollectStats((SES_mac_t)in_ePort, &stStatus);

    if (iStatus == SES_OK)
    {
        out_pPreemptionStatus->m_uiSupported               = stStatus.supported;
        out_pPreemptionStatus->m_eVerifyStatus             = stStatus.verifyStatus;
        out_pPreemptionStatus->m_uiEnableTx                = stStatus.enableTx;
        out_pPreemptionStatus->m_uiVerifyDisableTx         = stStatus.verifyDisableTx;
        out_pPreemptionStatus->m_uiStatusTx                = stStatus.statusTx;
        out_pPreemptionStatus->m_uiVerifyTimeMs            = stStatus.verifyTimeMs;
        out_pPreemptionStatus->m_uiAddFragSize             = stStatus.addFragSize;
        out_pPreemptionStatus->m_uiFrameAssemblyErrorCount = stStatus.frameAssemblyErrorCount;
        out_pPreemptionStatus->m_uiFrameSmdErrorCount      = stStatus.frameSmdErrorCount;
        out_pPreemptionStatus->m_uiFrameAssemblyOkCount    = stStatus.frameAssemblyOkCount;
        out_pPreemptionStatus->m_uiFragCountRx             = stStatus.fragCountRx;
        out_pPreemptionStatus->m_uiFragCountTx             = stStatus.fragCountTx;
        out_pPreemptionStatus->m_uiHoldCount               = stStatus.holdCount;

        return DP_TSN_OK;
    }

    return iStatus;
}

/**
 * @fn DP_TSN_PSFP_AllocateStreamFilter
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Allocate and return a validated PSFP filter table index.
 */
int32_t DP_TSN_PSFP_AllocateStreamFilter(uint8_t in_ucPortMap,
                                        uint8_t *out_pucFilterIndex)
{
    int32_t iFilterIndex = 0;

    if ((in_ucPortMap == 0U) || ((in_ucPortMap & ~DP_TSN_PORT_MASK) != 0U) ||
        (out_pucFilterIndex == NULL))
    {
        return DP_TSN_PARAM_ERROR;
    }

    iFilterIndex = SES_PSFP_GetStreamFilterIndex(in_ucPortMap);
    if (iFilterIndex < 0)
    {
        return iFilterIndex;
    }
    if (iFilterIndex >= TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES) {
        return DP_TSN_UNEXPECTED_STATUS;
    }

    *out_pucFilterIndex = (uint8_t)iFilterIndex;
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_PSFP_SetStreamFilter
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Validate and activate a PSFP stream filter.
 */
int32_t DP_TSN_PSFP_SetStreamFilter(
    const S_DP_TSN_PSFP_StreamFilterConfig_t *in_psConfig)
{
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t stFilter = {0};
    SES_mac_t sPort = {0};
    int32_t iRv = 0;

    if ((in_psConfig == NULL) || (in_psConfig->m_ucPort >= DP_TSN_MAX_PORTS) ||
        (in_psConfig->m_ucStreamFilterIndex >=
         TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES) ||
        (in_psConfig->m_uiPriority > DP_TSN_MAX_PRIORITY) || (in_psConfig->m_uiMaxSduSize == 0U))
    {
        return DP_TSN_PARAM_ERROR;
    }

    sPort = (SES_mac_t)(SES_macPort0 + in_psConfig->m_ucPort);
    stFilter.stream_filter_instance_id = in_psConfig->m_ucStreamFilterIndex;
    stFilter.stream_handle_spec.stream_handle = in_psConfig->m_uiStreamHandle;
    stFilter.priority_spec_type.priority_spec = in_psConfig->m_uiPriority;
    stFilter.max_sdu_size = in_psConfig->m_uiMaxSduSize;
    stFilter.stream_blocked_due_to_oversize_frame_enabled =
        (in_psConfig->m_ucBlockOversizeFrame != 0U);
    stFilter.stream_gate_ref = in_psConfig->m_ucStreamGateRef;
    stFilter.flow_meter_ref = in_psConfig->m_ucFlowMeterRef;

    iRv = SES_PSFP_SetStreamFilterActive(sPort, &stFilter);
    return iRv;
}

/**
 * @fn DP_TSN_PSFP_DisableStreamFilter
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Remove the filter table entry from the selected port.
 */
int32_t DP_TSN_PSFP_DisableStreamFilter(uint8_t in_ucPort, uint8_t in_ucFilterIndex)
{
    if ((in_ucPort >= DP_TSN_MAX_PORTS) ||
        (in_ucFilterIndex >= TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES)) {
        return DP_TSN_PARAM_ERROR;
    }

    SES_mac_t port = (SES_mac_t)(SES_macPort0 + in_ucPort);
    return SES_PSFP_RemoveStreamFilter(port, in_ucFilterIndex);
}

/**
 * @fn DP_TSN_PSFP_GetStreamFilterStatus
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read PSFP configuration and oversize-frame status.
 */
int32_t DP_TSN_PSFP_GetStreamFilterStatus(
    uint8_t in_ucPort, uint8_t in_ucFilterIndex,
    S_DP_TSN_PSFP_StreamFilterStatus_t *out_psStatus)
{
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t stFilter = {0};
    SES_streamFilterStatus_t stStatus = {0};
    SES_mac_t sPort = {0};
    int32_t iRv = 0;

    if ((in_ucPort >= DP_TSN_MAX_PORTS) || (out_psStatus == NULL))
    {
        return DP_TSN_PARAM_ERROR;
    }
    if (in_ucFilterIndex >= TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES)
    {
        return DP_TSN_PARAM_ERROR;
    }

    memset(out_psStatus, 0, sizeof(*out_psStatus));
    sPort = (SES_mac_t)(SES_macPort0 + in_ucPort);
    stFilter.stream_filter_instance_id = in_ucFilterIndex;

    iRv = SES_PSFP_GetStreamFilterStatus(sPort, &stFilter, &stStatus);
    if (iRv != SES_OK)
    {
        return iRv;
    }

    out_psStatus->m_uiStreamHandle = stFilter.stream_handle_spec.stream_handle;
    out_psStatus->m_uiPriority = stFilter.priority_spec_type.priority_spec;
    out_psStatus->m_uiMaxSduSize = stFilter.max_sdu_size;
    out_psStatus->m_ucStreamFilterIndex = in_ucFilterIndex;
    out_psStatus->m_ucStreamGateRef = stFilter.stream_gate_ref;
    out_psStatus->m_ucFlowMeterRef = stFilter.flow_meter_ref;
    out_psStatus->m_ucOversizeBlockEnabled =
        stFilter.stream_blocked_due_to_oversize_frame_enabled;
    out_psStatus->m_ucValid = stStatus.valid;
    out_psStatus->m_ucBlocked = stStatus.blocked;
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_AddStream
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Configure a stream lookup entry and return its hardware index.
 */
int32_t DP_TSN_AddStream(const S_DP_TSN_StreamConfig_t *in_psConfig,
                         uint16_t *out_pusStreamLookupIndex)
{
    SES_streamEntry_t stStream = {0};
    int32_t iRv = 0;

    if ((in_psConfig == NULL) || (out_pusStreamLookupIndex == NULL) ||
        (in_psConfig->m_usVlanId > DP_TSN_MAX_VLAN_ID) ||
        (in_psConfig->m_ucEgressPortMap == 0U) ||
        ((in_psConfig->m_ucEgressPortMap & ~DP_TSN_PORT_MASK) != 0U) ||
        ((in_psConfig->m_iReceiveFilterIndex != DP_TSN_STREAM_FILTER_UNUSED) &&
         ((in_psConfig->m_iReceiveFilterIndex < 0) ||
          (in_psConfig->m_iReceiveFilterIndex >=
           TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES))))
    {
        return DP_TSN_PARAM_ERROR;
    }

    memcpy(stStream.macVlan.macAddr, in_psConfig->m_arrucMacAddress,
           sizeof(stStream.macVlan.macAddr));
    stStream.macVlan.vid = in_psConfig->m_usVlanId;
    stStream.macVlan.srcEnable = (in_psConfig->m_ucSourceEntry != 0U);
    stStream.indices.strmFilterIndex =
        (in_psConfig->m_iReceiveFilterIndex == DP_TSN_STREAM_FILTER_UNUSED)
        ? SES_IGNORE_FIELD : in_psConfig->m_iReceiveFilterIndex;
    stStream.indices.sgaIrfIndex = SES_IGNORE_FIELD;
    stStream.indices.txXformIndex = SES_IGNORE_FIELD;

    iRv = SES_AddStream(&stStream, in_psConfig->m_ucEgressPortMap,
                        SES_streamDynTblNoSequenceOp,
                        out_pusStreamLookupIndex);
    return iRv;
}

/**
 * @fn DP_TSN_GetStreamStatus
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read stream lookup fields and validate their output
 * representation.
 */
int32_t DP_TSN_GetStreamStatus(uint16_t in_usStreamLookupIndex,
                               S_DP_TSN_StreamStatus_t *out_psStatus)
{
    SES_streamDynTblSeqMgmt_t eSequenceMgmt = SES_streamDynTblNoSequenceOp;
    int iStreamOverride = 0;
    int iSendToAe = 0;
    int iCutThrough = 0;
    int iVlanOverride = 0;
    int iSequenceIndex = SES_IGNORE_FIELD;
    int iSequenceValid = 0;
    int iTransmitFilter = SES_IGNORE_FIELD;
    int iTransmitFilterValid = 0;
    int iReceiveFilter = SES_IGNORE_FIELD;
    int iReceiveFilterValid = 0;
    uint8_t ucPortMap = 0;
    int32_t iRv = 0;

    if (out_psStatus == NULL)
    {
        return DP_TSN_PARAM_ERROR;
    }

    memset(out_psStatus, 0, sizeof(*out_psStatus));
    iRv = SES_ReadStreamSlt(in_usStreamLookupIndex,
                            &iStreamOverride,
                            &ucPortMap,
                            &iSendToAe,
                            &iCutThrough,
                            &eSequenceMgmt,
                            &iVlanOverride,
                            &iSequenceIndex,
                            &iSequenceValid,
                            &iTransmitFilter,
                            &iTransmitFilterValid,
                            &iReceiveFilter,
                            &iReceiveFilterValid);
    if (iRv != SES_OK)
    {
        out_psStatus->m_iReadStatus = iRv;
        return out_psStatus->m_iReadStatus;
    }

    if ((iReceiveFilter < INT16_MIN) || (iReceiveFilter > INT16_MAX) ||
        (iTransmitFilter < INT16_MIN) || (iTransmitFilter > INT16_MAX) ||
        (iSequenceIndex < INT16_MIN) || (iSequenceIndex > INT16_MAX)) {
        out_psStatus->m_iReadStatus = DP_TSN_UNEXPECTED_STATUS;
        return DP_TSN_UNEXPECTED_STATUS;
    }

    out_psStatus->m_iReadStatus = DP_TSN_OK;
    out_psStatus->m_ucEgressPortMap = ucPortMap;
    out_psStatus->m_ucCutThrough = (uint8_t)(iCutThrough != 0);
    out_psStatus->m_iReceiveFilterIndex = (int16_t)iReceiveFilter;
    out_psStatus->m_ucReceiveFilterValid = (uint8_t)(iReceiveFilterValid != 0);
    out_psStatus->m_iTransmitFilterIndex = (int16_t)iTransmitFilter;
    out_psStatus->m_ucTransmitFilterValid = (uint8_t)(iTransmitFilterValid != 0);
    out_psStatus->m_iSequenceIndex = (int16_t)iSequenceIndex;
    out_psStatus->m_ucSequenceValid = (uint8_t)(iSequenceValid != 0);
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_Set_ScheduledTrafficGateParams
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Validate and send a Qbv administrative gate schedule.
 */
int32_t DP_TSN_Set_ScheduledTrafficGateParams(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Params_t *in_psGateParams) {
    int32_t iStatus = 0;

    if ((in_psGateParams == NULL) || (in_ucPort >= DP_TSN_MAX_PORTS) ||
        (in_psGateParams->m_ucControlListLength > DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES) ||
        (in_psGateParams->m_uiAdminBaseTimeNanoseconds >= DP_TSN_NANOSECONDS_PER_SECOND) ||
        ((in_psGateParams->m_ucGateEnabled != 0U) &&
         ((in_psGateParams->m_uiAdminCycleTimeDenominator == 0U) ||
          (in_psGateParams->m_ucControlListLength == 0U)))) {
        return DP_TSN_PARAM_ERROR;
    }

    TSN_ieee802_dot1q_sched_gate_parameters_t stGateParams = {0};
    memset(&stGateParams, 0, sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t));

    stGateParams.gate_enabled = (in_psGateParams->m_ucGateEnabled != 0);
    stGateParams.config_change = (in_psGateParams->m_ucConfigChange != 0);
    stGateParams.guard_band_gate_event = (in_psGateParams->m_ucGuardBandGateEvent != 0);
    stGateParams.guard_band_hold_event = (in_psGateParams->m_ucGuardBandHoldEvent != 0);
    stGateParams.admin_gate_states = in_psGateParams->m_ucAdminGateStates;

    _Static_assert(DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES ==
                   TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES,
                   "DP and SES gate-list capacities must agree");

    /* Leave unused entries at the same neutral operation as the DP defaults. */
    for (size_t uEntry = in_psGateParams->m_ucControlListLength;
         uEntry < DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES; ++uEntry) {
        stGateParams.admin_control_list[uEntry].operation_name =
            TSN_ieee802_dot1q_sched_set_gate_states;
    }

    for (uint8_t ucEntry = 0U; ucEntry < in_psGateParams->m_ucControlListLength; ++ucEntry) {
        bool bValid = true;

        switch (in_psGateParams->m_arrControlList[ucEntry].m_eOperationName) {
            case DP_TSN_SCHED_SET_AND_RELEASE_MAC:
                stGateParams.admin_control_list[ucEntry].operation_name = TSN_ieee802_dot1q_sched_set_and_release_mac;
                break;
            case DP_TSN_SCHED_SET_AND_HOLD_MAC:
                stGateParams.admin_control_list[ucEntry].operation_name = TSN_ieee802_dot1q_sched_set_and_hold_mac;
                break;
            case DP_TSN_SCHED_SET_GATE_STATES:
                stGateParams.admin_control_list[ucEntry].operation_name = TSN_ieee802_dot1q_sched_set_gate_states;
                break;
            default:
                bValid = false;
                break;
        }
        if (!bValid) {
            return DP_TSN_PARAM_ERROR;
        }

        stGateParams.admin_control_list[ucEntry].time_interval_value = in_psGateParams->m_arrControlList[ucEntry].m_uiTimeIntervalValue;
        stGateParams.admin_control_list[ucEntry].gate_state_value = in_psGateParams->m_arrControlList[ucEntry].m_ucGateStateValue;
    }

    stGateParams.admin_cycle_time.numerator = in_psGateParams->m_uiAdminCycleTimeNumerator;
    stGateParams.admin_cycle_time.denominator = in_psGateParams->m_uiAdminCycleTimeDenominator;
    stGateParams.admin_cycle_time_extension = in_psGateParams->m_uiAdminCycleTimeExtension;
    stGateParams.admin_base_time.seconds = in_psGateParams->m_ullAdminBaseTimeSeconds;
    stGateParams.admin_base_time.nanoseconds = in_psGateParams->m_uiAdminBaseTimeNanoseconds;

    iStatus = SES_QbvSetGateParameters(
        (TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &stGateParams);
    return iStatus;
}

/**
 * @fn DP_TSN_Disable_ScheduledTraffic
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Disable a Qbv schedule and open all traffic-class gates.
 */
int32_t DP_TSN_Disable_ScheduledTraffic(uint8_t in_ucPort)
{
    if (in_ucPort >= DP_TSN_MAX_PORTS) {
        return DP_TSN_PARAM_ERROR;
    }

    TSN_ieee802_dot1q_types_port_number_t ePort = in_ucPort;
    TSN_ieee802_dot1q_sched_gate_parameters_t stGate = {0};
    int32_t iStatus = SES_QbvGetGateParameters(ePort, &stGate);
    if (iStatus != SES_OK) {
        return iStatus;
    }

    stGate.gate_enabled = false;
    stGate.config_change = false;
    stGate.admin_gate_states = UINT8_MAX;
    return SES_QbvSetGateParameters(ePort, &stGate);
}

/**
 * @fn DP_TSN_Get_ScheduledTrafficGateOperational
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read the applied Qbv schedule and current gate time.
 */
int32_t DP_TSN_Get_ScheduledTrafficGateOperational(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Operational_t *out_psOperational) {
    TSN_ieee802_dot1q_sched_gate_oper_parameters_t stOperational = {0};
    int32_t iStatus = 0;

    if ((out_psOperational == NULL) || (in_ucPort >= DP_TSN_MAX_PORTS)) {
        return DP_TSN_PARAM_ERROR;
    }
    memset(&stOperational, 0, sizeof(stOperational));
    memset(out_psOperational, 0, sizeof(*out_psOperational));
    iStatus = SES_QbvGetGateOperational(
        (TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &stOperational);
    if (iStatus != SES_OK) {
        return iStatus;
    }
    out_psOperational->m_ucConfigPending = stOperational.config_pending;
    out_psOperational->m_ucOperGateStates = stOperational.oper_gate_states;
    out_psOperational->m_uiOperCycleTimeNumerator = stOperational.oper_cycle_time.numerator;
    out_psOperational->m_uiOperCycleTimeDenominator = stOperational.oper_cycle_time.denominator;
    out_psOperational->m_ullOperBaseTimeSeconds = stOperational.oper_base_time.seconds;
    out_psOperational->m_uiOperBaseTimeNanoseconds = stOperational.oper_base_time.nanoseconds;
    out_psOperational->m_ullCurrentTimeSeconds = stOperational.current_time.seconds;
    out_psOperational->m_uiCurrentTimeNanoseconds = stOperational.current_time.nanoseconds;
    for (int i = 0; i < DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES; ++i) {
        out_psOperational->m_arrControlList[i].m_ucGateStateValue = stOperational.oper_control_list[i].gate_state_value;
        out_psOperational->m_arrControlList[i].m_uiTimeIntervalValue = stOperational.oper_control_list[i].time_interval_value;
        out_psOperational->m_arrControlList[i].m_uiOperationName = (uint32_t)stOperational.oper_control_list[i].operation_name;
    }
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_GetGateTime
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Return the current Qbv time for the selected physical port.
 */
int32_t DP_TSN_GetGateTime(uint8_t in_ucPort, uint64_t *out_pullSeconds,
                          uint32_t *out_puiNanoseconds) {
    if ((out_pullSeconds == NULL) || (out_puiNanoseconds == NULL)) {
        return DP_TSN_PARAM_ERROR;
    }

    S_DP_TSN_Sched_Gate_Operational_t stOperational = {0};
    int32_t iStatus = DP_TSN_Get_ScheduledTrafficGateOperational(in_ucPort, &stOperational);
    if (iStatus != DP_TSN_OK) {
        return iStatus;
    }

    *out_pullSeconds = stOperational.m_ullCurrentTimeSeconds;
    *out_puiNanoseconds = stOperational.m_uiCurrentTimeNanoseconds;
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_Get_ScheduledTrafficGateStats
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read Qbv gate errors and per-class overrun counters.
 */
int32_t DP_TSN_Get_ScheduledTrafficGateStats(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Stats_t *out_psStats) {
    SES_qbvStats_t stStats = {0};
    int32_t iStatus = 0;

    if ((out_psStats == NULL) || (in_ucPort >= DP_TSN_MAX_PORTS)) {
        return DP_TSN_PARAM_ERROR;
    }
    memset(&stStats, 0, sizeof(stStats));
    memset(out_psStats, 0, sizeof(*out_psStats));
    iStatus = SES_QbvGetStats(
        (TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &stStats);
    if (iStatus != SES_OK) {
        return iStatus;
    }
    out_psStats->m_uiConfigChangeError = stStats.configChangeError;
    for (size_t uQueueIndex = 0U; uQueueIndex < sizeof(stStats.transmissionOverrun) / sizeof(stStats.transmissionOverrun[0]); ++uQueueIndex) {
        out_psStats->m_arrTransmissionOverrun[uQueueIndex] = stStats.transmissionOverrun[uQueueIndex];
    }
    return DP_TSN_OK;
}

/* SES invokes the block provider synchronously and has one update engine. */
static FILE *DP_TSN_gpFirmwareFile = NULL;
static uint32_t DP_TSN_guiFirmwareFileSize = 0U;
static uint32_t DP_TSN_guiFirmwareBytesSent = 0U;
static uint32_t DP_TSN_guiBootloaderBytesSent = 0U;
static bool DP_TSN_gbFirmwareReadFailed = false;
static bool DP_TSN_gbFirmwareTransferComplete = false;
static DP_TSN_FirmwareStatusCallback_t DP_TSN_gpfFirmwareStatusCallback = NULL;

/**
 * @fn DP_TSN_ReadFirmwareFile
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Read one firmware chunk from the open binary stream.
 */
static int32_t DP_TSN_ReadFirmwareFile(FILE *in_pFirmwareFile, uint32_t in_uiLength,
                                      uint8_t out_arrucData[])
{
    size_t uBytesRead = fread(out_arrucData, 1U, in_uiLength, in_pFirmwareFile);

    return (uBytesRead == in_uiLength) ? DP_TSN_OK : DP_TSN_FILE_READ_ERROR;
}

/**
 * @fn DP_TSN_ReadFirmwareBlock
 * @author Not recorded in source
 * @par Global variables affected
 * Firmware upload state and byte counters.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Supply the requested bootloader or firmware block to SES.
 */
static int32_t DP_TSN_ReadFirmwareBlock(uint8_t *out_pucImageBlock,
                                        uint32_t *out_puiBlockSize,
                                        SES_imageType_t in_eImageType)
{
    const uint8_t *pkucImage = NULL;
    uint32_t *puiOffset = NULL;
    uint32_t uiImageSize = 0U;

    if (out_puiBlockSize == NULL) {
        return DP_TSN_PARAM_ERROR;
    }
    *out_puiBlockSize = 0U;
    if (out_pucImageBlock == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    switch (in_eImageType) {
        case SES_imageTypeBootloader:
            pkucImage = SES_bootloader_g;
            uiImageSize = SES_bootloaderLength_g;
            puiOffset = &DP_TSN_guiBootloaderBytesSent;
            break;
        case SES_imageTypeFirmware:
            pkucImage = SES_firmware_g;
            uiImageSize = (DP_TSN_gpFirmwareFile != NULL)
                ? DP_TSN_guiFirmwareFileSize : SES_firmwareLength_g;
            puiOffset = &DP_TSN_guiFirmwareBytesSent;
            break;
        default:
            break;
    }

    if ((puiOffset == NULL) || (*puiOffset >= uiImageSize)) {
        return DP_TSN_PARAM_ERROR;
    }

    uint32_t uiRemaining = uiImageSize - *puiOffset;
    uint32_t uiChunk = (uiRemaining > SES_UPDATE_BLOCK_SIZE)
        ? SES_UPDATE_BLOCK_SIZE : uiRemaining;

    if ((in_eImageType == SES_imageTypeFirmware) &&
        (DP_TSN_gpFirmwareFile != NULL)) {
        int32_t iReadStatus = DP_TSN_ReadFirmwareFile(DP_TSN_gpFirmwareFile, uiChunk,
                                                      out_pucImageBlock);

        if (iReadStatus != DP_TSN_OK) {
            DP_TSN_gbFirmwareReadFailed = true;
            return SES_PARAM_ERROR;
        }
    } else {
        memcpy(out_pucImageBlock, &pkucImage[*puiOffset], uiChunk);
    }

    *out_puiBlockSize = uiChunk;
    *puiOffset += uiChunk;
    if ((in_eImageType == SES_imageTypeBootloader) && (*puiOffset == uiImageSize)) {
        /* The ROM and SRAM stages each request the full bootloader. */
        *puiOffset = 0U;
    }
    return SES_OK;
}

/**
 * @fn DP_TSN_NotifyFirmwareStatus
 * @author Not recorded in source
 * @par Global variables affected
 * Firmware transfer completion flag.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Record transfer completion and invoke the caller callback.
 */
static void DP_TSN_NotifyFirmwareStatus(uint8_t in_ucStatus)
{
    if (in_ucStatus == SES_STATUS_FW_IMAGE_BIN_TRANSFERED) {
        DP_TSN_gbFirmwareTransferComplete = true;
    }
    if (DP_TSN_gpfFirmwareStatusCallback != NULL) {
        DP_TSN_gpfFirmwareStatusCallback(in_ucStatus);
    }
}

/**
 * @fn DP_TSN_WaitForFirmware
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Check that the switch responds after firmware upload.
 */
static int32_t DP_TSN_WaitForFirmware(sesID_t in_cDeviceId)
{
    SES_appInfo_t stAppInfo = {0};
    int32_t iStatus = DP_TSN_TIMEOUT;

    /* Allow boot time, then check readiness within a fixed attempt budget. */
    for (uint8_t ucAttempt = 0U; ucAttempt < DP_TSN_FW_REBOOT_CHECK_COUNT; ++ucAttempt) {
        const struct timespec stWait = {.tv_sec = 0, .tv_nsec = DP_TSN_FW_REBOOT_WAIT_NS};
        int iSleepStatus = thrd_sleep(&stWait, NULL);

        /* C11 returns -1 when the sleep is interrupted. */
        if ((iSleepStatus != 0) && (iSleepStatus != -1)) {
            return DP_TSN_ERROR;
        }

        iStatus = SES_MX_GetFirmwareInfo(in_cDeviceId, &stAppInfo,
                                         (int32_t)sizeof(stAppInfo));
        if (iStatus == SES_OK) {
            return DP_TSN_OK;
        }
    }

    return iStatus;
}

/**
 * @fn DP_TSN_RunFirmwareUpload
 * @author Not recorded in source
 * @par Global variables affected
 * Firmware upload state.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Run the SES upload and check the switch after transfer.
 */
static int32_t DP_TSN_RunFirmwareUpload(sesID_t in_cDeviceId, FILE *in_pFirmwareFile,
                                        uint32_t in_uiFileSize,
                                        DP_TSN_FirmwareStatusCallback_t in_pfStatusCallback)
{
    DP_TSN_gpFirmwareFile = in_pFirmwareFile;
    DP_TSN_guiFirmwareFileSize = in_uiFileSize;
    DP_TSN_guiFirmwareBytesSent = 0;
    DP_TSN_guiBootloaderBytesSent = 0;
    DP_TSN_gbFirmwareReadFailed = false;
    DP_TSN_gbFirmwareTransferComplete = false;
    DP_TSN_gpfFirmwareStatusCallback = in_pfStatusCallback;

    int32_t iStatus = SES_ImageLoader(in_cDeviceId, &DP_TSN_NotifyFirmwareStatus,
                                 NULL, NULL, &DP_TSN_ReadFirmwareBlock);
    if (DP_TSN_gbFirmwareReadFailed) {
        iStatus = DP_TSN_FILE_READ_ERROR;
    } else if ((iStatus == DP_TSN_OK) && !DP_TSN_gbFirmwareTransferComplete) {
        iStatus = DP_TSN_UNEXPECTED_STATUS;
    }
    if (iStatus == DP_TSN_OK) {
        iStatus = DP_TSN_WaitForFirmware(in_cDeviceId);
    }

    DP_TSN_gpFirmwareFile = NULL;
    DP_TSN_gpfFirmwareStatusCallback = NULL;
    return iStatus;
}

/**
 * @fn DP_TSN_GetFirmwareDevice
 * @author Not recorded in source
 * @par Global variables affected
 * None in this file.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Find the single SES device on the selected interface.
 */
static int32_t DP_TSN_GetFirmwareDevice(int32_t in_iInterfaceId, sesID_t *out_pcDeviceId)
{
    SES_PORT_intfType_t eInterfaceType = {0};
    *out_pcDeviceId = INVALID_SES_DEVICE_ID;
    if (in_iInterfaceId < 0) {
        return DP_TSN_INVALID_INTERFACE;
    }

    int32_t iRouteStatus = SES_ROUTE_GetInterfaceType(in_iInterfaceId, &eInterfaceType);

    if (iRouteStatus != SES_ROUTE_OK) {
        return DP_TSN_INVALID_INTERFACE;
    }
    for (sesID_t cCandidate = 0; cCandidate < SES_MAX_DEVICES; ++cCandidate) {
        if (SES_ROUTE_GetInterfaceFromSesId(cCandidate) == in_iInterfaceId) {
            if (*out_pcDeviceId != INVALID_SES_DEVICE_ID) {
                return DP_TSN_INVALID_INTERFACE;
            }
            *out_pcDeviceId = cCandidate;
        }
    }
    return *out_pcDeviceId == INVALID_SES_DEVICE_ID ? DP_TSN_DEVICE_NOT_INITIALIZED : DP_TSN_OK;
}

/**
 * @fn DP_TSN_HasFirmwareExtension
 * @author Not recorded in source
 * @par Global variables affected
 * None.
 * @par Created date
 * 2026-12-05
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * Use ISO C throughout this file.
 * @brief Recognize the .bin extension with either letter case.
 */
static bool DP_TSN_HasFirmwareExtension(const char *in_pkcFileName)
{
    const char *pkcExtension = strrchr(in_pkcFileName, '.');

    if ((pkcExtension == NULL) || (strlen(pkcExtension) != sizeof(".bin") - 1U)) {
        return false;
    }

    return ((pkcExtension[1] == 'b') || (pkcExtension[1] == 'B')) &&
           ((pkcExtension[2] == 'i') || (pkcExtension[2] == 'I')) &&
           ((pkcExtension[3] == 'n') || (pkcExtension[3] == 'N'));
}

/**
 * @fn DP_TSN_GetFirmwareFileSize
 * @author Not recorded in source
 * @par Global variables affected
 * None.
 * @par Created date
 * 2026-12-05
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * Use ISO C throughout this file.
 * @brief Validate the firmware size and reset the stream for transfer.
 */
static int32_t DP_TSN_GetFirmwareFileSize(FILE *in_pFirmwareFile,
                                         uint32_t *out_puiFileSize)
{
    uint8_t arrucBlock[SES_UPDATE_BLOCK_SIZE];
    uint32_t uiFileSize = 0U;

    *out_puiFileSize = 0U;

    /* ISO C does not require SEEK_END to work on binary streams. */
    for (;;) {
        size_t uBytesRead = fread(arrucBlock, 1U, sizeof(arrucBlock), in_pFirmwareFile);

        if (ferror(in_pFirmwareFile) != 0) {
            return DP_TSN_FILE_READ_ERROR;
        }
        if (uBytesRead > SES_FW_IMAGE_MAX_LENGTH - uiFileSize) {
            return DP_TSN_INVALID_FIRMWARE_SIZE;
        }
        uiFileSize += (uint32_t)uBytesRead;

        if (uBytesRead < sizeof(arrucBlock)) {
            if (feof(in_pFirmwareFile) == 0) {
                return DP_TSN_FILE_READ_ERROR;
            }
            break;
        }
    }

    if (uiFileSize <= SES_SEC_HDR_SIZE) {
        return DP_TSN_INVALID_FIRMWARE_SIZE;
    }
    if (fseek(in_pFirmwareFile, 0L, SEEK_SET) != 0) {
        return DP_TSN_FILE_READ_ERROR;
    }

    *out_puiFileSize = uiFileSize;
    return DP_TSN_OK;
}

/**
 * @fn DP_TSN_UploadFirmwareFromBin
 * @author Not recorded in source
 * @par Global variables affected
 * Firmware upload state via upload.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Validate, upload, and close a seekable firmware file.
 */
int32_t DP_TSN_UploadFirmwareFromBin(int32_t in_iInterfaceId, const char *in_pkcBinFileName,
                                    DP_TSN_FirmwareStatusCallback_t in_pfStatusCallback)
{
    if ((in_pkcBinFileName == NULL) || (in_pkcBinFileName[0] == '\0')) {
        return DP_TSN_PARAM_ERROR;
    }

    if (!DP_TSN_HasFirmwareExtension(in_pkcBinFileName)) {
        return DP_TSN_INVALID_FILE_TYPE;
    }

    sesID_t cDeviceId = INVALID_SES_DEVICE_ID;
    int32_t iStatus = DP_TSN_GetFirmwareDevice(in_iInterfaceId, &cDeviceId);

    if (iStatus != DP_TSN_OK) {
        return iStatus;
    }

    /* Validate the same stream that SES will use for the transfer. */
    errno = 0;
    FILE *pFirmwareFile = fopen(in_pkcBinFileName, "rb");

    if (pFirmwareFile == NULL) {
#ifdef ENOENT
        if (errno == ENOENT) {
            return DP_TSN_FILE_NOT_FOUND;
        }
#endif
#ifdef ENOTDIR
        if (errno == ENOTDIR) {
            return DP_TSN_FILE_NOT_FOUND;
        }
#endif
        return DP_TSN_FILE_OPEN_ERROR;
    }

    uint32_t uiFileSize = 0U;

    iStatus = DP_TSN_GetFirmwareFileSize(pFirmwareFile, &uiFileSize);
    if (iStatus == DP_TSN_OK) {
        iStatus = DP_TSN_RunFirmwareUpload(cDeviceId, pFirmwareFile,
                                           uiFileSize, in_pfStatusCallback);
    }

    int iFileStatus = fclose(pFirmwareFile);
    pFirmwareFile = NULL;
    if ((iStatus == DP_TSN_OK) && (iFileStatus != 0)) {
        iStatus = DP_TSN_FILE_READ_ERROR;
    }

    return iStatus;
}

/**
 * @fn DP_TSN_ImageLoaderSingleblock_Array
 * @author Not recorded in source
 * @par Global variables affected
 * Firmware upload state via upload.
 * @par Created date
 * Not recorded in source.
 * @par Revision date
 * 2026-12-05
 * @par Reason for revising
 * GL01 source review.
 * @brief Upload the embedded firmware and bootloader arrays.
 */
int32_t DP_TSN_ImageLoaderSingleblock_Array(DP_TSN_FirmwareStatusCallback_t in_pfStatusCallback)
{
    if ((SES_bootloaderLength_g <= SES_SEC_HDR_SIZE) ||
        (SES_bootloaderLength_g > SES_SRAM_IMAGE_MAX_LENGTH) ||
        (SES_firmwareLength_g <= SES_SEC_HDR_SIZE) ||
        (SES_firmwareLength_g > SES_FW_IMAGE_MAX_LENGTH)) {
        if (in_pfStatusCallback != NULL) {
            in_pfStatusCallback(DP_TSN_IMAGE_SIZE_INVALID);
        }
        return DP_TSN_INVALID_FIRMWARE_SIZE;
    }

    return DP_TSN_RunFirmwareUpload(DEFAULT_SES_DEVICE_ID, NULL, 0U, in_pfStatusCallback);
}
