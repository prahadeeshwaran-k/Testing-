# Graph Report - DP-TSN-LIB-1V00  (2026-12-03)

## Corpus Check
- 171 files · ~333,692 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 2000 nodes · 9046 edges · 93 communities
- Extraction: 64% EXTRACTED · 36% INFERRED · 0% AMBIGUOUS · INFERRED: 3217 edges (avg confidence: 0.85)
- Token cost: AST extraction used zero LLM tokens. Semantic agent token counts were unavailable.

## Graph Health
- The raw extraction contained 973 edges with dangling endpoints and 87 same-endpoint edges subject to collapse in the undirected graph.
- The AST parser reported syntax errors in `ADIN_lib_arm64_lin/smp-stk/inc/SMP_debug.h` at line 52 and `DP_TSN_inc/cJSON.h` at line 128. It extracted no symbols from those headers.
- Detection left compiled object files and Makefiles outside the supported corpus.

## Community Hubs (Navigation)
- Switch Control APIs
- Link Layer Discovery
- PRP and HSR Redundancy
- Frame Preemption APIs
- RPC Request Construction
- VLAN Control APIs
- RPC and SMP Types
- SPI Transport Drivers
- MSTP Port Queries
- Frame Replication and Elimination
- RPC Client Synchronization
- Multiple Registration Protocol
- SES Device Routing
- JSON Parsing Internals
- RPC Response Dispatch
- Stream Filtering and Policing
- JSON Configuration Loading
- MSTP Bridge Configuration
- Scheduled Traffic Gates
- Frame Send and Receive
- SMP Message Transport
- MST Instance Management
- JSON Object Mutation
- Switch Clock Control
- DP TSN Public API
- MSTP Bridge Timing
- JSON Allocation and Creation
- Remote Interface Lookup
- Logical MAC Configuration
- Firmware Transfer Control
- IGMP Snooping APIs
- JSON Value Serialization
- GPIO Timer Controls
- PTP Instance Management
- Firmware Update Examples
- VLAN Port Configuration
- Scheduled Frame Send Lists
- Stream Lookup Tables
- DP TSN Status Reporting
- Ethernet Transport Driver
- MSTP Edge Port Controls
- MSTP Bridge Identifiers
- PSFP Table Indexing
- PSFP Ethernet Callbacks
- MSTP Protocol Settings
- PTP Clock Configuration
- Graphify Setup and Transcription
- Event Subscription Callbacks
- PRP and HSR Startup
- PTP Link and Parent Data
- Graph Updates and Watch
- Graph Construction Pipeline
- Firmware Binary Upload
- Device Lifecycle Management
- Graphify Repository Automation
- Graph Query Traversal
- MSTP Point-to-Point Mode
- GPIO Drive Strength
- Graph Export Formats
- FRER Loop Prevention
- Static Forwarding Table
- Firmware Version Queries
- CMLDS Asymmetry Measurement
- PTP Default Dataset
- PTP External Port Configuration
- PTP Path Trace
- PTP Timestamp Correction
- Semantic Extraction Rules
- MST Configuration Identifier
- MSTP Port Roles
- MSTP Port States
- Switch Learning Mode
- Software Interface Statistics
- MDIO Clock Speed
- Dynamic Forwarding Table
- PTP Instance Creation
- VLAN Mode Mapping
- Cross-Repository Graph Merging
- EtherType Receive Callback
- MSTP Port Path Cost
- MSTP Port Priority
- CMLDS Link Port Statistics
- PTP Common Services Ports
- PTP Current Dataset
- PTP Port Description
- PTP Port Statistics
- PTP Time Properties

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

## Communities (93 total, 0 thin omitted)

### Community 0 - "Switch Control APIs"
Cohesion: 0.04
Nodes (170): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddExtendedStaticRoute_IPv4TcpUdp(), SES_AddExtendedStaticRoute_IPv6TcpUdp(), SES_AddExtendedStaticRoute_Simple(), SES_AddStaticTableEntry() (+162 more)

### Community 1 - "Link Layer Discovery"
Cohesion: 0.08
Nodes (87): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_LLDP_ClearRemoteStatistics(), SES_LLDP_ClearRemoteStatistics_non_blocking(), SES_LLDP_ClearRxStatistics(), SES_LLDP_ClearRxStatistics_non_blocking() (+79 more)

### Community 2 - "PRP and HSR Redundancy"
Cohesion: 0.07
Nodes (85): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddVlanSupervisionFrame(), SES_AddVlanSupervisionFrame_non_blocking(), SES_ClearLreStatistics(), SES_ClearLreStatistics_non_blocking() (+77 more)

### Community 3 - "Frame Preemption APIs"
Cohesion: 0.09
Nodes (83): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, SES_MX_PREEMPT_ClearStats(), SES_MX_PREEMPT_CollectStats() (+75 more)

### Community 4 - "RPC Request Construction"
Cohesion: 0.14
Nodes (80): Put16(), Put32(), Put64(), PutBv(), PutPad16(), PutPad8(), RPC_cbFunc_tp, RPC_GetReqBufAndRespDataStore() (+72 more)

