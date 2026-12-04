#include "DP_TSN_lib.h"
#include "TSN.h"

#include <endian.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

static int32_t DP_TSN_FirstError(int32_t first, int32_t next)
{
  return first != DP_TSN_OK ? first : next;
}

static int EX_StringToMacAddress(char *macString_p, uint8_t *mac_p, char *delimiter_p)
{
  int i, errno;
  char *token, *endPtr;
  token = strtok(macString_p, delimiter_p);

  for (i = 0; i < SES_MAC_ADDR_BYTES; ++i) {
    errno = 0;
    endPtr = NULL;
    if (token == NULL) {
      return (SES_PARAM_ERROR);
    }
    mac_p[i] = strtol(token, &endPtr, 16);

    if ((token == endPtr) || (errno != 0)) {
      return (SES_PARAM_ERROR);
    }

    token = strtok(NULL, delimiter_p);
  }

  return (SES_OK);
}

int32_t DP_TSN_Init(S_DP_TSN_Init_t *in_out_pstConfig) {
  int32_t iRv;
  uint8_t arrUcHostMac[DP_TSN_MAC_LEN];
  TSN_Init stSetup;

  if (in_out_pstConfig == NULL) {
    return DP_TSN_PARAM_ERROR;
  }
  if (in_out_pstConfig->ucPortCount > DP_TSN_MAX_PORTS) {
    return DP_TSN_PARAM_ERROR;
  }

  iRv = 0;
  memset(arrUcHostMac, 0, sizeof(arrUcHostMac));
  memset(&stSetup, 0, sizeof(TSN_Init));

  memcpy(stSetup.primaryMac, in_out_pstConfig->arrUcPrimaryMac, DP_TSN_MAC_LEN);
  stSetup.portCount = in_out_pstConfig->ucPortCount;
  memcpy(stSetup.initializePorts_p, in_out_pstConfig->arrStInitializePorts,
         sizeof(DP_TSN_PortInit_t) * in_out_pstConfig->ucPortCount);

  if (in_out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_SPI) {
    iRv = SES_Init();
    if (iRv != SES_OK) {
      return iRv;
    }

    memcpy(&stSetup.spiInitParams, &in_out_pstConfig->stSpiInitParams,
           sizeof(DP_TSN_PortSpidevInitParams_t));

    stSetup.driverFunctions.init_p = SES_PORT_SPI_Init;
    stSetup.driverFunctions.release_p = SES_PORT_SPI_Release;
    stSetup.driverFunctions.sendMessage_p = SES_PORT_SPI_SendMessage;

    iRv = SES_AddHwInterface(&stSetup.spiInitParams, &stSetup.driverFunctions,
                             &stSetup.interfaceId);
    if (iRv != SES_OK) {
      return iRv;
    }
  }
#if 0
    else if (in_out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_ETH)
    {
        if (in_out_pstConfig->stEthInitParams.szHostMac[0] == '\0')
        {
            return DP_TSN_PARAM_ERROR;
        }

        iRv = EX_StringToMacAddress(in_out_pstConfig->stEthInitParams.szHostMac, arrUcHostMac, ":");
        if (iRv != SES_OK) 
        {
            return iRv;
        }

        iRv = SES_Init();
        if (iRv != SES_OK)
        {
            return iRv;
        }

        stSetup.driverFunctions.init_p = SES_PORT_ETH_Init;
        stSetup.driverFunctions.release_p = SES_PORT_ETH_Release;
        stSetup.driverFunctions.sendMessage_p = SES_PORT_ETH_SendMessage;
        stSetup.driverFunctions.updateFilter_p = SES_PORT_ETH_UpdateFilter;

        iRv = SES_AddHwInterface(arrUcHostMac, &stSetup.driverFunctions, &stSetup.interfaceId);
        if (iRv != SES_OK) 
        {
            return iRv;
        }
    }
#endif
  else {
    return DP_TSN_UNSUPPORTED_INTERFACE;
  }

  // Add the device using the primary MAC and hardware interface ID.
  iRv = SES_AddDevice((uint32_t)(stSetup.interfaceId), stSetup.primaryMac,
                      &stSetup.deviceId);
  if (iRv != SES_OK) {
    SES_RemoveHwInterface(stSetup.interfaceId);
    return iRv;
  }

  iRv = SES_InitializePorts(stSetup.portCount, stSetup.initializePorts_p);
  for (int i = 0; iRv == SES_OK && i < stSetup.portCount; ++i) {
    if (stSetup.initializePorts_p[i].phyType == SES_phyADIN1300) {
      iRv = SES_SetGpioDriveStrength(SES_portDriveStrength,
                                     (SES_gpioSignal_t)i,
                                     SES_driveStrengthHigh);
    }
  }
  if (iRv != SES_OK) {
    SES_RemoveDevice(stSetup.deviceId);
    SES_RemoveHwInterface(stSetup.interfaceId);
    return iRv;
  }

  in_out_pstConfig->iDeviceId = stSetup.deviceId;
  in_out_pstConfig->iInterfaceId = stSetup.interfaceId;

  return DP_TSN_OK;
}

