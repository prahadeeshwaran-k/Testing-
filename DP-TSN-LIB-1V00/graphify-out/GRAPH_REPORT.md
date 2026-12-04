# Graph Report - DP-TSN-LIB-1V00  (2026-12-04)

## Corpus Check
- 169 files · ~333,041 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 1997 nodes · 9026 edges · 95 communities (91 shown, 4 thin omitted)
- Extraction: 64% EXTRACTED · 36% INFERRED · 0% AMBIGUOUS · INFERRED: 3215 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- SES_switch.c
- SES_lldp.c
- SES_prp_hsr.c
- SES_preemption.c
- RPC_GetReqBufAndRespDataStore
- SES_mac_t
- RPC_defines.h
- SES_PORT_FT4222_interface.c
- RPC_ReturnPoolSem
- SES_frer.c
- SES_PORT_WaitSemaphore
- SES_mrp.c
- SES_ROUTE_api.c
- cJSON.c
- RPC_ProcessResponse
- SES_mac_t
- cJSON_GetObjectItem
- SES_mstp.c
- TSN_ieee802_dot1q_types_port_number_t
- SES_frame_api.c
- SMP_stack_api.c
- sesID_t
- cJSON
- SES_switch_time.c
- DP_TSN_lib.c
- RPC_cbFunc_tp
- cJSON_Delete
- Put32
- SES_stream.c
- SES_firmware_update_control.c
- SES_igmp.c
- cJSON_bool
- SES_gpioTimerSignal_t
- SES_time_synchronization.c
- SES_firmware_update_examples.c
- What You Must Do When Invoked
- SES_sendlist.c
- graphify reference: extra exports and benchmark
- DP_TSN_status.c
- SES_PORT_ETH_interface.c
- RPC_sem_t
- SES_MstpGetDesignatedBridgeInfo_non_blocking
- SES_psfp.c
- SES_psfp_data.c
- SES_MstpSetProtocolVersion_non_blocking
- sesConfigurePtpClock
- SES_vlan.c
- SES_SubscribeEvent_non_blocking
- SES_QbvGetStats_non_blocking
- SES_MX_GetCmldsLinkPortDs
- graphify reference: query, path, explain
- SES_preemption_data.c
- SES_firmware_update_config.c
- DP_TSN_Init
- SES_MX_GetPortDs
- SES_MX_FlushDynamicTable
- SES_MstpGetAdminP2pMacStatus_non_blocking
- SES_MX_GetGpioDriveStrength
- graphify reference: add a URL and watch a folder
- EX_ConfigureDynamicLoopPrevention
- SES_MX_AddStaticTableEntryEx
- SES_MX_GetFirmwareInfo
- SES_MX_GetCmldsAsymmetryMeasurementModeDs
- graphify reference: commit hook and native CLAUDE.md integration
- SES_MX_GetExternalPortConfigPortDs
- SES_MX_GetPathTraceDs
- SES_MX_GetTimestampCorrectionPortDs
- graphify reference: incremental update and cluster-only
- RPC_ReservePoolSem
- SES_MstpGetPortRole_non_blocking
- SES_MstpGetPortState_non_blocking
- SES_GetLearnMode_non_blocking
- SES_MX_GetSoftwareInterfaceStatistics
- SES_MdioSetClockSpeed_non_blocking
- SES_ReadDynamicTable_non_blocking
- SES_MX_CreatePtpInstance
- SES_MX_SetVlanMode
- ETH_RxSesFramesByEtypeWrapper
- SES_MstpGetPortId_non_blocking
- SES_MstpSetRestrictedRole_non_blocking
- SES_MX_GetCmldsLinkPortStatisticsDs
- SES_MX_GetCommonServicesPortDs
- SES_MX_GetCurrentDs
- SES_MX_GetCmldsDefaultDs
- SES_MX_GetPortStatisticsDs
- graphify reference: GitHub clone and cross-repo merge
- graphify reference: transcribe video and audio
- extraction-spec.md

## God Nodes (most connected - your core abstractions)
1. `SES_PORT_WaitSemaphore()` - 413 edges
2. `RPC_ReservePoolSem()` - 355 edges
3. `RPC_ReturnPoolSem()` - 355 edges
4. `RPC_GetReqBufAndRespDataStore()` - 355 edges
5. `RPC_SetDataStoreCommonFields()` - 355 edges
6. `RPC_SendRequest()` - 354 edges
7. `Put32()` - 303 edges
8. `SES_ROUTE_GetRemoteInterfaceIdxFromSesId()` - 155 edges
9. `Put8()` - 99 edges
10. `Put16()` - 65 edges

## Surprising Connections (you probably didn't know these)
- `DP_TSN_PPS_Timer_Event_Register()` --calls--> `SES_SubscribeEvent()`  [INFERRED]
  DP_TSN_src/DP_TSN_lib.c → ADIN_lib_arm64_lin/ses-tsn-api-srv/src/SES_event.c
- `DP_TSN_Init()` --calls--> `SES_AddHwInterface()`  [INFERRED]
  DP_TSN_src/DP_TSN_lib.c → ADIN_lib_arm64_lin/ses-route-srv/src/SES_ROUTE_api.c
- `DP_TSN_Init()` --calls--> `SES_AddDevice()`  [INFERRED]
  DP_TSN_src/DP_TSN_lib.c → ADIN_lib_arm64_lin/ses-route-srv/src/SES_ROUTE_api.c
- `SES_UploadFirmwareFromBin()` --calls--> `SES_ImageLoader()`  [INFERRED]
  DP_TSN_src/SES_firmware_update_config.c → ADIN_lib_arm64_lin/ses-tsn-api-srv/src/SES_firmware_update_control.c
