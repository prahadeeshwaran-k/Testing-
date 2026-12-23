# Graph Report - tsnv5  (2026-12-12)

## Corpus Check
- 302 files · ~567,104 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 3363 nodes · 17111 edges · 94 communities (90 shown, 4 thin omitted)
- Extraction: 61% EXTRACTED · 39% INFERRED · 0% AMBIGUOUS · INFERRED: 6675 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `2f30400f`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- CCRpcSendRequest
- RPC_defines.h
- RPC_GetReqBufAndRespDataStore
- SES_switch.c
- RPC_SetDataStoreCommonFields
- ccTimeSynchronization.c
- RPC_ReturnPoolSem
- SES_preemption.c
- ccPreemption.c
- ccPsfp.c
- SES_psfp.c
- ccVlan.c
- SES_PORT_SPIDEV_interface.c
- ccPrpHsr.c
- SES_ROUTE_GetRemoteInterfaceIdxFromSesId
- ccLldp.c
- ccRpcDefines.h
- ccFrer.c
- SES_ROUTE_api.c
- ccPortSpiDevInterface.c
- SES_vlan.c
- SES_frer.c
- CCPortWaitSemaphore
- ccSwitch.c
- SES_frame_api.c
- SES_PORT_WaitSemaphore
- ccMstp.c
- SES_mstp.c
- SES_mac_t
- CCMxGetFirmwareInfo
- CCRpcProcessResponse
- ccInterfaceManagement.h
- SES_stream.c
- SES_scheduled_traffic.c
- ccScheduledTraffic.c
- CCPortSignalSemaphore
- SES_RxSesFramesByEtype_non_blocking
- RPC_cbFunc_tp
- RPC_SendRequest
- SES_PORT_SignalSemaphore
- SMP_stack_api.c
- SES_GetRxDelay_non_blocking
- Put32
- ccSmpStackApi.c
- CCSetPortTimerNonBlocking
- ccMrp.c
- ccFirmwareUpdateControl.c
- RPC_sem_t
- ccLogicalMac.c
- SES_logical_mac.c
- SES_firmware_update_control.c
- RPC_ReservePoolSem
- vxbCcTsnCommDrv.c
- SES_AddStaticTableEntryEx_non_blocking
- SES_MstpGetAdminP2pMacStatus_non_blocking
- Graphify
- SES_firmware_update_examples.c
- SES_ClearStatistics_non_blocking
- SES_GetPhyConfig_non_blocking
- SES_GetPhyState_non_blocking
- SES_GetSoftwareInterfaceStatistics_non_blocking
- SES_GetLearnMode_non_blocking
- TSN_ieee802_dot1q_mstp_bridge_identifier_t
- SES_GetPortMediaInterface_non_blocking
- SES_psfp_data.c
- SES_SetGpioDirection_non_blocking
- SES_switch_time.c
- SES_ReadDynamicTable_non_blocking
- ETH_XmitFrameWrapper
- ADIN6310 FRER v5 fix and v6 porting guide
- PRE_GetStateWrapper
- SES_sendlist.c
- ccEvent.c
- SES_EventCallback
- ETH_GetPsfpStatsWrapper
- CCGetGpioDriveStrengthNonBlocking
- CCReadStaticTableEntryNonBlocking
- SES_MstpSetProtocolVersion_non_blocking
- SES_GetGpioDriveStrength_non_blocking
- SES_MstpGetMstConfigId_non_blocking
- SES_MstpGetPortState_non_blocking
- ETH_RxSesFramesByEtypeWrapper
- ETH_RxSesFramesByEtypeWrapper
- GetImageSize
- PRE_GetConfigWrapper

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
- `SPI transmit stack overflow` --conceptually_related_to--> `tShell0 restart`  [AMBIGUOUS]
  mdFiles/frerSpi_Issue.md → log.txt
- `CCPortSpiSendMessage()` --calls--> `sysCcTsnXfer()`  [INFERRED]
  lib/src/ccPortSpiDevInterface.c → drv/src/vxbCcTsnCommLib.c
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

## Communities (94 total, 4 thin omitted)

### Community 0 - "CCRpcSendRequest"
Cohesion: 0.08
Nodes (184): Put16(), Put32(), Put64(), Put8(), PutBv(), PutMac(), PutPad16(), PutPad8() (+176 more)

### Community 1 - "RPC_defines.h"
Cohesion: 0.06
Nodes (31): Pull32(), ETH_frameData_t, ETH_XmitFrameWrapper(), sesID_t, SES_Frer_SmpMsgCallback(), sesID_t, SES_Igmp_SmpMsgCallback(), sesID_t (+23 more)

### Community 2 - "RPC_GetReqBufAndRespDataStore"
Cohesion: 0.06
Nodes (122): Put16(), Put64(), PutPad16(), PutPad8(), RPC_GetReqBufAndRespDataStore(), SES_PREEMPT_SetConfig_non_blocking(), SES_PSFP_GetFlowMeterStatus_non_blocking(), SES_PSFP_SetFlowMeterActive_non_blocking() (+114 more)