### Community 5 - "VLAN Control APIs"
Cohesion: 0.11
Nodes (72): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, SES_vlanMode_t, SES_vlanPortType_t, sesID_t, SES_AddVlanPortRemapEntry(), SES_AddVlanPortRemapEntry_non_blocking() (+64 more)

### Community 6 - "RPC and SMP Types"
Cohesion: 0.09
Nodes (6): ETH_XmitFrameWrapper(), TSN_ieee802_dot1q_frame_preemption_config_t, TSN_ieee802_dot1q_frame_preemption_state_t, PRE_GetConfigWrapper(), PRE_GetStateWrapper(), ETH_frameData_t

### Community 7 - "SPI Transport Drivers"
Cohesion: 0.06
Nodes (46): SES_PORT_Free(), SES_PORT_Malloc(), LogMessage(), SES_PORT_CreatePcapFile(), SES_PORT_LogHeaderlessMessage(), SES_PORT_LogMessage(), SES_PORT_filterOperation_t, RcvPacketsAsyncTask() (+38 more)

### Community 8 - "MSTP Port Queries"
Cohesion: 0.07
Nodes (54): RPC_sem_t, RPC_ReservePoolSem(), SES_mac_t, SES_MstpForceBpduMigrationCheck(), SES_MstpForceBpduMigrationCheck_non_blocking(), SES_MstpGetAdminEdgePortStatus(), SES_MstpGetAdminEdgePortStatus_non_blocking(), SES_MstpGetAutoEdgePortStatus() (+46 more)

### Community 9 - "Frame Replication and Elimination"
Cohesion: 0.15
Nodes (52): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, CopyFrerAndStreamStructsIntoMessage(), SES_FrerConfigureListenerProxyForStream(), SES_FrerConfigureListenerProxyForStream_non_blocking(), SES_FrerConfigureRelaySystemForStream() (+44 more)

### Community 10 - "RPC Client Synchronization"
Cohesion: 0.08
Nodes (46): SES_PORT_DeleteSemaphore(), SES_PORT_SignalSemaphore(), SES_PORT_WaitSemaphore(), SES_PORT_SPI_EnableReadOperations(), ThreadSpiIrq(), SES_PORT_SPI_EnableReadOperations(), SES_PORT_SPI_Release(), RPC_GetReqBuf() (+38 more)

### Community 12 - "Multiple Registration Protocol"
Cohesion: 0.12
Nodes (47): RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_MrpClearDomainError(), SES_MrpClearDomainError_non_blocking(), SES_MrpGetBestManagerInfo(), SES_MrpGetBestManagerInfo_non_blocking() (+39 more)

### Community 13 - "SES Device Routing"
Cohesion: 0.10
Nodes (43): AssembleMessage(), AttachEthSmpHeader(), AttachPad(), AttachSpiCommand(), AttachSpiSmpHeader(), SES_messageElement_t, SES_PORT_filterOperation_t, SES_PORT_interfaceError_t (+35 more)

### Community 14 - "JSON Parsing Internals"
Cohesion: 0.10
Nodes (35): cJSON_Hooks, buffer_skip_whitespace(), case_insensitive_strcmp(), cast_away_const(), cJSON_AddFalseToObject(), cJSON_AddNullToObject(), cJSON_AddObjectToObject(), cJSON_AddTrueToObject() (+27 more)

### Community 15 - "RPC Response Dispatch"
Cohesion: 0.07
Nodes (40): Pull16(), Pull32(), Pull64(), RPC_ProcessResponse(), RPC_ResponseDataStoreFind(), UnpackResponse(), sesID_t, SES_Event_SmpMsgCallback() (+32 more)

### Community 16 - "Stream Filtering and Policing"
Cohesion: 0.10
Nodes (40): SES_mac_t, TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, SES_MX_PSFP_DisableFlowMeter(), SES_MX_PSFP_EnableFlowMeter(), SES_MX_PSFP_GetFlowMeterStatus(), SES_MX_PSFP_GetStats(), SES_MX_PSFP_GetStreamFilterStatus() (+32 more)

### Community 17 - "JSON Configuration Loading"
Cohesion: 0.17
Nodes (38): DP_TSN_EthInitParams_t, DP_TSN_PortInit_t, DP_TSN_PortSpidevInitParams_t, cJSON_GetArrayItem(), cJSON_GetArraySize(), cJSON_GetObjectItem(), cJSON_IsArray(), cJSON_IsBool() (+30 more)

### Community 18 - "MSTP Bridge Configuration"
Cohesion: 0.09
Nodes (36): SES_MstpGetBridgeHelloTime(), SES_MstpGetBridgeHelloTime_non_blocking(), SES_MstpGetBridgeMaxAge(), SES_MstpGetBridgeMaxAge_non_blocking(), SES_MstpGetBridgePriority(), SES_MstpGetBridgePriority_non_blocking(), SES_MstpGetMaxAge(), SES_MstpGetMaxAge_non_blocking() (+28 more)

### Community 19 - "Scheduled Traffic Gates"
Cohesion: 0.20
Nodes (36): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_MX_QbvClearStats(), SES_MX_QbvGetGateOperational(), SES_MX_QbvGetGateParameters(), SES_MX_QbvGetQueueMaxSduTable(), SES_MX_QbvGetStats() (+28 more)