- `sesImageLoaderSingleblock_Array()` --calls--> `SES_ImageLoader()`  [INFERRED]
  DP_TSN_src/SES_firmware_update_config.c → ADIN_lib_arm64_lin/ses-tsn-api-srv/src/SES_firmware_update_control.c

## Import Cycles
- None detected.

## Communities (95 total, 4 thin omitted)

### Community 0 - "SES_switch.c"
Cohesion: 0.04
Nodes (168): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddExtendedStaticRoute_IPv4TcpUdp(), SES_AddExtendedStaticRoute_IPv6TcpUdp(), SES_AddExtendedStaticRoute_Simple(), SES_AddStaticTableEntry() (+160 more)

### Community 1 - "SES_lldp.c"
Cohesion: 0.08
Nodes (59): SES_mac_t, SES_LLDP_ClearRemoteStatistics(), SES_LLDP_ClearRxStatistics(), SES_LLDP_ClearTxStatistics(), SES_LLDP_GetActivePeerIds(), SES_LLDP_GetAdminConfig(), SES_LLDP_GetLocalSystemData(), SES_LLDP_GetPortMac() (+51 more)

### Community 2 - "SES_prp_hsr.c"
Cohesion: 0.06
Nodes (94): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddVlanSupervisionFrame(), SES_ClearLreStatistics(), SES_ClearLreStatistics_non_blocking(), SES_GetCutThroughForward() (+86 more)

### Community 3 - "SES_preemption.c"
Cohesion: 0.09
Nodes (83): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, SES_MX_PREEMPT_ClearStats(), SES_MX_PREEMPT_CollectStats() (+75 more)

### Community 4 - "RPC_GetReqBufAndRespDataStore"
Cohesion: 0.11
Nodes (104): Put16(), Put64(), Put8(), PutPad16(), PutPad8(), RPC_cbFunc_tp, RPC_GetReqBufAndRespDataStore(), RPC_SendRequest() (+96 more)

### Community 5 - "SES_mac_t"
Cohesion: 0.07
Nodes (57): SES_mac_t, SES_vlanMode_t, SES_vlanPortType_t, SES_AddVlanPortRemapEntry(), SES_DeleteVlanPortRemapEntry(), SES_DisableVlanRxPcpRemap(), SES_EnableVlanRxPcpRemap(), SES_GetVlanForwardingList() (+49 more)

### Community 7 - "SES_PORT_FT4222_interface.c"
Cohesion: 0.06
Nodes (46): SES_PORT_Free(), SES_PORT_Malloc(), LogMessage(), SES_PORT_CreatePcapFile(), SES_PORT_LogHeaderlessMessage(), SES_PORT_LogMessage(), SES_PORT_filterOperation_t, RcvPacketsAsyncTask() (+38 more)

### Community 8 - "RPC_ReturnPoolSem"
Cohesion: 0.07
Nodes (57): RPC_sem_t, RPC_ReturnPoolSem(), SES_mac_t, SES_MstpEnableSpanningTreePort(), SES_MstpEnableSpanningTreePort_non_blocking(), SES_MstpForceBpduMigrationCheck(), SES_MstpForceBpduMigrationCheck_non_blocking(), SES_MstpGetAdminEdgePortStatus() (+49 more)

### Community 9 - "SES_frer.c"
Cohesion: 0.15
Nodes (52): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, CopyFrerAndStreamStructsIntoMessage(), SES_FrerConfigureListenerProxyForStream(), SES_FrerConfigureListenerProxyForStream_non_blocking(), SES_FrerConfigureRelaySystemForStream() (+44 more)

### Community 10 - "SES_PORT_WaitSemaphore"
Cohesion: 0.08
Nodes (46): SES_PORT_DeleteSemaphore(), SES_PORT_SignalSemaphore(), SES_PORT_WaitSemaphore(), SES_PORT_SPI_EnableReadOperations(), ThreadSpiIrq(), SES_PORT_SPI_EnableReadOperations(), SES_PORT_SPI_Release(), RPC_GetReqBuf() (+38 more)

### Community 12 - "SES_mrp.c"
Cohesion: 0.12
Nodes (48): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_MrpClearDomainError(), SES_MrpClearDomainError_non_blocking(), SES_MrpGetBestManagerInfo(), SES_MrpGetBestManagerInfo_non_blocking() (+40 more)

### Community 13 - "SES_ROUTE_api.c"
Cohesion: 0.10
Nodes (43): AssembleMessage(), AttachEthSmpHeader(), AttachPad(), AttachSpiCommand(), AttachSpiSmpHeader(), SES_messageElement_t, SES_PORT_filterOperation_t, SES_PORT_interfaceError_t (+35 more)

### Community 14 - "cJSON.c"
Cohesion: 0.10
Nodes (35): cJSON_Hooks, buffer_skip_whitespace(), case_insensitive_strcmp(), cast_away_const(), cJSON_AddFalseToObject(), cJSON_AddNullToObject(), cJSON_AddObjectToObject(), cJSON_AddTrueToObject() (+27 more)

### Community 15 - "RPC_ProcessResponse"
Cohesion: 0.07
Nodes (40): Pull16(), Pull32(), Pull64(), RPC_ProcessResponse(), RPC_ResponseDataStoreFind(), UnpackResponse(), sesID_t, SES_Event_SmpMsgCallback() (+32 more)

