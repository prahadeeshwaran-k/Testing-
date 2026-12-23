# Graph Report - tsnv5  (2026-12-13)

## Corpus Check
- 302 files · ~562,462 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 3373 nodes · 17123 edges · 110 communities (105 shown, 5 thin omitted)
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
- RPC_SetDataStoreCommonFields
- RPC_ReturnPoolSem
- ccMstp.c
- SES_lldp.c
- SES_preemption.c
- ccPreemption.c
- ccPsfp.c
- SES_psfp.c
- ccVlan.c
- SES_PORT_SPIDEV_interface.c
- ccPrpHsr.c
- SES_switch.c
- ccLldp.c
- ccRpcDefines.h
- ccFrer.c
- SES_PORT_SignalSemaphore
- ccID_t
- SES_PORT_WaitSemaphore
- SES_frer.c
- vxbCcTsnCommDrv.c
- ccSwitch.c
- ccSmpStackApi.c
- RPC_SendRequest
- CCPortWaitSemaphore
- SES_mstp.c
- RPC_ProcessResponse
- ccID_t
- ccFirmwareUpdateControl.c
- main.c
- ccDebug.h
- SES_scheduled_traffic.c
- ccScheduledTraffic.c
- CCPortSignalSemaphore
- CC_gpioTimerSignal_t
- SES_MstpGetAdminP2pMacStatus_non_blocking
- SES_SetStoreAndForwardMask_non_blocking
- SMP_eth_fork.c
- SMP_stack_api.c
- SES_MstpSetProtocolVersion_non_blocking
- SES_logical_mac.c
- ccFrameApi.c
- RPC_sem_t
- ccSendList.c
- ccFirmwareUpdateExamples.c
- SES_SubscribeEvent_non_blocking
- CCRpcSendRequest
- SES_mrp.c
- SES_firmware_update_control.c
- SES_igmp.c
- CCMxAddStaticTableEntryEx
- SES_AddStaticTableEntryEx_non_blocking
- SES_AddStream_non_blocking
- Graphify
- SES_firmware_update_examples.c
- RPC_ReservePoolSem
- SES_frame_api.c
- ccEvent.c
- SES_GetRxDelay_non_blocking
- RPC_GetReqBufAndRespDataStore
- RPC_cbFunc_tp
- SES_MstpGetPortState_non_blocking
- ETH_GetPsfpStatsWrapper
- SES_SetGpioDirection_non_blocking
- CCMxPSFPGetStreamFilterStatus
- SES_MX_GetCmldsAsymmetryMeasurementModeDs
- SES_ClearExtendedStatistics_non_blocking
- ADIN6310 FRER v5 fix and v6 porting guide
- SES_ClearStatistics_non_blocking
- CCMxGetFirmwareInfo
- SES_GetPhyConfig_non_blocking
- SES_EventCallback
- ETH_GetPsfpStatsWrapper
- Put32
- SES_MX_GetCmldsLinkPortDs
- SES_MX_GetDefaultDs
- SES_MstpGetPortRole_non_blocking
- SES_MX_GetExternalPortConfigPortDs
- CCMxGetGpioDriveStrength
- SES_GetSoftwareInterfaceStatistics_non_blocking
- SES_GetGpioDriveStrength_non_blocking
- SES_MX_CreatePtpInstance
- SES_MX_GetPathTraceDs
- SES_MX_GetTimestampCorrectionPortDs
- SES_ReadDynamicTable_non_blocking
- SES_GetTimePropertiesDs_non_blocking
- CCMxPSFPGetStreamGateOperational
- ETH_RxSesFramesByEtypeWrapper
- SES_GetPhyState_non_blocking
- ccIgmp.c
- ETH_XmitFrameWrapper
- PRE_GetConfigWrapper
- SES_ROUTE_GetRemoteInterfaceIdxFromSesId
- PRE_GetStateWrapper
- ccTimeSynchronization.c
- SES_MstpGetMstConfigId_non_blocking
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

## Communities (110 total, 5 thin omitted)

### Community 0 - "ccMrp.c"
Cohesion: 0.15
Nodes (21): CC_mrpErrors_t, CC_mrpInstanceInfo_t, CC_mrpManagerInfo_t, CC_mrpPortInfo_t, CC_mrpStatistics_t, CCMrpClearDomainError(), CCMrpGetBestManagerInfo(), CCMrpGetDomainError() (+13 more)

### Community 1 - "RPC_defines.h"
Cohesion: 0.10
Nodes (6): ETH_frameData_t, ETH_XmitFrameWrapper(), TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, PRE_GetConfigWrapper(), PRE_GetStateWrapper()

### Community 2 - "SES_time_synchronization.c"
Cohesion: 0.07
Nodes (47): TSN_ptp_cmlds_default_ds_t, TSN_ptp_cmlds_link_port_statistics_ds_t, TSN_ptp_common_services_port_ds_t, TSN_ptp_current_ds_t, TSN_ptp_description_port_ds_t, TSN_ptp_init_cmlds_ds_t, TSN_ptp_parent_ds_t, TSN_ptp_port_ds_t (+39 more)

### Community 3 - "RPC_SetDataStoreCommonFields"
Cohesion: 0.07
Nodes (54): RPC_cbFunc_tp, RPC_SetDataStoreCommonFields(), SES_mac_t, SES_MstpEnableSpanningTreePort(), SES_MstpEnableSpanningTreePort_non_blocking(), SES_MstpForceBpduMigrationCheck(), SES_MstpForceBpduMigrationCheck_non_blocking(), SES_MstpGetAdminEdgePortStatus() (+46 more)