### Community 20 - "Frame Send and Receive"
Cohesion: 0.17
Nodes (30): RPC_cbFunc_tp, RPC_sem_t, SES_matchData_t, SES_rxCallback_tp, sesID_t, SES_GetCollectorQueuePriority(), SES_GetCollectorQueuePriority_non_blocking(), SES_MX_GetCollectorQueuePriority() (+22 more)

### Community 21 - "SMP Message Transport"
Cohesion: 0.12
Nodes (27): SES_PORT_CreateSemaphore(), SES_messageElement_t, sesID_t, RPC_ClientInit(), RPC_SendRequestByElements(), RPC_InitApiSets(), SES_ROUTE_Init(), SES_ImageTransferInit() (+19 more)

### Community 22 - "MST Instance Management"
Cohesion: 0.09
Nodes (29): Put8(), RPC_cbFunc_tp, SES_MstpCreateMstInstance(), SES_MstpCreateMstInstance_non_blocking(), SES_MstpEnableSpanningTreeAllPorts(), SES_MstpEnableSpanningTreeAllPorts_non_blocking(), SES_MstpGetActiveVlansInMsti(), SES_MstpGetActiveVlansInMsti_non_blocking() (+21 more)

### Community 23 - "JSON Object Mutation"
Cohesion: 0.11
Nodes (29): add_item_to_array(), cJSON, cJSON_AddItemReferenceToArray(), cJSON_AddItemToArray(), cJSON_DeleteItemFromArray(), cJSON_DeleteItemFromObject(), cJSON_DeleteItemFromObjectCaseSensitive(), cJSON_DetachItemFromArray() (+21 more)

### Community 24 - "Switch Clock Control"
Cohesion: 0.18
Nodes (27): SES_portTimer_t, SES_timer_t, SES_MX_Set1588Timer(), SES_MX_SetPortTimer(), RPC_cbFunc_tp, RPC_sem_t, SES_portTimer_t, SES_timer_t (+19 more)

### Community 25 - "DP TSN Public API"
Cohesion: 0.08
Nodes (26): SES_MX_SystemReset(), SES_SystemReset(), DP_TSN_mac_t, S_DP_TSN_FRER_Status, S_DP_TSN_FrerConfig, S_DP_TSN_PreemptionConfig_t, S_DP_TSN_PtpConfig, S_DP_TSN_Sched_Gate_Params_t (+18 more)

### Community 26 - "MSTP Bridge Timing"
Cohesion: 0.11
Nodes (25): sesID_t, SES_MstpDeleteMstInstance(), SES_MstpDeleteMstInstance_non_blocking(), SES_MstpExcludeVlanFromSpanningTree(), SES_MstpExcludeVlanFromSpanningTree_non_blocking(), SES_MstpGetForwardDelay(), SES_MstpGetForwardDelay_non_blocking(), SES_MstpGetMaxHops() (+17 more)

### Community 27 - "JSON Allocation and Creation"
Cohesion: 0.17
Nodes (23): add_item_to_object(), cJSON_AddArrayToObject(), cJSON_AddItemReferenceToObject(), cJSON_AddItemToObject(), cJSON_AddItemToObjectCS(), cJSON_AddNumberToObject(), cJSON_AddRawToObject(), cJSON_AddStringToObject() (+15 more)

### Community 28 - "Remote Interface Lookup"
Cohesion: 0.32
Nodes (21): SES_ROUTE_GetRemoteInterfaceIdxFromSesId(), RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_PSFP_DisableFlowMeter_non_blocking(), SES_PSFP_EnableFlowMeter_non_blocking(), SES_PSFP_GetFlowMeterIndex_non_blocking(), SES_PSFP_GetStreamFilterIndex_non_blocking() (+13 more)

### Community 29 - "Logical MAC Configuration"
Cohesion: 0.27
Nodes (19): PutMac(), RPC_cbFunc_tp, RPC_sem_t, SES_mac_t, sesID_t, SES_AddLogicalMac(), SES_AddLogicalMac_non_blocking(), SES_ApplyForwardMask() (+11 more)

### Community 30 - "Firmware Transfer Control"
Cohesion: 0.23
Nodes (19): sesID_t, CalculateFwUpdateBytes(), GetImageSize(), HandleProgrammingMessage(), HandleTransferStage(), HandleUploadState(), ImageRequestResponse(), ImageTransferStateMachine() (+11 more)

### Community 31 - "IGMP Snooping APIs"
Cohesion: 0.25
Nodes (19): RPC_cbFunc_tp, RPC_sem_t, sesID_t, SES_IgmpDisable(), SES_IgmpDisable_non_blocking(), SES_IgmpEnable(), SES_IgmpEnable_non_blocking(), SES_IgmpGetStatus() (+11 more)

### Community 32 - "JSON Value Serialization"
Cohesion: 0.24
Nodes (20): cJSON_bool, cJSON_AddBoolToObject(), cJSON_Compare(), cJSON_CreateBool(), cJSON_Duplicate(), cJSON_Duplicate_rec(), cJSON_PrintBuffered(), cJSON_PrintPreallocated() (+12 more)

