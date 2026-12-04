#include "DP_TSN_lib.h"
#include "TSN.h"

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
    return (DP_FAILED);
  }

  iRv = 0;
  memset(arrUcHostMac, 0, sizeof(arrUcHostMac));
  memset(&stSetup, 0, sizeof(TSN_Init));

  memcpy(stSetup.primaryMac, in_out_pstConfig->arrUcPrimaryMac, DP_TSN_MAC_LEN);
  stSetup.portCount = in_out_pstConfig->ucPortCount;
  memcpy(stSetup.initializePorts_p, in_out_pstConfig->arrStInitializePorts,
         sizeof(DP_TSN_PortInit_t) * in_out_pstConfig->ucPortCount);

  // 1. Initialize SES Library
  iRv = SES_Init();
  if (iRv != SES_OK) {
    return (DP_FAILED);
  }

  // 2. Configure Hardware Interface based on Type
  if (in_out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_SPI) {
    memcpy(&stSetup.spiInitParams, &in_out_pstConfig->stSpiInitParams,
           sizeof(DP_TSN_PortSpidevInitParams_t));

    stSetup.driverFunctions.init_p = SES_PORT_SPI_Init;
    stSetup.driverFunctions.release_p = SES_PORT_SPI_Release;
    stSetup.driverFunctions.sendMessage_p = SES_PORT_SPI_SendMessage;

    iRv = SES_AddHwInterface(&stSetup.spiInitParams, &stSetup.driverFunctions,
                             &stSetup.interfaceId);
    if (iRv != SES_OK) {
      return (DP_FAILED);
    }
  }
#if 0
    else if (in_out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_ETH)
    {
        if (in_out_pstConfig->stEthInitParams.szHostMac[0] == '\0')
        {
            return (DP_FAILED);
        }

        iRv = EX_StringToMacAddress(in_out_pstConfig->stEthInitParams.szHostMac, arrUcHostMac, ":");
        if (iRv != SES_OK) 
        {
            return (DP_FAILED);
        }
        
        stSetup.driverFunctions.init_p = SES_PORT_ETH_Init;
        stSetup.driverFunctions.release_p = SES_PORT_ETH_Release;
        stSetup.driverFunctions.sendMessage_p = SES_PORT_ETH_SendMessage;
        stSetup.driverFunctions.updateFilter_p = SES_PORT_ETH_UpdateFilter;

        iRv = SES_AddHwInterface(arrUcHostMac, &stSetup.driverFunctions, &stSetup.interfaceId);
        if (iRv != SES_OK) 
        {
            return (DP_FAILED);
        }
    }
#endif
  else {
    return (DP_FAILED);
  }

  // 3. Add Device using the primary MAC and generated interfaceId
  iRv = SES_AddDevice((uint32_t)(stSetup.interfaceId), stSetup.primaryMac,
                      &stSetup.deviceId);
  if (iRv != SES_OK) {
    SES_RemoveHwInterface(stSetup.interfaceId);
    return (DP_FAILED);
  }

  iRv = SES_InitializePorts(stSetup.portCount, stSetup.initializePorts_p);
  if (iRv != SES_OK) {
    SES_RemoveDevice(stSetup.deviceId);
    SES_RemoveHwInterface(stSetup.interfaceId);
    return (DP_FAILED);
  }

  for (int i = 0; i < stSetup.portCount; ++i) {
    if (stSetup.initializePorts_p[i].phyType == SES_phyADIN1300) {
      SES_SetGpioDriveStrength(SES_portDriveStrength, (SES_gpioSignal_t)i,
                               SES_driveStrengthHigh);
    }
  }

  in_out_pstConfig->iDeviceId = stSetup.deviceId;
  in_out_pstConfig->iInterfaceId = stSetup.interfaceId;

  return (DP_SUCCESS);
}

