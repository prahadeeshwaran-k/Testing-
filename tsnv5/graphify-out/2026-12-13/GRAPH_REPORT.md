# Graph Report - tsnv5  (2026-12-13)

## Corpus Check
- 302 files · ~562,453 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 3373 nodes · 17123 edges · 117 communities (116 shown, 1 thin omitted)
- Extraction: 61% EXTRACTED · 39% INFERRED · 0% AMBIGUOUS · INFERRED: 6664 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `2f30400f`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- ccMrp.c
- RPC_defines.h
- SES_time_synchronization.c
- RPC_ReturnPoolSem
- sesID_t
- CC_mac_t
- SES_lldp.c
- SES_PORT_WaitSemaphore
- ccPreemption.c
- ccPsfp.c
- SES_psfp.c
- ccVlan.c
- SES_PORT_SPIDEV_interface.c
- CCPortWaitSemaphore
- SES_switch.c
- ccLldp.c
- ccRpcDefines.h
- ccFrer.c
- SES_ROUTE_api.c
- SES_ROUTE_GetRemoteInterfaceIdxFromSesId
- SES_vlan.c
- SES_frer.c
- vxbCcTsnCommDrv.c
- CCRouteGetRemoteInterfaceIdxFromSesId
- ccRouteLibrary.h
- SES_mrp.c
- ccMstp.c
- RPC_ReservePoolSem
- ccSwitch.c
- ccSwitchTime.c
- ccFirmwareUpdateControl.c
- ccSendList.c
- ccDebug.h
- SES_scheduled_traffic.c
- ccScheduledTraffic.c
- CCPortSignalSemaphore
- CCSetGpioDirectionNonBlocking
- SES_MX_MstpGetAdminP2pMacStatus
- SES_SetStoreAndForwardMask_non_blocking
- SES_PORT_SignalSemaphore
- SMP_stack_api.c
- SES_MX_MstpGetProtocolVersion
- ccPrpHsr.c
- ccFrameApi.c
- SES_prp_hsr.c
- ccStream.c
- ccFirmwareUpdateExamples.c
- sesID_t
- CCRpcSendRequest
- SES_sendlist.c
- SES_firmware_update_control.c
- SES_igmp.c
- CCAddStaticTableEntryExNonBlocking
- SES_ReadStaticTableEntry_non_blocking
- PutMac
- Graphify
- SES_firmware_update_examples.c
- sesID_t
- SES_frame_api.c
- ccEvent.c
- SES_GetRxDelay_non_blocking
- RPC_GetReqBufAndRespDataStore
- TSN_ieee802_dot1q_mstp_bridge_identifier_t
- CCGetRxDelayNonBlocking
- SES_psfp_data.c
- SES_SetGpioDirection_non_blocking
- SES_TimeTune_non_blocking
- SES_switch_time.c
- SES_ClearExtendedStatistics_non_blocking
- ADIN6310 FRER v5 fix and v6 porting guide
- SES_ClearStatistics_non_blocking
- CCMxGetFirmwareInfo
- SES_GetPhyConfig_non_blocking
- SES_EventCallback
- ETH_GetPsfpStatsWrapper
- Put32
- TSN_ieee802_dot1q_mstp_bridge_identifier_t
- RPC_sem_t
- SES_MX_MstpGetPortRole
- CCMxHsrStart
- CCGetGpioDriveStrengthNonBlocking
- SES_GetSoftwareInterfaceStatistics_non_blocking
- SES_GetGpioDriveStrength_non_blocking
- SES_MX_CreatePtpInstance
- CCClearExtendedStatisticsNonBlocking
- CCGetPhyStateNonBlocking
- CCGetPhyConfigNonBlocking
- CCSetStoreAndForwardMaskNonBlocking
- CCClearStatisticsNonBlocking
- CCMxGetAdminP2pMacStatus
- SES_GetPhyState_non_blocking
- ccIgmp.c
- CCMxGetProtocolVersion
- CCMxGetCutThroughForward
- SES_GetPortMediaInterface_non_blocking
- SES_GetCmldsDefaultDs_non_blocking
- SES_GetCmldsLinkPortStatisticsDs_non_blocking
- CCGetLearnModeNonBlocking
- ccTimeSynchronization.c
- CCGetPortMediaInterfaceNonBlocking
- SES_MX_MstpGetMstConfigId
- CCMxGetPortRole
- ccLogicalMac.c
- CCMxGetLreProxyNodeEntry
- CCMxSetLreNodesTableClear
- RPC_cbFunc_tp
- ETH_RxSesFramesByEtypeWrapper
- GetImageSize

## God Nodes (most connected - your core abstractions)
1. `SES_PORT_WaitSemaphore()` - 413 edges
2. `CCPortWaitSemaphore()` - 395 edges
3. `RPC_ReservePoolSem()` - 355 edges
4. `RPC_ReturnPoolSem()` - 355 edges
5. `RPC_GetReqBufAndRespDataStore()` - 355 edges
6. `RPC_SetDataStoreCommonFields()` - 355 edges
7. `RPC_SendRequest()` - 354 edges
8. `CCRpcSendRequest()` - 354 edges
9. `CCRpcReservePoolSem()` - 350 edges
10. `CCRpcReturnPoolSem()` - 350 edges

## Surprising Connections (you probably didn't know these)
- `CCPortSpiSendMessage()` --calls--> `sysCcTsnXfer()`  [INFERRED]
  lib/src/ccPortSpiDevInterface.c → drv/src/vxbCcTsnCommLib.c
- `SPI transmit stack overflow` --conceptually_related_to--> `tShell0 restart`  [AMBIGUOUS]
  mdFiles/frerSpi_Issue.md → log.txt
- `SpiRead()` --calls--> `sysCcTsnXfer()`  [INFERRED]
  lib/src/ccPortSpiDevInterface.c → drv/src/vxbCcTsnCommLib.c
- `SpiRead()` --calls--> `sysCcTsnRead()`  [INFERRED]
  lib/src/ccPortSpiDevInterface.c → drv/src/vxbCcTsnCommLib.c