### Community 33 - "GPIO Timer Controls"
Cohesion: 0.18
Nodes (18): SES_GetGpioTimerConfig(), SES_MX_GetGpioTimerConfig(), SES_MX_SetGpioDirection(), SES_MX_SetGpioOut(), SES_MX_SetGpioTimerConfig(), SES_SetGpioDirection(), SES_SetGpioOut(), SES_SetGpioTimerConfig() (+10 more)

### Community 34 - "PTP Instance Management"
Cohesion: 0.17
Nodes (17): SES_MX_DeletePtpInstance(), SES_MX_GetCmldsDefaultDs(), SES_MX_GetNumberLinkPorts(), SES_MX_GetNumberPtpInstances(), SES_MX_GetPtpInstanceIndexes(), SES_MX_PtpGetXmitPriority(), SES_MX_PtpSetXmitPriority(), SES_MX_PtpStart() (+9 more)

### Community 35 - "Firmware Update Examples"
Cohesion: 0.21
Nodes (14): fclose_wrapper(), fopen_wrapper(), fread_wrapper(), FILE, stat_wrapper(), FILE, SES_imageType_t, CloseFiles() (+6 more)

### Community 36 - "VLAN Port Configuration"
Cohesion: 0.31
Nodes (15): SES_SetVlanPortType(), SES_mac_t, SES_vlanMode_t, SES_vlanPortType_t, normalize_vlan_port_mac(), ses_GetVlanStatus(), ses_GeVlanStatus(), sesConfigureAccessPort() (+7 more)

### Community 37 - "Scheduled Frame Send Lists"
Cohesion: 0.20
Nodes (14): SES_AddFrameToSublist(), SES_MX_AddFrameToSublist(), SES_MX_RegisterFrame(), SES_MX_SendListCreate(), SES_MX_SendListStart(), SES_MX_StopRegisteredFrame(), SES_MX_SublistCreate(), SES_MX_UpdateRegisteredFrame() (+6 more)

### Community 38 - "Stream Lookup Tables"
Cohesion: 0.23
Nodes (14): SES_AddStream(), SES_AddStreamBlock(), SES_MX_AddStream(), SES_MX_AddStreamBlock(), SES_MX_ReadStreamBlock(), SES_MX_ReadStreamSlt(), SES_MX_RemoveStream(), SES_MX_RemoveStreamBlock() (+6 more)

### Community 39 - "DP TSN Status Reporting"
Cohesion: 0.15
Nodes (12): DP_TSN_GetPortStatus(), DP_TSN_mac_t, S_DP_TSN_AppInfo_t, S_DP_TSN_FRER_Status, S_DP_TSN_PtpStatusReport, DP_TSN_APP_StatusPrint(), DP_TSN_FRER_StatusPrint(), DP_TSN_Port_StatusPrint() (+4 more)

### Community 40 - "Ethernet Transport Driver"
Cohesion: 0.24
Nodes (11): ApplyFilter(), SES_PORT_intfType_t, CloseEthDriver(), GetLinkDescriptionEntry(), GetPcapAdaptorName(), InitEthDriver(), IsSourceMacInUse(), SendEthMessage() (+3 more)

### Community 41 - "MSTP Edge Port Controls"
Cohesion: 0.15
Nodes (13): RPC_sem_t, SES_MstpEnableSpanningTreePort(), SES_MstpEnableSpanningTreePort_non_blocking(), SES_MstpGetActiveMstiCount(), SES_MstpGetActiveMstiCount_non_blocking(), SES_MstpGetDisputedPortStatus(), SES_MstpGetDisputedPortStatus_non_blocking(), SES_MstpSetAutoEdgePort() (+5 more)

### Community 42 - "MSTP Bridge Identifiers"
Cohesion: 0.26
Nodes (13): SES_MstpGetBridgeId(), SES_MstpGetBridgeId_non_blocking(), SES_MstpGetCistRootId(), SES_MstpGetCistRootId_non_blocking(), SES_MstpGetDesignatedBridgeInfo(), SES_MstpGetDesignatedBridgeInfo_non_blocking(), SES_MstpGetRegionalRootId(), SES_MstpGetRegionalRootId_non_blocking() (+5 more)

### Community 43 - "PSFP Table Indexing"
Cohesion: 0.23
Nodes (12): SES_MX_PSFP_GetFlowMeterIndex(), SES_MX_PSFP_GetStreamFilterIndex(), SES_MX_PSFP_GetStreamGateIndex(), SES_MX_PSFP_ReturnFlowMeterIndex(), SES_MX_PSFP_ReturnStreamFilterIndex(), SES_MX_PSFP_ReturnStreamGateIndex(), SES_PSFP_GetFlowMeterIndex(), SES_PSFP_GetStreamFilterIndex() (+4 more)

### Community 44 - "PSFP Ethernet Callbacks"
Cohesion: 0.20
Nodes (11): TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t, TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t, ETH_GetFlowMeterStatusWrapper(), ETH_GetPsfpStatsWrapper(), ETH_GetStreamGateStatusWrapper(), ETH_flowMeterStatus_t, ETH_mac_t, ETH_psfpStatsFilterMatchMeter_t (+3 more)