### Community 3 - "SES_switch.c"
Cohesion: 0.07
Nodes (61): sesID_t, SES_AddExtendedStaticRoute_IPv4TcpUdp(), SES_AddExtendedStaticRoute_IPv6TcpUdp(), SES_AddExtendedStaticRoute_Simple(), SES_AddStaticTableEntry(), SES_AddStaticTableEntry_non_blocking(), SES_FlushDynamicTable(), SES_FlushDynamicTable_non_blocking() (+53 more)

### Community 4 - "RPC_SetDataStoreCommonFields"
Cohesion: 0.06
Nodes (102): RPC_cbFunc_tp, RPC_SetDataStoreCommonFields(), MIB_PRP_HSR_cutThrough_t, MIB_PRP_HSR_dupDiscard_t, MIB_PRP_HSR_lreNodesEntry_t, MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_lreProxyNodeEntry_t, MIB_PRP_HSR_lreStatistics_t (+94 more)

### Community 5 - "ccTimeSynchronization.c"
Cohesion: 0.05
Nodes (84): CC_portInit_t, CC_ptpConfig_t, CCBoundaryClock1588(), CCOrdinaryClock1588GM(), CCPtpInstance802_1AS(), CCTransparentClock1588E2E(), CCGetPhyDelays(), CCInitializePorts() (+76 more)

### Community 6 - "RPC_ReturnPoolSem"
Cohesion: 0.09
Nodes (88): RPC_ReturnPoolSem(), RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_LLDP_ClearRemoteStatistics(), SES_LLDP_ClearRemoteStatistics_non_blocking(), SES_LLDP_ClearRxStatistics() (+80 more)

### Community 7 - "SES_preemption.c"
Cohesion: 0.09
Nodes (78): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, SES_MX_PREEMPT_ClearStats(), SES_MX_PREEMPT_CollectStats() (+70 more)

### Community 8 - "ccPreemption.c"
Cohesion: 0.10
Nodes (76): CC_preemptionStats_t, CC_mac_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, CCMxPreemptClearStats() (+68 more)

### Community 9 - "ccPsfp.c"
Cohesion: 0.10
Nodes (73): CC_flowMeterStatus_t, CC_psfpStatsFilterMatchMeter_t, CC_psfpStatsFilterSdu_t, CC_psfpStatsGate_t, CC_streamFilterStatus_t, CC_streamGateStatus_t, CC_mac_t, RPC_cbFunc_tp (+65 more)

### Community 10 - "SES_psfp.c"
Cohesion: 0.10
Nodes (72): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, TSN_ieee802_dot1q_stream_gate_oper_parameters_t (+64 more)

### Community 11 - "ccVlan.c"
Cohesion: 0.11
Nodes (50): CC_vlanMode_t, CC_vlanPortType_t, CC_mac_t, sesID_t, CCAddVlanPortRemapEntry(), CCDeleteVlanPortRemapEntry(), CCDisableVlanRxPcpRemap(), CCEnableVlanRxPcpRemap() (+42 more)

### Community 12 - "SES_PORT_SPIDEV_interface.c"
Cohesion: 0.05
Nodes (67): SES_PORT_Free(), SES_PORT_Malloc(), LogMessage(), SES_PORT_CreatePcapFile(), SES_PORT_LogHeaderlessMessage(), SES_PORT_LogMessage(), SES_PORT_DeleteSemaphore(), ApplyFilter() (+59 more)

### Community 13 - "ccPrpHsr.c"
Cohesion: 0.06
Nodes (73): CC_mac_t, MIB_PRP_HSR_cutThrough_t, MIB_PRP_HSR_dupDiscard_t, MIB_PRP_HSR_lreNodesEntry_t, MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_lreProxyNodeEntry_t, MIB_PRP_HSR_lreStatistics_t, MIB_PRP_HSR_lreStatus_t (+65 more)

### Community 14 - "SES_ROUTE_GetRemoteInterfaceIdxFromSesId"
Cohesion: 0.07
Nodes (57): SES_ROUTE_GetRemoteInterfaceIdxFromSesId(), SES_mac_t, SES_GetCutThroughMinByteCount(), SES_GetCutThroughMinByteCount_non_blocking(), SES_GetLinkPartnerAutoNegStatus(), SES_GetLinkPartnerAutoNegStatus_non_blocking(), SES_GetLinkState(), SES_GetLinkState_non_blocking() (+49 more)

### Community 15 - "ccLldp.c"
Cohesion: 0.09
Nodes (81): CC_LLDP_adminConfig_t, CC_LLDP_localSystemData_t, CC_LLDP_remoteStatistics_t, CC_LLDP_rxStatistics_t, CC_LLDP_tlvIdentifier_t, CC_LLDP_tlvQueryIn_t, CC_LLDP_tlvQueryOut_t, CC_LLDP_txStatistics_t (+73 more)