- `SpiRead()` --calls--> `sysCcTsnWrite()`  [INFERRED]
  lib/src/ccPortSpiDevInterface.c → drv/src/vxbCcTsnCommLib.c

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Firmware image request, image size and block serialization** — issues_adin_v6_ppc_firmware_update_and_spi_analysis_ses_imagetransfer_messagecallback, issues_adin_v6_ppc_firmware_update_and_spi_analysis_getimagesize, issues_adin_v6_ppc_firmware_update_and_spi_analysis_imagetransferstatemachine [EXTRACTED 1.00]
- **v5 FRER request, framing and SPI transfer** — mdfiles_adin6310_frer_spi_v5_fix_and_v6_porting_guide_ccrpcsendrequest, mdfiles_adin6310_frer_spi_v5_fix_and_v6_porting_guide_ccroutesendmessage, mdfiles_adin6310_frer_spi_v5_fix_and_v6_porting_guide_ccportspisendmessage, mdfiles_adin6310_frer_spi_v5_fix_and_v6_porting_guide_syscctsnxfer [EXTRACTED 1.00]

## Communities (117 total, 1 thin omitted)

### Community 0 - "ccMrp.c"
Cohesion: 0.12
Nodes (35): CC_mrpErrors_t, CC_mrpInstanceInfo_t, CC_mrpManagerInfo_t, CC_mrpPortInfo_t, CC_mrpStatistics_t, CC_mac_t, sesID_t, CCMrpClearDomainError() (+27 more)

### Community 1 - "RPC_defines.h"
Cohesion: 0.05
Nodes (57): Pull16(), Pull32(), Pull64(), RPC_responseDataDescriptor_t, RPC_whatData_t, SES_messageElement_t, sesID_t, RPC_ProcessResponse() (+49 more)