int32_t DP_TSN_DeInit(S_DP_TSN_Init_t *in_pConfig) {
  if (in_pConfig == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  if (in_pConfig->iDeviceId != DP_TSN_UNASSIGNED_ID) {
    int32_t rv = SES_RemoveDevice((sesID_t)in_pConfig->iDeviceId);
    if (rv != SES_OK) {
      return rv;
    }
    in_pConfig->iDeviceId = DP_TSN_UNASSIGNED_ID;
  }

  if (in_pConfig->iInterfaceId != DP_TSN_UNASSIGNED_ID) {
    int32_t rv = SES_RemoveHwInterface(in_pConfig->iInterfaceId);
    if (rv != SES_OK) {
      return rv;
    }
    in_pConfig->iInterfaceId = DP_TSN_UNASSIGNED_ID;
  }
  return DP_TSN_OK;
}

int32_t DP_TSN_Reset(void) {
  return SES_SystemReset();
}

int32_t DP_TSN_GetFirmwareVersion(S_DP_TSN_AppInfo_t *out_sAppInfo) {
  int rv = 0;
  SES_appInfo_t appInfo;

  if (out_sAppInfo == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  if (sizeof(S_DP_TSN_AppInfo_t) != sizeof(SES_appInfo_t)) {
    return DP_TSN_VERSION_ERROR;
  }

  rv = SES_GetFirmwareInfo(&appInfo, sizeof(appInfo));
  if (rv != SES_OK) {
    return rv;
  }
  memcpy(out_sAppInfo, &appInfo, sizeof(S_DP_TSN_AppInfo_t));
  return DP_TSN_OK;
}

int32_t DP_TSN_GetLinkState(uint8_t in_ucPort) {
  if (in_ucPort >= DP_TSN_MAX_PORTS) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_GetLinkState((SES_mac_t)(SES_macPort0 + in_ucPort));
}

int32_t DP_TSN_GetPortStatus(uint8_t in_uiPort,
                         S_DP_TSN_PortStatistic_t *out_sPortStats) {
  int rv = SES_OK;
  SES_statistic_t portStats;
  SES_mac_t sTargetPort;

  if (sizeof(S_DP_TSN_PortStatistic_t) != sizeof(SES_statistic_t)) {
    return DP_TSN_VERSION_ERROR;
  }
  if (out_sPortStats == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  switch (in_uiPort) {
  case 0:
    sTargetPort = SES_macPort0;
    break;
  case 1:
    sTargetPort = SES_macPort1;
    break;
  case 2:
    sTargetPort = SES_macPort2;
    break;
  case 3:
    sTargetPort = SES_macPort3;
    break;
  case 4:
    sTargetPort = SES_macPort4;
    break;
  case 5:
    sTargetPort = SES_macPort5;
    break;
  default:
    return DP_TSN_PARAM_ERROR;
  }

  rv = SES_GetStatistics(sTargetPort, &portStats, sizeof(SES_statistic_t));

  if (rv != SES_OK) {
    return rv;
  }

  memcpy(out_sPortStats, &portStats, sizeof(S_DP_TSN_PortStatistic_t));
  return DP_TSN_OK;
}

static int32_t DP_TSN_ConfigurePtpInstance(uint32_t instanceIndex,
                                          const S_DP_TSN_PtpConfig *config) {
  TSN_ptp_instance_type_t instanceType = config->m_iInstanceType;
  TSN_ptp_delay_mechanism_t delayMechanism = config->m_iDelayMechanism;
  TSN_ptp_default_ds_t defaultDs;
  int32_t rv = SES_PtpGetDefaultDs(instanceIndex, &defaultDs);
  if (rv != SES_OK) {
    return rv;
  }
  defaultDs.instance_type = instanceType;
  defaultDs.instance_enable = 1;
  if (instanceType != TSN_ptp_instance_type_e2e_tc) {
    defaultDs.priority1 = config->m_ucPriority1;
    defaultDs.priority2 = config->m_ucPriority2;
  }
  if (instanceType == TSN_ptp_instance_type_ptp_relay) {
    defaultDs.gm_capable = 0;
  }
  rv = SES_PtpSetDefaultDs(instanceIndex, &defaultDs);
  if (rv != SES_OK) {
    return rv;
  }

  for (uint16_t port = 0; port < config->m_usNumberPtpPorts; ++port) {
    TSN_ptp_port_ds_t portDs;
    rv = SES_PtpGetPortDs(instanceIndex, port, &portDs);
    if (rv != SES_OK) {
      return rv;
    }
    portDs.delay_mechanism = delayMechanism;
    portDs.port_enable = 1;
    rv = SES_PtpSetPortDs(instanceIndex, port, &portDs);
    if (rv != SES_OK) {
      return rv;
    }

    int16_t rxDelay = 0;
    int16_t txDelay = 0;
    if (SES_GetPhyDelays(config->m_arrusLinkPortNumber[port], &rxDelay, &txDelay) == SES_OK) {
      TSN_ptp_timestamp_correction_port_ds_t correction = {
          .egress_latency = txDelay,
          .ingress_latency = rxDelay
      };
      rv = SES_PtpSetTimestampCorrectionPortDs(instanceIndex, port, &correction);
      if (rv != SES_OK) {
        return rv;
      }
    }
  }

  return DP_TSN_OK;
}

int32_t DP_TSN_PTP_Init(S_DP_TSN_PtpConfig *in_pConfig, uint32_t *out_puiInstanceIndex) {
  if (in_pConfig == NULL || out_puiInstanceIndex == NULL ||
      in_pConfig->m_usNumberPtpPorts > DP_TSN_MAX_PORTS) {
    return DP_TSN_PARAM_ERROR;
  }

  int32_t rv = SES_PtpStart();
  if (rv != SES_OK) {
    return rv;
  }

  TSN_ptp_instance_type_t instanceType = in_pConfig->m_iInstanceType;
  TSN_ptp_delay_mechanism_t delayMechanism = in_pConfig->m_iDelayMechanism;
  TSN_ptp_init_instance_ds_t instance = {
      .clock_number = 0,
      .domain_number = in_pConfig->m_ucDomainNumber
  };
  memcpy(instance.clock_identity, in_pConfig->m_arrucSwitchMac, DP_TSN_MAC_LEN);

  if (instanceType == TSN_ptp_instance_type_ptp_relay ||
      delayMechanism == TSN_ptp_delay_mechanism_p2p) {
    TSN_ptp_init_cmlds_ds_t cmlds = { .clock_identity = {0} };
    memcpy(cmlds.clock_identity, in_pConfig->m_arrucSwitchMac, DP_TSN_MAC_LEN);
    cmlds.clock_identity[6] = 0xff;
    cmlds.clock_identity[7] = 0xff;
    rv = SES_PtpInitCmlds(&cmlds);
    if (rv != SES_OK) {
      return rv;
    }
  }

  uint16_t linkPortNumbers[DP_TSN_MAX_PORTS];
  memcpy(linkPortNumbers, in_pConfig->m_arrusLinkPortNumber, sizeof(linkPortNumbers));

  uint32_t instanceIndex;
  rv = SES_PtpCreatePtpInstance(instanceType, in_pConfig->m_usNumberPtpPorts,
                                linkPortNumbers, &instance, &instanceIndex);
  if (rv != SES_OK) {
    return rv;
  }

  rv = DP_TSN_ConfigurePtpInstance(instanceIndex, in_pConfig);
  if (rv != SES_OK) {
    DP_TSN_PTP_DeInit(instanceIndex);
  } else {
    *out_puiInstanceIndex = instanceIndex;
  }
  return rv;
}

int32_t DP_TSN_PTP_DeInit(uint32_t in_uiInstanceIndex) {
  return SES_PtpDeletePtpInstance(in_uiInstanceIndex);
}

int32_t DP_TSN_PTP_Status(int in_iInput,
                          S_DP_TSN_PtpStatusReport *out_psReport) {
  TSN_ptp_default_ds_t defaultDs;
  TSN_ptp_port_ds_t portDs;
  TSN_ptp_cmlds_link_port_ds_t cmldsP;
  TSN_ptp_parent_ds_t dsP;
  int iLoopIdx = 0;
  int iMacIdx = 0;
  int32_t iRv;

  if (out_psReport == NULL) {
    return DP_TSN_PARAM_ERROR;
  }
  memset(out_psReport, 0, sizeof(*out_psReport));

  switch (in_iInput) {
  case 1: {
    iRv = SES_PtpGetDefaultDs(0, &defaultDs);
    if (iRv != SES_OK) {
      return iRv;
    }
    out_psReport->m_iNumPorts = defaultDs.number_ports;

    if (out_psReport->m_iNumPorts > 6) {
      out_psReport->m_iNumPorts = 6;
    }

    for (iLoopIdx = 0; iLoopIdx < out_psReport->m_iNumPorts; iLoopIdx++) {
      iRv = SES_PtpGetPortDs(0, (uint16_t)iLoopIdx, &portDs);
      if (iRv != SES_OK) {
        return iRv;
      }
      iRv = SES_PtpGetParentDs((uint32_t)0, &dsP);
      if (iRv != SES_OK) {
        return iRv;
      }

      out_psReport->m_arrsPorts[iLoopIdx].m_iPortIndex = iLoopIdx;
      out_psReport->m_arrsPorts[iLoopIdx].m_iPortState = portDs.port_state;
      out_psReport->m_arrsPorts[iLoopIdx].m_ucAsCapable = portDs.as_capable;
      out_psReport->m_arrsPorts[iLoopIdx].m_ucSyncLocked = portDs.sync_locked;
      out_psReport->m_arrsPorts[iLoopIdx].m_liMeanLinkDelayNs =
          portDs.mean_link_delay / 65535;

      for (iMacIdx = 0; iMacIdx < 6; iMacIdx++) {
        out_psReport->m_arrsPorts[iLoopIdx].m_arrucGrandmasterMac[iMacIdx] =
            dsP.grandmaster_identity[iMacIdx];
      }
    }

    TSN_ptp_current_ds_t currentDs = {0};
    if (SES_PtpGetCurrentDs(0U, &currentDs) == SES_OK) {
      /* PTP TimeInterval values use units of 2^-16 nanoseconds. */
      out_psReport->m_dMasterOffsetNs = currentDs.offset_from_master / 65536.0;
      out_psReport->m_bMasterOffsetAvailable = true;
    }
    break;
  }

  case 2: {
    for (iLoopIdx = 0; iLoopIdx < 3; iLoopIdx++) {
      iRv = SES_PtpGetCmldsLinkPortDs((uint16_t)iLoopIdx, &cmldsP);
      if (iRv != SES_OK) {
        return iRv;
      }

      out_psReport->m_arrsCmlds[iLoopIdx].m_ucCmldsEnabled =
          cmldsP.cmlds_link_port_enabled;
      if (cmldsP.cmlds_link_port_enabled) {
        out_psReport->m_arrsCmlds[iLoopIdx].m_liMeanLinkDelayNs =
            cmldsP.mean_link_delay / 65535;
      } else {
        out_psReport->m_arrsCmlds[iLoopIdx].m_liMeanLinkDelayNs = 0;
      }
    }
    break;
  }

  default: {
    return DP_TSN_PARAM_ERROR;
  }
  }

  return DP_TSN_OK;
}

int32_t DP_TSN_GetSwitchTime(S_DP_TSN_SwitchTime_t *out_psTime) {
  return DP_TSN_GetSwitchTimeWithIndex(0U, out_psTime);
}

int32_t DP_TSN_GetSwitchTimeWithIndex(uint32_t in_uiInstanceIndex,
                                    S_DP_TSN_SwitchTime_t *out_psTime) {
  TSN_ptp_default_ds_t defaultDs = {0};
  int32_t iRv;

  if (out_psTime == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  memset(out_psTime, 0, sizeof(*out_psTime));
  iRv = SES_PtpGetDefaultDs(in_uiInstanceIndex, &defaultDs);
  if (iRv != SES_OK) {
    return iRv;
  }

  out_psTime->m_ullSeconds = defaultDs.current_time.seconds;
  out_psTime->m_uiNanoseconds = defaultDs.current_time.nanoseconds;
  out_psTime->m_iCurrentUtcOffset = defaultDs.current_utc_offset;
  out_psTime->m_ucCurrentUtcOffsetValid =
      (uint8_t)defaultDs.current_utc_offset_valid;
  out_psTime->m_ucPtpTimescale = (uint8_t)defaultDs.ptp_timescale;
  out_psTime->m_ucTimeTraceable = (uint8_t)defaultDs.time_traceable;
  out_psTime->m_ucFrequencyTraceable =
      (uint8_t)defaultDs.frequency_traceable;

  return DP_TSN_OK;
}

/* Enable the SES PTP time-synchronization diagnostic pulse. */
int32_t DP_TSN_PTP_DiagnosticPulse_Enable(void) {
  return SES_TimeEnableDiagPulse();
}

/* Disable the SES PTP time-synchronization diagnostic pulse. */
int32_t DP_TSN_PTP_DiagnosticPulse_Disable(void) {
  return SES_TimeDisableDiagPulse();
}

int32_t DP_TSN_PPS_InputCapture_Init(int32_t in_iGpioTimerPin) {
  SES_gpioTimerSignal_t signalTimer3 = (SES_gpioTimerSignal_t)in_iGpioTimerPin;
  SES_gpioTimerConfig_t config_p;
  int32_t iRv = 0;

  memset(&config_p, 0, sizeof(config_p));
  iRv = SES_GetGpioTimerConfig(signalTimer3, &config_p, sizeof(config_p));
  if (iRv != SES_OK) {
    return iRv;
  }

  config_p.gpioConfig.state = SES_gpioTimerEnabled;
  config_p.gpioConfig.direction = 1;           /* 1 = Input */
  config_p.timerMode = SES_timerModeCaptureIn; /* Capture In mode */
  config_p.captureEdge = 1;                    /* 1 = Rising edge */

  iRv = SES_SetGpioTimerConfig(signalTimer3, &config_p);
  return iRv;
}

int32_t DP_TSN_PPS_Timer_Event_Register(void *in_pvCallbackFptr) {
  SES_subscription_t sSubscribeCallback = {0};

  if (in_pvCallbackFptr == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  sSubscribeCallback.eventId = SES_inputCaptureEvent;
  sSubscribeCallback.subscriptions_p = (in_pvCallbackFptr);

  return SES_SubscribeEvent(sSubscribeCallback.eventId, sSubscribeCallback.subscriptions_p);
}

int32_t DP_TSN_SetGpioDirection(DP_TSN_gpioTimerSignal_t pin, const DP_TSN_gpioConfig_t* dp_config) {
    int iRv = 0;
    if (dp_config == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    SES_gpioConfig_t ses_config;
    memset(&ses_config, 0, sizeof(SES_gpioConfig_t));

    ses_config.state = (SES_gpioTimerstate_t)dp_config->m_iState;
    ses_config.direction = dp_config->m_ucDirection;
    // pad array is already zeroed out by memset

    // Map the pin and call the underlying SES function
    // Assuming DP_gpio0 maps directly to SES_gpio0 (e.g., both are 0)
    iRv = SES_SetGpioDirection(pin, &ses_config);
    return iRv;
         
}

int32_t DP_TSN_SetGpioOut(DP_TSN_gpioTimerSignal_t pin, DP_TSN_GpioOutState_t state) {
    // Map the DP state to the SES state
    int iRv = 0;
    int ses_state = (state == DP_setOutput) ? SES_setOutput : SES_clearOutput;
    
    // Call the underlying SES function
    iRv =  SES_SetGpioOut(pin, ses_state);
    return iRv;
}

static SES_mac_t DP_TSN_VlanPortMac(DP_TSN_mac_t port) {
  /* Keep the VLAN configuration API's legacy mapping of 0 to port 0. */
  return (port == DP_TSN_macPrimary) ? SES_macPort0 : (SES_mac_t)port;
}

/* Each of the six ports occupies two bits in the VLAN learning/forwarding map. */
int32_t DP_TSN_SetVlanMode(uint16_t in_usVid, uint16_t in_usMap) {
  if (in_usVid < 1 || in_usVid > 4094 || in_usMap > 0x0FFF) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_SetVlanMode(in_usVid, in_usMap);
}

int32_t DP_TSN_ResetVlanPort(DP_TSN_mac_t in_targetPort) {
  return SES_ResetVlanPort(DP_TSN_VlanPortMac(in_targetPort));
}

int32_t DP_TSN_GetVlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId,
                            S_DP_TSN_Vlan_Status_t *out_psVlanStatus) {
  if (out_psVlanStatus == NULL ||
      in_targetPort < DP_TSN_macPort0 || in_targetPort > DP_TSN_macPort5) {
    return DP_TSN_PARAM_ERROR;
  }

  SES_mac_t port = (SES_mac_t)in_targetPort;
  SES_vlanMode_t mode = SES_vlanNoLearn_NoForward;
  SES_vlanPortType_t type = SES_vlanNotMember;
  out_psVlanStatus->mode_rv = SES_GetVlanPortMode(port, in_targetVlanId, &mode);
  out_psVlanStatus->type_rv = SES_GetVlanPortType(port, &type);
  out_psVlanStatus->mode = (int32_t)mode;
  out_psVlanStatus->type = (int32_t)type;
  return out_psVlanStatus->mode_rv != DP_TSN_OK
      ? out_psVlanStatus->mode_rv : out_psVlanStatus->type_rv;
}

int32_t DP_TSN_SetVlanPortMode(DP_TSN_mac_t in_targetPort, uint16_t in_usVid,
                              DP_TSN_VlanMode_t in_eMode) {
  return SES_SetVlanPortMode(DP_TSN_VlanPortMac(in_targetPort),
                            in_usVid, (SES_vlanMode_t)in_eMode);
}

int32_t DP_TSN_SetVlanPortModeAll(DP_TSN_mac_t in_targetPort, DP_TSN_VlanMode_t in_eMode) {
  return SES_SetVlanPortModeAll(DP_TSN_VlanPortMac(in_targetPort), (SES_vlanMode_t)in_eMode);
}

int32_t DP_TSN_SetVlanPortType(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart,
                              uint16_t in_usVidEnd, uint8_t in_ucPcp,
                              DP_TSN_VlanPortType_t in_eType) {
  return SES_SetVlanPortType(DP_TSN_VlanPortMac(in_targetPort),
                            in_usVidStart, in_usVidEnd, in_ucPcp, (SES_vlanPortType_t)in_eType);
}

int32_t DP_TSN_ConfigureAccessPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVid,
                                 uint8_t in_ucPcp) {
  return DP_TSN_SetVlanPortType(in_targetPort, in_usVid, in_usVid, in_ucPcp, DP_TSN_VLAN_ACCESS);
}

int32_t DP_TSN_ConfigureTrunkPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart,
                                uint16_t in_usVidEnd, uint8_t in_ucPcp) {
  return DP_TSN_SetVlanPortType(in_targetPort, in_usVidStart, in_usVidEnd, in_ucPcp, DP_TSN_VLAN_TRUNK);
}

int32_t DP_TSN_GetVlanForwardingList(DP_TSN_mac_t in_targetPort, uint16_t out_ausVidList[],
                                   uint16_t *out_pusVidCount) {
  if (out_ausVidList == NULL || out_pusVidCount == NULL) {
    return DP_TSN_PARAM_ERROR;
  }

  return SES_GetVlanForwardingList(DP_TSN_VlanPortMac(in_targetPort),
                                  out_ausVidList, out_pusVidCount);
}

/*
 * Copyright (c) 2024 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

struct DP_TSN_FrerStreamHandle {
    uint32_t nodeType;
    TSN_ieee802Dot1cbFrer_t frer;
    TSN_ieee802Dot1cbStream_t stream;
};

static int32_t DP_TSN_ConfigureFrerNode(const S_DP_TSN_FrerConfig *config,
                                      DP_TSN_FrerStreamHandle_t *handle,
                                      int32_t *tableIndex)
{
    if (config->m_uiNodeType > DP_TSN_FRER_NODE_RELAY ||
        config->m_uiStreamIdType < TSN_nullStream || config->m_uiStreamIdType > TSN_maskAndMatch) {
        return SES_PARAM_ERROR;
    }

    int32_t rv = SES_OK;
    TSN_ieee802Dot1cbFrer_t frerParams;
    TSN_ieee802Dot1cbStream_t streamParams;
    TSN_ieee802Dot1cbMaskAndMatch_t maskMatchParams;

    memset(&frerParams, 0, sizeof(TSN_ieee802Dot1cbFrer_t));
    memset(&streamParams, 0, sizeof(TSN_ieee802Dot1cbStream_t));
    memset(&maskMatchParams, 0, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t));

    // 1. Configure VLAN Forwarding Mode (Learn & Forward on all ports)
    if (config->m_usVlan > 0) {
        rv = SES_SetVlanMode(config->m_usVlan, 0x0FFF);
        if (rv != SES_OK) {
            return rv;
        }
    }
    if (config->m_uiStreamIdType == TSN_dmacVlan && config->m_usVlanUp > 0) {
        rv = SES_SetVlanMode(config->m_usVlanUp, 0x0FFF);
        if (rv != SES_OK) {
            return rv;
        }
    }

    // 2. Map Stream Identification Types with Little-Endian wire encoding for PPC
    TSN_vlanTagIdentificationType_t tagType = (config->m_uiTagged > 0)
        ? (TSN_vlanTagIdentificationType_t)config->m_uiTagged
        : TSN_tagged;

    streamParams.TSN_streamIdentity.identificationType = (TSN_streamIdFunction_t)htole32(config->m_uiStreamIdType);

    switch (config->m_uiStreamIdType) {

        case TSN_nullStream:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_nullStream);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.destinationMac, config->m_arrucDestMac, DP_TSN_MAC_LEN);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.vlan = htole16(config->m_usVlan);
            break;

        case TSN_smacVlan:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_smacVlan);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.sourceMac, config->m_arrucSourceMac, DP_TSN_MAC_LEN);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.vlan = htole16(config->m_usVlan);
            break;

        case TSN_dmacVlan:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_dmacVlan);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.destinationMac, config->m_arrucActiveDestMacDown, DP_TSN_MAC_LEN);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.destinationMac, config->m_arrucActiveDestMacUp, DP_TSN_MAC_LEN);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.vlan = htole16(config->m_usVlan);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.vlan = htole16(config->m_usVlanUp);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.priority = 1;
            break;

        case TSN_ip:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_ip);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationMac, config->m_arrucDestMac, DP_TSN_MAC_LEN);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.vlan = htole16(config->m_usVlan);
            for (int i = 0; i < 4; i++) {
                streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipSource.TSN_ipv4Address[i] = config->m_arrucSourceIp[i];
                streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipDestination.TSN_ipv4Address[i] = config->m_arrucDestIp[i];
            }
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.dscp = 0x00;
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.nextProtocol =
                (TSN_nextProtocol_t)htole32(config->m_uiNextProtocol);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.sourcePort = htole16(config->m_usSourcePort);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationPort = htole16(config->m_usDestPort);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipv4 = true;
            break;

        case TSN_maskAndMatch:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_maskAndMatch);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMask, config->m_arrucSourceMacMask, DP_TSN_MAC_LEN);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMask, config->m_arrucDestMacMask, DP_TSN_MAC_LEN);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMatch, config->m_arrucSourceMac, DP_TSN_MAC_LEN);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMatch, config->m_arrucDestMac, DP_TSN_MAC_LEN);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.msduMaskLength = htole16(config->m_usMsduMaskLength);

            for (int i = 0; i < 4; i++) {
                maskMatchParams.msduMask[i] = config->m_arrucMsduMask[i];
                maskMatchParams.msduMatch[i] = config->m_arrucMsduMatch[i];
            }
            break;

        default:
            return SES_PARAM_ERROR;
    }

    // 3. Hardware Egress Mapping (Common to all roles)
    streamParams.portMap = (uint8_t)config->m_uiEgressPortMap;
    streamParams.TSN_HardwareTableIndices.dynTblIdx[0] = -1;
    streamParams.TSN_HardwareTableIndices.dynTblIdx[1] = -1;
    streamParams.TSN_HardwareTableIndices.exTblruleId = -1;
    streamParams.useStreamtable = false;
    streamParams.usedCnt = 0;

    // Reset Table Indices for FRER parameters
    frerParams.TSN_HardwareTableIndices.individualRecoveryTblIdx = 0xFF;
    frerParams.TSN_HardwareTableIndices.sequenceGenerationTblIdx = 0xFF;
    frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = 0xFF;
    frerParams.TSN_HardwareTableIndices.txTransformTblIdx = 0xFF;

    // 4. Apply Talker, Listener, or Relay Logic
    if (config->m_uiNodeType == DP_TSN_FRER_NODE_TALKER)
    {
        frerParams.TSN_sequenceGeneration.reset = false;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = config->m_ucIngressSplitPort; // Ingress port

        rv = SES_FrerConfigureTalkerProxyForStream(&frerParams, &streamParams, &maskMatchParams);
    }
    else if (config->m_uiNodeType == DP_TSN_FRER_NODE_LISTENER)
    {
        uint16_t histLen = config->m_usHistoryLength > 0 ? config->m_usHistoryLength : 5;
        uint32_t timeout = config->m_uiResetTimeout > 0 ? config->m_uiResetTimeout : 0xFFFF;

        frerParams.TSN_sequenceRecovery.algorithm = (TSN_seqRcvyAlgorithm_t)htole32(TSN_vector);
        frerParams.TSN_sequenceRecovery.historyLength = htole32(histLen);
        frerParams.TSN_sequenceRecovery.resetTimeout = htole32(timeout);
        frerParams.TSN_sequenceRecovery.takeNoSequence = config->m_ucTakeNoSequence != 0;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = 0xFF; // Disable stream splitting for listener

        rv = SES_FrerConfigureListenerProxyForStream(&frerParams, &streamParams, &maskMatchParams);
    }
    else if (config->m_uiNodeType == DP_TSN_FRER_NODE_RELAY)
    {
        uint16_t histLen = config->m_usHistoryLength > 0 ? config->m_usHistoryLength : 5;
        uint32_t timeout = config->m_uiResetTimeout > 0 ? config->m_uiResetTimeout : 0xFFFF;

        frerParams.TSN_sequenceRecovery.algorithm = (TSN_seqRcvyAlgorithm_t)htole32(TSN_vector);
        frerParams.TSN_sequenceRecovery.historyLength = htole32(histLen);
        frerParams.TSN_sequenceRecovery.resetTimeout = htole32(timeout);
        frerParams.TSN_sequenceRecovery.takeNoSequence = config->m_ucTakeNoSequence != 0;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = 0xFF; // Set to 0xFF for listener/relay operation
        frerParams.TagOperation = (TSN_relayOperation_t)htole32(TSN_relayRemoveTag);

        rv = SES_FrerConfigureRelaySystemForStream(&frerParams, &streamParams, &maskMatchParams);
    }

    if (rv == SES_OK) {
        handle->nodeType = config->m_uiNodeType;
        *tableIndex = config->m_uiNodeType == DP_TSN_FRER_NODE_TALKER
            ? frerParams.TSN_HardwareTableIndices.sequenceGenerationTblIdx
            : frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx;
        memcpy(&handle->frer, &frerParams, sizeof(handle->frer));
        memcpy(&handle->stream, &streamParams, sizeof(handle->stream));
    }
    return rv;
}

int32_t DP_TSN_FRER_Init(const S_DP_TSN_FrerConfig in_arrsConfig[],
                        int32_t out_arriFrerTableIdx[],
                        DP_TSN_FrerStreamHandle_t *in_out_apHandles[],
                        uint32_t in_uiNumOfNode) {
  if (in_arrsConfig == NULL || out_arriFrerTableIdx == NULL ||
      in_out_apHandles == NULL || in_uiNumOfNode == 0) {
    return DP_TSN_PARAM_ERROR;
  }

  for (uint32_t node = 0; node < in_uiNumOfNode; ++node) {
    if (in_out_apHandles[node] != NULL) {
      return DP_TSN_PARAM_ERROR;
    }
  }

  for (uint32_t node = 0; node < in_uiNumOfNode; ++node) {
    out_arriFrerTableIdx[node] = -1;
  }

  for (uint32_t node = 0; node < in_uiNumOfNode; ++node) {
    DP_TSN_FrerStreamHandle_t *handle = malloc(sizeof(*handle));
    if (handle == NULL) {
      return DP_TSN_MEMORY_ERROR;
    }

    int32_t rv = DP_TSN_ConfigureFrerNode(&in_arrsConfig[node], handle,
                                         &out_arriFrerTableIdx[node]);
    if (rv != SES_OK) {
      free(handle);
      return rv;
    }
    in_out_apHandles[node] = handle;
  }

  return SES_FlushDynamicTable();
}

static int32_t DP_TSN_RemoveFrerStream(const DP_TSN_FrerStreamHandle_t *handle)
{
    /* SES writes the response here. Keep the saved descriptors intact for retry. */
    TSN_ieee802Dot1cbFrer_t frer;
    TSN_ieee802Dot1cbStream_t stream;
    memcpy(&frer, &handle->frer, sizeof(frer));
    memcpy(&stream, &handle->stream, sizeof(stream));

    switch (handle->nodeType) {
        case DP_TSN_FRER_NODE_TALKER:
            return SES_FrerRemoveTalkerProxyForStream(&frer, &stream);
        case DP_TSN_FRER_NODE_LISTENER:
            return SES_FrerRemoveListenerProxyForStream(&frer, &stream);
        case DP_TSN_FRER_NODE_RELAY:
            return SES_FrerRemoveRelaySystemForStream(&frer, &stream);
        default:
            return DP_TSN_PARAM_ERROR;
    }
}

int32_t DP_TSN_FRER_DeInit(DP_TSN_FrerStreamHandle_t *in_out_apHandles[],
                          uint32_t in_uiNumOfNode)
{
    if (in_out_apHandles == NULL || in_uiNumOfNode == 0) {
        return DP_TSN_PARAM_ERROR;
    }

    int32_t firstError = DP_TSN_OK;
    for (uint32_t node = 0; node < in_uiNumOfNode; ++node) {
        DP_TSN_FrerStreamHandle_t *handle = in_out_apHandles[node];
        if (handle != NULL) {
            int32_t rv = DP_TSN_RemoveFrerStream(handle);
            if (rv == DP_TSN_OK) {
                free(handle);
                in_out_apHandles[node] = NULL;
            }
            firstError = DP_TSN_FirstError(firstError, rv);
        }
    }
    return firstError;
}

int32_t DP_TSN_FRER_Status(const uint32_t in_kuiListenerFrerTableIndex, S_DP_TSN_FRER_Status *out_pDpStruct)
{
    int32_t iRv = SES_OK;
    int32_t iNumPorts;
    int32_t iIndex;
    int32_t iFirstError = SES_OK;
    uint8_t arrucPortsToMonitor[] = {0, 1, 2, 3, 4, 5};

    iNumPorts = sizeof(arrucPortsToMonitor) / sizeof(arrucPortsToMonitor[0]);

    if ((in_kuiListenerFrerTableIndex > UINT8_MAX) || (out_pDpStruct == NULL)) 
    {
        return DP_TSN_PARAM_ERROR; 
    }

    memset(out_pDpStruct, 0, sizeof(S_DP_TSN_FRER_Status));
    out_pDpStruct->ucNumPortsPopulated = (uint8_t)iNumPorts;

    for (iIndex = 0; iIndex < iNumPorts; iIndex++) 
    {
        uint8_t srfIdx = (uint8_t)in_kuiListenerFrerTableIndex;
        TSN_frerPerPortPerStreamLessStatistics_t lessStats;
        TSN_frerPerPortPerStreamFullStatistics_t fullStats;
        memset(&lessStats, 0, sizeof(lessStats));
        memset(&fullStats, 0, sizeof(fullStats));

        SES_mac_t port = (SES_mac_t)(SES_macPort0 + arrucPortsToMonitor[iIndex]);

        iRv = SES_FrerGetSequenceRecoveryStatistics(port, 1, &srfIdx, &lessStats, false);

        out_pDpStruct->arrPortStats[iIndex].ucPort = arrucPortsToMonitor[iIndex];
        out_pDpStruct->arrPortStats[iIndex].uiStreams = in_kuiListenerFrerTableIndex;
        out_pDpStruct->arrPortStats[iIndex].iReadStatus = iRv;

        if (iRv == SES_PORT_OK || iRv == SES_OK) 
        {
            iRv = SES_FrerGetSequenceRecoveryStatistics(port, 1, &srfIdx,
                                                        &fullStats, true);
            if (iRv != SES_PORT_OK && iRv != SES_OK) {
                out_pDpStruct->arrPortStats[iIndex].iReadStatus = iRv;
                if (iFirstError == SES_OK) {
                    iFirstError = iRv;
                }
                continue;
            }

            out_pDpStruct->arrPortStats[iIndex].ullPassedPkts     = lessStats.rxPassedPkts;
            out_pDpStruct->arrPortStats[iIndex].ullDiscardedPkts  = lessStats.rxDiscardedPkts;
            out_pDpStruct->arrPortStats[iIndex].ullOutOfOrderPkts = fullStats.rxOutOfOrderPkts;
            out_pDpStruct->arrPortStats[iIndex].ullLostPkts       = fullStats.rxLostPkts;
            out_pDpStruct->arrPortStats[iIndex].ullTaglessPkts    = fullStats.rxTaglessPkts;
            out_pDpStruct->arrPortStats[iIndex].ullResets         = fullStats.rxResets;
            out_pDpStruct->arrPortStats[iIndex].ullEncoderErrPkts = fullStats.encodeErroredPkts;
        } 
        else 
        {
            if (iFirstError == SES_OK) {
                iFirstError = iRv;
            }
            out_pDpStruct->arrPortStats[iIndex].ullPassedPkts     = 0;
            out_pDpStruct->arrPortStats[iIndex].ullDiscardedPkts  = 0;
            out_pDpStruct->arrPortStats[iIndex].ullOutOfOrderPkts = 0;
            out_pDpStruct->arrPortStats[iIndex].ullLostPkts       = 0;
            out_pDpStruct->arrPortStats[iIndex].ullTaglessPkts    = 0;
            out_pDpStruct->arrPortStats[iIndex].ullResets         = 0;
            out_pDpStruct->arrPortStats[iIndex].ullEncoderErrPkts = 0;
        }
    }

    return iFirstError;
}


/* Helper to normalize 0-based port index (0..5) to SES_mac_t (SES_macPort0..SES_macPort5) */
static SES_mac_t DP_TSN_FrerPortMac(uint8_t port) {
    if (port < DP_TSN_MAX_PORTS) {
        return (SES_mac_t)(SES_macPort0 + port);
    }
    return (SES_mac_t)port;
}

int32_t DP_TSN_FRER_UnicastMulticast(const S_DP_TSN_FRER_UnicastMulticast_Rule *rules,
                                    uint8_t ruleCount)
{
    int32_t rv = SES_PORT_OK;
    uint8_t portMap;
    bool sendToAe;
    bool cutThrough;
    uint8_t lookupDone;
    uint8_t txFilter;
    bool txFilterValid;
    uint8_t rxFilter;
    bool rxFilterValid;

    if (rules == NULL || ruleCount == 0) {
        return DP_TSN_PARAM_ERROR;
    }

    for (uint8_t i = 0; i < ruleCount; i++) {
        SES_mac_t currentPort = DP_TSN_FrerPortMac(rules[i].ucSourcePort);
        uint8_t blockMask = rules[i].ucBlockedPortMask;

        rv = SES_GetUnicastMissReturn(currentPort, &portMap, &sendToAe, &cutThrough, &lookupDone,
                                      &txFilter, &txFilterValid, &rxFilter, &rxFilterValid);
        if (rv != SES_OK) {
            return rv;
        }
        rv = SES_SetUnicastMissReturn(currentPort, portMap & ~blockMask, sendToAe, cutThrough,
                                      lookupDone, txFilter, txFilterValid, rxFilter, rxFilterValid);
        if (rv != SES_OK) {
            return rv;
        }

        rv = SES_GetMulticastMissReturn(currentPort, &portMap, &sendToAe, &cutThrough, &lookupDone,
                                        &txFilter, &txFilterValid, &rxFilter, &rxFilterValid);
        if (rv != SES_OK) {
            return rv;
        }
        rv = SES_SetMulticastMissReturn(currentPort, portMap & ~blockMask, sendToAe, cutThrough,
                                        lookupDone, txFilter, txFilterValid, rxFilter, rxFilterValid);
        if (rv != SES_OK) {
            return rv;
        }
    }

    return DP_TSN_OK;
}

int32_t DP_TSN_Set_Preemption(S_DP_TSN_PreemptionConfig_t *in_psPreemptionConfig){
    if (in_psPreemptionConfig == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    int32_t firstError = DP_TSN_OK;
    for (uint8_t port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        const S_DP_TSN_PreemptionConfig_t *config = &in_psPreemptionConfig[port];
        SES_mac_t mac = (SES_mac_t)config->m_iPortMac;
        firstError = DP_TSN_FirstError(firstError, SES_PREEMPT_SetSupport(mac, config->m_ucSupport != 0));
        firstError = DP_TSN_FirstError(firstError, SES_PREEMPT_SetIgnorePeer(mac, config->m_ucIgnorePeer != 0));
        firstError = DP_TSN_FirstError(firstError, SES_PREEMPT_SetMinFragmentSize(mac, config->m_iMinFragmentSize));
        firstError = DP_TSN_FirstError(firstError, SES_PREEMPT_SetVerifyPeriod(mac, config->m_ucVerifyPeriod));
        firstError = DP_TSN_FirstError(firstError, SES_PREEMPT_SetVerifyDisable(mac, config->m_ucVerifyDisable != 0));
        firstError = DP_TSN_FirstError(firstError, SES_PREEMPT_SetExpressQueueMask(mac, config->m_ucExpressQueueMask));
    }

    return DP_TSN_FirstError(firstError, SES_PREEMPT_ProcessSettings());
}

int32_t DP_TSN_Disable_Preemption(DP_TSN_mac_t in_port) {
    if (in_port < DP_TSN_macPort0 || in_port > DP_TSN_macPort5) {
        return DP_TSN_PARAM_ERROR;
    }

    int32_t rv = SES_PREEMPT_SetSupport((SES_mac_t)in_port, false);
    return DP_TSN_FirstError(rv, SES_PREEMPT_ProcessSettings());
}


int32_t DP_TSN_Get_PreemptionStatus(DP_TSN_mac_t in_port, S_DP_TSN_PreemptionStatus_t *out_pPreemptionStatus) {
    int32_t iRv = 0;
    SES_preemptionStats_t status = {0};
    SES_mac_t sTargetPort;

    if (out_pPreemptionStatus == NULL){
        return DP_TSN_PARAM_ERROR;
    }

    switch (in_port) {
        case DP_TSN_macPort0: sTargetPort = SES_macPort0; break;
        case DP_TSN_macPort1: sTargetPort = SES_macPort1; break;
        case DP_TSN_macPort2: sTargetPort = SES_macPort2; break;
        case DP_TSN_macPort3: sTargetPort = SES_macPort3; break;
        case DP_TSN_macPort4: sTargetPort = SES_macPort4; break;
        case DP_TSN_macPort5: sTargetPort = SES_macPort5; break;
        default: return DP_TSN_PARAM_ERROR;
    }

    iRv = SES_PREEMPT_CollectStats(sTargetPort, &status);
    
    if (iRv == SES_OK)
    {
        out_pPreemptionStatus->m_uiSupported               = status.supported;
        out_pPreemptionStatus->m_eVerifyStatus             = status.verifyStatus;
        out_pPreemptionStatus->m_uiEnableTx                = status.enableTx;
        out_pPreemptionStatus->m_uiVerifyDisableTx         = status.verifyDisableTx;
        out_pPreemptionStatus->m_uiStatusTx                = status.statusTx;
        out_pPreemptionStatus->m_uiVerifyTimeMs            = status.verifyTimeMs;
        out_pPreemptionStatus->m_uiAddFragSize             = status.addFragSize;
        out_pPreemptionStatus->m_uiFrameAssemblyErrorCount = status.frameAssemblyErrorCount;
        out_pPreemptionStatus->m_uiFrameSmdErrorCount      = status.frameSmdErrorCount;
        out_pPreemptionStatus->m_uiFrameAssemblyOkCount    = status.frameAssemblyOkCount;
        out_pPreemptionStatus->m_uiFragCountRx             = status.fragCountRx;
        out_pPreemptionStatus->m_uiFragCountTx             = status.fragCountTx;
        out_pPreemptionStatus->m_uiHoldCount               = status.holdCount;
        
        return DP_TSN_OK;
    }

    return iRv;
}

int32_t DP_TSN_PSFP_AllocateStreamFilter(uint8_t in_ucPortMap,
                                        uint8_t *out_pucFilterIndex)
{
    int32_t iFilterIndex;

    if ((in_ucPortMap == 0U) || ((in_ucPortMap & 0xC0U) != 0U) ||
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

int32_t DP_TSN_PSFP_SetStreamFilter(
    const S_DP_TSN_PSFP_StreamFilterConfig_t *in_psConfig)
{
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t stFilter = {0};
    SES_mac_t sPort;
    int32_t iRv;

    if ((in_psConfig == NULL) || (in_psConfig->m_ucPort >= DP_TSN_MAX_PORTS) ||
        (in_psConfig->m_ucStreamFilterIndex >=
         TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES) ||
        (in_psConfig->m_uiPriority > 7U) || (in_psConfig->m_uiMaxSduSize == 0U))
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

int32_t DP_TSN_PSFP_DisableStreamFilter(uint8_t in_ucPort, uint8_t in_ucFilterIndex)
{
    if (in_ucPort >= DP_TSN_MAX_PORTS ||
        in_ucFilterIndex >= TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES) {
        return DP_TSN_PARAM_ERROR;
    }

    SES_mac_t port = (SES_mac_t)(SES_macPort0 + in_ucPort);
    return SES_PSFP_RemoveStreamFilter(port, in_ucFilterIndex);
}

int32_t DP_TSN_PSFP_GetStreamFilterStatus(
    uint8_t in_ucPort, uint8_t in_ucFilterIndex,
    S_DP_TSN_PSFP_StreamFilterStatus_t *out_psStatus)
{
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t stFilter = {0};
    SES_streamFilterStatus_t stStatus = {0};
    SES_mac_t sPort;
    int32_t iRv;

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

int32_t DP_TSN_AddStream(const S_DP_TSN_StreamConfig_t *in_psConfig,
                         uint16_t *out_pusStreamLookupIndex)
{
    SES_streamEntry_t stStream = {0};
    int32_t iRv;

    if ((in_psConfig == NULL) || (out_pusStreamLookupIndex == NULL) ||
        (in_psConfig->m_usVlanId > 4094U) ||
        (in_psConfig->m_ucEgressPortMap == 0U) ||
        ((in_psConfig->m_ucEgressPortMap & 0xC0U) != 0U) ||
        ((in_psConfig->m_iReceiveFilterIndex != SES_IGNORE_FIELD) &&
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
    stStream.indices.strmFilterIndex = in_psConfig->m_iReceiveFilterIndex;
    stStream.indices.sgaIrfIndex = SES_IGNORE_FIELD;
    stStream.indices.txXformIndex = SES_IGNORE_FIELD;

    iRv = SES_AddStream(&stStream, in_psConfig->m_ucEgressPortMap,
                        SES_streamDynTblNoSequenceOp,
                        out_pusStreamLookupIndex);
    return iRv;
}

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
    int32_t iRv;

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

int32_t DP_TSN_Set_ScheduledTrafficGateParams(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Params_t *in_psGateParams) {
    int32_t iRv;

    if ((in_psGateParams == NULL) || (in_ucPort >= DP_TSN_MAX_PORTS)) {
        return DP_TSN_PARAM_ERROR;
    }

    TSN_ieee802_dot1q_sched_gate_parameters_t gateParam;
    memset(&gateParam, 0, sizeof(TSN_ieee802_dot1q_sched_gate_parameters_t));

    gateParam.gate_enabled = (in_psGateParams->m_ucGateEnabled != 0);
    gateParam.config_change = (in_psGateParams->m_ucConfigChange != 0);
    gateParam.guard_band_gate_event = (in_psGateParams->m_ucGuardBandGateEvent != 0);
    gateParam.guard_band_hold_event = (in_psGateParams->m_ucGuardBandHoldEvent != 0);
    gateParam.admin_gate_states = in_psGateParams->m_ucAdminGateStates;

    for (int i = 0; i < TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES; i++) {
        switch (in_psGateParams->m_arrControlList[i].m_eOperationName) {
            case DP_TSN_SCHED_SET_AND_RELEASE_MAC:
                gateParam.admin_control_list[i].operation_name = TSN_ieee802_dot1q_sched_set_and_release_mac;
                break;
            case DP_TSN_SCHED_SET_AND_HOLD_MAC:
                gateParam.admin_control_list[i].operation_name = TSN_ieee802_dot1q_sched_set_and_hold_mac;
                break;
            case DP_TSN_SCHED_SET_GATE_STATES:
            default:
                gateParam.admin_control_list[i].operation_name = TSN_ieee802_dot1q_sched_set_gate_states;
                break;
        }
        gateParam.admin_control_list[i].time_interval_value = in_psGateParams->m_arrControlList[i].m_uiTimeIntervalValue;
        gateParam.admin_control_list[i].gate_state_value = in_psGateParams->m_arrControlList[i].m_ucGateStateValue;
    }

    gateParam.admin_cycle_time.numerator = in_psGateParams->m_uiAdminCycleTimeNumerator;
    gateParam.admin_cycle_time.denominator = in_psGateParams->m_uiAdminCycleTimeDenominator;
    gateParam.admin_cycle_time_extension = in_psGateParams->m_uiAdminCycleTimeExtension;
    gateParam.admin_base_time.seconds = in_psGateParams->m_ullAdminBaseTimeSeconds;
    gateParam.admin_base_time.nanoseconds = in_psGateParams->m_uiAdminBaseTimeNanoseconds;

    iRv = SES_QbvSetGateParameters(
        (TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &gateParam);
    return iRv;
}

int32_t DP_TSN_Disable_ScheduledTraffic(uint8_t in_ucPort)
{
    if (in_ucPort >= DP_TSN_MAX_PORTS) {
        return DP_TSN_PARAM_ERROR;
    }

    TSN_ieee802_dot1q_types_port_number_t port = in_ucPort;
    TSN_ieee802_dot1q_sched_gate_parameters_t gate = {0};
    int32_t rv = SES_QbvGetGateParameters(port, &gate);
    if (rv != SES_OK) {
        return rv;
    }

    gate.gate_enabled = false;
    gate.config_change = false;
    gate.admin_gate_states = UINT8_MAX;
    return SES_QbvSetGateParameters(port, &gate);
}

int32_t DP_TSN_Get_ScheduledTrafficGateOperational(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Operational_t *out_psOperational) {
    TSN_ieee802_dot1q_sched_gate_oper_parameters_t operational;
    int32_t iRv;

    if ((out_psOperational == NULL) || (in_ucPort >= DP_TSN_MAX_PORTS)) {
        return DP_TSN_PARAM_ERROR;
    }
    memset(&operational, 0, sizeof(operational));
    memset(out_psOperational, 0, sizeof(*out_psOperational));
    iRv = SES_QbvGetGateOperational(
        (TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &operational);
    if (iRv != SES_OK) {
        return iRv;
    }
    out_psOperational->m_ucConfigPending = operational.config_pending;
    out_psOperational->m_ucOperGateStates = operational.oper_gate_states;
    out_psOperational->m_uiOperCycleTimeNumerator = operational.oper_cycle_time.numerator;
    out_psOperational->m_uiOperCycleTimeDenominator = operational.oper_cycle_time.denominator;
    out_psOperational->m_ullOperBaseTimeSeconds = operational.oper_base_time.seconds;
    out_psOperational->m_uiOperBaseTimeNanoseconds = operational.oper_base_time.nanoseconds;
    out_psOperational->m_ullCurrentTimeSeconds = operational.current_time.seconds;
    out_psOperational->m_uiCurrentTimeNanoseconds = operational.current_time.nanoseconds;
    for (int i = 0; i < DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES; ++i) {
        out_psOperational->m_arrControlList[i].m_ucGateStateValue = operational.oper_control_list[i].gate_state_value;
        out_psOperational->m_arrControlList[i].m_uiTimeIntervalValue = operational.oper_control_list[i].time_interval_value;
        out_psOperational->m_arrControlList[i].m_uiOperationName = (uint32_t)operational.oper_control_list[i].operation_name;
    }
    return DP_TSN_OK;
}

int32_t DP_TSN_GetGateTime(uint8_t in_ucPort, uint64_t *out_pullSeconds,
                          uint32_t *out_puiNanoseconds) {
    if (out_pullSeconds == NULL || out_puiNanoseconds == NULL) {
        return DP_TSN_PARAM_ERROR;
    }

    S_DP_TSN_Sched_Gate_Operational_t operational;
    int32_t iRv = DP_TSN_Get_ScheduledTrafficGateOperational(in_ucPort, &operational);
    if (iRv != DP_TSN_OK) {
        return iRv;
    }

    *out_pullSeconds = operational.m_ullCurrentTimeSeconds;
    *out_puiNanoseconds = operational.m_uiCurrentTimeNanoseconds;
    return DP_TSN_OK;
}

int32_t DP_TSN_Get_ScheduledTrafficGateStats(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Stats_t *out_psStats) {
    SES_qbvStats_t stats;
    int32_t iRv;

    if ((out_psStats == NULL) || (in_ucPort >= DP_TSN_MAX_PORTS)) {
        return DP_TSN_PARAM_ERROR;
    }
    memset(&stats, 0, sizeof(stats));
    memset(out_psStats, 0, sizeof(*out_psStats));
    iRv = SES_QbvGetStats(
        (TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &stats);
    if (iRv != SES_OK) {
        return iRv;
    }
    out_psStats->m_uiConfigChangeError = stats.configChangeError;
    for (int i = 0; i < 8; ++i) {
        out_psStats->m_arrTransmissionOverrun[i] = stats.transmissionOverrun[i];
    }
    return DP_TSN_OK;
}

/* -------------------------------------------------------------------------- */
/* Static state for streaming the .bin file                                    */
/* -------------------------------------------------------------------------- */
static FILE     *s_fwBinFile   = NULL;
static uint32_t  s_fwFileSize  = 0;
static uint32_t  s_fwBytesSent = 0;
static uint32_t  s_blBytesSent = 0;
static uint8_t  *s_blLocation  = NULL;
static bool s_fwReadFailed;

/* -------------------------------------------------------------------------- */
/* Block provider: feeds Bootloader from memory, Firmware from .bin file      */
/* -------------------------------------------------------------------------- */
static int32_t DP_TSN_ReadFirmwareBlock(uint8_t *imgBlk_p,
                                            uint32_t *blkSize_p,
                                            SES_imageType_t imageType)
{
    if (imgBlk_p == NULL || blkSize_p == NULL) {
        return SES_PARAM_ERROR;
    }

    if (imageType == SES_imageTypeBootloader) {
        /* Supply bootloader blocks from the embedded SES_bootloader_g array */
        uint32_t totalBlSize = SES_bootloaderLength_g;
        uint32_t remaining   = totalBlSize - s_blBytesSent;
        uint32_t chunk       = (remaining > SES_UPDATE_BLOCK_SIZE) ? SES_UPDATE_BLOCK_SIZE : remaining;

        if (s_blBytesSent == 0) {
            s_blLocation = SES_bootloader_g;
        }

        memcpy(imgBlk_p, s_blLocation, chunk);
        s_blLocation  += chunk;
        s_blBytesSent += chunk;
        *blkSize_p     = chunk;

        if (s_blBytesSent >= totalBlSize) {
            s_blBytesSent = 0;
            s_blLocation  = NULL;
        }
        return SES_OK;
    }
    else if (imageType == SES_imageTypeFirmware) {
        /* Supply firmware blocks directly from the open .bin file */
        if (s_fwBinFile == NULL) {
            s_fwReadFailed = true;
            return SES_PARAM_ERROR;
        }

        uint32_t remaining = s_fwFileSize - s_fwBytesSent;
        uint32_t chunk     = (remaining > SES_UPDATE_BLOCK_SIZE) ? SES_UPDATE_BLOCK_SIZE : remaining;

        size_t bytesRead = fread(imgBlk_p, 1, chunk, s_fwBinFile);
        if (bytesRead != chunk) {
            s_fwReadFailed = true;
            return SES_PARAM_ERROR;
        }

        s_fwBytesSent += chunk;
        *blkSize_p     = chunk;

        if (s_fwBytesSent >= s_fwFileSize) {
            /* Transfer complete - close file */
            fclose(s_fwBinFile);
            s_fwBinFile   = NULL;
            s_fwBytesSent = 0;
        }
        return SES_OK;
    }

    return SES_PARAM_ERROR;
}

int32_t DP_TSN_UploadFirmwareFromBin(int8_t sesId, const char *binFileName,
                                    DP_TSN_FirmwareStatusCallback_t statusCallback)
{
    if (binFileName == NULL || binFileName[0] == '\0') {
        return DP_TSN_PARAM_ERROR;
    }

    const char *ext = strrchr(binFileName, '.');
    if (ext == NULL || strcasecmp(ext, ".bin") != 0) {
        return DP_TSN_INVALID_FILE_TYPE;
    }

    FILE *binFile = fopen(binFileName, "rb");
    if (binFile == NULL) {
        return (errno == ENOENT || errno == ENOTDIR)
            ? DP_TSN_FILE_NOT_FOUND : DP_TSN_FILE_OPEN_ERROR;
    }

    if (fseek(binFile, 0, SEEK_END) != 0) {
        fclose(binFile);
        return DP_TSN_FILE_READ_ERROR;
    }

    long fileSize = ftell(binFile);
    if (fileSize < 0 || fseek(binFile, 0, SEEK_SET) != 0) {
        fclose(binFile);
        return DP_TSN_FILE_READ_ERROR;
    }
    if (fileSize == 0 || fileSize > SES_FW_IMAGE_MAX_LENGTH) {
        fclose(binFile);
        return DP_TSN_INVALID_FIRMWARE_SIZE;
    }

    s_fwBinFile   = binFile;
    s_fwFileSize  = (uint32_t)fileSize;
    s_fwBytesSent = 0;
    s_blBytesSent = 0;
    s_blLocation  = NULL;
    s_fwReadFailed = false;

    int32_t rv = SES_ImageLoader(sesId, statusCallback, NULL, NULL, DP_TSN_ReadFirmwareBlock);
    if (rv == DP_TSN_OK && s_fwReadFailed) {
        rv = DP_TSN_FILE_READ_ERROR;
    }

    if (s_fwBinFile != NULL) {
        fclose(s_fwBinFile);
        s_fwBinFile = NULL;
    }

    if (rv == DP_TSN_OK) {
        /* Wait for the switch to reboot after flashing. */
        usleep(600000);
    }

    return rv;
}

int32_t DP_TSN_ImageLoaderSingleblock_Array(DP_TSN_FirmwareStatusCallback_t statusCallback)
{
    if (SES_bootloaderLength_g == 0 || SES_bootloaderLength_g > SES_SRAM_IMAGE_MAX_LENGTH ||
        SES_firmwareLength_g == 0 || SES_firmwareLength_g > SES_FW_IMAGE_MAX_LENGTH) {
        if (statusCallback != NULL) {
            statusCallback(DP_TSN_IMAGE_SIZE_INVALID);
        }
        return DP_TSN_INVALID_FIRMWARE_SIZE;
    }

    return SES_ImageLoader(0, statusCallback, NULL, NULL, GetImageBlockFromCharacterArray);
}