### Community 16 - "ccRpcDefines.h"
Cohesion: 0.12
Nodes (4): CCAddStreamBlock(), CCReadStreamBlock(), CCRemoveStream(), CCRemoveStreamBlock()

### Community 17 - "ccFrer.c"
Cohesion: 0.15
Nodes (49): CC_dynTblVlanTagOp_t, CC_tagOperation_t, CC_timestampOperation_t, FrerConfig_t, CC_mac_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t (+41 more)

### Community 18 - "SES_ROUTE_api.c"
Cohesion: 0.10
Nodes (43): AssembleMessage(), AttachEthSmpHeader(), AttachPad(), AttachSpiCommand(), AttachSpiSmpHeader(), SES_messageElement_t, SES_PORT_interfaceError_t, SES_PORT_intfType_t (+35 more)

### Community 19 - "ccPortSpiDevInterface.c"
Cohesion: 0.14
Nodes (18): STATUS, UINT32, UINT8, sysCcTsnRead(), sysCcTsnShow(), sysCcTsnWrite(), sysCcTsnXfer(), CCPortFree() (+10 more)

### Community 20 - "SES_vlan.c"
Cohesion: 0.10
Nodes (75): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddVlanPortRemapEntry(), SES_AddVlanPortRemapEntry_non_blocking(), SES_DeleteVlanPortRemapEntry(), SES_DeleteVlanPortRemapEntry_non_blocking() (+67 more)

### Community 21 - "SES_frer.c"
Cohesion: 0.16
Nodes (50): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802Dot1cbFrer_t, TSN_ieee802Dot1cbMaskAndMatch_t, TSN_ieee802Dot1cbStream_t, CopyFrerAndStreamStructsIntoMessage() (+42 more)

### Community 22 - "CCPortWaitSemaphore"
Cohesion: 0.04
Nodes (115): CC_igmpStatus_t, CC_mrpErrors_t, CC_mrpInstanceInfo_t, CC_mrpManagerInfo_t, CC_mrpPortInfo_t, CC_mrpStatistics_t, CC_streamDynTblSeqMgmt_t, CC_streamEntry_t (+107 more)

### Community 23 - "ccSwitch.c"
Cohesion: 0.04
Nodes (169): CC_dllMode_t, CC_dynTblEntry_t, CC_extendedStatistics_t, CC_gpioConfig_t, CC_gpioOutputLevel_t, CC_gpioTimerConfig_t, CC_gpioTimerSignal_t, CC_interfaceDescriptor_t (+161 more)

### Community 24 - "SES_frame_api.c"
Cohesion: 0.15
Nodes (20): SES_PORT_filterOperation_t, SES_ROUTE_UpdateFilterAllInterfaces(), SES_matchData_t, SES_rxCallback_tp, SES_GetCollectorQueuePriority(), SES_MX_RxSesFramesByEtype(), SES_MX_RxSesFramesByMac(), SES_RxSesFramesByEtype() (+12 more)

### Community 25 - "SES_PORT_WaitSemaphore"
Cohesion: 0.13
Nodes (49): SES_PORT_WaitSemaphore(), RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_MrpClearDomainError(), SES_MrpClearDomainError_non_blocking(), SES_MrpGetBestManagerInfo() (+41 more)

### Community 26 - "ccMstp.c"
Cohesion: 0.03
Nodes (196): CC_mac_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_mstp_admin_p2p_t, TSN_ieee802_dot1q_mstp_bridge_identifier_t, TSN_ieee802_dot1q_mstp_config_id_t, TSN_ieee802_dot1q_mstp_port_role_t (+188 more)

### Community 27 - "SES_mstp.c"
Cohesion: 0.05
Nodes (78): sesID_t, TSN_ieee802_dot1q_mstp_port_role_t, SES_MstpCreateMstInstance(), SES_MstpDeleteMstInstance(), SES_MstpEnableSpanningTreeAllPorts(), SES_MstpExcludeVlanFromSpanningTree(), SES_MstpExcludeVlanFromSpanningTree_non_blocking(), SES_MstpGetActiveMstiCount() (+70 more)

### Community 28 - "SES_mac_t"
Cohesion: 0.06
Nodes (55): SES_mac_t, SES_MstpEnableSpanningTreePort(), SES_MstpForceBpduMigrationCheck(), SES_MstpForceBpduMigrationCheck_non_blocking(), SES_MstpGetAdminEdgePortStatus(), SES_MstpGetAdminEdgePortStatus_non_blocking(), SES_MstpGetAutoEdgePortStatus(), SES_MstpGetAutoEdgePortStatus_non_blocking() (+47 more)