### Community 2 - "SES_time_synchronization.c"
Cohesion: 0.06
Nodes (102): Put64(), PutPad16(), PutPad8(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t, TSN_ptp_cmlds_link_port_ds_t (+94 more)

### Community 3 - "RPC_ReturnPoolSem"
Cohesion: 0.07
Nodes (52): RPC_sem_t, RPC_ReturnPoolSem(), SES_mac_t, TSN_ieee802_dot1q_mstp_port_state_t, SES_MstpEnableSpanningTreePort(), SES_MstpForceBpduMigrationCheck(), SES_MstpGetAdminEdgePortStatus(), SES_MstpGetAutoEdgePortStatus() (+44 more)

### Community 4 - "sesID_t"
Cohesion: 0.06
Nodes (80): MIB_PRP_HSR_cutThrough_t, MIB_PRP_HSR_dupDiscard_t, MIB_PRP_HSR_lreNodesEntry_t, MIB_PRP_HSR_lreProxyNodeEntry_t, MIB_PRP_HSR_lreStatistics_t, MIB_PRP_HSR_lreStatus_t, MIB_PRP_HSR_nodesTblClr_t, MIB_PRP_HSR_operatingMode_t (+72 more)

### Community 5 - "CC_mac_t"
Cohesion: 0.06
Nodes (50): CC_mac_t, TSN_ieee802_dot1q_mstp_port_state_t, CCMstpEnableSpanningTreePort(), CCMstpForceBpduMigrationCheck(), CCMstpGetAdminEdgePortStatus(), CCMstpGetAutoEdgePortStatus(), CCMstpGetAutoIsolatePortStatus(), CCMstpGetDisputedPortStatus() (+42 more)

### Community 6 - "SES_lldp.c"
Cohesion: 0.08
Nodes (87): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_LLDP_ClearRemoteStatistics(), SES_LLDP_ClearRemoteStatistics_non_blocking(), SES_LLDP_ClearRxStatistics(), SES_LLDP_ClearRxStatistics_non_blocking() (+79 more)

### Community 7 - "SES_PORT_WaitSemaphore"
Cohesion: 0.10
Nodes (80): SES_PORT_WaitSemaphore(), RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, SES_MX_PREEMPT_ClearStats() (+72 more)

### Community 8 - "ccPreemption.c"
Cohesion: 0.09
Nodes (80): CC_preemptionStats_t, PutPad8(), CC_mac_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t (+72 more)

### Community 9 - "ccPsfp.c"
Cohesion: 0.09
Nodes (75): CC_flowMeterStatus_t, CC_psfpStatsFilterMatchMeter_t, CC_psfpStatsFilterSdu_t, CC_psfpStatsGate_t, CC_streamFilterStatus_t, CC_streamGateStatus_t, CC_mac_t, RPC_cbFunc_tp (+67 more)

### Community 10 - "SES_psfp.c"
Cohesion: 0.10
Nodes (68): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, TSN_ieee802_dot1q_stream_gate_oper_parameters_t (+60 more)

### Community 11 - "ccVlan.c"
Cohesion: 0.10
Nodes (75): CC_vlanMode_t, CC_vlanPortType_t, CC_mac_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, CCAddVlanPortRemapEntry(), CCAddVlanPortRemapEntryNonBlocking() (+67 more)

### Community 12 - "SES_PORT_SPIDEV_interface.c"
Cohesion: 0.04
Nodes (69): SES_PORT_Free(), SES_PORT_Malloc(), LogMessage(), SES_PORT_CreatePcapFile(), SES_PORT_LogHeaderlessMessage(), SES_PORT_LogMessage(), ApplyFilter(), SES_PORT_filterOperation_t (+61 more)

### Community 13 - "CCPortWaitSemaphore"
Cohesion: 0.10
Nodes (53): CCPortWaitSemaphore(), MIB_PRP_HSR_lreNodesEntry_t, MIB_PRP_HSR_lreStatistics_t, MIB_PRP_HSR_lreStatus_t, MIB_PRP_HSR_operatingMode_t, MIB_PRP_HSR_proxyNodeTblClr_t, MIB_PRP_HSR_transRecep_t, CCGetLreNodesEntry() (+45 more)

### Community 14 - "SES_switch.c"
Cohesion: 0.07
Nodes (65): sesID_t, SES_AddExtendedStaticRoute_IPv4TcpUdp(), SES_AddExtendedStaticRoute_IPv6TcpUdp(), SES_AddExtendedStaticRoute_Simple(), SES_AddStaticTableEntry(), SES_AddStaticTableEntry_non_blocking(), SES_CheckSecurityVersion(), SES_CheckSecurityVersion_non_blocking() (+57 more)

### Community 15 - "ccLldp.c"
Cohesion: 0.08
Nodes (87): CC_LLDP_adminConfig_t, CC_LLDP_localSystemData_t, CC_LLDP_remoteStatistics_t, CC_LLDP_rxStatistics_t, CC_LLDP_tlvIdentifier_t, CC_LLDP_tlvQueryIn_t, CC_LLDP_tlvQueryOut_t, CC_LLDP_txStatistics_t (+79 more)

### Community 16 - "ccRpcDefines.h"
Cohesion: 0.12
Nodes (6): ETH_frameData_t, ETH_XmitFrameWrapper(), TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, PRE_GetConfigWrapper(), PRE_GetStateWrapper()

### Community 17 - "ccFrer.c"
Cohesion: 0.14
Nodes (54): CC_dynTblVlanTagOp_t, CC_tagOperation_t, CC_timestampOperation_t, FrerConfig_t, CC_mac_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t (+46 more)

### Community 18 - "SES_ROUTE_api.c"
Cohesion: 0.10
Nodes (42): AssembleMessage(), AttachEthSmpHeader(), AttachPad(), AttachSpiCommand(), AttachSpiSmpHeader(), SES_messageElement_t, SES_PORT_interfaceError_t, SES_PORT_intfType_t (+34 more)

### Community 19 - "SES_ROUTE_GetRemoteInterfaceIdxFromSesId"
Cohesion: 0.07
Nodes (58): SES_ROUTE_GetRemoteInterfaceIdxFromSesId(), SES_mac_t, SES_GetCutThroughMinByteCount(), SES_GetCutThroughMinByteCount_non_blocking(), SES_GetLinkPartnerAutoNegStatus(), SES_GetLinkPartnerAutoNegStatus_non_blocking(), SES_GetLinkState(), SES_GetLinkState_non_blocking() (+50 more)

### Community 20 - "SES_vlan.c"
Cohesion: 0.10
Nodes (49): SES_mac_t, SES_AddVlanPortRemapEntry(), SES_DeleteVlanPortRemapEntry(), SES_DisableVlanRxPcpRemap(), SES_EnableVlanRxPcpRemap(), SES_GetVlanForwardingList(), SES_GetVlanMode(), SES_GetVlanPortMode() (+41 more)

### Community 21 - "SES_frer.c"
Cohesion: 0.16
Nodes (50): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802Dot1cbFrer_t, TSN_ieee802Dot1cbMaskAndMatch_t, TSN_ieee802Dot1cbStream_t, CopyFrerAndStreamStructsIntoMessage() (+42 more)

### Community 22 - "vxbCcTsnCommDrv.c"
Cohesion: 0.15
Nodes (23): UINT32, UINT8, VXB_DEV_ID, vxbDpTsnAttach(), vxbDpTsnDetach(), vxbDpTsnProbe(), vxbDpTsnRead(), vxbDpTsnShow() (+15 more)

### Community 23 - "CCRouteGetRemoteInterfaceIdxFromSesId"
Cohesion: 0.08
Nodes (60): CCRouteGetRemoteInterfaceIdxFromSesId(), CC_mac_t, RPC_cbFunc_tp, CCGetCutThroughMinByteCount(), CCGetCutThroughMinByteCountNonBlocking(), CCGetFirmwareInfoNonBlocking(), CCGetLinkPartnerAutoNegStatus(), CCGetLinkPartnerAutoNegStatusNonBlocking() (+52 more)

### Community 24 - "ccRouteLibrary.h"
Cohesion: 0.13
Nodes (22): CCImageTransferInit(), CCPortCreateSemaphore(), CCRouteInit(), CCRpcClientInit(), CCRpcInitApiSets(), CCSmpForkInit(), sesID_t, SMP_messageUrgency_t (+14 more)

### Community 25 - "SES_mrp.c"
Cohesion: 0.12
Nodes (48): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_MrpClearDomainError(), SES_MrpClearDomainError_non_blocking(), SES_MrpGetBestManagerInfo(), SES_MrpGetBestManagerInfo_non_blocking() (+40 more)

### Community 26 - "ccMstp.c"
Cohesion: 0.06
Nodes (62): sesID_t, TSN_ieee802_dot1q_mstp_config_id_t, CCMstpCreateMstInstance(), CCMstpDeleteMstInstance(), CCMstpEnableSpanningTreeAllPorts(), CCMstpGetActiveMstiCount(), CCMstpGetActiveVlansInMsti(), CCMstpGetBridgeForwardDelay() (+54 more)

### Community 27 - "RPC_ReservePoolSem"
Cohesion: 0.06
Nodes (61): RPC_ReservePoolSem(), SES_MstpCreateMstInstance(), SES_MstpDeleteMstInstance(), SES_MstpEnableSpanningTreeAllPorts(), SES_MstpExcludeVlanFromSpanningTree(), SES_MstpGetActiveMstiCount(), SES_MstpGetActiveVlansInMsti(), SES_MstpGetBridgeForwardDelay() (+53 more)

### Community 28 - "ccSwitch.c"
Cohesion: 0.08
Nodes (43): PutBv(), CCAddExtendedStaticRouteIPv4TcpUdp(), CCAddExtendedStaticRouteIPv6TcpUdp(), CCAddExtendedStaticRouteSimple(), CCAddStaticTableEntry(), CCAddStaticTableEntryNonBlocking(), CCFlushDynamicTable(), CCFlushDynamicTableEx() (+35 more)

### Community 29 - "ccSwitchTime.c"
Cohesion: 0.22
Nodes (23): CC_portTimer_t, CC_timer_t, CC_timeSpec_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, CCMxTimeDisableDiagPulse(), CCMxTimeEnableDiagPulse() (+15 more)

### Community 30 - "ccFirmwareUpdateControl.c"
Cohesion: 0.05
Nodes (60): CC_fwUpdateInstance_t, CC_fwUpdateRequestSetup_tp, CC_fwUpdateStatusCallback_tp, Pull16(), Pull32(), Pull64(), sesID_t, CCEventSmpMsgCallback() (+52 more)

### Community 31 - "ccSendList.c"
Cohesion: 0.06
Nodes (27): configure_adin6310_1_talker(), configure_adin6310_2_listener(), CCMstpExcludeVlanFromSpanningTree(), CCMstpStart(), CCAddFrameToSublist(), CCRegisterFrame(), CCSendListCreate(), CCSendListStart() (+19 more)

### Community 32 - "ccDebug.h"
Cohesion: 0.12
Nodes (15): CCPortFree(), CCPortMalloc(), CCPortDeleteSemaphore(), ms_to_abs_timespec(), CC_PORT_intfType_t, CCPortSpiInit(), CCPortSpiRelease(), CCPortSpiSendMessage() (+7 more)

### Community 33 - "SES_scheduled_traffic.c"
Cohesion: 0.19
Nodes (37): PutBv(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_bridge_traffic_class_map_t, TSN_ieee802_dot1q_sched_gate_oper_parameters_t, TSN_ieee802_dot1q_sched_gate_parameters_t, TSN_ieee802_dot1q_sched_queue_max_sdu_table_t (+29 more)

### Community 34 - "ccScheduledTraffic.c"
Cohesion: 0.20
Nodes (36): CC_qbvStats_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_bridge_traffic_class_map_t, TSN_ieee802_dot1q_sched_gate_oper_parameters_t, TSN_ieee802_dot1q_sched_gate_parameters_t, TSN_ieee802_dot1q_sched_queue_max_sdu_table_t (+28 more)

### Community 36 - "CCPortSignalSemaphore"
Cohesion: 0.08
Nodes (50): CC_driverFunctions_t, CC_frameAttributes_t, CC_PORT_filterOperation_t, CCPortSignalSemaphore(), CC_PORT_intfType_t, CC_timeSpec_t, sesID_t, CCAddDevice() (+42 more)

### Community 37 - "CCSetGpioDirectionNonBlocking"
Cohesion: 0.25
Nodes (17): CC_gpioConfig_t, CC_gpioOutputLevel_t, CC_gpioTimerConfig_t, CC_gpioTimerSignal_t, CCGetGpioTimerConfig(), CCGetGpioTimerConfigNonBlocking(), CCMxGetGpioTimerConfig(), CCMxSetGpioDirection() (+9 more)

### Community 38 - "SES_MX_MstpGetAdminP2pMacStatus"
Cohesion: 0.60
Nodes (5): TSN_ieee802_dot1q_mstp_admin_p2p_t, SES_MstpGetAdminP2pMacStatus(), SES_MstpSetAdminP2pMac(), SES_MX_MstpGetAdminP2pMacStatus(), SES_MX_MstpSetAdminP2pMac()

### Community 39 - "SES_SetStoreAndForwardMask_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetStoreAndForwardMask(), SES_GetStoreAndForwardMask_non_blocking(), SES_MX_GetStoreAndForwardMask(), SES_MX_SetStoreAndForwardMask(), SES_SetStoreAndForwardMask(), SES_SetStoreAndForwardMask_non_blocking(), SES_queueFrameSwitching_t

### Community 40 - "SES_PORT_SignalSemaphore"
Cohesion: 0.11
Nodes (30): SES_PORT_DeleteSemaphore(), SES_PORT_SignalSemaphore(), gpio_close_and_unexport(), SES_PORT_SPI_Release(), IsInterfaceAssigned(), SES_RemoveHwInterface(), SES_ROUTE_GetInterfaceHandle(), SES_matchData_t (+22 more)

### Community 41 - "SMP_stack_api.c"
Cohesion: 0.13
Nodes (24): SES_PORT_CreateSemaphore(), RPC_ClientInit(), RPC_InitApiSets(), SES_ROUTE_Init(), SES_ImageTransferInit(), SES_Init(), SMP_ForkInit(), SES_messageElement_t (+16 more)

### Community 42 - "SES_MX_MstpGetProtocolVersion"
Cohesion: 0.60
Nodes (5): TSN_ieee802_dot1q_mstp_protocol_version_t, SES_MstpGetProtocolVersion(), SES_MstpSetProtocolVersion(), SES_MX_MstpGetProtocolVersion(), SES_MX_MstpSetProtocolVersion()

### Community 43 - "ccPrpHsr.c"
Cohesion: 0.13
Nodes (21): CC_mac_t, MIB_PRP_HSR_dupDiscard_t, MIB_PRP_HSR_portAdminState_t, CCAddVlanSupervisionFrame(), CCClearLreStatistics(), CCGetHsrVlanId(), CCGetHwDuplicateMode(), CCGetSupMacAddress() (+13 more)

### Community 44 - "ccFrameApi.c"
Cohesion: 0.16
Nodes (21): CC_transmitFrameData_t, CCSmpForkRegisterEthertypeOnly(), CC_rxCallback_tp, CC_matchData_t, CC_rxCallback_tp, sesID_t, CCMxRxSesFramesByEtype(), CCMxRxSesFramesByEtypeOnly() (+13 more)

### Community 45 - "SES_prp_hsr.c"
Cohesion: 0.18
Nodes (20): MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_rbInterlinkPorts_t, MIB_PRP_HSR_switchEndNode_t, SES_AddVlanSupervisionFrame(), SES_ClearLreStatistics(), SES_GetHsrVlanId(), SES_GetSupMacAddress(), SES_HsrStart() (+12 more)

### Community 46 - "ccStream.c"
Cohesion: 0.23
Nodes (15): CC_streamDynTblSeqMgmt_t, CC_streamEntry_t, sesID_t, CCAddStream(), CCAddStreamBlock(), CCMxAddStream(), CCMxAddStreamBlock(), CCMxReadStreamBlock() (+7 more)

### Community 47 - "ccFirmwareUpdateExamples.c"
Cohesion: 0.19
Nodes (13): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), CC_getImgBlk_tp, CC_imageType_t, CCImageLoadFromFileSetup() (+5 more)

### Community 48 - "sesID_t"
Cohesion: 0.15
Nodes (21): CC_dynTblEntry_t, CC_interfaceDescriptor_t, CC_portInit_t, sesID_t, CCCheckSecurityVersionNonBlocking(), CCGetDynamicTblAgeOutPeriod(), CCGetDynamicTblAgeOutPeriodNonBlocking(), CCGetInterfaces() (+13 more)

### Community 49 - "CCRpcSendRequest"
Cohesion: 0.08
Nodes (192): Put16(), Put32(), Put64(), Put8(), PutMac(), PutPad16(), RPC_cbFunc_tp, RPC_sem_t (+184 more)

### Community 50 - "SES_sendlist.c"
Cohesion: 0.12
Nodes (21): RPC_cbFunc_tp, RPC_sem_t, sesID_t, GetEventCallbackIndex(), SES_EventCallback(), SES_MX_SubscribeEvent(), SES_SubscribeEvent(), SES_SubscribeEvent_non_blocking() (+13 more)

### Community 51 - "SES_firmware_update_control.c"
Cohesion: 0.23
Nodes (19): sesID_t, CalculateFwUpdateBytes(), GetImageSize(), HandleProgrammingMessage(), HandleTransferStage(), HandleUploadState(), ImageRequestResponse(), ImageTransferStateMachine() (+11 more)

### Community 52 - "SES_igmp.c"
Cohesion: 0.25
Nodes (19): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_IgmpDisable(), SES_IgmpDisable_non_blocking(), SES_IgmpEnable(), SES_IgmpEnable_non_blocking(), SES_IgmpGetStatus() (+11 more)

### Community 53 - "CCAddStaticTableEntryExNonBlocking"
Cohesion: 0.57
Nodes (8): CC_dynTblLookup_t, CC_dynTblSeqMgmt_t, CCAddStaticTableEntryEx(), CCAddStaticTableEntryExNonBlocking(), CCMxAddStaticTableEntryEx(), CCMxReadStaticTableEntry(), CCReadStaticTableEntry(), CCReadStaticTableEntryNonBlocking()

### Community 54 - "SES_ReadStaticTableEntry_non_blocking"
Cohesion: 0.62
Nodes (7): SES_AddStaticTableEntryEx(), SES_MX_AddStaticTableEntryEx(), SES_MX_ReadStaticTableEntry(), SES_ReadStaticTableEntry(), SES_ReadStaticTableEntry_non_blocking(), SES_dynTblLookup_t, SES_dynTblSeqMgmt_t

### Community 55 - "PutMac"
Cohesion: 0.14
Nodes (33): PutMac(), RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddLogicalMac_non_blocking(), SES_ApplyForwardMask(), SES_ApplyForwardMask_non_blocking() (+25 more)

### Community 56 - "Graphify"
Cohesion: 0.16
Nodes (18): Graph-first repository workflow, Folder watcher, URL ingestion, Graphify exports and benchmark, Semantic extraction specification, Stable node IDs, Cross-repository graph merge, Post-commit hook (+10 more)

### Community 57 - "SES_firmware_update_examples.c"
Cohesion: 0.21
Nodes (14): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), FILE, CloseFiles(), GetBlockSize() (+6 more)