int32_t DP_TSN_DeInit(S_DP_TSN_Init_t *in_pConfig) {
  int32_t iRv;

  if (in_pConfig == NULL)
    return (DP_FAILED);

  iRv = SES_OK;

  if (in_pConfig->iDeviceId != DP_FAILED) {
    iRv = SES_RemoveDevice((uint32_t)in_pConfig->iDeviceId);
    if (iRv != SES_OK)
      return (DP_FAILED);

    if (in_pConfig->iInterfaceId != DP_FAILED) {
      iRv = SES_RemoveHwInterface((uint32_t)in_pConfig->iInterfaceId);

      if (iRv != SES_OK) {
        return (DP_FAILED);
      }

      in_pConfig->iInterfaceId = DP_FAILED;
    }

    in_pConfig->iDeviceId = DP_FAILED;
  }

  return (DP_SUCCESS);
}

int32_t DP_TSN_Reset() {
  int32_t rv = SES_OK;
  rv = SES_SystemReset();

  if (rv != SES_OK) {
    return DP_FAILED;
  }
  return DP_SUCCESS;
}

int32_t DP_TSN_GetFirmwareVersion(S_DP_TSN_AppInfo_t *out_sAppInfo) {
  int rv = 0;
  SES_appInfo_t appInfo;

  if (sizeof(S_DP_TSN_AppInfo_t) != sizeof(SES_appInfo_t)) {
    return DP_FAILED;
  }

  rv = SES_GetFirmwareInfo(&appInfo, sizeof(appInfo));
  if (rv != SES_OK) {
    return DP_FAILED;
  }
  memcpy(out_sAppInfo, &appInfo, sizeof(S_DP_TSN_AppInfo_t));
  return DP_SUCCESS;
}

int32_t DP_TSN_GetLinkState(uint8_t in_ucPort) {
  SES_mac_t mac = (SES_mac_t)(SES_macPort0 + in_ucPort);
  int32_t iLinkState = SES_GetLinkState(mac);
  return iLinkState;
}

int DP_TSN_GetPortStatus(uint8_t in_uiPort,
                         S_DP_TSN_PortStatistic_t *out_sPortStats) {
  int rv = SES_OK;
  SES_statistic_t portStats;
  SES_mac_t sTargetPort;

  if (sizeof(S_DP_TSN_PortStatistic_t) != sizeof(SES_statistic_t)) {
    return DP_FAILED;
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
    return DP_FAILED;
  }

  rv = SES_GetStatistics(sTargetPort, &portStats, sizeof(SES_statistic_t));

  if (rv != SES_OK) {
    return DP_FAILED;
  }

  memcpy(out_sPortStats, &portStats, sizeof(S_DP_TSN_PortStatistic_t));
  return DP_SUCCESS;
}

int32_t DP_TSN_PTP_Init(S_DP_TSN_PtpConfig *in_pConfig) {
  PtpConfig_t config;
  memset(&config, 0, sizeof(config));
  memcpy(&config, in_pConfig, sizeof(PtpConfig_t));

  int32_t rv = sesConfigurePtpClock(&config);

  if (rv != SES_OK) {
    return DP_FAILED;
  }
  return DP_SUCCESS;
}