### Community 16 - "SES_mac_t"
Cohesion: 0.10
Nodes (40): SES_mac_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, SES_MX_PSFP_DisableFlowMeter(), SES_MX_PSFP_EnableFlowMeter(), SES_MX_PSFP_GetFlowMeterStatus(), SES_MX_PSFP_GetStats(), SES_MX_PSFP_GetStreamFilterStatus() (+32 more)

### Community 17 - "cJSON_GetObjectItem"
Cohesion: 0.17
Nodes (38): DP_TSN_EthInitParams_t, DP_TSN_PortInit_t, DP_TSN_PortSpidevInitParams_t, cJSON_GetArrayItem(), cJSON_GetArraySize(), cJSON_GetObjectItem(), cJSON_IsArray(), cJSON_IsBool() (+30 more)

### Community 18 - "SES_mstp.c"
Cohesion: 0.08
Nodes (42): SES_MstpGetActiveMstiCount(), SES_MstpGetActiveMstiCount_non_blocking(), SES_MstpGetActiveVlansInMsti(), SES_MstpGetActiveVlansInMsti_non_blocking(), SES_MstpGetBridgeHelloTime(), SES_MstpGetBridgeHelloTime_non_blocking(), SES_MstpGetBridgeMaxAge(), SES_MstpGetBridgeMaxAge_non_blocking() (+34 more)

### Community 19 - "TSN_ieee802_dot1q_types_port_number_t"
Cohesion: 0.19
Nodes (30): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_MX_QbvClearStats(), SES_MX_QbvGetGateOperational(), SES_MX_QbvGetGateParameters(), SES_MX_QbvGetQueueMaxSduTable(), SES_MX_QbvGetTrafficClassMap() (+22 more)

### Community 20 - "SES_frame_api.c"
Cohesion: 0.17
Nodes (30): RPC_cbFunc_tp, RPC_sem_t, SES_matchData_t, SES_rxCallback_tp, sesID_t, SES_GetCollectorQueuePriority(), SES_GetCollectorQueuePriority_non_blocking(), SES_MX_GetCollectorQueuePriority() (+22 more)

### Community 21 - "SMP_stack_api.c"
Cohesion: 0.12
Nodes (27): SES_PORT_CreateSemaphore(), SES_messageElement_t, sesID_t, RPC_ClientInit(), RPC_SendRequestByElements(), RPC_InitApiSets(), SES_ROUTE_Init(), SES_ImageTransferInit() (+19 more)

### Community 22 - "sesID_t"
Cohesion: 0.10
Nodes (28): sesID_t, SES_MstpDeleteMstInstance(), SES_MstpDeleteMstInstance_non_blocking(), SES_MstpGetRootPathCost(), SES_MstpGetRootPathCost_non_blocking(), SES_MstpGetRootPortId(), SES_MstpGetRootPortId_non_blocking(), SES_MstpGetTcChangeCount() (+20 more)

### Community 23 - "cJSON"
Cohesion: 0.11
Nodes (29): add_item_to_array(), cJSON, cJSON_AddItemReferenceToArray(), cJSON_AddItemToArray(), cJSON_DeleteItemFromArray(), cJSON_DeleteItemFromObject(), cJSON_DeleteItemFromObjectCaseSensitive(), cJSON_DetachItemFromArray() (+21 more)

### Community 24 - "SES_switch_time.c"
Cohesion: 0.18
Nodes (27): SES_portTimer_t, SES_timer_t, SES_MX_Set1588Timer(), SES_MX_SetPortTimer(), RPC_cbFunc_tp, RPC_sem_t, SES_portTimer_t, SES_timer_t (+19 more)

### Community 25 - "DP_TSN_lib.c"
Cohesion: 0.10
Nodes (20): SES_MX_SystemReset(), SES_SystemReset(), DP_TSN_mac_t, S_DP_TSN_FRER_Status, S_DP_TSN_PreemptionConfig_t, S_DP_TSN_PtpConfig, S_DP_TSN_Sched_Gate_Params_t, DP_TSN_Disable_Preemption() (+12 more)

### Community 26 - "RPC_cbFunc_tp"
Cohesion: 0.15
Nodes (13): RPC_cbFunc_tp, SES_MstpCreateMstInstance(), SES_MstpCreateMstInstance_non_blocking(), SES_MstpGetMaxHops(), SES_MstpGetMaxHops_non_blocking(), SES_MstpGetOperEdgePortStatus(), SES_MstpGetOperEdgePortStatus_non_blocking(), SES_MstpSetMstRevision() (+5 more)

### Community 27 - "cJSON_Delete"
Cohesion: 0.17
Nodes (23): add_item_to_object(), cJSON_AddArrayToObject(), cJSON_AddItemReferenceToObject(), cJSON_AddItemToObject(), cJSON_AddItemToObjectCS(), cJSON_AddNumberToObject(), cJSON_AddRawToObject(), cJSON_AddStringToObject() (+15 more)

### Community 28 - "Put32"
Cohesion: 0.19
Nodes (41): Put32(), PutBv(), SES_ROUTE_GetRemoteInterfaceIdxFromSesId(), SES_LreXmitFrame_non_blocking(), SES_QbvGetTrafficClassMap_non_blocking(), RPC_cbFunc_tp, RPC_sem_t, sesID_t (+33 more)

### Community 29 - "SES_stream.c"
Cohesion: 0.12
Nodes (42): PutMac(), RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddLogicalMac(), SES_AddLogicalMac_non_blocking(), SES_ApplyForwardMask() (+34 more)

### Community 30 - "SES_firmware_update_control.c"
Cohesion: 0.23
Nodes (19): sesID_t, CalculateFwUpdateBytes(), GetImageSize(), HandleProgrammingMessage(), HandleTransferStage(), HandleUploadState(), ImageRequestResponse(), ImageTransferStateMachine() (+11 more)