### Community 45 - "MSTP Protocol Settings"
Cohesion: 0.27
Nodes (11): RPC_ReturnPoolSem(), SES_MstpGetProtocolVersion(), SES_MstpGetProtocolVersion_non_blocking(), SES_MstpGetRestrictedTcnStatus(), SES_MstpGetRestrictedTcnStatus_non_blocking(), SES_MstpSetProtocolVersion(), SES_MstpSetProtocolVersion_non_blocking(), SES_MX_MstpGetProtocolVersion() (+3 more)

### Community 46 - "PTP Clock Configuration"
Cohesion: 0.25
Nodes (10): SES_MX_GetPortDs(), SES_MX_InitCmlds(), SES_MX_SetPortDs(), SES_PtpGetPortDs(), SES_PtpInitCmlds(), SES_PtpSetPortDs(), sesConfigurePtpClock(), PtpConfig_t (+2 more)

### Community 47 - "Graphify Setup and Transcription"
Cohesion: 0.18
Nodes (11): Corpus-Aware Whisper Prompt, Media Transcription Reference, Whisper Transcription, Existing Graph Fast Path, Semantic Extraction, Codex Multi-Agent Extraction, Global Codex Skill Installation, Graphify Setup for Codex on Linux (+3 more)

### Community 48 - "Event Subscription Callbacks"
Cohesion: 0.38
Nodes (10): RPC_cbFunc_tp, RPC_sem_t, sesID_t, GetEventCallbackIndex(), SES_EventCallback(), SES_MX_SubscribeEvent(), SES_SubscribeEvent(), SES_SubscribeEvent_non_blocking() (+2 more)

### Community 49 - "PRP and HSR Startup"
Cohesion: 0.56
Nodes (10): SES_HsrStart(), SES_HsrStart_non_blocking(), SES_MX_HsrStart(), SES_MX_PrpStart(), SES_PrpStart(), SES_PrpStart_non_blocking(), MIB_PRP_HSR_lrePorts_t, MIB_PRP_HSR_rbInterlinkPorts_t (+2 more)

### Community 50 - "PTP Link and Parent Data"
Cohesion: 0.27
Nodes (10): SES_MX_GetCmldsLinkPortDs(), SES_MX_GetParentDs(), SES_MX_SetCmldsLinkPortDs(), SES_PtpGetCmldsLinkPortDs(), SES_PtpGetParentDs(), SES_PtpSetCmldsLinkPortDs(), S_DP_TSN_PtpStatusReport, DP_TSN_PTP_Status() (+2 more)

### Community 51 - "Graph Updates and Watch"
Cohesion: 0.20
Nodes (10): Debounced File Watch, Semantic Update Flag, URL Ingestion, URL Ingestion and Watch Reference, Cluster-only Rebuild, Incremental Build Reference, Incremental File Detection, Replace-on-Reextract Merge (+2 more)

### Community 52 - "Graph Construction Pipeline"
Cohesion: 0.20
Nodes (10): Community Labeling, Corpus Detection, Extraction Cost Tracking, Graph Clustering, Graph Health Diagnostics, Graph Merge, Graph Shrink Guard, Graphify Pipeline (+2 more)

### Community 53 - "Firmware Binary Upload"
Cohesion: 0.20
Nodes (7): DP_TSN_ImageLoaderSingleblock_Array(), DP_TSN_UploadFirmwareFromBin(), SES_imageType_t, sesID_t, SES_GetImageBlockFromBinFile(), SES_UploadFirmwareFromBin(), sesImageLoaderSingleblock_Array()

### Community 54 - "Device Lifecycle Management"
Cohesion: 0.36
Nodes (8): SES_RemoveDevice(), SES_RemoveHwInterface(), SES_InitializePorts(), SES_MX_InitializePorts(), S_DP_TSN_Init_t, DP_TSN_DeInit(), DP_TSN_Init(), SES_portInit_t

### Community 55 - "Graphify Repository Automation"
Cohesion: 0.25
Nodes (8): AST Update After Code Changes, Repository Graphify Instructions, Wiki-first Broad Navigation, Wiki Export, AST Post-Commit Hook, Graphify Hook Reference, Native CLAUDE.md Integration, Structural AST Extraction

### Community 56 - "Graph Query Traversal"
Cohesion: 0.29
Nodes (8): Graph-first Codebase Questions, BFS and DFS Traversal, Constrained Vocabulary Expansion, Graph Reflections, Graph Traversal Reference, Node Explanation, Query Result Feedback, Shortest Graph Path

### Community 57 - "MSTP Point-to-Point Mode"
Cohesion: 0.48
Nodes (7): SES_MstpGetAdminP2pMacStatus(), SES_MstpGetAdminP2pMacStatus_non_blocking(), SES_MstpSetAdminP2pMac(), SES_MstpSetAdminP2pMac_non_blocking(), SES_MX_MstpGetAdminP2pMacStatus(), SES_MX_MstpSetAdminP2pMac(), TSN_ieee802_dot1q_mstp_admin_p2p_t

### Community 58 - "GPIO Drive Strength"
Cohesion: 0.67
Nodes (7): SES_GetGpioDriveStrength(), SES_MX_GetGpioDriveStrength(), SES_MX_SetGpioDriveStrength(), SES_SetGpioDriveStrength(), SES_driveStrength_t, SES_gpioSignal_t, SES_typeDriveSignal_t