### Community 29 - "CCMxGetFirmwareInfo"
Cohesion: 0.19
Nodes (13): CCMxDecodeAppInfo(), CCMxDecodeCounters32(), CC_appInfo_t, CC_appInfo_t, CCGetBootloaderFirmwareInfo(), CCGetFirmwareInfo(), CCMxGetFirmwareInfo(), TSN_ptp_cmlds_link_port_statistics_ds_t (+5 more)

### Community 30 - "CCRpcProcessResponse"
Cohesion: 0.07
Nodes (42): Pull16(), Pull32(), Pull64(), sesID_t, CCEventSmpMsgCallback(), sesID_t, CCFrerSmpMsgCallback(), sesID_t (+34 more)

### Community 31 - "ccInterfaceManagement.h"
Cohesion: 0.10
Nodes (10): configure_adin6310_1_talker(), configure_adin6310_2_listener(), CCMstpExcludeVlanFromSpanningTree(), CCMstpStart(), STATUS, ccGetFrerListenerStatistics(), gptpClockShow(), gptpSyncSystemUtc() (+2 more)

### Community 32 - "SES_stream.c"
Cohesion: 0.25
Nodes (15): sesID_t, SES_AddStream(), SES_AddStreamBlock(), SES_MX_AddStream(), SES_MX_AddStreamBlock(), SES_MX_ReadStreamBlock(), SES_MX_ReadStreamSlt(), SES_MX_RemoveStream() (+7 more)

### Community 33 - "SES_scheduled_traffic.c"
Cohesion: 0.20
Nodes (36): RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_bridge_traffic_class_map_t, TSN_ieee802_dot1q_sched_gate_oper_parameters_t, TSN_ieee802_dot1q_sched_gate_parameters_t, TSN_ieee802_dot1q_sched_queue_max_sdu_table_t, TSN_ieee802_dot1q_types_port_number_t (+28 more)

### Community 34 - "ccScheduledTraffic.c"
Cohesion: 0.20
Nodes (36): CC_qbvStats_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, TSN_ieee802_dot1q_bridge_traffic_class_map_t, TSN_ieee802_dot1q_sched_gate_oper_parameters_t, TSN_ieee802_dot1q_sched_gate_parameters_t, TSN_ieee802_dot1q_sched_queue_max_sdu_table_t (+28 more)

### Community 36 - "CCPortSignalSemaphore"
Cohesion: 0.08
Nodes (52): CC_driverFunctions_t, CC_frameAttributes_t, CC_PORT_filterOperation_t, CCRxStackProcessorFramesByMac(), CCPortSignalSemaphore(), CC_PORT_intfType_t, CC_timeSpec_t, sesID_t (+44 more)