### Community 31 - "SES_igmp.c"
Cohesion: 0.25
Nodes (19): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_IgmpDisable(), SES_IgmpDisable_non_blocking(), SES_IgmpEnable(), SES_IgmpEnable_non_blocking(), SES_IgmpGetStatus() (+11 more)

### Community 32 - "cJSON_bool"
Cohesion: 0.24
Nodes (20): cJSON_bool, cJSON_AddBoolToObject(), cJSON_Compare(), cJSON_CreateBool(), cJSON_Duplicate(), cJSON_Duplicate_rec(), cJSON_PrintBuffered(), cJSON_PrintPreallocated() (+12 more)

### Community 33 - "SES_gpioTimerSignal_t"
Cohesion: 0.18
Nodes (18): SES_GetGpioTimerConfig(), SES_MX_GetGpioTimerConfig(), SES_MX_SetGpioDirection(), SES_MX_SetGpioOut(), SES_MX_SetGpioTimerConfig(), SES_SetGpioDirection(), SES_SetGpioOut(), SES_SetGpioTimerConfig() (+10 more)

### Community 34 - "SES_time_synchronization.c"
Cohesion: 0.16
Nodes (18): SES_MX_DeletePtpInstance(), SES_MX_GetDescriptionPortDs(), SES_MX_GetNumberLinkPorts(), SES_MX_GetNumberPtpInstances(), SES_MX_GetPtpInstanceIndexes(), SES_MX_GetTimePropertiesDs(), SES_MX_PtpGetXmitPriority(), SES_MX_PtpSetXmitPriority() (+10 more)

### Community 35 - "SES_firmware_update_examples.c"
Cohesion: 0.21
Nodes (14): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), FILE, SES_imageType_t, CloseFiles() (+6 more)

### Community 36 - "What You Must Do When Invoked"
Cohesion: 0.08
Nodes (24): For /graphify add and --watch, For /graphify query, For the commit hook and native CLAUDE.md integration, For --update and --cluster-only, /graphify, Honesty Rules, Interpreter guard for subcommands, Part A - Structural extraction for code files (+16 more)

### Community 37 - "SES_sendlist.c"
Cohesion: 0.20
Nodes (14): SES_AddFrameToSublist(), SES_MX_AddFrameToSublist(), SES_MX_RegisterFrame(), SES_MX_SendListCreate(), SES_MX_SendListStart(), SES_MX_StopRegisteredFrame(), SES_MX_SublistCreate(), SES_MX_UpdateRegisteredFrame() (+6 more)

### Community 38 - "graphify reference: extra exports and benchmark"
Cohesion: 0.22
Nodes (8): graphify reference: extra exports and benchmark, Step 6b - Wiki (only if --wiki flag), Step 7 - Neo4j export (only if --neo4j or --neo4j-push flag), Step 7a - FalkorDB export (only if --falkordb or --falkordb-push flag), Step 7b - SVG export (only if --svg flag), Step 7c - GraphML export (only if --graphml flag), Step 7d - MCP server (only if --mcp flag), Step 8 - Token reduction benchmark (only if total_words > 5000)

### Community 39 - "DP_TSN_status.c"
Cohesion: 0.13
Nodes (14): DP_TSN_GetPortStatus(), DP_TSN_GetVlanStatus(), DP_TSN_mac_t, S_DP_TSN_AppInfo_t, S_DP_TSN_FRER_Status, S_DP_TSN_PtpStatusReport, DP_TSN_APP_StatusPrint(), DP_TSN_FRER_StatusPrint() (+6 more)

### Community 40 - "SES_PORT_ETH_interface.c"
Cohesion: 0.24
Nodes (11): ApplyFilter(), SES_PORT_intfType_t, CloseEthDriver(), GetLinkDescriptionEntry(), GetPcapAdaptorName(), InitEthDriver(), IsSourceMacInUse(), SendEthMessage() (+3 more)

### Community 41 - "RPC_sem_t"
Cohesion: 0.15
Nodes (13): RPC_sem_t, SES_MstpEnableSpanningTreeAllPorts(), SES_MstpEnableSpanningTreeAllPorts_non_blocking(), SES_MstpExcludeVlanFromSpanningTree(), SES_MstpExcludeVlanFromSpanningTree_non_blocking(), SES_MstpGetAutoIsolatePortStatus(), SES_MstpGetAutoIsolatePortStatus_non_blocking(), SES_MstpSetAutoIsolatePort() (+5 more)

### Community 42 - "SES_MstpGetDesignatedBridgeInfo_non_blocking"
Cohesion: 0.26
Nodes (13): SES_MstpGetBridgeId(), SES_MstpGetBridgeId_non_blocking(), SES_MstpGetCistRootId(), SES_MstpGetCistRootId_non_blocking(), SES_MstpGetDesignatedBridgeInfo(), SES_MstpGetDesignatedBridgeInfo_non_blocking(), SES_MstpGetRegionalRootId(), SES_MstpGetRegionalRootId_non_blocking() (+5 more)

### Community 43 - "SES_psfp.c"
Cohesion: 0.23
Nodes (12): SES_MX_PSFP_GetFlowMeterIndex(), SES_MX_PSFP_GetStreamFilterIndex(), SES_MX_PSFP_GetStreamGateIndex(), SES_MX_PSFP_ReturnFlowMeterIndex(), SES_MX_PSFP_ReturnStreamFilterIndex(), SES_MX_PSFP_ReturnStreamGateIndex(), SES_PSFP_GetFlowMeterIndex(), SES_PSFP_GetStreamFilterIndex() (+4 more)