### Community 58 - "sesID_t"
Cohesion: 0.26
Nodes (17): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_AddFrameToSublist_non_blocking(), SES_MX_AddFrameToSublist(), SES_MX_RegisterFrame(), SES_MX_SendListCreate(), SES_MX_SendListStart() (+9 more)

### Community 59 - "SES_frame_api.c"
Cohesion: 0.14
Nodes (34): RPC_ReturnReqBuf(), SES_PORT_filterOperation_t, SES_ROUTE_UpdateFilterAllInterfaces(), RPC_cbFunc_tp, RPC_sem_t, SES_matchData_t, SES_rxCallback_tp, sesID_t (+26 more)

### Community 60 - "ccEvent.c"
Cohesion: 0.38
Nodes (10): CC_eventCallback_tp, CC_eventId_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, CCEventCallback(), CCMxSubscribeEvent(), CCSubscribeEvent() (+2 more)

### Community 61 - "SES_GetRxDelay_non_blocking"
Cohesion: 0.26
Nodes (13): SES_GetRxDelay(), SES_GetRxDelay_non_blocking(), SES_GetTxDelay(), SES_GetTxDelay_non_blocking(), SES_MX_GetRxDelay(), SES_MX_GetTxDelay(), SES_MX_SetRxDelay(), SES_MX_SetTxDelay() (+5 more)