### Community 59 - "Graph Export Formats"
Cohesion: 0.29
Nodes (7): FalkorDB Export, Graphify Export Reference, GraphML Export, MCP Graph Server, Neo4j Export, SVG Export, Token Reduction Benchmark

### Community 60 - "FRER Loop Prevention"
Cohesion: 0.33
Nodes (6): S_DP_TSN_FRER_UnicastMulticast_Rule, DP_TSN_FRER_UnicastMulticast(), SES_mac_t, EX_ConfigureDynamicLoopPrevention(), frer_normalize_port_mac(), LoopProtectionRule_t

### Community 61 - "Static Forwarding Table"
Cohesion: 0.67
Nodes (6): SES_AddStaticTableEntryEx(), SES_MX_AddStaticTableEntryEx(), SES_MX_ReadStaticTableEntry(), SES_ReadStaticTableEntry(), SES_dynTblLookup_t, SES_dynTblSeqMgmt_t

### Community 62 - "Firmware Version Queries"
Cohesion: 0.40
Nodes (6): SES_GetBootloaderFirmwareInfo(), SES_GetFirmwareInfo(), SES_MX_GetFirmwareInfo(), S_DP_TSN_AppInfo_t, DP_TSN_GetFirmwareVersion(), SES_appInfo_t

### Community 63 - "CMLDS Asymmetry Measurement"
Cohesion: 0.60
Nodes (5): SES_MX_GetCmldsAsymmetryMeasurementModeDs(), SES_MX_SetCmldsAsymmetryMeasurementModeDs(), SES_PtpGetCmldsAsymmetryMeasurementModeDs(), SES_PtpSetCmldsAsymmetryMeasurementModeDs(), TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t

### Community 64 - "PTP Default Dataset"
Cohesion: 0.60
Nodes (5): SES_MX_GetDefaultDs(), SES_MX_SetDefaultDs(), SES_PtpGetDefaultDs(), SES_PtpSetDefaultDs(), TSN_ptp_default_ds_t

### Community 65 - "PTP External Port Configuration"
Cohesion: 0.60
Nodes (5): SES_MX_GetExternalPortConfigPortDs(), SES_MX_SetExternalPortConfigPortDs(), SES_PtpGetExternalPortConfigPortDs(), SES_PtpSetExternalPortConfigPortDs(), TSN_ptp_external_port_config_port_ds_t

### Community 66 - "PTP Path Trace"
Cohesion: 0.60
Nodes (5): SES_MX_GetPathTraceDs(), SES_MX_SetPathTraceDs(), SES_PtpGetPathTraceDs(), SES_PtpSetPathTraceDs(), TSN_ptp_path_trace_ds_t

### Community 67 - "PTP Timestamp Correction"
Cohesion: 0.60
Nodes (5): SES_MX_GetTimestampCorrectionPortDs(), SES_MX_SetTimestampCorrectionPortDs(), SES_PtpGetTimestampCorrectionPortDs(), SES_PtpSetTimestampCorrectionPortDs(), TSN_ptp_timestamp_correction_port_ds_t

### Community 68 - "Semantic Extraction Rules"
Cohesion: 0.40
Nodes (5): Deterministic Node IDs, Relationship Confidence, Semantic Extraction Specification, Semantic Hyperedges, Source File Provenance

### Community 69 - "MST Configuration Identifier"
Cohesion: 0.83
Nodes (4): SES_MstpGetMstConfigId(), SES_MstpGetMstConfigId_non_blocking(), SES_MX_MstpGetMstConfigId(), TSN_ieee802_dot1q_mstp_config_id_t

### Community 70 - "MSTP Port Roles"
Cohesion: 0.83
Nodes (4): SES_MstpGetPortRole(), SES_MstpGetPortRole_non_blocking(), SES_MX_MstpGetPortRole(), TSN_ieee802_dot1q_mstp_port_role_t

### Community 71 - "MSTP Port States"
Cohesion: 0.83
Nodes (4): SES_MstpGetPortState(), SES_MstpGetPortState_non_blocking(), SES_MX_MstpGetPortState(), TSN_ieee802_dot1q_mstp_port_state_t

### Community 72 - "Switch Learning Mode"
Cohesion: 0.83
Nodes (4): SES_GetLearnMode(), SES_GetLearnMode_non_blocking(), SES_MX_GetLearnMode(), SES_learningMode_t

### Community 73 - "Software Interface Statistics"
Cohesion: 0.83
Nodes (4): SES_GetSoftwareInterfaceStatistics(), SES_MX_GetSoftwareInterfaceStatistics(), SES_ethStatistics_t, SES_spiStatistics_t

### Community 74 - "MDIO Clock Speed"
Cohesion: 0.83
Nodes (4): SES_MdioSetClockSpeed(), SES_MdioSetClockSpeed_non_blocking(), SES_MX_MdioSetClockSpeed(), SES_mdioFreq_t

### Community 75 - "Dynamic Forwarding Table"
Cohesion: 0.83
Nodes (4): SES_MX_ReadDynamicTable(), SES_ReadDynamicTable(), SES_ReadDynamicTable_non_blocking(), SES_dynTblEntry_t