### Community 44 - "SES_psfp_data.c"
Cohesion: 0.20
Nodes (11): TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, ETH_GetFlowMeterStatusWrapper(), ETH_GetPsfpStatsWrapper(), ETH_GetStreamGateStatusWrapper(), ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t (+3 more)

### Community 45 - "SES_MstpSetProtocolVersion_non_blocking"
Cohesion: 0.48
Nodes (7): SES_MstpGetProtocolVersion(), SES_MstpGetProtocolVersion_non_blocking(), SES_MstpSetProtocolVersion(), SES_MstpSetProtocolVersion_non_blocking(), SES_MX_MstpGetProtocolVersion(), SES_MX_MstpSetProtocolVersion(), TSN_ieee802_dot1q_mstp_protocol_version_t

### Community 46 - "sesConfigurePtpClock"
Cohesion: 0.23
Nodes (11): SES_MX_GetDefaultDs(), SES_MX_InitCmlds(), SES_MX_SetDefaultDs(), SES_PtpGetDefaultDs(), SES_PtpInitCmlds(), SES_PtpSetDefaultDs(), SES_PtpStart(), sesConfigurePtpClock() (+3 more)

### Community 47 - "SES_vlan.c"
Cohesion: 0.38
Nodes (4): SES_GetVlanMode(), SES_GetVlanTxFilterIndex(), SES_MX_GetVlanMode(), SES_MX_GetVlanTxFilterIndex()

### Community 48 - "SES_SubscribeEvent_non_blocking"
Cohesion: 0.38
Nodes (10): RPC_cbFunc_tp, RPC_sem_t, sesID_t, GetEventCallbackIndex(), SES_EventCallback(), SES_MX_SubscribeEvent(), SES_SubscribeEvent(), SES_SubscribeEvent_non_blocking() (+2 more)

### Community 49 - "SES_QbvGetStats_non_blocking"
Cohesion: 0.47
Nodes (6): SES_MX_QbvGetStats(), SES_QbvGetStats(), SES_QbvGetStats_non_blocking(), DP_TSN_Get_ScheduledTrafficGateStats(), S_DP_TSN_Sched_Gate_Stats_t, SES_qbvStats_t

### Community 50 - "SES_MX_GetCmldsLinkPortDs"
Cohesion: 0.27
Nodes (10): SES_MX_GetCmldsLinkPortDs(), SES_MX_GetParentDs(), SES_MX_SetCmldsLinkPortDs(), SES_PtpGetCmldsLinkPortDs(), SES_PtpGetParentDs(), SES_PtpSetCmldsLinkPortDs(), S_DP_TSN_PtpStatusReport, DP_TSN_PTP_Status() (+2 more)

### Community 51 - "graphify reference: query, path, explain"
Cohesion: 0.33
Nodes (5): For /graphify explain, For /graphify path, graphify reference: query, path, explain, Step 0 — Constrained query expansion (REQUIRED before traversal), Step 1 — Traversal

### Community 52 - "SES_preemption_data.c"
Cohesion: 0.40
Nodes (4): TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, PRE_GetConfigWrapper(), PRE_GetStateWrapper()

### Community 53 - "SES_firmware_update_config.c"
Cohesion: 0.20
Nodes (7): DP_TSN_ImageLoaderSingleblock_Array(), DP_TSN_UploadFirmwareFromBin(), SES_imageType_t, sesID_t, SES_GetImageBlockFromBinFile(), SES_UploadFirmwareFromBin(), sesImageLoaderSingleblock_Array()

### Community 54 - "DP_TSN_Init"
Cohesion: 0.36
Nodes (8): SES_RemoveDevice(), SES_RemoveHwInterface(), SES_InitializePorts(), SES_MX_InitializePorts(), S_DP_TSN_Init_t, DP_TSN_DeInit(), DP_TSN_Init(), SES_portInit_t

### Community 55 - "SES_MX_GetPortDs"
Cohesion: 0.60
Nodes (5): SES_MX_GetPortDs(), SES_MX_SetPortDs(), SES_PtpGetPortDs(), SES_PtpSetPortDs(), TSN_ptp_port_ds_t

### Community 56 - "SES_MX_FlushDynamicTable"
Cohesion: 0.50
Nodes (4): SES_FlushDynamicTable(), SES_MX_FlushDynamicTable(), S_DP_TSN_FrerConfig, DP_TSN_FRER_Init()

### Community 57 - "SES_MstpGetAdminP2pMacStatus_non_blocking"
Cohesion: 0.48
Nodes (7): SES_MstpGetAdminP2pMacStatus(), SES_MstpGetAdminP2pMacStatus_non_blocking(), SES_MstpSetAdminP2pMac(), SES_MstpSetAdminP2pMac_non_blocking(), SES_MX_MstpGetAdminP2pMacStatus(), SES_MX_MstpSetAdminP2pMac(), TSN_ieee802_dot1q_mstp_admin_p2p_t

### Community 58 - "SES_MX_GetGpioDriveStrength"
Cohesion: 0.67
Nodes (7): SES_GetGpioDriveStrength(), SES_MX_GetGpioDriveStrength(), SES_MX_SetGpioDriveStrength(), SES_SetGpioDriveStrength(), SES_driveStrength_t, SES_gpioSignal_t, SES_typeDriveSignal_t

### Community 59 - "graphify reference: add a URL and watch a folder"
Cohesion: 0.50
Nodes (3): For /graphify add, For --watch, graphify reference: add a URL and watch a folder