### Community 62 - "RPC_GetReqBufAndRespDataStore"
Cohesion: 0.15
Nodes (77): Put8(), RPC_cbFunc_tp, RPC_GetReqBufAndRespDataStore(), RPC_SendRequest(), RPC_SetDataStoreCommonFields(), RPC_cbFunc_tp, RPC_sem_t, sesID_t (+69 more)

### Community 63 - "TSN_ieee802_dot1q_mstp_bridge_identifier_t"
Cohesion: 0.33
Nodes (9): TSN_ieee802_dot1q_mstp_bridge_identifier_t, SES_MstpGetBridgeId(), SES_MstpGetCistRootId(), SES_MstpGetDesignatedBridgeInfo(), SES_MstpGetRegionalRootId(), SES_MX_MstpGetBridgeId(), SES_MX_MstpGetCistRootId(), SES_MX_MstpGetDesignatedBridgeInfo() (+1 more)

### Community 64 - "CCGetRxDelayNonBlocking"
Cohesion: 0.26
Nodes (13): CC_dllMode_t, CCGetRxDelay(), CCGetRxDelayNonBlocking(), CCGetTxDelay(), CCGetTxDelayNonBlocking(), CCMxGetRxDelay(), CCMxGetTxDelay(), CCMxSetRxDelay() (+5 more)

### Community 65 - "SES_psfp_data.c"
Cohesion: 0.20
Nodes (11): ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t, ETH_psfpStatsFilterSdu_t, ETH_psfpStatsGate_t, ETH_streamGateStatus_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t (+3 more)

### Community 66 - "SES_SetGpioDirection_non_blocking"
Cohesion: 0.27
Nodes (16): SES_GetGpioTimerConfig(), SES_GetGpioTimerConfig_non_blocking(), SES_MX_GetGpioTimerConfig(), SES_MX_SetGpioDirection(), SES_MX_SetGpioOut(), SES_MX_SetGpioTimerConfig(), SES_SetGpioDirection(), SES_SetGpioDirection_non_blocking() (+8 more)

### Community 67 - "SES_TimeTune_non_blocking"
Cohesion: 0.32
Nodes (13): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_MX_TimeDisableDiagPulse(), SES_MX_TimeEnableDiagPulse(), SES_MX_TimeGetState(), SES_MX_TimeSetTuning(), SES_MX_TimeTune() (+5 more)

### Community 68 - "SES_switch_time.c"
Cohesion: 0.25
Nodes (10): SES_portTimer_t, SES_timer_t, SES_timeSpec_t, SES_Set1588Timer(), SES_SetPortTimer(), SES_TimeDisableDiagPulse(), SES_TimeEnableDiagPulse(), SES_TimeGetState() (+2 more)

### Community 69 - "SES_ClearExtendedStatistics_non_blocking"
Cohesion: 0.48
Nodes (7): SES_ClearExtendedStatistics(), SES_ClearExtendedStatistics_non_blocking(), SES_GetExtendedStatistics(), SES_GetExtendedStatistics_non_blocking(), SES_MX_ClearExtendedStatistics(), SES_MX_GetExtendedStatistics(), SES_extendedStatistics_t

### Community 70 - "ADIN6310 FRER v5 fix and v6 porting guide"
Cohesion: 0.20
Nodes (12): tShell0 restart, VxWorks ADIN6310 console log, ADIN6310 FRER v5 fix and v6 porting guide, CCPortSpiSendMessage, CCRouteSendMessage, CCRpcCancelPendingResponse, CCRpcSendRequest, FRER host simulation (+4 more)