int32_t DP_TSN_PTP_Status(int in_iInput,
                          S_DP_TSN_PtpStatusReport *out_psReport) {
  TSN_ptp_default_ds_t defaultDs;
  TSN_ptp_port_ds_t portDs;
  TSN_ptp_cmlds_link_port_ds_t cmldsP;
  TSN_ptp_parent_ds_t dsP;
  int iLoopIdx = 0;
  int iMacIdx = 0;

  if (out_psReport == NULL) {
    return -1;
  }

  switch (in_iInput) {
  case 1: {
    SES_PtpGetDefaultDs(0, &defaultDs);
    out_psReport->m_iNumPorts = defaultDs.number_ports;

    if (out_psReport->m_iNumPorts > 6) {
      out_psReport->m_iNumPorts = 6;
    }

    for (iLoopIdx = 0; iLoopIdx < out_psReport->m_iNumPorts; iLoopIdx++) {
      SES_PtpGetPortDs(0, iLoopIdx, &portDs);
      SES_PtpGetParentDs((uint32_t)0, &dsP);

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
    break;
  }

  case 2: {
    for (iLoopIdx = 0; iLoopIdx < 3; iLoopIdx++) {
      SES_PtpGetCmldsLinkPortDs(iLoopIdx, &cmldsP);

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
    return -2;
  }
  }

  return 0; // Success
}

int32_t DP_TSN_PPS_InputCapture_Init(int32_t in_iGpioTimerPin) {
  SES_gpioTimerSignal_t signalTimer3 = (SES_gpioTimerSignal_t)in_iGpioTimerPin;
  SES_gpioTimerConfig_t config_p;
  int32_t iRv = 0;

  memset(&config_p, 0, sizeof(config_p));
  SES_GetGpioTimerConfig(signalTimer3, &config_p, sizeof(config_p));

  config_p.gpioConfig.state = SES_gpioTimerEnabled;
  config_p.gpioConfig.direction = 1;           /* 1 = Input */
  config_p.timerMode = SES_timerModeCaptureIn; /* Capture In mode */
  config_p.captureEdge = 1;                    /* 1 = Rising edge */

  iRv = SES_SetGpioTimerConfig(signalTimer3, &config_p);
  if (iRv != SES_OK) {
    return DP_FAILED;
  }

  return DP_SUCCESS;
}

int32_t DP_TSN_PPS_Timer_Event_Register(void *in_pvCallbackFptr) {
  SES_subscription_t sSubscribeCallback = {0};

  sSubscribeCallback.eventId = SES_inputCaptureEvent;
  sSubscribeCallback.subscriptions_p = (in_pvCallbackFptr);

  if (0 <= SES_SubscribeEvent(sSubscribeCallback.eventId,
                              sSubscribeCallback.subscriptions_p)) {
    return DP_SUCCESS;
  } else {
    return DP_FAILED;
  }
}

int32_t DP_SetGpioDirection(DP_TSN_gpioTimerSignal_t pin, const DP_TSN_gpioConfig_t* dp_config) {
    int iRv = 0;
    if (dp_config == NULL) {
        return -1;
    }

    SES_gpioConfig_t ses_config;
    memset(&ses_config, 0, sizeof(SES_gpioConfig_t));

    ses_config.state = (SES_gpioTimerstate_t)dp_config->m_iState;
    ses_config.direction = dp_config->m_ucDirection;
    // pad array is already zeroed out by memset

    // Map the pin and call the underlying SES function
    // Assuming DP_gpio0 maps directly to SES_gpio0 (e.g., both are 0)
    iRv = SES_SetGpioDirection(pin, &ses_config);
    if (iRv != SES_OK)
        return DP_FAILED;
    
    return DP_SUCCESS;
         
}

int32_t DP_SetGpioOut(DP_TSN_gpioTimerSignal_t pin, DP_TSN_GpioOutState_t state) {
    // Map the DP state to the SES state
    int iRv = 0;
    int ses_state = (state == DP_setOutput) ? SES_setOutput : SES_clearOutput;
    
    // Call the underlying SES function
    iRv =  SES_SetGpioOut(pin, ses_state);
    if (iRv != SES_OK)
        return DP_FAILED;
    
    return DP_SUCCESS;
}

int32_t DP_TSN_SetVlanMode(uint16_t in_usVid, uint16_t in_usMap) {
  int32_t iRv = 0;

  if ((in_usVid < 1) || (in_usVid > 4094)) {
    return DP_FAILED;
  }

  if (in_usMap > 0x0FFF) {
    return DP_FAILED;
  }

  iRv = sesSetVlanModeMap(in_usVid, in_usMap);

  if (iRv != SES_OK) {
    return DP_FAILED;
  }

  return DP_SUCCESS;
}

int32_t DP_TSN_ResetVlanPort(DP_TSN_mac_t in_targetPort) {
  int32_t iRv = 0;
  iRv = sesResetVlanPort(in_targetPort);

  if (iRv != SES_OK) {
    return DP_FAILED;
  }

  return DP_SUCCESS;
}

void DP_TSN_GetVlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId,
                          S_DP_TSN_Vlan_Status_t *out_psVlanStatus) {
  SES_vlanStatus_t sVlanStatus = {0};
  SES_mac_t sTargetPort = SES_macPrimary;

  switch (in_targetPort) {
  case DP_TSN_macPort0:
    sTargetPort = SES_macPort0;
    break;
  case DP_TSN_macPort1:
    sTargetPort = SES_macPort1;
    break;
  case DP_TSN_macPort2:
    sTargetPort = SES_macPort2;
    break;
  case DP_TSN_macPort3:
    sTargetPort = SES_macPort3;
    break;
  case DP_TSN_macPort4:
    sTargetPort = SES_macPort4;
    break;
  case DP_TSN_macPort5:
    sTargetPort = SES_macPort5;
    break;
  default:
    return;
  }

  // Safety check
  if (out_psVlanStatus == NULL) {
    return;
  }

  ses_GeVlanStatus(sTargetPort, in_targetVlanId, &sVlanStatus);

  out_psVlanStatus->mode = (int32_t)sVlanStatus.mode;
  out_psVlanStatus->type = (int32_t)sVlanStatus.type;
  out_psVlanStatus->mode_rv = sVlanStatus.mode_rv;
  out_psVlanStatus->type_rv = sVlanStatus.type_rv;
}

int32_t DP_TSN_FRER_Init(const S_DP_TSN_FrerConfig in_arrsConfig[],
                         int32_t out_arriFrerTableIdx[],
                         uint32_t in_uiNumOfNode) {
  uint32_t uiLoopIdx = 0;
  int32_t iMacIdx = 0;
  int32_t iReturnVal = 0;
  FrerConfig_t configNode = {0};

  if ((in_arrsConfig == NULL) || (out_arriFrerTableIdx == NULL) ||
      (in_uiNumOfNode == 0)) {
    return DP_FAILED;
  }

  for (uiLoopIdx = 0; uiLoopIdx < in_uiNumOfNode; uiLoopIdx++) {
    configNode.nodeType = in_arrsConfig[uiLoopIdx].m_uiNodeType;
    configNode.streamIdType = in_arrsConfig[uiLoopIdx].m_uiStreamIdType;
    configNode.vlan = in_arrsConfig[uiLoopIdx].m_usVlan;
    configNode.vlanUp = in_arrsConfig[uiLoopIdx].m_usVlanUp;
    configNode.sourcePort = in_arrsConfig[uiLoopIdx].m_usSourcePort;
    configNode.destPort = in_arrsConfig[uiLoopIdx].m_usDestPort;
    configNode.nextProtocol = in_arrsConfig[uiLoopIdx].m_uiNextProtocol;
    configNode.msduMaskLength = in_arrsConfig[uiLoopIdx].m_usMsduMaskLength;
    configNode.egressPortMap = in_arrsConfig[uiLoopIdx].m_uiEgressPortMap;
    configNode.ingressSplitPort = in_arrsConfig[uiLoopIdx].m_ucIngressSplitPort;
    configNode.historyLength = in_arrsConfig[uiLoopIdx].m_usHistoryLength;
    configNode.resetTimeout = in_arrsConfig[uiLoopIdx].m_uiResetTimeout;
    configNode.takeNoSequence = in_arrsConfig[uiLoopIdx].m_ucTakeNoSequence ? true : false;
    configNode.tagged = in_arrsConfig[uiLoopIdx].m_uiTagged;

    for (iMacIdx = 0; iMacIdx < 6; iMacIdx++) {
      configNode.sourceMac[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucSourceMac[iMacIdx];
      configNode.destMac[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucDestMac[iMacIdx];
      configNode.activeDestMacDown[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucActiveDestMacDown[iMacIdx];
      configNode.activeDestMacUp[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucActiveDestMacUp[iMacIdx];
      configNode.sourceMacMask[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucSourceMacMask[iMacIdx];
      configNode.destMacMask[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucDestMacMask[iMacIdx];
    }

    for (iMacIdx = 0; iMacIdx < 4; iMacIdx++) {
      configNode.sourceIp[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucSourceIp[iMacIdx];
      configNode.destIp[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucDestIp[iMacIdx];
      configNode.msduMask[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucMsduMask[iMacIdx];
      configNode.msduMatch[iMacIdx] =
          in_arrsConfig[uiLoopIdx].m_arrucMsduMatch[iMacIdx];
    }

    iReturnVal = configure_adin6310_frer_node(&configNode,
                                              &out_arriFrerTableIdx[uiLoopIdx]);

    if (iReturnVal != SES_OK) {
      return DP_FAILED;
    }

    memset(&configNode, 0, sizeof(FrerConfig_t));
  }

  SES_FlushDynamicTable();
  return DP_SUCCESS;
}


int32_t DP_TSN_FRER_Status(const uint32_t in_kuiListenerFrerTableIndex, S_DP_TSN_FRER_Status *out_pDpStruct)
{
    int32_t iRv = SES_OK;
    int32_t iNumPorts;
    int32_t iIndex;
    uint8_t arrucPortsToMonitor[] = {0, 1, 2, 3, 4, 5};

    iNumPorts = sizeof(arrucPortsToMonitor) / sizeof(arrucPortsToMonitor[0]);

    if ((in_kuiListenerFrerTableIndex == (uint32_t)-1) || (out_pDpStruct == NULL)) 
    {
        return DP_FAILED; 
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
            SES_FrerGetSequenceRecoveryStatistics(port, 1, &srfIdx, &fullStats, true);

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
            out_pDpStruct->arrPortStats[iIndex].ullPassedPkts     = 0;
            out_pDpStruct->arrPortStats[iIndex].ullDiscardedPkts  = 0;
            out_pDpStruct->arrPortStats[iIndex].ullOutOfOrderPkts = 0;
            out_pDpStruct->arrPortStats[iIndex].ullLostPkts       = 0;
            out_pDpStruct->arrPortStats[iIndex].ullTaglessPkts    = 0;
            out_pDpStruct->arrPortStats[iIndex].ullResets         = 0;
            out_pDpStruct->arrPortStats[iIndex].ullEncoderErrPkts = 0;
        }
    }

    if (iRv != SES_OK && iRv != SES_PORT_OK) {
        return DP_FAILED;
    }
    return DP_SUCCESS;
}


int32_t DP_TSN_FRER_UnicastMulticast(const S_DP_TSN_FRER_UnicastMulticast_Rule *in_pkRules, const uint8_t in_kucRuleCount)
{
    int32_t iRv = 0;

    if ((in_pkRules == NULL) || (in_kucRuleCount == 0)) 
    {
        return DP_FAILED;
    }

    iRv = EX_ConfigureDynamicLoopPrevention((LoopProtectionRule_t*)in_pkRules, in_kucRuleCount);

    if (iRv != SES_OK) 
    {
        return DP_FAILED;
    }

    return DP_SUCCESS;
}


int32_t DP_TSN_Set_Preemption(S_DP_TSN_PreemptionConfig_t *in_psPreemptionConfig){

    int32_t iRv = 0;
    if (in_psPreemptionConfig == NULL){
        return DP_FAILED;
    }

    iRv = sesSetPreemptionConfiguration((PreemptionConfig*)in_psPreemptionConfig);
    
    if (iRv != SES_OK) 
    {
        return DP_FAILED;
    }

    return DP_SUCCESS;

}


int32_t DP_TSN_Disable_Preemption(DP_TSN_mac_t in_port){
    int32_t iRv = 0;
    SES_mac_t sTargetPort;

    switch (in_port) {
        case DP_TSN_macPort0: sTargetPort = SES_macPort0; break;
        case DP_TSN_macPort1: sTargetPort = SES_macPort1; break;
        case DP_TSN_macPort2: sTargetPort = SES_macPort2; break;
        case DP_TSN_macPort3: sTargetPort = SES_macPort3; break;
        case DP_TSN_macPort4: sTargetPort = SES_macPort4; break;
        case DP_TSN_macPort5: sTargetPort = SES_macPort5; break;
        default: return DP_FAILED;
    }

    iRv = sesDisablePreemption(sTargetPort);

    if (iRv != SES_OK) 
    {
        return DP_FAILED;
    }

    return DP_SUCCESS;
}


int32_t DP_TSN_Get_PreemptionStatus(DP_TSN_mac_t in_port, S_DP_TSN_PreemptionStatus_t *out_pPreemptionStatus) {
    int32_t iRv = 0;
    SES_preemptionStats_t status = {0};
    SES_mac_t sTargetPort;

    if (out_pPreemptionStatus == NULL){
        return DP_FAILED;
    }

    switch (in_port) {
        case DP_TSN_macPort0: sTargetPort = SES_macPort0; break;
        case DP_TSN_macPort1: sTargetPort = SES_macPort1; break;
        case DP_TSN_macPort2: sTargetPort = SES_macPort2; break;
        case DP_TSN_macPort3: sTargetPort = SES_macPort3; break;
        case DP_TSN_macPort4: sTargetPort = SES_macPort4; break;
        case DP_TSN_macPort5: sTargetPort = SES_macPort5; break;
        default: return DP_FAILED;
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
        
        return DP_SUCCESS;
    }

    return DP_FAILED;
}

int32_t DP_TSN_Set_ScheduledTrafficGateParams(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Params_t *in_psGateParams) {
    if (in_psGateParams == NULL) {
        return DP_FAILED;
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

    int32_t iRv = SES_QbvSetGateParameters((TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &gateParam);
    if (iRv != SES_OK) {
        return DP_FAILED;
    }

    return DP_SUCCESS;
}

int32_t DP_TSN_Get_ScheduledTrafficGateOperational(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Operational_t *out_psOperational) {
    TSN_ieee802_dot1q_sched_gate_oper_parameters_t operational;
    if (out_psOperational == NULL) {
        return DP_FAILED;
    }
    memset(&operational, 0, sizeof(operational));
    memset(out_psOperational, 0, sizeof(*out_psOperational));
    if (SES_QbvGetGateOperational((TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &operational) != SES_OK) {
        return DP_FAILED;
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
    return DP_SUCCESS;
}

int32_t DP_TSN_Get_ScheduledTrafficGateStats(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Stats_t *out_psStats) {
    SES_qbvStats_t stats;
    if (out_psStats == NULL) {
        return DP_FAILED;
    }
    memset(&stats, 0, sizeof(stats));
    memset(out_psStats, 0, sizeof(*out_psStats));
    if (SES_QbvGetStats((TSN_ieee802_dot1q_types_port_number_t)in_ucPort, &stats) != SES_OK) {
        return DP_FAILED;
    }
    out_psStats->m_uiConfigChangeError = stats.configChangeError;
    for (int i = 0; i < 8; ++i) {
        out_psStats->m_arrTransmissionOverrun[i] = stats.transmissionOverrun[i];
    }
    return DP_SUCCESS;
}

int32_t DP_TSN_UploadFirmwareFromBin(int8_t in_sesId, const char *in_pBinFileName) {
    int32_t iRv;

    if (in_pBinFileName == NULL) {
        return DP_FAILED;
    }

    iRv = (int32_t)SES_UploadFirmwareFromBin(in_sesId, in_pBinFileName);

    if (iRv != (int32_t)SES_OK) {
        return DP_FAILED;
    }

    return DP_SUCCESS;
}

void DP_TSN_ImageLoaderSingleblock_Array(void) {
    sesImageLoaderSingleblock_Array();
}