### Community 60 - "EX_ConfigureDynamicLoopPrevention"
Cohesion: 0.33
Nodes (6): S_DP_TSN_FRER_UnicastMulticast_Rule, DP_TSN_FRER_UnicastMulticast(), SES_mac_t, EX_ConfigureDynamicLoopPrevention(), frer_normalize_port_mac(), LoopProtectionRule_t

### Community 61 - "SES_MX_AddStaticTableEntryEx"
Cohesion: 0.67
Nodes (6): SES_AddStaticTableEntryEx(), SES_MX_AddStaticTableEntryEx(), SES_MX_ReadStaticTableEntry(), SES_ReadStaticTableEntry(), SES_dynTblLookup_t, SES_dynTblSeqMgmt_t

### Community 62 - "SES_MX_GetFirmwareInfo"
Cohesion: 0.40
Nodes (6): SES_GetBootloaderFirmwareInfo(), SES_GetFirmwareInfo(), SES_MX_GetFirmwareInfo(), S_DP_TSN_AppInfo_t, DP_TSN_GetFirmwareVersion(), SES_appInfo_t

### Community 63 - "SES_MX_GetCmldsAsymmetryMeasurementModeDs"
Cohesion: 0.60
Nodes (5): SES_MX_GetCmldsAsymmetryMeasurementModeDs(), SES_MX_SetCmldsAsymmetryMeasurementModeDs(), SES_PtpGetCmldsAsymmetryMeasurementModeDs(), SES_PtpSetCmldsAsymmetryMeasurementModeDs(), TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t

### Community 64 - "graphify reference: commit hook and native CLAUDE.md integration"
Cohesion: 0.50
Nodes (3): For git commit hook, For native CLAUDE.md integration, graphify reference: commit hook and native CLAUDE.md integration

### Community 65 - "SES_MX_GetExternalPortConfigPortDs"
Cohesion: 0.60
Nodes (5): SES_MX_GetExternalPortConfigPortDs(), SES_MX_SetExternalPortConfigPortDs(), SES_PtpGetExternalPortConfigPortDs(), SES_PtpSetExternalPortConfigPortDs(), TSN_ptp_external_port_config_port_ds_t

### Community 66 - "SES_MX_GetPathTraceDs"
Cohesion: 0.60
Nodes (5): SES_MX_GetPathTraceDs(), SES_MX_SetPathTraceDs(), SES_PtpGetPathTraceDs(), SES_PtpSetPathTraceDs(), TSN_ptp_path_trace_ds_t

### Community 67 - "SES_MX_GetTimestampCorrectionPortDs"
Cohesion: 0.60
Nodes (5): SES_MX_GetTimestampCorrectionPortDs(), SES_MX_SetTimestampCorrectionPortDs(), SES_PtpGetTimestampCorrectionPortDs(), SES_PtpSetTimestampCorrectionPortDs(), TSN_ptp_timestamp_correction_port_ds_t

### Community 68 - "graphify reference: incremental update and cluster-only"
Cohesion: 0.50
Nodes (3): For --cluster-only, For --update (incremental re-extraction), graphify reference: incremental update and cluster-only

### Community 69 - "RPC_ReservePoolSem"
Cohesion: 0.14
Nodes (16): RPC_ReservePoolSem(), SES_MstpGetBridgeForwardDelay(), SES_MstpGetBridgeForwardDelay_non_blocking(), SES_MstpGetMstConfigId(), SES_MstpGetMstConfigId_non_blocking(), SES_MstpSetVlanToMstiMap(), SES_MstpSetVlanToMstiMap_non_blocking(), SES_MX_MstpGetBridgeForwardDelay() (+8 more)

### Community 70 - "SES_MstpGetPortRole_non_blocking"
Cohesion: 0.83
Nodes (4): SES_MstpGetPortRole(), SES_MstpGetPortRole_non_blocking(), SES_MX_MstpGetPortRole(), TSN_ieee802_dot1q_mstp_port_role_t

### Community 71 - "SES_MstpGetPortState_non_blocking"
Cohesion: 0.83
Nodes (4): SES_MstpGetPortState(), SES_MstpGetPortState_non_blocking(), SES_MX_MstpGetPortState(), TSN_ieee802_dot1q_mstp_port_state_t

### Community 72 - "SES_GetLearnMode_non_blocking"
Cohesion: 0.83
Nodes (4): SES_GetLearnMode(), SES_GetLearnMode_non_blocking(), SES_MX_GetLearnMode(), SES_learningMode_t

### Community 73 - "SES_MX_GetSoftwareInterfaceStatistics"
Cohesion: 0.83
Nodes (4): SES_GetSoftwareInterfaceStatistics(), SES_MX_GetSoftwareInterfaceStatistics(), SES_ethStatistics_t, SES_spiStatistics_t

### Community 74 - "SES_MdioSetClockSpeed_non_blocking"
Cohesion: 0.83
Nodes (4): SES_MdioSetClockSpeed(), SES_MdioSetClockSpeed_non_blocking(), SES_MX_MdioSetClockSpeed(), SES_mdioFreq_t

### Community 75 - "SES_ReadDynamicTable_non_blocking"
Cohesion: 0.83
Nodes (4): SES_MX_ReadDynamicTable(), SES_ReadDynamicTable(), SES_ReadDynamicTable_non_blocking(), SES_dynTblEntry_t

### Community 76 - "SES_MX_CreatePtpInstance"
Cohesion: 0.83
Nodes (4): SES_MX_CreatePtpInstance(), SES_PtpCreatePtpInstance(), TSN_ptp_init_instance_ds_t, TSN_ptp_instance_type_t