### Community 71 - "SES_ClearStatistics_non_blocking"
Cohesion: 0.48
Nodes (7): SES_ClearStatistics(), SES_ClearStatistics_non_blocking(), SES_GetStatistics(), SES_GetStatistics_non_blocking(), SES_MX_ClearStatistics(), SES_MX_GetStatistics(), SES_statistic_t

### Community 72 - "CCMxGetFirmwareInfo"
Cohesion: 0.31
Nodes (8): CCMxDecodeAppInfo(), CCMxDecodeCounters32(), CC_appInfo_t, CCCheckFirmwareVersion(), CC_appInfo_t, CCGetBootloaderFirmwareInfo(), CCGetFirmwareInfo(), CCMxGetFirmwareInfo()

### Community 73 - "SES_GetPhyConfig_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetPhyConfig(), SES_GetPhyConfig_non_blocking(), SES_MX_GetPhyConfig(), SES_MX_SetPhyConfig(), SES_SetPhyConfig(), SES_SetPhyConfig_non_blocking(), SES_phyConfig_t

### Community 74 - "SES_EventCallback"
Cohesion: 0.18
Nodes (11): GetEventCallbackIndex, SES_EventCallback, SES_inputCaptureEventParam_t, ImageRequestResponse, SES_ImageLoader, SES_ImageTransfer_MessageCallback, RPC_data_bv, RPC_SwapByteVectorPayload (+3 more)

### Community 75 - "ETH_GetPsfpStatsWrapper"
Cohesion: 0.18
Nodes (11): ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t, ETH_psfpStatsFilterSdu_t, ETH_psfpStatsGate_t, ETH_streamGateStatus_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t (+3 more)