### Community 76 - "PTP Instance Creation"
Cohesion: 0.83
Nodes (4): SES_MX_CreatePtpInstance(), SES_PtpCreatePtpInstance(), TSN_ptp_init_instance_ds_t, TSN_ptp_instance_type_t

### Community 77 - "VLAN Mode Mapping"
Cohesion: 0.50
Nodes (4): SES_MX_SetVlanMode(), SES_SetVlanMode(), DP_TSN_SetVlanMode(), sesSetVlanModeMap()

### Community 78 - "Cross-Repository Graph Merging"
Cohesion: 0.50
Nodes (4): Cross-Repository Graph Merge, Cross-Repository Graph Reference, GitHub Repository Clone, Monorepo Graph Merge

### Community 80 - "EtherType Receive Callback"
Cohesion: 0.67
Nodes (3): ETH_RxSesFramesByEtypeWrapper(), ETH_matchData_t, ETH_rxCallback_tp

### Community 81 - "MSTP Port Path Cost"
Cohesion: 0.67
Nodes (3): SES_MstpSetPortPathCost(), SES_MstpSetPortPathCost_non_blocking(), SES_MX_MstpSetPortPathCost()

### Community 82 - "MSTP Port Priority"
Cohesion: 0.67
Nodes (3): SES_MstpSetPortPriority(), SES_MstpSetPortPriority_non_blocking(), SES_MX_MstpSetPortPriority()

### Community 83 - "CMLDS Link Port Statistics"
Cohesion: 1.00
Nodes (3): SES_MX_GetCmldsLinkPortStatisticsDs(), SES_PtpGetCmldsLinkPortStatisticsDs(), TSN_ptp_cmlds_link_port_statistics_ds_t

### Community 84 - "PTP Common Services Ports"
Cohesion: 1.00
Nodes (3): SES_MX_GetCommonServicesPortDs(), SES_PtpGetCommonServicesPortDs(), TSN_ptp_common_services_port_ds_t

### Community 85 - "PTP Current Dataset"
Cohesion: 1.00
Nodes (3): SES_MX_GetCurrentDs(), SES_PtpGetCurrentDs(), TSN_ptp_current_ds_t

### Community 86 - "PTP Port Description"
Cohesion: 1.00
Nodes (3): SES_MX_GetDescriptionPortDs(), SES_PtpGetDescriptionPortDs(), TSN_ptp_description_port_ds_t

### Community 87 - "PTP Port Statistics"
Cohesion: 1.00
Nodes (3): SES_MX_GetPortStatisticsDs(), SES_PtpGetPortStatisticsDs(), TSN_ptp_port_statistics_ds_t

### Community 88 - "PTP Time Properties"
Cohesion: 1.00
Nodes (3): SES_MX_GetTimePropertiesDs(), SES_PtpGetTimePropertiesDs(), TSN_ptp_time_properties_ds_t

## Knowledge Gaps
- **34 isolated node(s):** `Corpus Detection`, `Prompt-aware Semantic Cache`, `Graph Merge`, `Graph Clustering`, `Graph Health Diagnostics` (+29 more)
  These have ≤1 connection - possible missing edges or undocumented components.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `SES_PORT_WaitSemaphore()` connect `RPC Client Synchronization` to `Switch Control APIs`, `Link Layer Discovery`, `PRP and HSR Redundancy`, `Frame Preemption APIs`, `VLAN Control APIs`, `SPI Transport Drivers`, `MSTP Port Queries`, `Frame Replication and Elimination`, `Multiple Registration Protocol`, `SES Device Routing`, `RPC Response Dispatch`, `Stream Filtering and Policing`, `MSTP Bridge Configuration`, `Scheduled Traffic Gates`, `Frame Send and Receive`, `SMP Message Transport`, `MST Instance Management`, `Switch Clock Control`, `DP TSN Public API`, `MSTP Bridge Timing`, `Logical MAC Configuration`, `Firmware Transfer Control`, `IGMP Snooping APIs`, `GPIO Timer Controls`, `PTP Instance Management`, `Scheduled Frame Send Lists`, `Stream Lookup Tables`, `Ethernet Transport Driver`, `MSTP Edge Port Controls`, `MSTP Bridge Identifiers`, `PSFP Table Indexing`, `MSTP Protocol Settings`, `PTP Clock Configuration`, `Event Subscription Callbacks`, `PRP and HSR Startup`, `PTP Link and Parent Data`, `Device Lifecycle Management`, `MSTP Point-to-Point Mode`, `GPIO Drive Strength`, `Static Forwarding Table`, `Firmware Version Queries`, `CMLDS Asymmetry Measurement`, `PTP Default Dataset`, `PTP External Port Configuration`, `PTP Path Trace`, `PTP Timestamp Correction`, `MST Configuration Identifier`, `MSTP Port Roles`, `MSTP Port States`, `Switch Learning Mode`, `Software Interface Statistics`, `MDIO Clock Speed`, `Dynamic Forwarding Table`, `PTP Instance Creation`, `VLAN Mode Mapping`, `MSTP Port Path Cost`, `MSTP Port Priority`, `CMLDS Link Port Statistics`, `PTP Common Services Ports`, `PTP Current Dataset`, `PTP Port Description`, `PTP Port Statistics`, `PTP Time Properties`?**
  _High betweenness centrality (0.206) - this node is a cross-community bridge._