### Community 4 - "RPC_ReturnPoolSem"
Cohesion: 0.07
Nodes (101): RPC_ReturnPoolSem(), ccID_t, MIB_PRP_HSR_cutThrough_t, MIB_PRP_HSR_dupDiscard_t, MIB_PRP_HSR_lreNodesEntry_t, MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_lreProxyNodeEntry_t, MIB_PRP_HSR_lreStatistics_t (+93 more)

### Community 5 - "ccMstp.c"
Cohesion: 0.06
Nodes (144): Put8(), CC_mac_t, ccID_t, RPC_cbFunc_tp, RPC_sem_t, TSN_ieee802_dot1q_mstp_admin_p2p_t, TSN_ieee802_dot1q_mstp_bridge_identifier_t, TSN_ieee802_dot1q_mstp_config_id_t (+136 more)

### Community 6 - "SES_lldp.c"
Cohesion: 0.08
Nodes (87): ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, SES_LLDP_ClearRemoteStatistics(), SES_LLDP_ClearRemoteStatistics_non_blocking(), SES_LLDP_ClearRxStatistics(), SES_LLDP_ClearRxStatistics_non_blocking() (+79 more)

### Community 7 - "SES_preemption.c"
Cohesion: 0.09
Nodes (79): ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, SES_MX_PREEMPT_ClearStats(), SES_MX_PREEMPT_CollectStats() (+71 more)

### Community 8 - "ccPreemption.c"
Cohesion: 0.10
Nodes (75): CC_preemptionStats_t, CC_mac_t, ccID_t, RPC_cbFunc_tp, RPC_sem_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, CCMxPreemptClearStats() (+67 more)

### Community 9 - "ccPsfp.c"
Cohesion: 0.14
Nodes (53): CC_flowMeterStatus_t, CC_psfpStatsFilterMatchMeter_t, CC_psfpStatsFilterSdu_t, CC_psfpStatsGate_t, CC_streamGateStatus_t, CC_mac_t, ccID_t, RPC_cbFunc_tp (+45 more)

### Community 10 - "SES_psfp.c"
Cohesion: 0.10
Nodes (74): ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, TSN_ieee802_dot1q_stream_gate_oper_parameters_t (+66 more)

### Community 11 - "ccVlan.c"
Cohesion: 0.11
Nodes (70): CC_vlanMode_t, CC_vlanPortType_t, CC_mac_t, ccID_t, RPC_cbFunc_tp, RPC_sem_t, CCAddVlanPortRemapEntry(), CCAddVlanPortRemapEntryNonBlocking() (+62 more)

### Community 12 - "SES_PORT_SPIDEV_interface.c"
Cohesion: 0.05
Nodes (66): SES_PORT_Free(), SES_PORT_Malloc(), LogMessage(), SES_PORT_CreatePcapFile(), SES_PORT_LogHeaderlessMessage(), SES_PORT_LogMessage(), ApplyFilter(), SES_PORT_filterOperation_t (+58 more)

### Community 13 - "ccPrpHsr.c"
Cohesion: 0.06
Nodes (71): CC_mac_t, ccID_t, MIB_PRP_HSR_cutThrough_t, MIB_PRP_HSR_dupDiscard_t, MIB_PRP_HSR_lreNodesEntry_t, MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_lreProxyNodeEntry_t, MIB_PRP_HSR_lreStatistics_t (+63 more)

### Community 14 - "SES_switch.c"
Cohesion: 0.06
Nodes (57): SES_AddExtendedStaticRoute_IPv4TcpUdp(), SES_AddExtendedStaticRoute_IPv6TcpUdp(), SES_AddExtendedStaticRoute_Simple(), SES_AddStaticTableEntry(), SES_AddStaticTableEntry_non_blocking(), SES_FlushDynamicTable(), SES_FlushDynamicTable_non_blocking(), SES_FlushDynamicTableEx() (+49 more)

### Community 15 - "ccLldp.c"
Cohesion: 0.09
Nodes (60): CC_LLDP_adminConfig_t, CC_LLDP_localSystemData_t, CC_LLDP_remoteStatistics_t, CC_LLDP_rxStatistics_t, CC_LLDP_tlvIdentifier_t, CC_LLDP_tlvQueryIn_t, CC_LLDP_tlvQueryOut_t, CC_LLDP_txStatistics_t (+52 more)

### Community 17 - "ccFrer.c"
Cohesion: 0.14
Nodes (53): CC_dynTblVlanTagOp_t, CC_tagOperation_t, CC_timestampOperation_t, FrerConfig_t, CC_mac_t, ccID_t, RPC_cbFunc_tp, RPC_sem_t (+45 more)

### Community 18 - "SES_PORT_SignalSemaphore"
Cohesion: 0.09
Nodes (47): SES_PORT_DeleteSemaphore(), SES_PORT_SignalSemaphore(), AssembleMessage(), AttachEthSmpHeader(), AttachPad(), AttachSpiCommand(), AttachSpiSmpHeader(), ccID_t (+39 more)