### Community 77 - "SES_MX_SetVlanMode"
Cohesion: 0.50
Nodes (4): SES_MX_SetVlanMode(), SES_SetVlanMode(), DP_TSN_SetVlanMode(), sesSetVlanModeMap()

### Community 80 - "ETH_RxSesFramesByEtypeWrapper"
Cohesion: 0.67
Nodes (3): ETH_RxSesFramesByEtypeWrapper(), ETH_matchData_t, ETH_rxCallback_tp

### Community 81 - "SES_MstpGetPortId_non_blocking"
Cohesion: 0.67
Nodes (3): SES_MstpGetPortId(), SES_MstpGetPortId_non_blocking(), SES_MX_MstpGetPortId()

### Community 82 - "SES_MstpSetRestrictedRole_non_blocking"
Cohesion: 0.67
Nodes (3): SES_MstpSetRestrictedRole(), SES_MstpSetRestrictedRole_non_blocking(), SES_MX_MstpSetRestrictedRole()

### Community 83 - "SES_MX_GetCmldsLinkPortStatisticsDs"
Cohesion: 1.00
Nodes (3): SES_MX_GetCmldsLinkPortStatisticsDs(), SES_PtpGetCmldsLinkPortStatisticsDs(), TSN_ptp_cmlds_link_port_statistics_ds_t

### Community 84 - "SES_MX_GetCommonServicesPortDs"
Cohesion: 1.00
Nodes (3): SES_MX_GetCommonServicesPortDs(), SES_PtpGetCommonServicesPortDs(), TSN_ptp_common_services_port_ds_t

### Community 85 - "SES_MX_GetCurrentDs"
Cohesion: 1.00
Nodes (3): SES_MX_GetCurrentDs(), SES_PtpGetCurrentDs(), TSN_ptp_current_ds_t

### Community 86 - "SES_MX_GetCmldsDefaultDs"
Cohesion: 1.00
Nodes (3): SES_MX_GetCmldsDefaultDs(), SES_PtpGetCmldsDefaultDs(), TSN_ptp_cmlds_default_ds_t

### Community 87 - "SES_MX_GetPortStatisticsDs"
Cohesion: 1.00
Nodes (3): SES_MX_GetPortStatisticsDs(), SES_PtpGetPortStatisticsDs(), TSN_ptp_port_statistics_ds_t