### Community 37 - "SES_RxSesFramesByEtype_non_blocking"
Cohesion: 0.30
Nodes (14): RPC_ReturnReqBuf(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_GetCollectorQueuePriority_non_blocking(), SES_MX_GetCollectorQueuePriority(), SES_MX_RxSesFramesByEtypeOnly(), SES_MX_SetCollectorQueuePriority() (+6 more)

### Community 38 - "RPC_cbFunc_tp"
Cohesion: 0.21
Nodes (14): RPC_cbFunc_tp, SES_portTimer_t, SES_timer_t, SES_CheckSecurityVersion(), SES_CheckSecurityVersion_non_blocking(), SES_MdioSetClockSpeed(), SES_MdioSetClockSpeed_non_blocking(), SES_MX_CheckSecurityVersion() (+6 more)

### Community 39 - "RPC_SendRequest"
Cohesion: 0.11
Nodes (58): Put8(), PutMac(), RPC_SendRequest(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_AddLogicalMac_non_blocking(), SES_ApplyForwardMask_non_blocking() (+50 more)

### Community 40 - "SES_PORT_SignalSemaphore"
Cohesion: 0.06
Nodes (50): SES_PORT_SignalSemaphore(), Pull16(), Pull64(), RPC_responseDataDescriptor_t, RPC_whatData_t, SES_messageElement_t, sesID_t, RPC_GetReqBuf() (+42 more)

### Community 41 - "SMP_stack_api.c"
Cohesion: 0.13
Nodes (24): SES_PORT_CreateSemaphore(), RPC_ClientInit(), RPC_InitApiSets(), SES_ROUTE_Init(), SES_ImageTransferInit(), SES_Init(), SMP_ForkInit(), SES_messageElement_t (+16 more)

### Community 42 - "SES_GetRxDelay_non_blocking"
Cohesion: 0.26
Nodes (13): SES_GetRxDelay(), SES_GetRxDelay_non_blocking(), SES_GetTxDelay(), SES_GetTxDelay_non_blocking(), SES_MX_GetRxDelay(), SES_MX_GetTxDelay(), SES_MX_SetRxDelay(), SES_MX_SetTxDelay() (+5 more)

### Community 43 - "Put32"
Cohesion: 0.30
Nodes (12): Put32(), PutBv(), SES_ClearExtendedStatistics(), SES_ClearExtendedStatistics_non_blocking(), SES_GetExtendedStatistics(), SES_GetExtendedStatistics_non_blocking(), SES_InstallExtLookupEntry_non_blocking(), SES_MX_ClearExtendedStatistics() (+4 more)

### Community 44 - "ccSmpStackApi.c"
Cohesion: 0.14
Nodes (22): CCImageTransferInit(), CCPortCreateSemaphore(), CCRouteInit(), CCRpcClientInit(), CCRpcInitApiSets(), CCSmpForkInit(), sesID_t, SMP_messageUrgency_t (+14 more)

### Community 45 - "CCSetPortTimerNonBlocking"
Cohesion: 0.47
Nodes (6): CC_portTimer_t, CC_timer_t, CCMxSetPortTimer(), CCSetPortTimerNonBlocking(), CC_portTimer_t, CCSetPortTimer()

### Community 46 - "ccMrp.c"
Cohesion: 0.07
Nodes (30): CC_transmitFrameData_t, CCSmpForkRegisterEthertypeOnly(), CC_rxCallback_tp, CC_matchData_t, CC_rxCallback_tp, CCMxRxSesFramesByEtype(), CCMxRxSesFramesByMac(), CCMxXmitFrame() (+22 more)

### Community 47 - "ccFirmwareUpdateControl.c"
Cohesion: 0.11
Nodes (30): CC_fwUpdateInstance_t, CC_fwUpdateRequestSetup_tp, CC_fwUpdateStatusCallback_tp, CC_imageType_t, fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE (+22 more)

### Community 48 - "RPC_sem_t"
Cohesion: 0.23
Nodes (12): RPC_sem_t, SES_GetInterfaces(), SES_GetInterfaces_non_blocking(), SES_InitializePorts(), SES_InitializePorts_non_blocking(), SES_MX_GetInterfaces(), SES_MX_InitializePorts(), SES_MX_SystemReset() (+4 more)

### Community 49 - "ccLogicalMac.c"
Cohesion: 0.33
Nodes (10): CC_logicalMacConfig_t, CC_logicalMacReturns_t, CC_mac_t, CCAddLogicalMac(), CCApplyForwardMask(), CCConfigureLogicalMacFrame(), CCDeleteLogicalMac(), CCMxAddLogicalMac() (+2 more)

### Community 50 - "SES_logical_mac.c"
Cohesion: 0.33
Nodes (8): SES_mac_t, SES_AddLogicalMac(), SES_ApplyForwardMask(), SES_ConfigureLogicalMacFrame(), SES_DeleteLogicalMac(), SES_MX_AddLogicalMac(), SES_logicalMacConfig_t, SES_logicalMacReturns_t

### Community 51 - "SES_firmware_update_control.c"
Cohesion: 0.23
Nodes (19): sesID_t, CalculateFwUpdateBytes(), GetImageSize(), HandleProgrammingMessage(), HandleTransferStage(), HandleUploadState(), ImageRequestResponse(), ImageTransferStateMachine() (+11 more)

### Community 52 - "RPC_ReservePoolSem"
Cohesion: 0.13
Nodes (38): RPC_sem_t, RPC_ReservePoolSem(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_IgmpDisable(), SES_IgmpDisable_non_blocking(), SES_IgmpEnable() (+30 more)

### Community 53 - "vxbCcTsnCommDrv.c"
Cohesion: 0.21
Nodes (15): UINT32, UINT8, VXB_DEV_ID, vxbDpTsnAttach(), vxbDpTsnDetach(), vxbDpTsnProbe(), vxbDpTsnRead(), vxbDpTsnShow() (+7 more)

### Community 54 - "SES_AddStaticTableEntryEx_non_blocking"
Cohesion: 0.57
Nodes (8): SES_AddStaticTableEntryEx(), SES_AddStaticTableEntryEx_non_blocking(), SES_MX_AddStaticTableEntryEx(), SES_MX_ReadStaticTableEntry(), SES_ReadStaticTableEntry(), SES_ReadStaticTableEntry_non_blocking(), SES_dynTblLookup_t, SES_dynTblSeqMgmt_t

### Community 55 - "SES_MstpGetAdminP2pMacStatus_non_blocking"
Cohesion: 0.48
Nodes (7): TSN_ieee802_dot1q_mstp_admin_p2p_t, SES_MstpGetAdminP2pMacStatus(), SES_MstpGetAdminP2pMacStatus_non_blocking(), SES_MstpSetAdminP2pMac(), SES_MstpSetAdminP2pMac_non_blocking(), SES_MX_MstpGetAdminP2pMacStatus(), SES_MX_MstpSetAdminP2pMac()

### Community 56 - "Graphify"
Cohesion: 0.16
Nodes (18): Graph-first repository workflow, Folder watcher, URL ingestion, Graphify exports and benchmark, Semantic extraction specification, Stable node IDs, Cross-repository graph merge, Post-commit hook (+10 more)

### Community 57 - "SES_firmware_update_examples.c"
Cohesion: 0.21
Nodes (14): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), FILE, CloseFiles(), GetBlockSize() (+6 more)

### Community 58 - "SES_ClearStatistics_non_blocking"
Cohesion: 0.48
Nodes (7): SES_ClearStatistics(), SES_ClearStatistics_non_blocking(), SES_GetStatistics(), SES_GetStatistics_non_blocking(), SES_MX_ClearStatistics(), SES_MX_GetStatistics(), SES_statistic_t

### Community 59 - "SES_GetPhyConfig_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetPhyConfig(), SES_GetPhyConfig_non_blocking(), SES_MX_GetPhyConfig(), SES_MX_SetPhyConfig(), SES_SetPhyConfig(), SES_SetPhyConfig_non_blocking(), SES_phyConfig_t

### Community 60 - "SES_GetPhyState_non_blocking"
Cohesion: 0.48
Nodes (7): SES_GetPhyState(), SES_GetPhyState_non_blocking(), SES_MX_GetPhyState(), SES_MX_SetPhyState(), SES_SetPhyState(), SES_SetPhyState_non_blocking(), SES_phyAction_t

### Community 61 - "SES_GetSoftwareInterfaceStatistics_non_blocking"
Cohesion: 0.80
Nodes (5): SES_GetSoftwareInterfaceStatistics(), SES_GetSoftwareInterfaceStatistics_non_blocking(), SES_MX_GetSoftwareInterfaceStatistics(), SES_ethStatistics_t, SES_spiStatistics_t

### Community 62 - "SES_GetLearnMode_non_blocking"
Cohesion: 0.83
Nodes (4): SES_GetLearnMode(), SES_GetLearnMode_non_blocking(), SES_MX_GetLearnMode(), SES_learningMode_t

### Community 63 - "TSN_ieee802_dot1q_mstp_bridge_identifier_t"
Cohesion: 0.31
Nodes (10): TSN_ieee802_dot1q_mstp_bridge_identifier_t, SES_MstpGetBridgeId(), SES_MstpGetCistRootId(), SES_MstpGetCistRootId_non_blocking(), SES_MstpGetDesignatedBridgeInfo(), SES_MstpGetRegionalRootId(), SES_MX_MstpGetBridgeId(), SES_MX_MstpGetCistRootId() (+2 more)

### Community 64 - "SES_GetPortMediaInterface_non_blocking"
Cohesion: 0.83
Nodes (4): SES_GetPortMediaInterface(), SES_GetPortMediaInterface_non_blocking(), SES_MX_GetPortMediaInterface(), SES_miiMode_t

### Community 65 - "SES_psfp_data.c"
Cohesion: 0.20
Nodes (11): ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t, ETH_psfpStatsFilterSdu_t, ETH_psfpStatsGate_t, ETH_streamGateStatus_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t (+3 more)

### Community 66 - "SES_SetGpioDirection_non_blocking"
Cohesion: 0.27
Nodes (16): SES_GetGpioTimerConfig(), SES_GetGpioTimerConfig_non_blocking(), SES_MX_GetGpioTimerConfig(), SES_MX_SetGpioDirection(), SES_MX_SetGpioOut(), SES_MX_SetGpioTimerConfig(), SES_SetGpioDirection(), SES_SetGpioDirection_non_blocking() (+8 more)

### Community 67 - "SES_switch_time.c"
Cohesion: 0.22
Nodes (23): RPC_cbFunc_tp, RPC_sem_t, SES_portTimer_t, SES_timer_t, SES_timeSpec_t, sesID_t, SES_MX_TimeDisableDiagPulse(), SES_MX_TimeEnableDiagPulse() (+15 more)

### Community 68 - "SES_ReadDynamicTable_non_blocking"
Cohesion: 0.83
Nodes (4): SES_MX_ReadDynamicTable(), SES_ReadDynamicTable(), SES_ReadDynamicTable_non_blocking(), SES_dynTblEntry_t

### Community 70 - "ADIN6310 FRER v5 fix and v6 porting guide"
Cohesion: 0.20
Nodes (12): tShell0 restart, VxWorks ADIN6310 console log, ADIN6310 FRER v5 fix and v6 porting guide, CCPortSpiSendMessage, CCRouteSendMessage, CCRpcCancelPendingResponse, CCRpcSendRequest, FRER host simulation (+4 more)

### Community 72 - "SES_sendlist.c"
Cohesion: 0.14
Nodes (19): RPC_cbFunc_tp, RPC_sem_t, sesID_t, GetEventCallbackIndex(), SES_EventCallback(), SES_MX_SubscribeEvent(), SES_SubscribeEvent(), SES_SubscribeEvent_non_blocking() (+11 more)

### Community 73 - "ccEvent.c"
Cohesion: 0.38
Nodes (10): CC_eventCallback_tp, CC_eventId_t, RPC_cbFunc_tp, RPC_sem_t, sesID_t, CCEventCallback(), CCMxSubscribeEvent(), CCSubscribeEvent() (+2 more)

### Community 74 - "SES_EventCallback"
Cohesion: 0.18
Nodes (11): GetEventCallbackIndex, SES_EventCallback, SES_inputCaptureEventParam_t, ImageRequestResponse, SES_ImageLoader, SES_ImageTransfer_MessageCallback, RPC_data_bv, RPC_SwapByteVectorPayload (+3 more)

### Community 75 - "ETH_GetPsfpStatsWrapper"
Cohesion: 0.18
Nodes (11): ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t, ETH_psfpStatsFilterSdu_t, ETH_psfpStatsGate_t, ETH_streamGateStatus_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t (+3 more)

### Community 78 - "CCGetGpioDriveStrengthNonBlocking"
Cohesion: 0.61
Nodes (9): CC_driveStrength_t, CC_gpioSignal_t, CC_typeDriveSignal_t, CCGetGpioDriveStrength(), CCGetGpioDriveStrengthNonBlocking(), CCMxGetGpioDriveStrength(), CCMxSetGpioDriveStrength(), CCSetGpioDriveStrength() (+1 more)

### Community 80 - "CCReadStaticTableEntryNonBlocking"
Cohesion: 0.62
Nodes (7): CC_dynTblLookup_t, CC_dynTblSeqMgmt_t, CCAddStaticTableEntryEx(), CCMxAddStaticTableEntryEx(), CCMxReadStaticTableEntry(), CCReadStaticTableEntry(), CCReadStaticTableEntryNonBlocking()

### Community 82 - "SES_MstpSetProtocolVersion_non_blocking"
Cohesion: 0.48
Nodes (7): TSN_ieee802_dot1q_mstp_protocol_version_t, SES_MstpGetProtocolVersion(), SES_MstpGetProtocolVersion_non_blocking(), SES_MstpSetProtocolVersion(), SES_MstpSetProtocolVersion_non_blocking(), SES_MX_MstpGetProtocolVersion(), SES_MX_MstpSetProtocolVersion()

### Community 83 - "SES_GetGpioDriveStrength_non_blocking"
Cohesion: 0.61
Nodes (9): SES_GetGpioDriveStrength(), SES_GetGpioDriveStrength_non_blocking(), SES_MX_GetGpioDriveStrength(), SES_MX_SetGpioDriveStrength(), SES_SetGpioDriveStrength(), SES_SetGpioDriveStrength_non_blocking(), SES_driveStrength_t, SES_gpioSignal_t (+1 more)

### Community 94 - "SES_MstpGetMstConfigId_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ieee802_dot1q_mstp_config_id_t, SES_MstpGetMstConfigId(), SES_MstpGetMstConfigId_non_blocking(), SES_MX_MstpGetMstConfigId()

### Community 96 - "SES_MstpGetPortState_non_blocking"
Cohesion: 0.83
Nodes (4): TSN_ieee802_dot1q_mstp_port_state_t, SES_MstpGetPortState(), SES_MstpGetPortState_non_blocking(), SES_MX_MstpGetPortState()

### Community 100 - "ETH_RxSesFramesByEtypeWrapper"
Cohesion: 0.67
Nodes (3): ETH_matchData_t, ETH_rxCallback_tp, ETH_RxSesFramesByEtypeWrapper()

### Community 112 - "ETH_RxSesFramesByEtypeWrapper"
Cohesion: 0.67
Nodes (3): ETH_matchData_t, ETH_rxCallback_tp, ETH_RxSesFramesByEtypeWrapper()

## Ambiguous Edges - Review These
- `tShell0 restart` → `SPI transmit stack overflow`  [AMBIGUOUS]
  mdFiles/frerSpi_Issue.md · relation: conceptually_related_to

## Knowledge Gaps
- **14 isolated node(s):** `GetImageSize`, `ImageTransferStateMachine`, `build_merge`, `graphifyy`, `Graphify exports and benchmark` (+9 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **4 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **What is the exact relationship between `tShell0 restart` and `SPI transmit stack overflow`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **Why does `SES_PORT_WaitSemaphore()` connect `SES_PORT_WaitSemaphore` to `RPC_GetReqBufAndRespDataStore`, `SES_switch.c`, `RPC_SetDataStoreCommonFields`, `RPC_ReturnPoolSem`, `SES_preemption.c`, `SES_psfp.c`, `SES_PORT_SPIDEV_interface.c`, `SES_ROUTE_GetRemoteInterfaceIdxFromSesId`, `SES_ROUTE_api.c`, `SES_vlan.c`, `SES_frer.c`, `SES_frame_api.c`, `SES_mstp.c`, `SES_mac_t`, `SES_stream.c`, `SES_scheduled_traffic.c`, `SES_RxSesFramesByEtype_non_blocking`, `RPC_cbFunc_tp`, `RPC_SendRequest`, `SES_PORT_SignalSemaphore`, `SMP_stack_api.c`, `SES_GetRxDelay_non_blocking`, `Put32`, `RPC_sem_t`, `SES_logical_mac.c`, `SES_firmware_update_control.c`, `RPC_ReservePoolSem`, `SES_AddStaticTableEntryEx_non_blocking`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_ClearStatistics_non_blocking`, `SES_GetPhyConfig_non_blocking`, `SES_GetPhyState_non_blocking`, `SES_GetSoftwareInterfaceStatistics_non_blocking`, `SES_GetLearnMode_non_blocking`, `TSN_ieee802_dot1q_mstp_bridge_identifier_t`, `SES_GetPortMediaInterface_non_blocking`, `SES_SetGpioDirection_non_blocking`, `SES_switch_time.c`, `SES_ReadDynamicTable_non_blocking`, `SES_sendlist.c`, `SES_MstpSetProtocolVersion_non_blocking`, `SES_GetGpioDriveStrength_non_blocking`, `SES_MstpGetMstConfigId_non_blocking`, `SES_MstpGetPortState_non_blocking`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Why does `CCPortWaitSemaphore()` connect `CCPortWaitSemaphore` to `CCRpcSendRequest`, `ccTimeSynchronization.c`, `ccPreemption.c`, `ccPsfp.c`, `ccVlan.c`, `ccPrpHsr.c`, `ccLldp.c`, `ccFrer.c`, `ccPortSpiDevInterface.c`, `ccSwitch.c`, `ccMstp.c`, `CCMxGetFirmwareInfo`, `CCRpcProcessResponse`, `ccScheduledTraffic.c`, `CCPortSignalSemaphore`, `ccSmpStackApi.c`, `CCSetPortTimerNonBlocking`, `ccMrp.c`, `ccFirmwareUpdateControl.c`, `ccLogicalMac.c`, `ccEvent.c`, `CCGetGpioDriveStrengthNonBlocking`, `CCReadStaticTableEntryNonBlocking`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Why does `RPC_ReservePoolSem()` connect `RPC_ReservePoolSem` to `RPC_GetReqBufAndRespDataStore`, `SES_switch.c`, `RPC_SetDataStoreCommonFields`, `RPC_ReturnPoolSem`, `SES_preemption.c`, `SES_psfp.c`, `SES_ROUTE_GetRemoteInterfaceIdxFromSesId`, `SES_ROUTE_api.c`, `SES_vlan.c`, `SES_frer.c`, `SES_frame_api.c`, `SES_PORT_WaitSemaphore`, `SES_mstp.c`, `SES_mac_t`, `SES_stream.c`, `SES_scheduled_traffic.c`, `SES_RxSesFramesByEtype_non_blocking`, `RPC_cbFunc_tp`, `RPC_SendRequest`, `SES_PORT_SignalSemaphore`, `SES_GetRxDelay_non_blocking`, `Put32`, `RPC_sem_t`, `SES_logical_mac.c`, `SES_AddStaticTableEntryEx_non_blocking`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_ClearStatistics_non_blocking`, `SES_GetPhyConfig_non_blocking`, `SES_GetPhyState_non_blocking`, `SES_GetSoftwareInterfaceStatistics_non_blocking`, `SES_GetLearnMode_non_blocking`, `TSN_ieee802_dot1q_mstp_bridge_identifier_t`, `SES_GetPortMediaInterface_non_blocking`, `SES_SetGpioDirection_non_blocking`, `SES_switch_time.c`, `SES_ReadDynamicTable_non_blocking`, `SES_sendlist.c`, `SES_MstpSetProtocolVersion_non_blocking`, `SES_GetGpioDriveStrength_non_blocking`, `SES_MstpGetMstConfigId_non_blocking`, `SES_MstpGetPortState_non_blocking`?**
  _High betweenness centrality (0.029) - this node is a cross-community bridge._
- **Are the 412 inferred relationships involving `SES_PORT_WaitSemaphore()` (e.g. with `SES_PORT_ETH_Init()` and `SES_PORT_ETH_Release()`) actually correct?**
  _`SES_PORT_WaitSemaphore()` has 412 INFERRED edges - model-reasoned connections that need verification._
- **Are the 393 inferred relationships involving `CCPortWaitSemaphore()` (e.g. with `CCEventCallback()` and `CCMxSubscribeEvent()`) actually correct?**
  _`CCPortWaitSemaphore()` has 393 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReservePoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReservePoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._