### Community 19 - "ccID_t"
Cohesion: 0.07
Nodes (60): ccID_t, SES_mac_t, SES_CheckSecurityVersion(), SES_CheckSecurityVersion_non_blocking(), SES_GetCutThroughMinByteCount(), SES_GetCutThroughMinByteCount_non_blocking(), SES_GetLinkPartnerAutoNegStatus(), SES_GetLinkPartnerAutoNegStatus_non_blocking() (+52 more)

### Community 20 - "SES_PORT_WaitSemaphore"
Cohesion: 0.11
Nodes (76): SES_PORT_WaitSemaphore(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, SES_AddVlanPortRemapEntry(), SES_AddVlanPortRemapEntry_non_blocking(), SES_DeleteVlanPortRemapEntry() (+68 more)

### Community 21 - "SES_frer.c"
Cohesion: 0.16
Nodes (48): ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, TSN_ieee802Dot1cbFrer_t, TSN_ieee802Dot1cbMaskAndMatch_t, TSN_ieee802Dot1cbStream_t, CopyFrerAndStreamStructsIntoMessage() (+40 more)

### Community 22 - "vxbCcTsnCommDrv.c"
Cohesion: 0.15
Nodes (23): UINT32, UINT8, VXB_DEV_ID, vxbDpTsnAttach(), vxbDpTsnDetach(), vxbDpTsnProbe(), vxbDpTsnRead(), vxbDpTsnShow() (+15 more)

### Community 23 - "ccSwitch.c"
Cohesion: 0.04
Nodes (131): CC_dllMode_t, CC_dynTblEntry_t, CC_extendedStatistics_t, CC_interfaceDescriptor_t, CC_learningMode_t, CC_miiMode_t, CC_phyAction_t, CC_phyConfig_t (+123 more)

### Community 24 - "ccSmpStackApi.c"
Cohesion: 0.15
Nodes (22): CCImageTransferInit(), CCPortCreateSemaphore(), CCRouteInit(), CCRpcClientInit(), CCRpcInitApiSets(), CCSmpForkInit(), ccID_t, SMP_messageUrgency_t (+14 more)

### Community 25 - "RPC_SendRequest"
Cohesion: 0.12
Nodes (45): RPC_SendRequest(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, SES_MrpClearDomainError_non_blocking(), SES_MrpGetBestManagerInfo(), SES_MrpGetBestManagerInfo_non_blocking() (+37 more)

### Community 26 - "CCPortWaitSemaphore"
Cohesion: 0.03
Nodes (142): CC_logicalMacConfig_t, CC_logicalMacReturns_t, CC_streamDynTblSeqMgmt_t, CC_streamEntry_t, CC_mac_t, ccID_t, CCAddLogicalMac(), CCApplyForwardMask() (+134 more)

### Community 27 - "SES_mstp.c"
Cohesion: 0.08
Nodes (39): SES_MstpDeleteMstInstance(), SES_MstpDeleteMstInstance_non_blocking(), SES_MstpGetActiveMstiCount(), SES_MstpGetActiveMstiCount_non_blocking(), SES_MstpGetBridgeMaxAge(), SES_MstpGetBridgeMaxAge_non_blocking(), SES_MstpGetForwardDelay(), SES_MstpGetForwardDelay_non_blocking() (+31 more)

### Community 28 - "RPC_ProcessResponse"
Cohesion: 0.06
Nodes (47): Pull16(), Pull32(), Pull64(), ccID_t, RPC_whatData_t, SES_messageElement_t, RPC_ProcessResponse(), RPC_ResponseDataStoreFind() (+39 more)

### Community 29 - "ccID_t"
Cohesion: 0.11
Nodes (25): ccID_t, SES_MstpEnableSpanningTreeAllPorts(), SES_MstpEnableSpanningTreeAllPorts_non_blocking(), SES_MstpGetActiveVlansInMsti(), SES_MstpGetActiveVlansInMsti_non_blocking(), SES_MstpGetBridgeHelloTime(), SES_MstpGetBridgeHelloTime_non_blocking(), SES_MstpGetMaxHops() (+17 more)

### Community 30 - "ccFirmwareUpdateControl.c"
Cohesion: 0.06
Nodes (50): CC_fwUpdateInstance_t, CC_fwUpdateRequestSetup_tp, CC_fwUpdateStatusCallback_tp, Pull32(), ccID_t, CCEventSmpMsgCallback(), CC_getImgBlk_tp, ccID_t (+42 more)

### Community 31 - "main.c"
Cohesion: 0.06
Nodes (19): configure_adin6310_1_talker(), configure_adin6310_2_listener(), CCMstpExcludeVlanFromSpanningTree(), CCMstpStart(), CCTimeDisableDiagPulse(), CCTimeEnableDiagPulse(), CCSetVlanMode(), CC_imageType_t (+11 more)

### Community 32 - "ccDebug.h"
Cohesion: 0.15
Nodes (11): CCPortFree(), CCPortMalloc(), CCPortDeleteSemaphore(), ms_to_abs_timespec(), CC_PORT_intfType_t, CCPortSpiInit(), CCPortSpiRelease(), CCPortSpiSendMessage() (+3 more)

### Community 33 - "SES_scheduled_traffic.c"
Cohesion: 0.19
Nodes (37): PutBv(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, TSN_ieee802_dot1q_bridge_traffic_class_map_t, TSN_ieee802_dot1q_sched_gate_oper_parameters_t, TSN_ieee802_dot1q_sched_gate_parameters_t, TSN_ieee802_dot1q_sched_queue_max_sdu_table_t (+29 more)

### Community 34 - "ccScheduledTraffic.c"
Cohesion: 0.20
Nodes (36): CC_qbvStats_t, ccID_t, RPC_cbFunc_tp, RPC_sem_t, TSN_ieee802_dot1q_bridge_traffic_class_map_t, TSN_ieee802_dot1q_sched_gate_oper_parameters_t, TSN_ieee802_dot1q_sched_gate_parameters_t, TSN_ieee802_dot1q_sched_queue_max_sdu_table_t (+28 more)

### Community 36 - "CCPortSignalSemaphore"
Cohesion: 0.07
Nodes (56): CC_driverFunctions_t, CC_frameAttributes_t, CC_PORT_filterOperation_t, CCSmpForkRegisterEthertypeOnly(), CC_rxCallback_tp, CCRxStackProcessorFramesByEtype(), CCRxStackProcessorFramesByMac(), CCPortSignalSemaphore() (+48 more)

### Community 37 - "CC_gpioTimerSignal_t"
Cohesion: 0.28
Nodes (13): CC_gpioConfig_t, CC_gpioOutputLevel_t, CC_gpioTimerConfig_t, CC_gpioTimerSignal_t, CCGetGpioTimerConfig(), CCMxGetGpioTimerConfig(), CCMxSetGpioDirection(), CCMxSetGpioOut() (+5 more)

### Community 38 - "SES_MstpGetAdminP2pMacStatus_non_blocking"
Cohesion: 0.48
Nodes (7): TSN_ieee802_dot1q_mstp_admin_p2p_t, SES_MstpGetAdminP2pMacStatus(), SES_MstpGetAdminP2pMacStatus_non_blocking(), SES_MstpSetAdminP2pMac(), SES_MstpSetAdminP2pMac_non_blocking(), SES_MX_MstpGetAdminP2pMacStatus(), SES_MX_MstpSetAdminP2pMac()

### Community 39 - "SES_SetStoreAndForwardMask_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetStoreAndForwardMask(), SES_GetStoreAndForwardMask_non_blocking(), SES_MX_GetStoreAndForwardMask(), SES_MX_SetStoreAndForwardMask(), SES_SetStoreAndForwardMask(), SES_SetStoreAndForwardMask_non_blocking(), SES_queueFrameSwitching_t

### Community 40 - "SMP_eth_fork.c"
Cohesion: 0.12
Nodes (22): SES_matchData_t, SES_rxCallback_tp, SMP_ForkRegisterEthertype(), SMP_ForkRegisterEthertypeOnly(), SMP_ForkRegisterMAC(), SMP_ForkRemoveEtype(), SMP_ForkRemoveMAC(), ccID_t (+14 more)

### Community 41 - "SMP_stack_api.c"
Cohesion: 0.15
Nodes (24): SES_PORT_CreateSemaphore(), RPC_ClientInit(), RPC_InitApiSets(), SES_ROUTE_Init(), SES_ImageTransferInit(), SES_Init(), SMP_ForkInit(), ccID_t (+16 more)

### Community 42 - "SES_MstpSetProtocolVersion_non_blocking"
Cohesion: 0.48
Nodes (7): TSN_ieee802_dot1q_mstp_protocol_version_t, SES_MstpGetProtocolVersion(), SES_MstpGetProtocolVersion_non_blocking(), SES_MstpSetProtocolVersion(), SES_MstpSetProtocolVersion_non_blocking(), SES_MX_MstpGetProtocolVersion(), SES_MX_MstpSetProtocolVersion()

### Community 43 - "SES_logical_mac.c"
Cohesion: 0.27
Nodes (19): PutMac(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, SES_AddLogicalMac(), SES_AddLogicalMac_non_blocking(), SES_ApplyForwardMask() (+11 more)

### Community 44 - "ccFrameApi.c"
Cohesion: 0.21
Nodes (17): CC_transmitFrameData_t, CC_matchData_t, CC_rxCallback_tp, ccID_t, CCMxRxSesFramesByEtype(), CCMxRxSesFramesByEtypeOnly(), CCMxRxSesFramesByMac(), CCMxXmitFrame() (+9 more)

### Community 45 - "RPC_sem_t"
Cohesion: 0.15
Nodes (13): RPC_sem_t, SES_MstpGetBridgeForwardDelay(), SES_MstpGetBridgeForwardDelay_non_blocking(), SES_MstpGetPortPathCost(), SES_MstpGetPortPathCost_non_blocking(), SES_MstpSetAutoIsolatePort(), SES_MstpSetAutoIsolatePort_non_blocking(), SES_MstpSetRestrictedRole() (+5 more)

### Community 46 - "ccSendList.c"
Cohesion: 0.12
Nodes (11): CCAddFrameToSublist(), CCRegisterFrame(), CCSendListCreate(), CCSendListStart(), CCStopRegisteredFrame(), CCSublistCreate(), CCUpdateRegisteredFrame(), CCAddStreamBlock() (+3 more)

### Community 47 - "ccFirmwareUpdateExamples.c"
Cohesion: 0.23
Nodes (13): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), CC_getImgBlk_tp, CC_imageType_t, CCImageLoadFromFileSetup() (+5 more)

### Community 48 - "SES_SubscribeEvent_non_blocking"
Cohesion: 0.40
Nodes (10): ccID_t, RPC_cbFunc_tp, RPC_sem_t, GetEventCallbackIndex(), SES_EventCallback(), SES_MX_SubscribeEvent(), SES_SubscribeEvent(), SES_SubscribeEvent_non_blocking() (+2 more)

### Community 49 - "CCRpcSendRequest"
Cohesion: 0.06
Nodes (228): Put16(), Put32(), Put64(), PutBv(), PutMac(), PutPad16(), PutPad8(), RPC_cbFunc_tp (+220 more)

### Community 50 - "SES_mrp.c"
Cohesion: 0.07
Nodes (25): SES_MrpClearDomainError(), SES_MrpResetRoundTripDelays(), SES_MrpStart(), SES_MrpVerifyEnabled(), SES_AddFrameToSublist(), SES_RegisterFrame(), SES_SendListCreate(), SES_SendListStart() (+17 more)

### Community 51 - "SES_firmware_update_control.c"
Cohesion: 0.23
Nodes (19): ccID_t, CalculateFwUpdateBytes(), GetImageSize(), HandleProgrammingMessage(), HandleTransferStage(), HandleUploadState(), ImageRequestResponse(), ImageTransferStateMachine() (+11 more)

### Community 52 - "SES_igmp.c"
Cohesion: 0.25
Nodes (19): ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_IgmpDisable(), SES_IgmpDisable_non_blocking(), SES_IgmpEnable(), SES_IgmpEnable_non_blocking(), SES_IgmpGetStatus() (+11 more)

### Community 53 - "CCMxAddStaticTableEntryEx"
Cohesion: 0.67
Nodes (6): CC_dynTblLookup_t, CC_dynTblSeqMgmt_t, CCAddStaticTableEntryEx(), CCMxAddStaticTableEntryEx(), CCMxReadStaticTableEntry(), CCReadStaticTableEntry()

### Community 54 - "SES_AddStaticTableEntryEx_non_blocking"
Cohesion: 0.57
Nodes (8): SES_AddStaticTableEntryEx(), SES_AddStaticTableEntryEx_non_blocking(), SES_MX_AddStaticTableEntryEx(), SES_MX_ReadStaticTableEntry(), SES_ReadStaticTableEntry(), SES_ReadStaticTableEntry_non_blocking(), SES_dynTblLookup_t, SES_dynTblSeqMgmt_t

### Community 55 - "SES_AddStream_non_blocking"
Cohesion: 0.24
Nodes (19): ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_AddStream(), SES_AddStream_non_blocking(), SES_AddStreamBlock_non_blocking(), SES_MX_AddStream(), SES_MX_AddStreamBlock() (+11 more)

### Community 56 - "Graphify"
Cohesion: 0.16
Nodes (18): Graph-first repository workflow, Folder watcher, URL ingestion, Graphify exports and benchmark, Semantic extraction specification, Stable node IDs, Cross-repository graph merge, Post-commit hook (+10 more)

### Community 57 - "SES_firmware_update_examples.c"
Cohesion: 0.21
Nodes (14): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), FILE, CloseFiles(), GetBlockSize() (+6 more)

### Community 58 - "RPC_ReservePoolSem"
Cohesion: 0.14
Nodes (33): RPC_sem_t, RPC_ReservePoolSem(), SES_MX_FrerGetSequenceRecoveryStatistics(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_AddFrameToSublist_non_blocking(), SES_MX_AddFrameToSublist() (+25 more)

### Community 59 - "SES_frame_api.c"
Cohesion: 0.14
Nodes (34): SES_PORT_filterOperation_t, SES_ROUTE_UpdateFilterAllInterfaces(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, SES_matchData_t, SES_rxCallback_tp, SES_GetCollectorQueuePriority() (+26 more)

### Community 60 - "ccEvent.c"
Cohesion: 0.19
Nodes (17): CC_eventCallback_tp, CC_eventId_t, Pull16(), Pull64(), ccID_t, RPC_cbFunc_tp, RPC_sem_t, CCEventCallback() (+9 more)

### Community 61 - "SES_GetRxDelay_non_blocking"
Cohesion: 0.26
Nodes (13): SES_GetRxDelay(), SES_GetRxDelay_non_blocking(), SES_GetTxDelay(), SES_GetTxDelay_non_blocking(), SES_MX_GetRxDelay(), SES_MX_GetTxDelay(), SES_MX_SetRxDelay(), SES_MX_SetTxDelay() (+5 more)

### Community 62 - "RPC_GetReqBufAndRespDataStore"
Cohesion: 0.08
Nodes (32): Put8(), RPC_responseDataDescriptor_t, RPC_GetReqBufAndRespDataStore(), RPC_ResponseDataStoreFindFirstFree(), SES_FrerGetSequenceRecoveryStatistics_non_blocking(), SES_MstpCreateMstInstance(), SES_MstpCreateMstInstance_non_blocking(), SES_MstpGetBridgePriority() (+24 more)

### Community 63 - "RPC_cbFunc_tp"
Cohesion: 0.20
Nodes (17): RPC_cbFunc_tp, TSN_ieee802_dot1q_mstp_bridge_identifier_t, SES_MstpExcludeVlanFromSpanningTree(), SES_MstpExcludeVlanFromSpanningTree_non_blocking(), SES_MstpGetBridgeId(), SES_MstpGetBridgeId_non_blocking(), SES_MstpGetCistRootId(), SES_MstpGetCistRootId_non_blocking() (+9 more)

### Community 64 - "SES_MstpGetPortState_non_blocking"
Cohesion: 0.33
Nodes (7): TSN_ieee802_dot1q_mstp_port_state_t, SES_MstpGetPortId(), SES_MstpGetPortId_non_blocking(), SES_MstpGetPortState(), SES_MstpGetPortState_non_blocking(), SES_MX_MstpGetPortId(), SES_MX_MstpGetPortState()

### Community 65 - "ETH_GetPsfpStatsWrapper"
Cohesion: 0.18
Nodes (11): ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t, ETH_psfpStatsFilterSdu_t, ETH_psfpStatsGate_t, ETH_streamGateStatus_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t (+3 more)

### Community 66 - "SES_SetGpioDirection_non_blocking"
Cohesion: 0.27
Nodes (16): SES_GetGpioTimerConfig(), SES_GetGpioTimerConfig_non_blocking(), SES_MX_GetGpioTimerConfig(), SES_MX_SetGpioDirection(), SES_MX_SetGpioOut(), SES_MX_SetGpioTimerConfig(), SES_SetGpioDirection(), SES_SetGpioDirection_non_blocking() (+8 more)

### Community 67 - "CCMxPSFPGetStreamFilterStatus"
Cohesion: 0.53
Nodes (6): CC_streamFilterStatus_t, TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t, CCMxPSFPGetStreamFilterStatus(), CCMxPSFPSetStreamFilterActive(), CCPSFPGetStreamFilterStatus(), CCPSFPSetStreamFilterActive()

### Community 68 - "SES_MX_GetCmldsAsymmetryMeasurementModeDs"
Cohesion: 0.60
Nodes (5): TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t, SES_MX_GetCmldsAsymmetryMeasurementModeDs(), SES_MX_SetCmldsAsymmetryMeasurementModeDs(), SES_PtpGetCmldsAsymmetryMeasurementModeDs(), SES_PtpSetCmldsAsymmetryMeasurementModeDs()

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
Cohesion: 0.36
Nodes (8): CCMxDecodeAppInfo(), CC_appInfo_t, CCCheckFirmwareVersion(), CC_appInfo_t, CCGetBootloaderFirmwareInfo(), CCGetFirmwareInfo(), CCMxGetFirmwareInfo(), ccPrintFirmwareDetails()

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
Nodes (34): Put16(), Put32(), Put64(), PutPad16(), PutPad8(), ccID_t, RPC_cbFunc_tp, RPC_sem_t (+26 more)

### Community 77 - "SES_MX_GetCmldsLinkPortDs"
Cohesion: 0.60
Nodes (5): TSN_ptp_cmlds_link_port_ds_t, SES_MX_GetCmldsLinkPortDs(), SES_MX_SetCmldsLinkPortDs(), SES_PtpGetCmldsLinkPortDs(), SES_PtpSetCmldsLinkPortDs()

### Community 78 - "SES_MX_GetDefaultDs"
Cohesion: 0.60
Nodes (5): TSN_ptp_default_ds_t, SES_MX_GetDefaultDs(), SES_MX_SetDefaultDs(), SES_PtpGetDefaultDs(), SES_PtpSetDefaultDs()

### Community 79 - "SES_MstpGetPortRole_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ieee802_dot1q_mstp_port_role_t, SES_MstpGetPortRole(), SES_MstpGetPortRole_non_blocking(), SES_MX_MstpGetPortRole()

### Community 80 - "SES_MX_GetExternalPortConfigPortDs"
Cohesion: 0.60
Nodes (5): TSN_ptp_external_port_config_port_ds_t, SES_MX_GetExternalPortConfigPortDs(), SES_MX_SetExternalPortConfigPortDs(), SES_PtpGetExternalPortConfigPortDs(), SES_PtpSetExternalPortConfigPortDs()

### Community 81 - "CCMxGetGpioDriveStrength"
Cohesion: 0.67
Nodes (7): CC_driveStrength_t, CC_gpioSignal_t, CC_typeDriveSignal_t, CCGetGpioDriveStrength(), CCMxGetGpioDriveStrength(), CCMxSetGpioDriveStrength(), CCSetGpioDriveStrength()

### Community 82 - "SES_GetSoftwareInterfaceStatistics_non_blocking"
Cohesion: 0.80
Nodes (5): SES_GetSoftwareInterfaceStatistics(), SES_GetSoftwareInterfaceStatistics_non_blocking(), SES_MX_GetSoftwareInterfaceStatistics(), SES_ethStatistics_t, SES_spiStatistics_t

### Community 83 - "SES_GetGpioDriveStrength_non_blocking"
Cohesion: 0.61
Nodes (9): SES_GetGpioDriveStrength(), SES_GetGpioDriveStrength_non_blocking(), SES_MX_GetGpioDriveStrength(), SES_MX_SetGpioDriveStrength(), SES_SetGpioDriveStrength(), SES_SetGpioDriveStrength_non_blocking(), SES_driveStrength_t, SES_gpioSignal_t (+1 more)

### Community 84 - "SES_MX_CreatePtpInstance"
Cohesion: 0.83
Nodes (4): TSN_ptp_init_instance_ds_t, TSN_ptp_instance_type_t, SES_MX_CreatePtpInstance(), SES_PtpCreatePtpInstance()

### Community 85 - "SES_MX_GetPathTraceDs"
Cohesion: 0.60
Nodes (5): TSN_ptp_path_trace_ds_t, SES_MX_GetPathTraceDs(), SES_MX_SetPathTraceDs(), SES_PtpGetPathTraceDs(), SES_PtpSetPathTraceDs()

### Community 86 - "SES_MX_GetTimestampCorrectionPortDs"
Cohesion: 0.60
Nodes (5): TSN_ptp_timestamp_correction_port_ds_t, SES_MX_GetTimestampCorrectionPortDs(), SES_MX_SetTimestampCorrectionPortDs(), SES_PtpGetTimestampCorrectionPortDs(), SES_PtpSetTimestampCorrectionPortDs()

### Community 87 - "SES_ReadDynamicTable_non_blocking"
Cohesion: 0.83
Nodes (4): SES_MX_ReadDynamicTable(), SES_ReadDynamicTable(), SES_ReadDynamicTable_non_blocking(), SES_dynTblEntry_t

### Community 88 - "SES_GetTimePropertiesDs_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ptp_time_properties_ds_t, SES_GetTimePropertiesDs_non_blocking(), SES_MX_GetTimePropertiesDs(), SES_PtpGetTimePropertiesDs()

### Community 89 - "CCMxPSFPGetStreamGateOperational"
Cohesion: 0.83
Nodes (4): TSN_ieee802_dot1q_stream_gate_oper_parameters_t, TSN_ieee802_dot1q_types_port_number_t, CCMxPSFPGetStreamGateOperational(), CCPSFPGetStreamGateOperational()

### Community 90 - "ETH_RxSesFramesByEtypeWrapper"
Cohesion: 0.67
Nodes (3): ETH_matchData_t, ETH_rxCallback_tp, ETH_RxSesFramesByEtypeWrapper()

### Community 91 - "SES_GetPhyState_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetPhyState(), SES_GetPhyState_non_blocking(), SES_MX_GetPhyState(), SES_MX_SetPhyState(), SES_SetPhyState(), SES_SetPhyState_non_blocking(), SES_phyAction_t

### Community 92 - "ccIgmp.c"
Cohesion: 0.25
Nodes (12): CC_igmpStatus_t, ccID_t, CCIgmpDisable(), CCIgmpEnable(), CCIgmpGetStatus(), CCIgmpSetGroupTimeout(), CCIgmpSetRouterTimeout(), CCMxIgmpDisable() (+4 more)

### Community 95 - "SES_ROUTE_GetRemoteInterfaceIdxFromSesId"
Cohesion: 0.26
Nodes (12): SES_ROUTE_GetRemoteInterfaceIdxFromSesId(), SES_portTimer_t, SES_timer_t, SES_GetPortMediaInterface(), SES_GetPortMediaInterface_non_blocking(), SES_MX_GetPortMediaInterface(), SES_MX_Set1588Timer(), SES_MX_SetPortTimer() (+4 more)

### Community 99 - "ccTimeSynchronization.c"
Cohesion: 0.05
Nodes (92): CC_ptpConfig_t, CCBoundaryClock1588(), CCOrdinaryClock1588GM(), CCPtpInstance802_1AS(), CCTransparentClock1588E2E(), CCGetPhyDelays(), ccID_t, TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t (+84 more)

### Community 101 - "SES_MstpGetMstConfigId_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ieee802_dot1q_mstp_config_id_t, SES_MstpGetMstConfigId(), SES_MstpGetMstConfigId_non_blocking(), SES_MX_MstpGetMstConfigId()

### Community 110 - "RPC_cbFunc_tp"
Cohesion: 0.16
Nodes (22): RPC_GetReqBuf(), RPC_GetUniqueSequenceNumber(), RPC_cbFunc_tp, RPC_sem_t, SES_GetExtendedLookupEntryPortMap_non_blocking(), SES_GetInterfaces(), SES_GetInterfaces_non_blocking(), SES_GetLearnMode() (+14 more)

### Community 112 - "ETH_RxSesFramesByEtypeWrapper"
Cohesion: 0.67
Nodes (3): ETH_matchData_t, ETH_rxCallback_tp, ETH_RxSesFramesByEtypeWrapper()

## Ambiguous Edges - Review These
- `tShell0 restart` → `SPI transmit stack overflow`  [AMBIGUOUS]
  mdFiles/frerSpi_Issue.md · relation: conceptually_related_to

## Knowledge Gaps
- **14 isolated node(s):** `GetImageSize`, `ImageTransferStateMachine`, `build_merge`, `graphifyy`, `Graphify exports and benchmark` (+9 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **5 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **What is the exact relationship between `tShell0 restart` and `SPI transmit stack overflow`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **Why does `SES_PORT_WaitSemaphore()` connect `SES_PORT_WaitSemaphore` to `SES_time_synchronization.c`, `RPC_SetDataStoreCommonFields`, `RPC_ReturnPoolSem`, `SES_lldp.c`, `SES_preemption.c`, `SES_psfp.c`, `SES_PORT_SPIDEV_interface.c`, `SES_switch.c`, `SES_PORT_SignalSemaphore`, `ccID_t`, `SES_frer.c`, `RPC_SendRequest`, `SES_mstp.c`, `RPC_ProcessResponse`, `ccID_t`, `SES_scheduled_traffic.c`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_SetStoreAndForwardMask_non_blocking`, `SMP_eth_fork.c`, `SMP_stack_api.c`, `SES_MstpSetProtocolVersion_non_blocking`, `SES_logical_mac.c`, `RPC_sem_t`, `SES_SubscribeEvent_non_blocking`, `SES_firmware_update_control.c`, `SES_igmp.c`, `SES_AddStaticTableEntryEx_non_blocking`, `SES_AddStream_non_blocking`, `RPC_ReservePoolSem`, `SES_frame_api.c`, `SES_GetRxDelay_non_blocking`, `RPC_GetReqBufAndRespDataStore`, `RPC_cbFunc_tp`, `SES_MstpGetPortState_non_blocking`, `SES_SetGpioDirection_non_blocking`, `SES_MX_GetCmldsAsymmetryMeasurementModeDs`, `SES_ClearExtendedStatistics_non_blocking`, `SES_ClearStatistics_non_blocking`, `SES_GetPhyConfig_non_blocking`, `SES_MX_GetCmldsLinkPortDs`, `SES_MX_GetDefaultDs`, `SES_MstpGetPortRole_non_blocking`, `SES_MX_GetExternalPortConfigPortDs`, `SES_GetSoftwareInterfaceStatistics_non_blocking`, `SES_GetGpioDriveStrength_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_MX_GetPathTraceDs`, `SES_MX_GetTimestampCorrectionPortDs`, `SES_ReadDynamicTable_non_blocking`, `SES_GetTimePropertiesDs_non_blocking`, `SES_GetPhyState_non_blocking`, `SES_ROUTE_GetRemoteInterfaceIdxFromSesId`, `SES_MstpGetMstConfigId_non_blocking`, `RPC_cbFunc_tp`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Why does `CCPortWaitSemaphore()` connect `CCPortWaitSemaphore` to `ccMrp.c`, `ccMstp.c`, `ccPreemption.c`, `ccPsfp.c`, `ccVlan.c`, `ccPrpHsr.c`, `ccLldp.c`, `ccFrer.c`, `vxbCcTsnCommDrv.c`, `ccSwitch.c`, `ccSmpStackApi.c`, `ccFirmwareUpdateControl.c`, `ccDebug.h`, `ccScheduledTraffic.c`, `CCPortSignalSemaphore`, `CC_gpioTimerSignal_t`, `ccFrameApi.c`, `CCRpcSendRequest`, `CCMxAddStaticTableEntryEx`, `ccEvent.c`, `CCMxPSFPGetStreamFilterStatus`, `CCMxGetFirmwareInfo`, `CCMxGetGpioDriveStrength`, `CCMxPSFPGetStreamGateOperational`, `ccIgmp.c`, `ccTimeSynchronization.c`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Why does `RPC_ReservePoolSem()` connect `RPC_ReservePoolSem` to `SES_time_synchronization.c`, `RPC_SetDataStoreCommonFields`, `RPC_ReturnPoolSem`, `SES_lldp.c`, `SES_preemption.c`, `SES_psfp.c`, `SES_switch.c`, `SES_PORT_SignalSemaphore`, `ccID_t`, `SES_PORT_WaitSemaphore`, `SES_frer.c`, `RPC_SendRequest`, `SES_mstp.c`, `RPC_ProcessResponse`, `ccID_t`, `SES_scheduled_traffic.c`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_SetStoreAndForwardMask_non_blocking`, `SES_MstpSetProtocolVersion_non_blocking`, `SES_logical_mac.c`, `RPC_sem_t`, `SES_SubscribeEvent_non_blocking`, `SES_igmp.c`, `SES_AddStaticTableEntryEx_non_blocking`, `SES_AddStream_non_blocking`, `SES_frame_api.c`, `SES_GetRxDelay_non_blocking`, `RPC_GetReqBufAndRespDataStore`, `RPC_cbFunc_tp`, `SES_MstpGetPortState_non_blocking`, `SES_SetGpioDirection_non_blocking`, `SES_MX_GetCmldsAsymmetryMeasurementModeDs`, `SES_ClearExtendedStatistics_non_blocking`, `SES_ClearStatistics_non_blocking`, `SES_GetPhyConfig_non_blocking`, `SES_MX_GetCmldsLinkPortDs`, `SES_MX_GetDefaultDs`, `SES_MstpGetPortRole_non_blocking`, `SES_MX_GetExternalPortConfigPortDs`, `SES_GetSoftwareInterfaceStatistics_non_blocking`, `SES_GetGpioDriveStrength_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_MX_GetPathTraceDs`, `SES_MX_GetTimestampCorrectionPortDs`, `SES_ReadDynamicTable_non_blocking`, `SES_GetTimePropertiesDs_non_blocking`, `SES_GetPhyState_non_blocking`, `SES_ROUTE_GetRemoteInterfaceIdxFromSesId`, `SES_MstpGetMstConfigId_non_blocking`, `RPC_cbFunc_tp`?**
  _High betweenness centrality (0.029) - this node is a cross-community bridge._
- **Are the 412 inferred relationships involving `SES_PORT_WaitSemaphore()` (e.g. with `SES_PORT_ETH_Init()` and `SES_PORT_ETH_Release()`) actually correct?**
  _`SES_PORT_WaitSemaphore()` has 412 INFERRED edges - model-reasoned connections that need verification._
- **Are the 393 inferred relationships involving `CCPortWaitSemaphore()` (e.g. with `CCEventCallback()` and `CCMxSubscribeEvent()`) actually correct?**
  _`CCPortWaitSemaphore()` has 393 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReservePoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReservePoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._