## Knowledge Gaps
- **41 isolated node(s):** `Usage`, `What graphify is for`, `Step 0 - GitHub repos and multi-path merge (only if a URL or several paths)`, `Step 1 - Ensure graphify is installed`, `Step 2 - Detect files` (+36 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **4 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `SES_PORT_WaitSemaphore()` connect `SES_PORT_WaitSemaphore` to `SES_switch.c`, `SES_lldp.c`, `SES_prp_hsr.c`, `SES_preemption.c`, `SES_mac_t`, `SES_PORT_FT4222_interface.c`, `RPC_ReturnPoolSem`, `SES_frer.c`, `SES_mrp.c`, `SES_ROUTE_api.c`, `RPC_ProcessResponse`, `SES_mac_t`, `SES_mstp.c`, `TSN_ieee802_dot1q_types_port_number_t`, `SES_frame_api.c`, `SMP_stack_api.c`, `sesID_t`, `SES_switch_time.c`, `DP_TSN_lib.c`, `RPC_cbFunc_tp`, `SES_stream.c`, `SES_firmware_update_control.c`, `SES_igmp.c`, `SES_gpioTimerSignal_t`, `SES_time_synchronization.c`, `SES_sendlist.c`, `SES_PORT_ETH_interface.c`, `RPC_sem_t`, `SES_MstpGetDesignatedBridgeInfo_non_blocking`, `SES_psfp.c`, `SES_MstpSetProtocolVersion_non_blocking`, `sesConfigurePtpClock`, `SES_vlan.c`, `SES_SubscribeEvent_non_blocking`, `SES_QbvGetStats_non_blocking`, `SES_MX_GetCmldsLinkPortDs`, `DP_TSN_Init`, `SES_MX_GetPortDs`, `SES_MX_FlushDynamicTable`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_MX_GetGpioDriveStrength`, `SES_MX_AddStaticTableEntryEx`, `SES_MX_GetFirmwareInfo`, `SES_MX_GetCmldsAsymmetryMeasurementModeDs`, `SES_MX_GetExternalPortConfigPortDs`, `SES_MX_GetPathTraceDs`, `SES_MX_GetTimestampCorrectionPortDs`, `RPC_ReservePoolSem`, `SES_MstpGetPortRole_non_blocking`, `SES_MstpGetPortState_non_blocking`, `SES_GetLearnMode_non_blocking`, `SES_MX_GetSoftwareInterfaceStatistics`, `SES_MdioSetClockSpeed_non_blocking`, `SES_ReadDynamicTable_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_MX_SetVlanMode`, `SES_MstpGetPortId_non_blocking`, `SES_MstpSetRestrictedRole_non_blocking`, `SES_MX_GetCmldsLinkPortStatisticsDs`, `SES_MX_GetCommonServicesPortDs`, `SES_MX_GetCurrentDs`, `SES_MX_GetCmldsDefaultDs`, `SES_MX_GetPortStatisticsDs`?**
  _High betweenness centrality (0.171) - this node is a cross-community bridge._
- **Why does `RPC_ReservePoolSem()` connect `RPC_ReservePoolSem` to `SES_switch.c`, `SES_lldp.c`, `SES_prp_hsr.c`, `SES_preemption.c`, `SES_mac_t`, `RPC_ReturnPoolSem`, `SES_frer.c`, `SES_PORT_WaitSemaphore`, `SES_mrp.c`, `SES_ROUTE_api.c`, `SES_mac_t`, `SES_mstp.c`, `TSN_ieee802_dot1q_types_port_number_t`, `SES_frame_api.c`, `sesID_t`, `SES_switch_time.c`, `DP_TSN_lib.c`, `RPC_cbFunc_tp`, `SES_stream.c`, `SES_igmp.c`, `SES_gpioTimerSignal_t`, `SES_time_synchronization.c`, `SES_sendlist.c`, `RPC_sem_t`, `SES_MstpGetDesignatedBridgeInfo_non_blocking`, `SES_psfp.c`, `SES_MstpSetProtocolVersion_non_blocking`, `sesConfigurePtpClock`, `SES_vlan.c`, `SES_SubscribeEvent_non_blocking`, `SES_QbvGetStats_non_blocking`, `SES_MX_GetCmldsLinkPortDs`, `DP_TSN_Init`, `SES_MX_GetPortDs`, `SES_MX_FlushDynamicTable`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_MX_GetGpioDriveStrength`, `SES_MX_AddStaticTableEntryEx`, `SES_MX_GetFirmwareInfo`, `SES_MX_GetCmldsAsymmetryMeasurementModeDs`, `SES_MX_GetExternalPortConfigPortDs`, `SES_MX_GetPathTraceDs`, `SES_MX_GetTimestampCorrectionPortDs`, `SES_MstpGetPortRole_non_blocking`, `SES_MstpGetPortState_non_blocking`, `SES_GetLearnMode_non_blocking`, `SES_MX_GetSoftwareInterfaceStatistics`, `SES_MdioSetClockSpeed_non_blocking`, `SES_ReadDynamicTable_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_MX_SetVlanMode`, `SES_MstpGetPortId_non_blocking`, `SES_MstpSetRestrictedRole_non_blocking`, `SES_MX_GetCmldsLinkPortStatisticsDs`, `SES_MX_GetCommonServicesPortDs`, `SES_MX_GetCurrentDs`, `SES_MX_GetCmldsDefaultDs`, `SES_MX_GetPortStatisticsDs`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Why does `RPC_ReturnPoolSem()` connect `RPC_ReturnPoolSem` to `SES_switch.c`, `SES_lldp.c`, `SES_prp_hsr.c`, `SES_preemption.c`, `SES_mac_t`, `SES_frer.c`, `SES_PORT_WaitSemaphore`, `SES_mrp.c`, `SES_ROUTE_api.c`, `SES_mac_t`, `SES_mstp.c`, `TSN_ieee802_dot1q_types_port_number_t`, `SES_frame_api.c`, `sesID_t`, `SES_switch_time.c`, `DP_TSN_lib.c`, `RPC_cbFunc_tp`, `SES_stream.c`, `SES_igmp.c`, `SES_gpioTimerSignal_t`, `SES_time_synchronization.c`, `SES_sendlist.c`, `RPC_sem_t`, `SES_MstpGetDesignatedBridgeInfo_non_blocking`, `SES_psfp.c`, `SES_MstpSetProtocolVersion_non_blocking`, `sesConfigurePtpClock`, `SES_vlan.c`, `SES_SubscribeEvent_non_blocking`, `SES_QbvGetStats_non_blocking`, `SES_MX_GetCmldsLinkPortDs`, `DP_TSN_Init`, `SES_MX_GetPortDs`, `SES_MX_FlushDynamicTable`, `SES_MstpGetAdminP2pMacStatus_non_blocking`, `SES_MX_GetGpioDriveStrength`, `SES_MX_AddStaticTableEntryEx`, `SES_MX_GetFirmwareInfo`, `SES_MX_GetCmldsAsymmetryMeasurementModeDs`, `SES_MX_GetExternalPortConfigPortDs`, `SES_MX_GetPathTraceDs`, `SES_MX_GetTimestampCorrectionPortDs`, `RPC_ReservePoolSem`, `SES_MstpGetPortRole_non_blocking`, `SES_MstpGetPortState_non_blocking`, `SES_GetLearnMode_non_blocking`, `SES_MX_GetSoftwareInterfaceStatistics`, `SES_MdioSetClockSpeed_non_blocking`, `SES_ReadDynamicTable_non_blocking`, `SES_MX_CreatePtpInstance`, `SES_MX_SetVlanMode`, `SES_MstpGetPortId_non_blocking`, `SES_MstpSetRestrictedRole_non_blocking`, `SES_MX_GetCmldsLinkPortStatisticsDs`, `SES_MX_GetCommonServicesPortDs`, `SES_MX_GetCurrentDs`, `SES_MX_GetCmldsDefaultDs`, `SES_MX_GetPortStatisticsDs`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Are the 412 inferred relationships involving `SES_PORT_WaitSemaphore()` (e.g. with `SES_PORT_ETH_Init()` and `SES_PORT_ETH_Release()`) actually correct?**
  _`SES_PORT_WaitSemaphore()` has 412 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReservePoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReservePoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReturnPoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReturnPoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._
- **Are the 349 inferred relationships involving `RPC_GetReqBufAndRespDataStore()` (e.g. with `SES_SubscribeEvent_non_blocking()` and `SES_GetCollectorQueuePriority_non_blocking()`) actually correct?**
  _`RPC_GetReqBufAndRespDataStore()` has 349 INFERRED edges - model-reasoned connections that need verification._