### Community 76 - "Put32"
Cohesion: 0.24
Nodes (30): Put16(), Put32(), SES_PSFP_GetFlowMeterStatus_non_blocking(), SES_PSFP_SetFlowMeterActive_non_blocking(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_AddVlanPortRemapEntry_non_blocking() (+22 more)

### Community 77 - "TSN_ieee802_dot1q_mstp_bridge_identifier_t"
Cohesion: 0.33
Nodes (9): TSN_ieee802_dot1q_mstp_bridge_identifier_t, CCMstpGetBridgeId(), CCMstpGetCistRootId(), CCMstpGetDesignatedBridgeInfo(), CCMstpGetRegionalRootId(), CCMxGetBridgeId(), CCMxGetCistRootId(), CCMxGetDesignatedBridgeInfo() (+1 more)

### Community 78 - "RPC_sem_t"
Cohesion: 0.33
Nodes (9): CC_portTimer_t, CC_timer_t, RPC_sem_t, CCMxSet1588Timer(), CCMxSetPortTimer(), CCMxSystemReset(), CCSet1588TimerNonBlocking(), CCSetPortTimerNonBlocking() (+1 more)

### Community 79 - "SES_MX_MstpGetPortRole"
Cohesion: 1.00
Nodes (3): TSN_ieee802_dot1q_mstp_port_role_t, SES_MstpGetPortRole(), SES_MX_MstpGetPortRole()

### Community 80 - "CCMxHsrStart"
Cohesion: 0.57
Nodes (8): MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_rbInterlinkPorts_t, MIB_PRP_HSR_switchEndNode_t, CCHsrStart(), CCMxHsrStart(), CCMxPrpStart(), CCPrpStart(), MIB_PRP_HSR_redundancyType_t

### Community 81 - "CCGetGpioDriveStrengthNonBlocking"
Cohesion: 0.61
Nodes (9): CC_driveStrength_t, CC_gpioSignal_t, CC_typeDriveSignal_t, CCGetGpioDriveStrength(), CCGetGpioDriveStrengthNonBlocking(), CCMxGetGpioDriveStrength(), CCMxSetGpioDriveStrength(), CCSetGpioDriveStrength() (+1 more)

### Community 82 - "SES_GetSoftwareInterfaceStatistics_non_blocking"
Cohesion: 0.80
Nodes (5): SES_GetSoftwareInterfaceStatistics(), SES_GetSoftwareInterfaceStatistics_non_blocking(), SES_MX_GetSoftwareInterfaceStatistics(), SES_ethStatistics_t, SES_spiStatistics_t

### Community 83 - "SES_GetGpioDriveStrength_non_blocking"
Cohesion: 0.61
Nodes (9): SES_GetGpioDriveStrength(), SES_GetGpioDriveStrength_non_blocking(), SES_MX_GetGpioDriveStrength(), SES_MX_SetGpioDriveStrength(), SES_SetGpioDriveStrength(), SES_SetGpioDriveStrength_non_blocking(), SES_driveStrength_t, SES_gpioSignal_t (+1 more)

### Community 84 - "SES_MX_CreatePtpInstance"
Cohesion: 0.38
Nodes (7): TSN_ptp_init_instance_ds_t, TSN_ptp_instance_type_t, TSN_ptp_parent_ds_t, SES_MX_CreatePtpInstance(), SES_MX_GetParentDs(), SES_PtpCreatePtpInstance(), SES_PtpGetParentDs()

### Community 85 - "CCClearExtendedStatisticsNonBlocking"
Cohesion: 0.48
Nodes (7): CC_extendedStatistics_t, CCClearExtendedStatistics(), CCClearExtendedStatisticsNonBlocking(), CCGetExtendedStatistics(), CCGetExtendedStatisticsNonBlocking(), CCMxClearExtendedStatistics(), CCMxGetExtendedStatistics()

### Community 86 - "CCGetPhyStateNonBlocking"
Cohesion: 0.48
Nodes (7): CC_phyAction_t, CCGetPhyState(), CCGetPhyStateNonBlocking(), CCMxGetPhyState(), CCMxSetPhyState(), CCSetPhyState(), CCSetPhyStateNonBlocking()

### Community 87 - "CCGetPhyConfigNonBlocking"
Cohesion: 0.48
Nodes (7): CC_phyConfig_t, CCGetPhyConfig(), CCGetPhyConfigNonBlocking(), CCMxGetPhyConfig(), CCMxSetPhyConfig(), CCSetPhyConfig(), CCSetPhyConfigNonBlocking()

### Community 88 - "CCSetStoreAndForwardMaskNonBlocking"
Cohesion: 0.48
Nodes (7): CC_queueFrameSwitching_t, CCGetStoreAndForwardMask(), CCGetStoreAndForwardMaskNonBlocking(), CCMxGetStoreAndForwardMask(), CCMxSetStoreAndForwardMask(), CCSetStoreAndForwardMask(), CCSetStoreAndForwardMaskNonBlocking()

### Community 89 - "CCClearStatisticsNonBlocking"
Cohesion: 0.48
Nodes (7): CC_statistic_t, CCClearStatistics(), CCClearStatisticsNonBlocking(), CCGetStatistics(), CCGetStatisticsNonBlocking(), CCMxClearStatistics(), CCMxGetStatistics()

### Community 90 - "CCMxGetAdminP2pMacStatus"
Cohesion: 0.60
Nodes (5): TSN_ieee802_dot1q_mstp_admin_p2p_t, CCMstpGetAdminP2pMacStatus(), CCMstpSetAdminP2pMac(), CCMxGetAdminP2pMacStatus(), CCMxSetAdminP2pMac()

### Community 91 - "SES_GetPhyState_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetPhyState(), SES_GetPhyState_non_blocking(), SES_MX_GetPhyState(), SES_MX_SetPhyState(), SES_SetPhyState(), SES_SetPhyState_non_blocking(), SES_phyAction_t

### Community 92 - "ccIgmp.c"
Cohesion: 0.25
Nodes (12): CC_igmpStatus_t, sesID_t, CCIgmpDisable(), CCIgmpEnable(), CCIgmpGetStatus(), CCIgmpSetGroupTimeout(), CCIgmpSetRouterTimeout(), CCMxIgmpDisable() (+4 more)

### Community 93 - "CCMxGetProtocolVersion"
Cohesion: 0.60
Nodes (5): TSN_ieee802_dot1q_mstp_protocol_version_t, CCMstpGetProtocolVersion(), CCMstpSetProtocolVersion(), CCMxGetProtocolVersion(), CCMxSetProtocolVersion()

### Community 94 - "CCMxGetCutThroughForward"
Cohesion: 0.60
Nodes (5): MIB_PRP_HSR_cutThrough_t, CCGetCutThroughForward(), CCMxGetCutThroughForward(), CCMxSetCutThroughForward(), CCSetCutThroughForward()

### Community 95 - "SES_GetPortMediaInterface_non_blocking"
Cohesion: 0.83
Nodes (4): SES_GetPortMediaInterface(), SES_GetPortMediaInterface_non_blocking(), SES_MX_GetPortMediaInterface(), SES_miiMode_t

### Community 96 - "SES_GetCmldsDefaultDs_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ptp_cmlds_default_ds_t, SES_GetCmldsDefaultDs_non_blocking(), SES_MX_GetCmldsDefaultDs(), SES_PtpGetCmldsDefaultDs()

### Community 97 - "SES_GetCmldsLinkPortStatisticsDs_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ptp_cmlds_link_port_statistics_ds_t, SES_GetCmldsLinkPortStatisticsDs_non_blocking(), SES_MX_GetCmldsLinkPortStatisticsDs(), SES_PtpGetCmldsLinkPortStatisticsDs()

### Community 98 - "CCGetLearnModeNonBlocking"
Cohesion: 0.83
Nodes (4): CC_learningMode_t, CCGetLearnMode(), CCGetLearnModeNonBlocking(), CCMxGetLearnMode()

### Community 99 - "ccTimeSynchronization.c"
Cohesion: 0.05
Nodes (77): CC_ptpConfig_t, CCBoundaryClock1588(), CCOrdinaryClock1588GM(), CCPtpInstance802_1AS(), CCTransparentClock1588E2E(), CCGetPhyDelays(), TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t, TSN_ptp_cmlds_default_ds_t (+69 more)

### Community 100 - "CCGetPortMediaInterfaceNonBlocking"
Cohesion: 0.83
Nodes (4): CC_miiMode_t, CCGetPortMediaInterface(), CCGetPortMediaInterfaceNonBlocking(), CCMxGetPortMediaInterface()

### Community 101 - "SES_MX_MstpGetMstConfigId"
Cohesion: 1.00
Nodes (3): TSN_ieee802_dot1q_mstp_config_id_t, SES_MstpGetMstConfigId(), SES_MX_MstpGetMstConfigId()

### Community 102 - "CCMxGetPortRole"
Cohesion: 1.00
Nodes (3): TSN_ieee802_dot1q_mstp_port_role_t, CCMstpGetPortRole(), CCMxGetPortRole()

### Community 103 - "ccLogicalMac.c"
Cohesion: 0.31
Nodes (12): CC_logicalMacConfig_t, CC_logicalMacReturns_t, CC_mac_t, sesID_t, CCAddLogicalMac(), CCApplyForwardMask(), CCConfigureLogicalMacFrame(), CCDeleteLogicalMac() (+4 more)

### Community 104 - "CCMxGetLreProxyNodeEntry"
Cohesion: 1.00
Nodes (3): MIB_PRP_HSR_lreProxyNodeEntry_t, CCGetLreProxyNodeEntry(), CCMxGetLreProxyNodeEntry()

### Community 105 - "CCMxSetLreNodesTableClear"
Cohesion: 1.00
Nodes (3): MIB_PRP_HSR_nodesTblClr_t, CCMxSetLreNodesTableClear(), CCSetLreNodesTableClear()

### Community 110 - "RPC_cbFunc_tp"
Cohesion: 0.13
Nodes (28): RPC_GetReqBuf(), RPC_GetUniqueSequenceNumber(), RPC_cbFunc_tp, RPC_sem_t, SES_portTimer_t, SES_timer_t, SES_GetExtendedLookupEntryPortMap_non_blocking(), SES_GetInterfaces() (+20 more)

### Community 112 - "ETH_RxSesFramesByEtypeWrapper"
Cohesion: 0.67
Nodes (3): ETH_matchData_t, ETH_rxCallback_tp, ETH_RxSesFramesByEtypeWrapper()

## Ambiguous Edges - Review These
- `tShell0 restart` → `SPI transmit stack overflow`  [AMBIGUOUS]
  mdFiles/frerSpi_Issue.md · relation: conceptually_related_to

## Knowledge Gaps
- **14 isolated node(s):** `GetImageSize`, `ImageTransferStateMachine`, `build_merge`, `graphifyy`, `Graphify exports and benchmark` (+9 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **1 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **What is the exact relationship between `tShell0 restart` and `SPI transmit stack overflow`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **Why does `SES_PORT_WaitSemaphore()` connect `SES_PORT_WaitSemaphore` to `RPC_defines.h`, `SES_time_synchronization.c`, `RPC_ReturnPoolSem`, `sesID_t`, `SES_lldp.c`, `SES_psfp.c`, `SES_PORT_SPIDEV_interface.c`, `SES_switch.c`, `SES_ROUTE_api.c`, `SES_ROUTE_GetRemoteInterfaceIdxFromSesId`, `SES_vlan.c`, `SES_frer.c`, `SES_mrp.c`, `RPC_ReservePoolSem`, `SES_scheduled_traffic.c`, `SES_MX_MstpGetAdminP2pMacStatus`, `SES_SetStoreAndForwardMask_non_blocking`, `SES_PORT_SignalSemaphore`, `SMP_stack_api.c`, `SES_MX_MstpGetProtocolVersion`, `SES_prp_hsr.c`, `SES_sendlist.c`, `SES_firmware_update_control.c`, `SES_igmp.c`, `SES_ReadStaticTableEntry_non_blocking`, `PutMac`, `sesID_t`, `SES_frame_api.c`, `SES_GetRxDelay_non_blocking`, `TSN_ieee802_dot1q_mstp_bridge_identifier_t`, `SES_SetGpioDirection_non_blocking`, `SES_TimeTune_non_blocking`, `SES_ClearExtendedStatistics_non_blocking`, `SES_ClearStatistics_non_blocking`, `SES_GetPhyConfig_non_blocking`, `SES_MX_MstpGetPortRole`, `SES_GetSoftwareInterfaceStatistics_non_blocking`, `SES_GetGpioDriveStrength_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_GetPhyState_non_blocking`, `SES_GetPortMediaInterface_non_blocking`, `SES_GetCmldsDefaultDs_non_blocking`, `SES_GetCmldsLinkPortStatisticsDs_non_blocking`, `SES_MX_MstpGetMstConfigId`, `RPC_cbFunc_tp`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Why does `CCPortWaitSemaphore()` connect `CCPortWaitSemaphore` to `ccMrp.c`, `CC_mac_t`, `ccPreemption.c`, `ccPsfp.c`, `ccVlan.c`, `ccLldp.c`, `ccFrer.c`, `vxbCcTsnCommDrv.c`, `CCRouteGetRemoteInterfaceIdxFromSesId`, `ccRouteLibrary.h`, `ccMstp.c`, `ccSwitch.c`, `ccSwitchTime.c`, `ccFirmwareUpdateControl.c`, `ccDebug.h`, `ccScheduledTraffic.c`, `CCPortSignalSemaphore`, `CCSetGpioDirectionNonBlocking`, `ccPrpHsr.c`, `ccFrameApi.c`, `ccStream.c`, `sesID_t`, `CCRpcSendRequest`, `CCAddStaticTableEntryExNonBlocking`, `ccEvent.c`, `CCGetRxDelayNonBlocking`, `CCMxGetFirmwareInfo`, `TSN_ieee802_dot1q_mstp_bridge_identifier_t`, `RPC_sem_t`, `CCMxHsrStart`, `CCGetGpioDriveStrengthNonBlocking`, `CCClearExtendedStatisticsNonBlocking`, `CCGetPhyStateNonBlocking`, `CCGetPhyConfigNonBlocking`, `CCSetStoreAndForwardMaskNonBlocking`, `CCClearStatisticsNonBlocking`, `CCMxGetAdminP2pMacStatus`, `ccIgmp.c`, `CCMxGetProtocolVersion`, `CCMxGetCutThroughForward`, `CCGetLearnModeNonBlocking`, `ccTimeSynchronization.c`, `CCGetPortMediaInterfaceNonBlocking`, `CCMxGetPortRole`, `ccLogicalMac.c`, `CCMxGetLreProxyNodeEntry`, `CCMxSetLreNodesTableClear`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Why does `RPC_ReservePoolSem()` connect `RPC_ReservePoolSem` to `RPC_defines.h`, `SES_time_synchronization.c`, `RPC_ReturnPoolSem`, `sesID_t`, `SES_lldp.c`, `SES_PORT_WaitSemaphore`, `SES_psfp.c`, `SES_PORT_SPIDEV_interface.c`, `SES_switch.c`, `SES_ROUTE_api.c`, `SES_ROUTE_GetRemoteInterfaceIdxFromSesId`, `SES_vlan.c`, `SES_frer.c`, `SES_mrp.c`, `SES_scheduled_traffic.c`, `SES_MX_MstpGetAdminP2pMacStatus`, `SES_SetStoreAndForwardMask_non_blocking`, `SES_PORT_SignalSemaphore`, `SES_MX_MstpGetProtocolVersion`, `SES_prp_hsr.c`, `SES_sendlist.c`, `SES_igmp.c`, `SES_ReadStaticTableEntry_non_blocking`, `PutMac`, `sesID_t`, `SES_frame_api.c`, `SES_GetRxDelay_non_blocking`, `TSN_ieee802_dot1q_mstp_bridge_identifier_t`, `SES_SetGpioDirection_non_blocking`, `SES_TimeTune_non_blocking`, `SES_ClearExtendedStatistics_non_blocking`, `SES_ClearStatistics_non_blocking`, `SES_GetPhyConfig_non_blocking`, `SES_MX_MstpGetPortRole`, `SES_GetSoftwareInterfaceStatistics_non_blocking`, `SES_GetGpioDriveStrength_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_GetPhyState_non_blocking`, `SES_GetPortMediaInterface_non_blocking`, `SES_GetCmldsDefaultDs_non_blocking`, `SES_GetCmldsLinkPortStatisticsDs_non_blocking`, `SES_MX_MstpGetMstConfigId`, `RPC_cbFunc_tp`?**
  _High betweenness centrality (0.029) - this node is a cross-community bridge._
- **Are the 412 inferred relationships involving `SES_PORT_WaitSemaphore()` (e.g. with `SES_PORT_ETH_Init()` and `SES_PORT_ETH_Release()`) actually correct?**
  _`SES_PORT_WaitSemaphore()` has 412 INFERRED edges - model-reasoned connections that need verification._
- **Are the 393 inferred relationships involving `CCPortWaitSemaphore()` (e.g. with `CCEventCallback()` and `CCMxSubscribeEvent()`) actually correct?**
  _`CCPortWaitSemaphore()` has 393 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReservePoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReservePoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._