- **Why does `RPC_ReservePoolSem()` connect `MSTP Port Queries` to `Switch Control APIs`, `Link Layer Discovery`, `PRP and HSR Redundancy`, `Frame Preemption APIs`, `VLAN Control APIs`, `Frame Replication and Elimination`, `RPC Client Synchronization`, `Multiple Registration Protocol`, `SES Device Routing`, `Stream Filtering and Policing`, `MSTP Bridge Configuration`, `Scheduled Traffic Gates`, `Frame Send and Receive`, `MST Instance Management`, `Switch Clock Control`, `DP TSN Public API`, `MSTP Bridge Timing`, `Logical MAC Configuration`, `IGMP Snooping APIs`, `GPIO Timer Controls`, `PTP Instance Management`, `Scheduled Frame Send Lists`, `Stream Lookup Tables`, `MSTP Edge Port Controls`, `MSTP Bridge Identifiers`, `PSFP Table Indexing`, `MSTP Protocol Settings`, `PTP Clock Configuration`, `Event Subscription Callbacks`, `PRP and HSR Startup`, `PTP Link and Parent Data`, `Device Lifecycle Management`, `MSTP Point-to-Point Mode`, `GPIO Drive Strength`, `Static Forwarding Table`, `Firmware Version Queries`, `CMLDS Asymmetry Measurement`, `PTP Default Dataset`, `PTP External Port Configuration`, `PTP Path Trace`, `PTP Timestamp Correction`, `MST Configuration Identifier`, `MSTP Port Roles`, `MSTP Port States`, `Switch Learning Mode`, `Software Interface Statistics`, `MDIO Clock Speed`, `Dynamic Forwarding Table`, `PTP Instance Creation`, `VLAN Mode Mapping`, `MSTP Port Path Cost`, `MSTP Port Priority`, `CMLDS Link Port Statistics`, `PTP Common Services Ports`, `PTP Current Dataset`, `PTP Port Description`, `PTP Port Statistics`, `PTP Time Properties`?**
  _High betweenness centrality (0.072) - this node is a cross-community bridge._
- **Why does `RPC_ReturnPoolSem()` connect `MSTP Protocol Settings` to `Switch Control APIs`, `Link Layer Discovery`, `PRP and HSR Redundancy`, `Frame Preemption APIs`, `VLAN Control APIs`, `MSTP Port Queries`, `Frame Replication and Elimination`, `RPC Client Synchronization`, `Multiple Registration Protocol`, `SES Device Routing`, `Stream Filtering and Policing`, `MSTP Bridge Configuration`, `Scheduled Traffic Gates`, `Frame Send and Receive`, `MST Instance Management`, `Switch Clock Control`, `DP TSN Public API`, `MSTP Bridge Timing`, `Logical MAC Configuration`, `IGMP Snooping APIs`, `GPIO Timer Controls`, `PTP Instance Management`, `Scheduled Frame Send Lists`, `Stream Lookup Tables`, `MSTP Edge Port Controls`, `MSTP Bridge Identifiers`, `PSFP Table Indexing`, `PTP Clock Configuration`, `Event Subscription Callbacks`, `PRP and HSR Startup`, `PTP Link and Parent Data`, `Device Lifecycle Management`, `MSTP Point-to-Point Mode`, `GPIO Drive Strength`, `Static Forwarding Table`, `Firmware Version Queries`, `CMLDS Asymmetry Measurement`, `PTP Default Dataset`, `PTP External Port Configuration`, `PTP Path Trace`, `PTP Timestamp Correction`, `MST Configuration Identifier`, `MSTP Port Roles`, `MSTP Port States`, `Switch Learning Mode`, `Software Interface Statistics`, `MDIO Clock Speed`, `Dynamic Forwarding Table`, `PTP Instance Creation`, `VLAN Mode Mapping`, `MSTP Port Path Cost`, `MSTP Port Priority`, `CMLDS Link Port Statistics`, `PTP Common Services Ports`, `PTP Current Dataset`, `PTP Port Description`, `PTP Port Statistics`, `PTP Time Properties`?**
  _High betweenness centrality (0.072) - this node is a cross-community bridge._
- **Are the 412 inferred relationships involving `SES_PORT_WaitSemaphore()` (e.g. with `SES_PORT_ETH_Init()` and `SES_PORT_ETH_Release()`) actually correct?**
  _`SES_PORT_WaitSemaphore()` has 412 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReservePoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReservePoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._
- **Are the 353 inferred relationships involving `RPC_ReturnPoolSem()` (e.g. with `SES_PORT_SignalSemaphore()` and `SES_PORT_WaitSemaphore()`) actually correct?**
  _`RPC_ReturnPoolSem()` has 353 INFERRED edges - model-reasoned connections that need verification._
- **Are the 349 inferred relationships involving `RPC_GetReqBufAndRespDataStore()` (e.g. with `SES_SubscribeEvent_non_blocking()` and `SES_GetCollectorQueuePriority_non_blocking()`) actually correct?**
  _`RPC_GetReqBufAndRespDataStore()` has 349 INFERRED edges - model-reasoned connections that need verification._