---
title: "DP TSN Library — Software Programming and API Reference Manual"
lang: en
papersize: a4
---

**Source snapshot** 7 December 2026

**Document identification** Not assigned in the source

**DP software version** Not specified in the current implementation

**Validation scope** Public C interface, SDK integration and ARM64 example builds. Hardware execution was outside this validation.

::: {.cover-break}
:::

## Table of contents

1. [Introduction](#chapter-1)
2. [Software architecture](#chapter-2)
3. [Development environment and integration](#chapter-3)
4. [Library programming model](#chapter-4)
5. [Public data types, structures, enumerations and macros](#chapter-5)
6. [Functional programming guides](#chapter-6)
7. [Detailed API reference](#chapter-7)
8. [Complete application programming examples](#chapter-8)
9. [TSN configuration and API dependencies](#chapter-9)
10. [Error handling and troubleshooting](#chapter-10)
11. [Performance and implementation considerations](#chapter-11)
12. [API coverage and traceability](#chapter-12)
13. [Appendices](#chapter-13)

## List of figures

1. [Software architecture and host transport](#fig-software_architecture)
2. [Initialization sequence and rollback](#fig-initialization_sequence)
3. [Example Ethernet management and test network](#fig-ethernet_topology)
4. [Status API execution and output publication](#fig-api_execution)
5. [Application lifecycle](#fig-application_lifecycle)
6. [PTP instance and link-specific datasets](#fig-ptp_synchronization)
7. [PPS rising-edge callback path](#fig-pps_capture)
8. [Frame preemption configuration and verification](#fig-frame_preemption)
9. [PSFP lookup and filter associations](#fig-psfp_pipeline)
10. [FRER sequences and redundant paths](#fig-frer_pipeline)
11. [Firmware transfer and readiness verification](#fig-firmware_sequence)
12. [VLAN and PCP configuration boundaries](#fig-vlan_classification)
13. [Conceptual classification to transmission](#fig-egress_queues)
14. [Example 500 microsecond TAS cycle](#fig-tas_schedule)
15. [Failure handling and partial results](#fig-error_handling)

## List of tables

- [Table 3-1. Build and runtime dependencies.](#table-3-1)
- [Table 5-1. Members of `DP_TSN_PhyConfiguration_t`.](#table-5-1)
- [Table 5-2. Members of `DP_TSN_MiiClkConfig_t`.](#table-5-2)
- [Table 5-3. Members of `DP_TSN_PortInit_t`.](#table-5-3)
- [Table 5-4. Members of `DP_TSN_PortSpidevInitParams_t`.](#table-5-4)
- [Table 5-5. Members of `DP_TSN_DriverFunctions_t`.](#table-5-5)
- [Table 5-6. Members of `DP_TSN_EthInitParams_t`.](#table-5-6)
- [Table 5-7. Members of `S_DP_TSN_Init_t`.](#table-5-7)
- [Table 5-8. Members of `S_DP_TSN_AppInfo_t`.](#table-5-8)
- [Table 5-9. Members of `S_DP_TSN_PortStatistic_t`.](#table-5-9)
- [Table 5-10. Members of `S_DP_TSN_PtpConfig`.](#table-5-10)
- [Table 5-11. Members of `S_DP_TSN_SwitchTime_t`.](#table-5-11)
- [Table 5-12. Members of `DP_TSN_gpioConfig_t`.](#table-5-12)
- [Table 5-13. Members of `DP_TSN_PPS_gpioTimerConfig_t`.](#table-5-13)
- [Table 5-14. Members of `DP_TSN_PPS_inputCaptureEventParam_t`.](#table-5-14)
- [Table 5-15. Members of `S_DP_TSN_PortStatus`.](#table-5-15)
- [Table 5-16. Members of `S_DP_TSN_CmldsStatus`.](#table-5-16)
- [Table 5-17. Members of `S_DP_TSN_PtpStatusReport`.](#table-5-17)
- [Table 5-18. Members of `S_DP_TSN_FrerConfig`.](#table-5-18)
- [Table 5-19. Members of `S_DP_TSN_FrerStreamData`.](#table-5-19)
- [Table 5-20. Members of `DP_TSN_FRER_Port_Stats_t`.](#table-5-20)
- [Table 5-21. Members of `S_DP_TSN_FRER_Status`.](#table-5-21)
- [Table 5-22. Members of `S_DP_TSN_FRER_UnicastMulticast_Rule`.](#table-5-22)
- [Table 5-23. Members of `S_DP_TSN_VlanConfig`.](#table-5-23)
- [Table 5-24. Members of `S_DP_TSN_Vlan_Status_t`.](#table-5-24)
- [Table 5-25. Members of `S_DP_TSN_PreemptionConfig_t`.](#table-5-25)
- [Table 5-26. Members of `S_DP_TSN_PreemptionStatus_t`.](#table-5-26)
- [Table 5-27. Members of `S_DP_TSN_PSFP_StreamFilterConfig_t`.](#table-5-27)
- [Table 5-28. Members of `S_DP_TSN_PSFP_StreamFilterStatus_t`.](#table-5-28)
- [Table 5-29. Members of `S_DP_TSN_StreamConfig_t`.](#table-5-29)
- [Table 5-30. Members of `S_DP_TSN_StreamStatus_t`.](#table-5-30)
- [Table 5-31. Members of `S_DP_TSN_Sched_Operational_Gate_Entry_t`.](#table-5-31)
- [Table 5-32. Members of `S_DP_TSN_Sched_Gate_Operational_t`.](#table-5-32)
- [Table 5-33. Members of `S_DP_TSN_Sched_Gate_Stats_t`.](#table-5-33)
- [Table 5-34. Members of `S_DP_TSN_Sched_Gate_Control_Entry_t`.](#table-5-34)
- [Table 5-35. Members of `S_DP_TSN_Sched_Gate_Params_t`.](#table-5-35)
- [Table 5-36. Values of `DP_TSN_MiiMode_t`.](#table-5-36)
- [Table 5-37. Values of `DP_TSN_PhyType_t`.](#table-5-37)
- [Table 5-38. Values of `DP_TSN_PhySpeed_t`.](#table-5-38)
- [Table 5-39. Values of `DP_TSN_PhyDuplexMode_t`.](#table-5-39)
- [Table 5-40. Values of `DP_TSN_PhyMdiMdixConfig_t`.](#table-5-40)
- [Table 5-41. Values of `DP_TSN_PortSpiMode_t`.](#table-5-41)
- [Table 5-42. Values of `DP_TSN_PortIntfType_t`.](#table-5-42)
- [Table 5-43. Values of `DP_TSN_PortFilterOperation_t`.](#table-5-43)
- [Table 5-44. Values of `DP_timerMode_t`.](#table-5-44)
- [Table 5-45. Values of `DP_TSN_gpioTimerSignal_t`.](#table-5-45)
- [Table 5-46. Values of `DP_TSN_gpioTimerstate_t`.](#table-5-46)
- [Table 5-47. Values of `DP_TSN_GpioOutState_t`.](#table-5-47)
- [Table 5-48. Values of `DP_TSN_PtpPortState_t`.](#table-5-48)
- [Table 5-49. Values of `DP_TSN_FrerNodeType_t`.](#table-5-49)
- [Table 5-50. Values of `DP_TSN_VlanMode_t`.](#table-5-50)
- [Table 5-51. Values of `DP_TSN_VlanPortType_t`.](#table-5-51)
- [Table 5-52. Values of `DP_TSN_PreemptionVerifyStatus_t`.](#table-5-52)
- [Table 5-53. Values of `DP_TSN_mac_t`.](#table-5-53)
- [Table 5-54. Values of `DP_TSN_Sched_Op_Name_t`.](#table-5-54)
- [Table 5-55. Resource limits and selectors.](#table-5-55)
- [Table 5-56. Status and errors.](#table-5-56)
- [Table 5-57. Firmware progress milestones.](#table-5-57)
- [Table 5-58. Bit masks and index conventions.](#table-5-58)
- [Table 7-1. Parameters for DP_TSN_Init.](#table-7-1)
- [Table 7-2. Results for DP_TSN_Init.](#table-7-2)
- [Table 7-3. Parameters for DP_TSN_DeInit.](#table-7-3)
- [Table 7-4. Results for DP_TSN_DeInit.](#table-7-4)
- [Table 7-5. Results for DP_TSN_Reset.](#table-7-5)
- [Table 7-6. Parameters for DP_TSN_GetLinkState.](#table-7-6)
- [Table 7-7. Results for DP_TSN_GetLinkState.](#table-7-7)
- [Table 7-8. Parameters for DP_TSN_GetFirmwareVersion.](#table-7-8)
- [Table 7-9. Results for DP_TSN_GetFirmwareVersion.](#table-7-9)
- [Table 7-10. Parameters for DP_TSN_GetPortStatus.](#table-7-10)
- [Table 7-11. Results for DP_TSN_GetPortStatus.](#table-7-11)
- [Table 7-12. Parameters for DP_TSN_PTP_Init.](#table-7-12)
- [Table 7-13. Results for DP_TSN_PTP_Init.](#table-7-13)
- [Table 7-14. Parameters for DP_TSN_PTP_DeInit.](#table-7-14)
- [Table 7-15. Results for DP_TSN_PTP_DeInit.](#table-7-15)
- [Table 7-16. Parameters for DP_TSN_PTP_GetInstanceCount.](#table-7-16)
- [Table 7-17. Results for DP_TSN_PTP_GetInstanceCount.](#table-7-17)
- [Table 7-18. Parameters for DP_TSN_PTP_Status.](#table-7-18)
- [Table 7-19. Results for DP_TSN_PTP_Status.](#table-7-19)
- [Table 7-20. Parameters for DP_TSN_PTP_GetSwitchTime.](#table-7-20)
- [Table 7-21. Results for DP_TSN_PTP_GetSwitchTime.](#table-7-21)
- [Table 7-22. Results for DP_TSN_PTP_DiagnosticPulse_Enable.](#table-7-22)
- [Table 7-23. Results for DP_TSN_PTP_DiagnosticPulse_Disable.](#table-7-23)
- [Table 7-24. Parameters for DP_TSN_PPS_InputCapture_Init.](#table-7-24)
- [Table 7-25. Results for DP_TSN_PPS_InputCapture_Init.](#table-7-25)
- [Table 7-26. Parameters for DP_TSN_PPS_Timer_Event_Register.](#table-7-26)
- [Table 7-27. Results for DP_TSN_PPS_Timer_Event_Register.](#table-7-27)
- [Table 7-28. Parameters for DP_TSN_SetGpioDirection.](#table-7-28)
- [Table 7-29. Results for DP_TSN_SetGpioDirection.](#table-7-29)
- [Table 7-30. Parameters for DP_TSN_SetGpioOut.](#table-7-30)
- [Table 7-31. Results for DP_TSN_SetGpioOut.](#table-7-31)
- [Table 7-32. Parameters for DP_TSN_SetVlanMode.](#table-7-32)
- [Table 7-33. Results for DP_TSN_SetVlanMode.](#table-7-33)
- [Table 7-34. Parameters for DP_TSN_GetVlanStatus.](#table-7-34)
- [Table 7-35. Results for DP_TSN_GetVlanStatus.](#table-7-35)
- [Table 7-36. Parameters for DP_TSN_ResetVlanPort.](#table-7-36)
- [Table 7-37. Results for DP_TSN_ResetVlanPort.](#table-7-37)
- [Table 7-38. Parameters for DP_TSN_SetVlanPortMode.](#table-7-38)
- [Table 7-39. Results for DP_TSN_SetVlanPortMode.](#table-7-39)
- [Table 7-40. Parameters for DP_TSN_SetVlanPortModeAll.](#table-7-40)
- [Table 7-41. Results for DP_TSN_SetVlanPortModeAll.](#table-7-41)
- [Table 7-42. Parameters for DP_TSN_SetVlanPortType.](#table-7-42)
- [Table 7-43. Results for DP_TSN_SetVlanPortType.](#table-7-43)
- [Table 7-44. Parameters for DP_TSN_ConfigureAccessPort.](#table-7-44)
- [Table 7-45. Results for DP_TSN_ConfigureAccessPort.](#table-7-45)
- [Table 7-46. Parameters for DP_TSN_ConfigureTrunkPort.](#table-7-46)
- [Table 7-47. Results for DP_TSN_ConfigureTrunkPort.](#table-7-47)
- [Table 7-48. Parameters for DP_TSN_GetVlanForwardingList.](#table-7-48)
- [Table 7-49. Results for DP_TSN_GetVlanForwardingList.](#table-7-49)
- [Table 7-50. Parameters for DP_TSN_FRER_Init.](#table-7-50)
- [Table 7-51. Results for DP_TSN_FRER_Init.](#table-7-51)
- [Table 7-52. Parameters for DP_TSN_FRER_Remove.](#table-7-52)
- [Table 7-53. Results for DP_TSN_FRER_Remove.](#table-7-53)
- [Table 7-54. Parameters for DP_TSN_FRER_Status.](#table-7-54)
- [Table 7-55. Results for DP_TSN_FRER_Status.](#table-7-55)
- [Table 7-56. Parameters for DP_TSN_FRER_UnicastMulticast.](#table-7-56)
- [Table 7-57. Results for DP_TSN_FRER_UnicastMulticast.](#table-7-57)
- [Table 7-58. Parameters for DP_TSN_Set_Preemption.](#table-7-58)
- [Table 7-59. Results for DP_TSN_Set_Preemption.](#table-7-59)
- [Table 7-60. Parameters for DP_TSN_Disable_Preemption.](#table-7-60)
- [Table 7-61. Results for DP_TSN_Disable_Preemption.](#table-7-61)
- [Table 7-62. Parameters for DP_TSN_Get_PreemptionStatus.](#table-7-62)
- [Table 7-63. Results for DP_TSN_Get_PreemptionStatus.](#table-7-63)
- [Table 7-64. Parameters for DP_TSN_PSFP_AllocateStreamFilter.](#table-7-64)
- [Table 7-65. Results for DP_TSN_PSFP_AllocateStreamFilter.](#table-7-65)
- [Table 7-66. Parameters for DP_TSN_PSFP_SetStreamFilter.](#table-7-66)
- [Table 7-67. Results for DP_TSN_PSFP_SetStreamFilter.](#table-7-67)
- [Table 7-68. Parameters for DP_TSN_PSFP_DisableStreamFilter.](#table-7-68)
- [Table 7-69. Results for DP_TSN_PSFP_DisableStreamFilter.](#table-7-69)
- [Table 7-70. Parameters for DP_TSN_PSFP_GetStreamFilterStatus.](#table-7-70)
- [Table 7-71. Results for DP_TSN_PSFP_GetStreamFilterStatus.](#table-7-71)
- [Table 7-72. Parameters for DP_TSN_AddStream.](#table-7-72)
- [Table 7-73. Results for DP_TSN_AddStream.](#table-7-73)
- [Table 7-74. Parameters for DP_TSN_GetStreamStatus.](#table-7-74)
- [Table 7-75. Results for DP_TSN_GetStreamStatus.](#table-7-75)
- [Table 7-76. Parameters for DP_TSN_Set_ScheduledTrafficGateParams.](#table-7-76)
- [Table 7-77. Results for DP_TSN_Set_ScheduledTrafficGateParams.](#table-7-77)
- [Table 7-78. Parameters for DP_TSN_Disable_ScheduledTraffic.](#table-7-78)
- [Table 7-79. Results for DP_TSN_Disable_ScheduledTraffic.](#table-7-79)
- [Table 7-80. Parameters for DP_TSN_Get_ScheduledTrafficGateOperational.](#table-7-80)
- [Table 7-81. Results for DP_TSN_Get_ScheduledTrafficGateOperational.](#table-7-81)
- [Table 7-82. Parameters for DP_TSN_GetGateTime.](#table-7-82)
- [Table 7-83. Results for DP_TSN_GetGateTime.](#table-7-83)
- [Table 7-84. Parameters for DP_TSN_Get_ScheduledTrafficGateStats.](#table-7-84)
- [Table 7-85. Results for DP_TSN_Get_ScheduledTrafficGateStats.](#table-7-85)
- [Table 7-86. Parameters for DP_TSN_UploadFirmwareFromBin.](#table-7-86)
- [Table 7-87. Results for DP_TSN_UploadFirmwareFromBin.](#table-7-87)
- [Table 7-88. Parameters for DP_TSN_ImageLoaderSingleblock_Array.](#table-7-88)
- [Table 7-89. Results for DP_TSN_ImageLoaderSingleblock_Array.](#table-7-89)
- [Table 9-1. Recommended order and read-back checkpoints.](#table-9-1)
- [Table 10-1. Error diagnosis and recovery.](#table-10-1)
- [Table 11-1. Source-derived overhead and capacities.](#table-11-1)
- [Table 12-1. API inventory and traceability.](#table-12-1)
- [Table 13-1. Standards as feature references.](#table-13-1)
- [Table 13-2. Abbreviations.](#table-13-2)
- [Table 13-4. Parameter naming differences without a type mismatch.](#table-13-4)
- [Table 13-3. Document revision history.](#table-13-3)

# 1. Introduction {#chapter-1}

## 1.1 Purpose and scope

Use this manual to integrate the DP TSN C library with an embedded Linux host, configure the supported switch features, and verify the resulting device state. It is intended for embedded developers, integration teams and validation engineers. Chapters 3 and 4 cover first attachment and lifecycle. Chapters 5 and 7 are the source-indexed type and function references. Chapter 8 contains complete application programs.

The public API boundary is the set of function declarations in `Library/DP_TSN_inc/DP_TSN_lib.h`. The case-sensitive names in this snapshot are `DP_TSN_lib.h` and `DP_TSN_lib.c`. The Linux application ships a synchronized copy of the header. The C ABI includes fixed-length structures, integer status values and callbacks. Application utilities and the wider SES SDK have their own interfaces.

## 1.2 Hardware and feature scope

The SDK and repository guides target the Analog Devices ADIN3310/ADIN6310 switch family. The DP host implementation contains an ARM64 Linux build with raw Ethernet or Linux spidev transport. Port profiles describe up to six physical port slots and support SDK PHY selections including ADIN1100, ADIN1200 and ADIN1300. Board wiring, silicon variant, image and firmware revision govern actual availability. The supplied hardcoded and JSON configurations describe one board wiring profile.

DP exposes host attachment, port and firmware diagnostics, VLAN and PCP settings, Ethernet PTP, PPS capture and GPIO, Qbv gate scheduling, frame preemption, PSFP ingress filters and static stream lookup, and FRER configuration and recovery statistics. IEEE terminology identifies the protocol feature family. This manual provides no conformance certification.

## 1.3 References and conventions

- **DP.H** is `Library/DP_TSN_inc/DP_TSN_lib.h`. **DP.C** is `Library/DP_TSN_src/DP_TSN_lib.c`. Locations cite the line at which the declaration, definition or relevant operation starts.
- **SDK** means `Library/ADIN_lib_arm64_lin`. Its service trees contain `SES_*.h`, SDK implementation files and the `TSN_*.h` model. `Library/DP_TSN_inc/TSN.h` is the internal include aggregation point.
- **Application** means `Application/app_src`, `Application/app_inc`, `Application/Makefile` and `Application/config.json`. The workspace-root `config.json` has its own VLAN configuration.
- Analog Devices UG-2287 Rev. D, *ADIN3310/ADIN6310 Software Driver User Guide*, is bundled as `adin3310-6310-driver-ug-2287.pdf`. UG-2280 Rev. D, *ADIN6310 Hardware and TSN Switch Evaluation User Guide*, is bundled as `eval-adin6310-ug-2280.pdf`. The relevant PTP sections and table locations are indexed in `PTP_CAPABILITIES.md`.
- The historical IEEE amendment labels in §13 identify functional concepts. Check the applicable edition or profile selected for a deployment. [IEEE 802.1 TSN Task Group](https://1.ieee802.org/tsn/)

# 2. Software architecture {#chapter-2}

## 2.1 Control path

![Figure 1. Software architecture and host transport.](diagrams/software_architecture.svg){#fig-software_architecture width=63%}


The application calls the DP symbols in the shared library. DP validates arguments, constructs SES objects and invokes SDK calls from the same library artifact. Control data is serialized and routed by `ses-proxy-srv`, `ses-route-srv` and `smp-stk`. The Linux port service binds those requests to the selected physical interface. Ethernet uses libpcap capture and send with an adapter selected by source MAC. SPI uses spidev ioctls plus libgpiod for the interrupt GPIO. Ordinary network forwarding and TSN packet processing execute in the switch. Per-port status snapshots, programming commands and event notification traverse the host control path.

`TSN.h` defines a private setup aggregate and imports the service headers. DP.C lines 26–49 define private ranges and constants. The static helpers perform MAC parsing, port mapping, first-error selection, FRER conversion/removal serialization, and firmware I/O. The application layer owns JSON configuration, console rendering and menu choices. Its `config.h` and JSON format are examples and carry no public SDK ABI.

## 2.2 Initialization, internal state and network topology

![Figure 2. Initialization sequence and rollback.](diagrams/initialization_sequence.svg){#fig-initialization_sequence width=61%}


The public setup object is the attachment handle. Device/interface registration is maintained in SES, and most DP calls go through an SDK default-device wrapper. PTP instance and stream indices refer to resources within the attached device. FRER removal context is in caller memory. Firmware transfer uses file-scope DP state shared by both upload functions. SDK RPC pools and event subscription state live below DP. An application should avoid treating the presence of IDs in several structures as a general multi-switch dispatch API.

![Figure 3. Example Ethernet management and test network.](diagrams/ethernet_topology.svg){#fig-ethernet_topology width=68%}


Use the device's assigned primary MAC and the physical adapter's local MAC. The two roles are independent. Adapt the topology to the board's management wiring. An example link-port number of 2 refers to physical port 1, while a Qbv port argument of 2 refers to physical port 2.

![Figure 4. Status API execution and output publication.](diagrams/api_execution.svg){#fig-api_execution width=52%}


# 3. Development environment and integration {#chapter-3}

## 3.1 Target and toolchain

<span id="table-3-1"></span>

**Table 3-1. Build and runtime dependencies.**

| Area | Repository evidence and integration requirement |
|---|---|
| ARM64 Linux | `Library/mk/arm64.mk` builds the vendored ARM64 SES sources and DP C with GNU C11. The checked ARM toolchain is TI Arago Linux devkit 2025.01 with driver `aarch64-oe-linux-gcc`. |
| PPC64 Linux | `Library/mk/ppc64.mk` exists. The specified `ADIN_lib_ppc64_lin` tree is absent from this snapshot. Treat this target as unavailable here. |
| Windows | `windows-project-for-adinx310` contains a separate ADIN/SES demo. The repository does not build the DP shared library for Windows. |
| Includes | DP applications need `DP_TSN_lib.h`, which includes `stdbool.h` and `stdint.h`. Use SDK headers only when intentionally integrating a separate SES capability. |
| Linux system APIs | Ethernet requires an accessible pcap adapter and capture/send permissions. SPI requires accessible spidev and gpiochip devices, matching IRQ wiring, driver options and libgpiod. Privilege and device ownership are deployment settings. |
| Shared linking | The main build generates `libtsn.so`. Its ARM64 ELF currently requests libpcap.so.1, libgpiod.so.3, libpthread.so.0, libm.so.6 and libc.so.6. Use target-runtime packages matching the sysroot. |
| Static linking | No DP static archive target or documented public static build exists in this workspace. |

The ARM64 library build uses `-std=gnu11 -pthread -fPIC -DSPIDEV=1 -DENABLE_MESSAGE_TAP -mbranch-protection=standard` and the SDK sysroot. It links with `-shared -lpcap -lgpiod -lpthread -lm`. The CLI uses GNU C99 and also defines `SIGNATURE_TYPE_PRODUCTION` in its compilation rules. The library Makefile leaves the signature choice to its includes. The bundled `SES_firmware_update.h:17` defines `SIGNATURE_TYPE_PRODUCTION` and line 27 defines `LINK_FIRMWARE_ARRAY`, so the inspected source selects the production signature and embeds image arrays. Determine the required signed image and build settings for the target firmware before using the updater.

Attachment can itself invoke an SDK firmware update. The stock source leaves `DISABLE_AUTOMATIC_FW_UPDATE` unset. The device-add path checks the expected and default MACs and can invoke the embedded image loader on a ROM image request or a firmware version mismatch. Use the intended library/image pairing when first attaching to a board. [SDK `ses-route-srv/src/SES_ROUTE_api.c`, lines 1177–1305.]

## 3.2 Build and load

From the repository root, build the library and both existing applications.

```bash
make -C Library arm64
make -C Application all main2
```

Override `TOOLCHAIN_ENV` in both builds if the SDK is installed elsewhere. The application build synchronizes the library and DP header from `Library`, installs the application JSON as `Application/bin/config.json`, and uses `$ORIGIN` when searching for the shared object. Run the JSON CLI with an explicit config path to remove working-directory ambiguity. The hardcoded build reads its structures from `Application/app_inc/config.h`.

```bash
./Application/bin/dptsnapp Application/bin/config.json
./Application/bin/dptsnapp2
```

Chapter 8 gives the standalone-example compile/link command. Keep target and host artifacts separate. Initialization programs ports, so start on an isolated test switch and use the intended board profile.

# 4. Library programming model {#chapter-4}

## 4.1 Lifecycle and ordering

![Figure 5. Application lifecycle.](diagrams/application_lifecycle.svg){#fig-application_lifecycle width=49%}


1. Start with a valid transport and zero-initialized configuration, setting unused identifiers to `DP_TSN_UNASSIGNED_ID`. Acquire a single switch attachment using `DP_TSN_Init`.
2. Read firmware and link status. Apply VLAN/shared forwarding prerequisites, PTP and feature objects in an order matched to the topology. Chapter 9 gives dependencies.
3. Retain real hardware handles and distinguish physical port, MAC enum, PTP link port and PTP instance-port indices. Read back each installed feature before sending test traffic.
4. Stop application workers and traffic. Remove configured features when a matching deletion or disable API exists. Detach with the same setup object. When the SDK has no public DP cleanup API for a resource, use the board's configuration restoration procedure.
5. On successful switch reset or firmware reload, treat all feature records and indices as stale. Verify switch readiness and reconstruct the configuration during the resumed session.

`DP_TSN_DeInit` removes registration and releases the interface. Source does not show it resetting hardware or clearing the SES process-global initialization flag. `SES_Init` rejects an already-initialized process. The wrapper propagates that state on a later `DP_TSN_Init`, even after ordinary detach, and after some partial initialization failures. Use a fresh process when repeating global initialization. [DP.C lines 288–364 and SDK `ses-tsn-api-srv/src/SES_switch.c`, `SES_Init` at line 700.]

## 4.2 Memory, blocking and concurrency

Caller arrays and configuration pointers remain application-owned. Output buffers must be writable for the full documented type or array size. DP copies structures into SDK requests as needed. FRER records contain opaque vendor descriptors used by removal, and are valid only for the active configuration and running switch. Firmware file and callback pointers are held during a synchronous upload. The input-capture callback receives SDK-delivered event data. Copy data needed after the callback and retain callback code while registered.

The public SDK operations in this manual are synchronous calls unless they install a callback or request a hardware state that changes later. SES often implements a synchronous call as a request followed by a semaphore wait. The firmware callback is invoked while the transfer is in progress and must not initiate another upload. Capture callbacks are asynchronous with respect to the application loop. Overall reentrancy, dispatch context, thread-safety guarantees and worst-case service latency are **Not specified in the current implementation**. Serialize configuration, reset, teardown and uploads at the application level. Use explicit status and read-back after ambiguous failures.

# 5. Public data types, structures, enumerations and macros {#chapter-5}

Public type definitions and declarations below are transcribed from DP.H. Array sizes are included in the type column. A scalar's C storage range does not establish a switch resource range. An em dash in the units column means dimensionless or inapplicable. In a default column it means the library supplies no default. Examples using `{0}` show object initialization; they are not statements that the resulting configuration is ready to apply. For output types, a zeroed object is suitable as a destination on entry.

## 5.1 Structures

### 5.1.1 DP_TSN_PhyConfiguration_t {#DP_TSN_PhyConfiguration_t}

Board PHY parameters forwarded unchanged in the compatible port structure. Source `DP_TSN_lib.h:291`.

```c
typedef struct {
  bool bAutoNegEnable;
  uint8_t ucPhyPullupCtrl;
  uint16_t usPhyAddr;
  DP_TSN_PhySpeed_t eSpeed;
  DP_TSN_PhyDuplexMode_t eDuplexMode;
  DP_TSN_PhyMdiMdixConfig_t eCrossover;
} DP_TSN_PhyConfiguration_t;
```

<span id="table-5-1"></span>

**Table 5-1. Members of `DP_TSN_PhyConfiguration_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `bAutoNegEnable` | `bool` | Auto-negotiation enable | Boolean | — | — | Input |
| `ucPhyPullupCtrl` | `uint8_t` | PHY pull-up control | Not specified in the current implementation | — | — | Input |
| `usPhyAddr` | `uint16_t` | PHY management address | Board-wired, DP does not check | — | — | Input |
| `eSpeed` | `DP_TSN_PhySpeed_t` | Requested speed | DP_TSN_PhySpeed_t | Mb/s by enum | — | Input |
| `eDuplexMode` | `DP_TSN_PhyDuplexMode_t` | Duplex selection | DP_TSN_PhyDuplexMode_t | — | — | Input |
| `eCrossover` | `DP_TSN_PhyMdiMdixConfig_t` | MDI/MDI-X configuration | DP_TSN_PhyMdiMdixConfig_t | — | — | Input |

**Initialization example**

```c
DP_TSN_PhyConfiguration_t object = {.bAutoNegEnable = true, .usPhyAddr = 0,
    .eSpeed = DP_TSN_PHY_SPEED_1000, .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL};
```

**API use**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit).

### 5.1.2 DP_TSN_MiiClkConfig_t {#DP_TSN_MiiClkConfig_t}

MAC interface clock delay selection. The DP wrapper passes these bytes to SES. Source `DP_TSN_lib.h:300`.

```c
typedef struct {
  uint8_t ucEnableRxDelay;
  uint8_t ucEnableTxDelay;
  uint8_t ucClkSelection;
} DP_TSN_MiiClkConfig_t;
```

<span id="table-5-2"></span>

**Table 5-2. Members of `DP_TSN_MiiClkConfig_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `ucEnableRxDelay` | `uint8_t` | Enable receive clock delay | 0 or 1 by convention | — | — | Input |
| `ucEnableTxDelay` | `uint8_t` | Enable transmit clock delay | 0 or 1 by convention | — | — | Input |
| `ucClkSelection` | `uint8_t` | Clock selection | Not specified in the current implementation | — | — | Input |

**Initialization example**

```c
DP_TSN_MiiClkConfig_t object = {.ucEnableTxDelay = 1};
```

**API use**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit).

### 5.1.3 DP_TSN_PortInit_t {#DP_TSN_PortInit_t}

Settings for one port in the initialization array. SDK compatibility is checked by structure size at compile time. Source `DP_TSN_lib.h:306`.

```c
typedef struct {
  uint32_t uiEnablePort;
  DP_TSN_MiiMode_t eMii;
  DP_TSN_MiiClkConfig_t stMiiClkDelays;
  uint8_t ucLinkStatusPolarity;
  DP_TSN_PhyType_t ePhyType;
  DP_TSN_PhyConfiguration_t stPhyConfig;
} DP_TSN_PortInit_t;
```

<span id="table-5-3"></span>

**Table 5-3. Members of `DP_TSN_PortInit_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `uiEnablePort` | `uint32_t` | Port enable setting | 0 or 1 by convention | — | — | Input |
| `eMii` | `DP_TSN_MiiMode_t` | MAC-facing interface mode | DP_TSN_MiiMode_t | — | — | Input |
| `stMiiClkDelays` | `DP_TSN_MiiClkConfig_t` | MII delay settings | Board-specific | — | — | Input |
| `ucLinkStatusPolarity` | `uint8_t` | Link-status polarity setting | Board-specific | — | — | Input |
| `ePhyType` | `DP_TSN_PhyType_t` | PHY model | DP_TSN_PhyType_t | — | — | Input |
| `stPhyConfig` | `DP_TSN_PhyConfiguration_t` | PHY configuration | Board-specific | — | — | Input |

**Initialization example**

```c
DP_TSN_PortInit_t object = {.uiEnablePort = 1, .eMii = DP_TSN_RGMII_MODE,
    .ePhyType = DP_TSN_PHY_ADIN1300,
    .stPhyConfig = {.bAutoNegEnable = true, .eSpeed = DP_TSN_PHY_SPEED_1000,
                    .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL}};
```

**API use**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit).

### 5.1.4 DP_TSN_PortSpidevInitParams_t {#DP_TSN_PortSpidevInitParams_t}

Linux SPI transport settings. GPIO identifies the host interrupt line, not a switch PPS pin. Source `DP_TSN_lib.h:315`.

```c
typedef struct {
  const char *pSpiDevice;
  const char *pGpioPin;
  uint32_t uiSpeed;
  DP_TSN_PortSpiMode_t eSpiMode;
} DP_TSN_PortSpidevInitParams_t;
```

<span id="table-5-4"></span>

**Table 5-4. Members of `DP_TSN_PortSpidevInitParams_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `pSpiDevice` | `const char *` | Device node path | Non-NULL nonempty NUL-terminated | — | — | Input |
| `pGpioPin` | `const char *` | GPIO chip path and line, chip:offset | Non-NULL nonempty, at most 258 characters | — | — | Input |
| `uiSpeed` | `uint32_t` | SPI clock rate | Greater than 0 | Hz | — | Input |
| `eSpiMode` | `DP_TSN_PortSpiMode_t` | SPI mode | 1, 2 or 4 | — | — | Input |

**Initialization example**

```c
DP_TSN_PortSpidevInitParams_t object = {.pSpiDevice = "/dev/spidev0.0", .pGpioPin = "/dev/gpiochip0:0",
    .uiSpeed = 1000000, .eSpiMode = DP_TSN_SPI_SINGLE_MODE};
```

**API use**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit).

### 5.1.5 DP_TSN_DriverFunctions_t {#DP_TSN_DriverFunctions_t}

Public driver ABI mirror. DP_TSN_Init ignores this table and chooses built-in SES transport functions. Source `DP_TSN_lib.h:339`.

```c
typedef struct {
  DP_TSN_PortInitFunc_t init_p;
  DP_TSN_PortReleaseFunc_t release_p;
  DP_TSN_PortSendMessageFunc_t sendMessage_p;
  DP_TSN_PortUpdateFilterFunc_t updateFilter_p;
} DP_TSN_DriverFunctions_t;
```

<span id="table-5-5"></span>

**Table 5-5. Members of `DP_TSN_DriverFunctions_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `init_p` | `DP_TSN_PortInitFunc_t` | Driver initialization callback | Not specified in the current implementation | — | — | Ignored by DP |
| `release_p` | `DP_TSN_PortReleaseFunc_t` | Driver release callback | Not specified in the current implementation | — | — | Ignored by DP |
| `sendMessage_p` | `DP_TSN_PortSendMessageFunc_t` | Driver message callback | Not specified in the current implementation | — | — | Ignored by DP |
| `updateFilter_p` | `DP_TSN_PortUpdateFilterFunc_t` | Driver filter callback | Not specified in the current implementation | — | — | Ignored by DP |

**Initialization example**

```c
DP_TSN_DriverFunctions_t object = {0};
```

**API use**

No declared DP function consumes this object directly..

### 5.1.6 DP_TSN_EthInitParams_t {#DP_TSN_EthInitParams_t}

Selects the host Ethernet adapter by its MAC address. Source `DP_TSN_lib.h:350`.

```c
typedef struct S_DP_TSN_EthInitParams {
  char szHostMac[DP_TSN_MAX_STR_LEN];
} DP_TSN_EthInitParams_t;
```

<span id="table-5-6"></span>

**Table 5-6. Members of `DP_TSN_EthInitParams_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `szHostMac` | `char[DP_TSN_MAX_STR_LEN]` | Host adapter MAC in colon notation | 17 hexadecimal/colon characters plus NUL in 128-byte array | — | — | Input |

**Initialization example**

```c
DP_TSN_EthInitParams_t object = {.szHostMac = "02:00:00:00:00:01"};
```

**API use**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit).

### 5.1.7 S_DP_TSN_Init_t {#S_DP_TSN_Init_t}

Caller-owned board configuration and live attachment identifiers. Retain it until detach. Source `DP_TSN_lib.h:354`.

```c
typedef struct S_DP_TSN_Init {
  int32_t iInterfaceId;
  int32_t iDeviceId;
  uint8_t ucPortCount;
  uint8_t arrUcPrimaryMac[DP_TSN_MAC_LEN];
  DP_TSN_PortInit_t arrStInitializePorts[DP_TSN_MAX_PORTS];

  uint8_t ucInterfaceFlag;

  DP_TSN_PortSpidevInitParams_t stSpiInitParams;
  DP_TSN_EthInitParams_t stEthInitParams;

  DP_TSN_DriverFunctions_t stDriverFunctions;
} S_DP_TSN_Init_t;
```

<span id="table-5-7"></span>

**Table 5-7. Members of `S_DP_TSN_Init_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `iInterfaceId` | `int32_t` | Host interface identifier | SDK assigned or −1 | — | Set to −1 before attachment | IN/OUT |
| `iDeviceId` | `int32_t` | Device identifier | 0–9 or −1 | — | Set to −1 before attachment | IN/OUT |
| `ucPortCount` | `uint8_t` | Length of active port configuration prefix | 0–6 | ports | — | Input |
| `arrUcPrimaryMac` | `uint8_t[DP_TSN_MAC_LEN]` | Primary switch MAC | 6 octets | bytes | — | Input |
| `arrStInitializePorts` | `DP_TSN_PortInit_t[DP_TSN_MAX_PORTS]` | Physical port configuration in zero-based order | 6 slots, only ucPortCount consumed | — | — | Input |
| `ucInterfaceFlag` | `uint8_t` | Host transport selector | DP_TSN_INTF_SPI (1) or DP_TSN_INTF_ETH (2) | — | — | Input |
| `stSpiInitParams` | `DP_TSN_PortSpidevInitParams_t` | SPI settings | When SPI selected | — | — | Conditional |
| `stEthInitParams` | `DP_TSN_EthInitParams_t` | Ethernet settings | When Ethernet selected | — | — | Conditional |
| `stDriverFunctions` | `DP_TSN_DriverFunctions_t` | Driver table mirror | Ignored | — | — | Ignored by DP |

**Initialization example**

```c
S_DP_TSN_Init_t object = {.iInterfaceId = DP_TSN_UNASSIGNED_ID,
    .iDeviceId = DP_TSN_UNASSIGNED_ID, .ucInterfaceFlag = DP_TSN_INTF_ETH};
```

Populate the remaining resource-specific fields using the corresponding complete application in chapter 8 before applying the configuration.

**API use**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit).

### 5.1.8 S_DP_TSN_AppInfo_t {#S_DP_TSN_AppInfo_t}

Firmware information copied from SES after an ABI-size check. Source `DP_TSN_lib.h:372`.

```c
typedef struct {
  uint32_t uiAppInfoVersion;    /**< Version of this structure definition */
  uint32_t uiBuildNumber;       /**< Firmware build number */
  char szName[DP_NAME_MAX_LEN]; /**< Name */
  char szPartNum[DP_PART_NUMBER_LEN]; /**< Part number of the device */
  char szVersion[DP_VERSION_MAX_LEN]; /**< Version of the firmware */
} S_DP_TSN_AppInfo_t;
```

<span id="table-5-8"></span>

**Table 5-8. Members of `S_DP_TSN_AppInfo_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `uiAppInfoVersion` | `uint32_t` | Firmware information structure version | uint32_t | — | — | Output |
| `uiBuildNumber` | `uint32_t` | Firmware build number | uint32_t | — | — | Output |
| `szName` | `char[DP_NAME_MAX_LEN]` | Firmware name buffer | 64 bytes | bytes | — | Output |
| `szPartNum` | `char[DP_PART_NUMBER_LEN]` | Part number buffer | 14 bytes | bytes | — | Output |
| `szVersion` | `char[DP_VERSION_MAX_LEN]` | Firmware version buffer | 12 bytes | bytes | — | Output |

**Initialization example**

```c
S_DP_TSN_AppInfo_t object = {0};
```

**API use**

[DP_TSN_GetFirmwareVersion](#DP_TSN_GetFirmwareVersion).

### 5.1.9 S_DP_TSN_PortStatistic_t {#S_DP_TSN_PortStatistic_t}

One physical MAC statistics snapshot. Counter accumulation and rollover policy beyond the public width are unspecified. Source `DP_TSN_lib.h:383`.

```c
typedef struct {
  uint32_t uiRxByte;       /**< Bytes received */
  uint32_t uiRxUnicast;    /**< Unicast packets received */
  uint32_t uiRxBroadcast;  /**< Broadcast packets received */
  uint32_t uiRxMulticast;  /**< Multicast packets received */
  uint32_t uiRxAlignError; /**< Frames received with alignment error */
  uint32_t uiRxFcsError;   /**< Frames received with CRC/FCS error */
  uint32_t uiRxLargeError; /**< Frames received with large frame error */
  uint32_t uiRxMacError;   /**< Frames with RX MAC errors */

  uint32_t uiTxByte;       /**< Bytes transmitted */
  uint32_t uiTxUnicast;    /**< Unicast packets transmitted */
  uint32_t uiTxBroadcast;  /**< Broadcast packets transmitted */
  uint32_t uiTxMulticast;  /**< Multicast packets transmitted */
  uint32_t uiTxSingleColl; /**< Frames transmitted after single collision */
  uint32_t uiTxMultiColl;  /**< Frames transmitted after multiple collisions */
  uint32_t uiTxExcessColl; /**< Frames dropped after excessive collisions */
  uint32_t uiTxLateColl;   /**< Frames with a collision after 512 bits */
  uint32_t uiTxDeferred;   /**< Frames delayed by traffic */
  uint32_t uiTxMacError;   /**< Frames with TX MAC errors */
} S_DP_TSN_PortStatistic_t;
```

<span id="table-5-9"></span>

**Table 5-9. Members of `S_DP_TSN_PortStatistic_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `uiRxByte` | `uint32_t` | RX bytes | uint32_t | bytes | — | Output |
| `uiRxUnicast` | `uint32_t` | RX unicast packets | uint32_t | packets | — | Output |
| `uiRxBroadcast` | `uint32_t` | RX broadcast packets | uint32_t | packets | — | Output |
| `uiRxMulticast` | `uint32_t` | RX multicast packets | uint32_t | packets | — | Output |
| `uiRxAlignError` | `uint32_t` | RX alignment errors | uint32_t | frames | — | Output |
| `uiRxFcsError` | `uint32_t` | RX FCS errors | uint32_t | frames | — | Output |
| `uiRxLargeError` | `uint32_t` | RX oversized/large-frame errors | uint32_t | frames | — | Output |
| `uiRxMacError` | `uint32_t` | RX MAC errors | uint32_t | frames | — | Output |
| `uiTxByte` | `uint32_t` | TX bytes | uint32_t | bytes | — | Output |
| `uiTxUnicast` | `uint32_t` | TX unicast packets | uint32_t | packets | — | Output |
| `uiTxBroadcast` | `uint32_t` | TX broadcast packets | uint32_t | packets | — | Output |
| `uiTxMulticast` | `uint32_t` | TX multicast packets | uint32_t | packets | — | Output |
| `uiTxSingleColl` | `uint32_t` | TX frames with one collision | uint32_t | frames | — | Output |
| `uiTxMultiColl` | `uint32_t` | TX frames with multiple collisions | uint32_t | frames | — | Output |
| `uiTxExcessColl` | `uint32_t` | Excess-collision drops | uint32_t | frames | — | Output |
| `uiTxLateColl` | `uint32_t` | TX frames with late collision | uint32_t | frames | — | Output |
| `uiTxDeferred` | `uint32_t` | Deferred TX frames | uint32_t | frames | — | Output |
| `uiTxMacError` | `uint32_t` | TX MAC errors | uint32_t | frames | — | Output |

**Initialization example**

```c
S_DP_TSN_PortStatistic_t object = {0};
```

**API use**

[DP_TSN_GetPortStatus](#DP_TSN_GetPortStatus).

### 5.1.10 S_DP_TSN_PtpConfig {#S_DP_TSN_PtpConfig}

Ethernet PTP instance setup. See §6 for SDK profile and clock restrictions. Source `DP_TSN_lib.h:406`.

```c
typedef struct SPtpConfig {
  uint8_t m_arrucSwitchMac[6];
  uint8_t m_ucDomainNumber;
  uint8_t m_ucPriority1;
  uint8_t m_ucPriority2;
  uint16_t m_usNumberPtpPorts;
  uint16_t m_arrusLinkPortNumber[6];
  int m_iInstanceType;
  int m_iDelayMechanism;
} S_DP_TSN_PtpConfig;
```

<span id="table-5-10"></span>

**Table 5-10. Members of `S_DP_TSN_PtpConfig`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_arrucSwitchMac` | `uint8_t[6]` | First six clock-identity octets copied to SDK | 6 octets | bytes | — | Input |
| `m_ucDomainNumber` | `uint8_t` | PTP domain number | uint8_t, profile-dependent | — | — | Input |
| `m_ucPriority1` | `uint8_t` | Priority 1, skipped for transparent clocks | uint8_t | — | — | Conditional |
| `m_ucPriority2` | `uint8_t` | Priority 2, skipped for transparent clocks | uint8_t | — | — | Conditional |
| `m_usNumberPtpPorts` | `uint16_t` | Participating port count | 1–6 | ports | — | Input |
| `m_arrusLinkPortNumber` | `uint16_t[6]` | List of link port numbers | 1–6 per active element, consumes count entries | — | — | Input |
| `m_iInstanceType` | `int` | Clock type (ordinary, boundary, P2P TC, E2E TC, relay) | 0–4 | — | — | Input |
| `m_iDelayMechanism` | `int` | Delay mechanism (E2E, P2P, special, no mechanism) | 1, 2, 4, 254 | — | — | Input |

**Initialization example**

```c
S_DP_TSN_PtpConfig object = {.m_arrucSwitchMac = {2, 0, 0, 0, 0, 2},
    .m_ucPriority1 = 200, .m_ucPriority2 = 200, .m_usNumberPtpPorts = 2,
    .m_arrusLinkPortNumber = {2, 6}, .m_iInstanceType = 4, .m_iDelayMechanism = 2};
```

**API use**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init).

### 5.1.11 S_DP_TSN_SwitchTime_t {#S_DP_TSN_SwitchTime_t}

Current PTP timestamp and default dataset time properties. Source `DP_TSN_lib.h:418`.

```c
typedef struct {
  uint64_t m_ullSeconds;
  uint32_t m_uiNanoseconds;
  int16_t m_iCurrentUtcOffset;
  uint8_t m_ucCurrentUtcOffsetValid;
  uint8_t m_ucPtpTimescale;
  uint8_t m_ucTimeTraceable;
  uint8_t m_ucFrequencyTraceable;
} S_DP_TSN_SwitchTime_t;
```

<span id="table-5-11"></span>

**Table 5-11. Members of `S_DP_TSN_SwitchTime_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ullSeconds` | `uint64_t` | Raw whole seconds | uint64_t | s | — | Output |
| `m_uiNanoseconds` | `uint32_t` | Raw fractional part | SDK timestamp fraction | ns | — | Output |
| `m_iCurrentUtcOffset` | `int16_t` | Current UTC offset | int16_t, check validity | s | — | Output |
| `m_ucCurrentUtcOffsetValid` | `uint8_t` | Whether UTC offset is valid | 0 or 1 | — | — | Output |
| `m_ucPtpTimescale` | `uint8_t` | Whether the instance uses the PTP timescale | 0 or 1 | — | — | Output |
| `m_ucTimeTraceable` | `uint8_t` | Time traceability flag | 0 or 1 | — | — | Output |
| `m_ucFrequencyTraceable` | `uint8_t` | Frequency traceability flag | 0 or 1 | — | — | Output |

**Initialization example**

```c
S_DP_TSN_SwitchTime_t object = {0};
```

**API use**

[DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime).

### 5.1.12 DP_TSN_gpioConfig_t {#DP_TSN_gpioConfig_t}

Switch timer GPIO control passed to DP_TSN_SetGpioDirection. Source `DP_TSN_lib.h:428`.

```c
typedef struct {
  DP_TSN_gpioTimerstate_t m_iState;
  uint8_t m_ucDirection;
  uint8_t m_ucPad[3];
} DP_TSN_gpioConfig_t;
```

<span id="table-5-12"></span>

**Table 5-12. Members of `DP_TSN_gpioConfig_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_iState` | `DP_TSN_gpioTimerstate_t` | GPIO enable state | 0 or 1 | — | — | Input |
| `m_ucDirection` | `uint8_t` | Direction (0 output, 1 input) | 0 or 1 | — | — | Input |
| `m_ucPad` | `uint8_t[3]` | Padding | Ignored | — | — | Reserved |

**Initialization example**

```c
DP_TSN_gpioConfig_t object = {.m_iState = DP_gpioTimerEnabled, .m_ucDirection = 1};
```

**API use**

[DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection).

### 5.1.13 DP_TSN_PPS_gpioTimerConfig_t {#DP_TSN_PPS_gpioTimerConfig_t}

SDK layout mirror retained in public header. No declared DP API accepts this object directly. Source `DP_TSN_lib.h:434`.

```c
typedef struct {
  DP_TSN_gpioConfig_t m_iGpioConfig;
  DP_timerMode_t m_iTimerMode;
  uint32_t m_uiOutputHighPulseWidth;
  uint32_t m_uiOutputLowPulseWidth;
  uint32_t m_uiOutputPhase;
  uint8_t m_ucOutputTimer;
  uint8_t m_ucActualPinStatus;
  uint8_t m_ucCaptureEdge;
  uint8_t m_ucPad;
} DP_TSN_PPS_gpioTimerConfig_t;
```

<span id="table-5-13"></span>

**Table 5-13. Members of `DP_TSN_PPS_gpioTimerConfig_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_iGpioConfig` | `DP_TSN_gpioConfig_t` | Embedded GPIO state and direction | Not specified in the current implementation | — | — | Layout only |
| `m_iTimerMode` | `DP_timerMode_t` | Timer mode | DP_timerMode_t | — | — | Layout only |
| `m_uiOutputHighPulseWidth` | `uint32_t` | High pulse duration field | Not specified in the current implementation | — | — | Layout only |
| `m_uiOutputLowPulseWidth` | `uint32_t` | Low pulse duration field | Not specified in the current implementation | — | — | Layout only |
| `m_uiOutputPhase` | `uint32_t` | Output phase field | Not specified in the current implementation | — | — | Layout only |
| `m_ucOutputTimer` | `uint8_t` | Output timer selector | Not specified in the current implementation | — | — | Layout only |
| `m_ucActualPinStatus` | `uint8_t` | Actual pin-status field | Not specified in the current implementation | — | — | Layout only |
| `m_ucCaptureEdge` | `uint8_t` | Capture edge selector | Not specified in the current implementation | — | — | Layout only |
| `m_ucPad` | `uint8_t` | Padding | Ignored | — | — | Layout only |

**Initialization example**

```c
DP_TSN_PPS_gpioTimerConfig_t object = {0};
```

**API use**

No declared DP function consumes this object directly..

### 5.1.14 DP_TSN_PPS_inputCaptureEventParam_t {#DP_TSN_PPS_inputCaptureEventParam_t}

Payload layout for SDK input-capture callbacks. Copy information that must outlive the callback. Source `DP_TSN_lib.h:446`.

```c
typedef struct {
  int32_t m_iInterfaceIdx;
  uint32_t m_uiCapture;         /**< From input capture channel 0 or 1 */
  uint64_t m_ullFreeTimestamp;  /**< Free-running timer capture in nanoseconds */
  uint64_t m_ullSynt0Timestamp; /**< Syntonized timer 0 capture in nanoseconds */
  uint64_t m_ullSynt1Timestamp; /**< Syntonized timer 1 capture in nanoseconds */
} DP_TSN_PPS_inputCaptureEventParam_t;
```

<span id="table-5-14"></span>

**Table 5-14. Members of `DP_TSN_PPS_inputCaptureEventParam_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_iInterfaceIdx` | `int32_t` | SDK interface index | SDK-defined | — | — | Output |
| `m_uiCapture` | `uint32_t` | Capture channel | 0 or 1 | — | — | Output |
| `m_ullFreeTimestamp` | `uint64_t` | Free-running timer capture | uint64_t | ns | — | Output |
| `m_ullSynt0Timestamp` | `uint64_t` | Syntonized timer 0 capture | uint64_t | ns | — | Output |
| `m_ullSynt1Timestamp` | `uint64_t` | Syntonized timer 1 capture | uint64_t | ns | — | Output |

**Initialization example**

```c
DP_TSN_PPS_inputCaptureEventParam_t object = {0};
```

**API use**

[DP_TSN_PPS_Timer_Event_Register](#DP_TSN_PPS_Timer_Event_Register).

### 5.1.15 S_DP_TSN_PortStatus {#S_DP_TSN_PortStatus}

One PTP instance port dataset row. The grandmaster identity is shared by the instance. Source `DP_TSN_lib.h:467`.

```c
typedef struct SPortStatus {
  int m_iPortIndex;
  int m_iPortState; /**< Value from DP_TSN_PtpPortState_t. */
  uint8_t m_ucAsCapable;
  uint8_t m_ucSyncLocked;
  int64_t m_liMeanLinkDelayNs;
  uint8_t m_arrucGrandmasterMac[6];
} S_DP_TSN_PortStatus;
```

<span id="table-5-15"></span>

**Table 5-15. Members of `S_DP_TSN_PortStatus`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_iPortIndex` | `int` | Index inside the PTP instance | 0–5 as copied by DP | — | — | Output |
| `m_iPortState` | `int` | Port state | DP_TSN_PtpPortState_t or raw SDK value | — | — | Output |
| `m_ucAsCapable` | `uint8_t` | AS-capable flag | 0 or 1 | — | — | Output |
| `m_ucSyncLocked` | `uint8_t` | Synchronization lock flag | 0 or 1 | — | — | Output |
| `m_liMeanLinkDelayNs` | `int64_t` | Mean link delay | int64_t, scaled value truncated to integer | ns | — | Output |
| `m_arrucGrandmasterMac` | `uint8_t[6]` | First six octets of instance grandmaster identity | 6 octets | bytes | — | Output |

**Initialization example**

```c
S_DP_TSN_PortStatus object = {0};
```

**API use**

[DP_TSN_PTP_Status](#DP_TSN_PTP_Status).

### 5.1.16 S_DP_TSN_CmldsStatus {#S_DP_TSN_CmldsStatus}

CMLDS layout retained within S_DP_TSN_PtpStatusReport. The current status path leaves these fields zeroed. Source `DP_TSN_lib.h:476`.

```c
typedef struct SCmldsStatus {
  uint8_t m_ucCmldsEnabled;
  int64_t m_liMeanLinkDelayNs;
} S_DP_TSN_CmldsStatus;
```

<span id="table-5-16"></span>

**Table 5-16. Members of `S_DP_TSN_CmldsStatus`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ucCmldsEnabled` | `uint8_t` | CMLDS-enabled flag | Boolean | — | 0 in report | Unpopulated |
| `m_liMeanLinkDelayNs` | `int64_t` | CMLDS mean link delay slot | int64_t | ns | 0 in report | Unpopulated |

**Initialization example**

```c
S_DP_TSN_CmldsStatus object = {0};
```

**API use**

[DP_TSN_PTP_Status](#DP_TSN_PTP_Status).

### 5.1.17 S_DP_TSN_PtpStatusReport {#S_DP_TSN_PtpStatusReport}

Combined PTP port and instance status. Check the top-level return and offset flag. Source `DP_TSN_lib.h:481`.

```c
typedef struct SPtpStatusReport {
  int m_iNumPorts;
  S_DP_TSN_PortStatus m_arrsPorts[6];
  S_DP_TSN_CmldsStatus m_arrsCmlds[3]; /**< Retained for struct layout. PTP status leaves it zeroed. */
  double m_dMasterOffsetNs;
  bool m_bMasterOffsetAvailable;
} S_DP_TSN_PtpStatusReport;
```

<span id="table-5-17"></span>

**Table 5-17. Members of `S_DP_TSN_PtpStatusReport`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_iNumPorts` | `int` | Number of rows made available | 0–6 | ports | — | Output |
| `m_arrsPorts` | `S_DP_TSN_PortStatus[6]` | Port rows | 6 slots | — | — | Output |
| `m_arrsCmlds` | `S_DP_TSN_CmldsStatus[3]` | CMLDS layout-only slots | 3 slots | — | Zeroed | Unpopulated |
| `m_dMasterOffsetNs` | `double` | Instance offset from master | double, valid only with flag | ns | — | Output |
| `m_bMasterOffsetAvailable` | `bool` | Offset-read availability | Boolean | — | False until successful current dataset read | Output |

**Initialization example**

```c
S_DP_TSN_PtpStatusReport object = {0};
```

**API use**

[DP_TSN_PTP_Status](#DP_TSN_PTP_Status).

### 5.1.18 S_DP_TSN_FrerConfig {#S_DP_TSN_FrerConfig}

One role and stream identification definition. Supported types are SDK numeric codes from TSN_ieee802_dot1cb_stream.h. Match fields depend on the selected identification type. Source `DP_TSN_lib.h:495`.

```c
typedef struct SFrerConfig {
  uint32_t m_uiNodeType;
  uint32_t m_uiStreamIdType;

  uint8_t m_arrucSourceMac[6];
  uint8_t m_arrucDestMac[6];
  uint16_t m_usVlan;

  uint8_t m_arrucActiveDestMacDown[6];
  uint8_t m_arrucActiveDestMacUp[6];
  uint16_t m_usVlanUp;

  uint8_t m_arrucSourceIp[4];
  uint8_t m_arrucDestIp[4];
  uint16_t m_usSourcePort;
  uint16_t m_usDestPort;
  uint32_t m_uiNextProtocol;

  uint8_t m_arrucSourceMacMask[6];
  uint8_t m_arrucDestMacMask[6];
  uint8_t m_arrucMsduMask[4];
  uint8_t m_arrucMsduMatch[4];
  uint16_t m_usMsduMaskLength;

  uint32_t m_uiEgressPortMap;
  uint8_t m_ucIngressSplitPort;
  uint16_t m_usHistoryLength;
  uint32_t m_uiResetTimeout;
  uint8_t m_ucTakeNoSequence;
  uint32_t m_uiTagged;

} S_DP_TSN_FrerConfig;
```

<span id="table-5-18"></span>

**Table 5-18. Members of `S_DP_TSN_FrerConfig`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_uiNodeType` | `uint32_t` | Node role | 0 talker, 1 listener, 2 relay | — | — | Input |
| `m_uiStreamIdType` | `uint32_t` | Identification function | 1 null, 2 SMAC, 3 active DMAC, 4 IPv4, 5 mask/match | — | — | Input |
| `m_arrucSourceMac` | `uint8_t[6]` | Source MAC or source match pattern | 6 octets | bytes | — | Conditional |
| `m_arrucDestMac` | `uint8_t[6]` | Destination MAC or destination match pattern | 6 octets | bytes | — | Conditional |
| `m_usVlan` | `uint16_t` | Base VID. Nonzero also programs all-port VLAN mode | 0–4094 | — | — | Input |
| `m_arrucActiveDestMacDown` | `uint8_t[6]` | Active DMAC downstream value | 6 octets | bytes | — | Conditional |
| `m_arrucActiveDestMacUp` | `uint8_t[6]` | Active DMAC upstream value | 6 octets | bytes | — | Conditional |
| `m_usVlanUp` | `uint16_t` | Active DMAC upstream VID | 0–4094 | — | — | Conditional |
| `m_arrucSourceIp` | `uint8_t[4]` | IPv4 source match | 4 octets | bytes | — | Conditional |
| `m_arrucDestIp` | `uint8_t[4]` | IPv4 destination match | 4 octets | bytes | — | Conditional |
| `m_usSourcePort` | `uint16_t` | Source transport port for IP identification | uint16_t | — | — | Conditional |
| `m_usDestPort` | `uint16_t` | Destination transport port for IP identification | uint16_t | — | — | Conditional |
| `m_uiNextProtocol` | `uint32_t` | IP protocol selector | 0 none, 1 UDP, 2 TCP, 3 SCTP | — | — | Conditional |
| `m_arrucSourceMacMask` | `uint8_t[6]` | Source MAC mask | 6 octets | bytes | — | Conditional |
| `m_arrucDestMacMask` | `uint8_t[6]` | Destination MAC mask | 6 octets | bytes | — | Conditional |
| `m_arrucMsduMask` | `uint8_t[4]` | MSDU mask | 4 octets | bytes | — | Conditional |
| `m_arrucMsduMatch` | `uint8_t[4]` | MSDU match | 4 octets | bytes | — | Conditional |
| `m_usMsduMaskLength` | `uint16_t` | MSDU match length | 0–4 | bytes | — | Conditional |
| `m_uiEgressPortMap` | `uint32_t` | Physical egress port bits | 0–0x3F | bitmask | — | Input |
| `m_ucIngressSplitPort` | `uint8_t` | Talker ingress split port | 0–5 or 255 for no split | — | — | Conditional |
| `m_usHistoryLength` | `uint16_t` | Listener/relay vector history length | uint16_t. Zero selects default | entries | 5 | Conditional |
| `m_uiResetTimeout` | `uint32_t` | Listener/relay vector reset timeout | uint32_t. Zero selects default | Not specified in the current implementation | 65535 | Conditional |
| `m_ucTakeNoSequence` | `uint8_t` | Accept an unsequenced frame | 0 false, nonzero true | — | — | Input |
| `m_uiTagged` | `uint32_t` | Tag identification | 0 or 1 tagged, 2 priority, 3 all | — | Tagged when zero | Input |

**Initialization example**

```c
S_DP_TSN_FrerConfig object = {.m_uiNodeType = DP_TSN_FRER_NODE_TALKER, .m_uiStreamIdType = 2,
    .m_arrucSourceMac = {2, 0, 0, 0, 0, 11}, .m_usVlan = 100,
    .m_uiEgressPortMap = 3, .m_ucIngressSplitPort = 5, .m_uiTagged = 1};
```

**API use**

[DP_TSN_FRER_Init](#DP_TSN_FRER_Init).

### 5.1.19 S_DP_TSN_FrerStreamData {#S_DP_TSN_FrerStreamData}

Caller-owned removal token and hardware index. Keep through deletion and discard after reset, firmware reload or detach. Source `DP_TSN_lib.h:533`.

```c
typedef struct {
  int32_t StreamIndex;
  uint8_t m_arrucRemovalData[DP_TSN_FRER_REMOVAL_DATA_SIZE];
} S_DP_TSN_FrerStreamData;
```

<span id="table-5-19"></span>

**Table 5-19. Members of `S_DP_TSN_FrerStreamData`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `StreamIndex` | `int32_t` | Hardware sequence generation/recovery index | −1 unconfigured, otherwise SDK index | — | −1 written before setup and after removal | IN/OUT |
| `m_arrucRemovalData` | `uint8_t[DP_TSN_FRER_REMOVAL_DATA_SIZE]` | Opaque deletion context | 768-byte array | bytes | Must begin zeroed | IN/OUT |

**Initialization example**

```c
S_DP_TSN_FrerStreamData object = {.StreamIndex = -1};
```

**API use**

[DP_TSN_FRER_Init](#DP_TSN_FRER_Init), [DP_TSN_FRER_Remove](#DP_TSN_FRER_Remove).

### 5.1.20 DP_TSN_FRER_Port_Stats_t {#DP_TSN_FRER_Port_Stats_t}

One FRER recovery port report. Counters are populated only when both SDK reads succeed. Source `DP_TSN_lib.h:538`.

```c
typedef struct SDpFrerPortStats {
  uint8_t ucPort;
  uint32_t uiStreams;
  uint64_t ullPassedPkts;
  uint64_t ullDiscardedPkts;
  uint64_t ullOutOfOrderPkts;
  uint64_t ullLostPkts;
  uint64_t ullTaglessPkts;
  uint64_t ullResets;
  uint64_t ullEncoderErrPkts;
  int32_t iReadStatus;
} DP_TSN_FRER_Port_Stats_t;
```

<span id="table-5-20"></span>

**Table 5-20. Members of `DP_TSN_FRER_Port_Stats_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `ucPort` | `uint8_t` | Physical port | 0–5 | — | — | Output |
| `uiStreams` | `uint32_t` | Requested recovery table index, despite member name | 0–255 at wrapper boundary | — | — | Output |
| `ullPassedPkts` | `uint64_t` | Passed packets | uint64_t | packets | — | Output |
| `ullDiscardedPkts` | `uint64_t` | Discarded packets | uint64_t | packets | — | Output |
| `ullOutOfOrderPkts` | `uint64_t` | Out-of-order packets | uint64_t | packets | — | Output |
| `ullLostPkts` | `uint64_t` | Lost packets | uint64_t | packets | — | Output |
| `ullTaglessPkts` | `uint64_t` | Tagless packets | uint64_t | packets | — | Output |
| `ullResets` | `uint64_t` | Recovery resets | uint64_t | resets | — | Output |
| `ullEncoderErrPkts` | `uint64_t` | Packets with encoding errors | uint64_t | packets | — | Output |
| `iReadStatus` | `int32_t` | Combined per-port read status | Zero on success, otherwise SES status | — | — | Output |

**Initialization example**

```c
DP_TSN_FRER_Port_Stats_t object = {0};
```

**API use**

[DP_TSN_FRER_Status](#DP_TSN_FRER_Status).

### 5.1.21 S_DP_TSN_FRER_Status {#S_DP_TSN_FRER_Status}

FRER recovery report with independently valid port rows. Source `DP_TSN_lib.h:551`.

```c
typedef struct SDpFrerStatus {
  uint8_t ucNumPortsPopulated;
  DP_TSN_FRER_Port_Stats_t arrPortStats[MAX_MONITOR_PORTS];
} S_DP_TSN_FRER_Status;
```

<span id="table-5-21"></span>

**Table 5-21. Members of `S_DP_TSN_FRER_Status`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `ucNumPortsPopulated` | `uint8_t` | Number of populated report slots | 6 after accepted index validation, zero before it | ports | — | Output |
| `arrPortStats` | `DP_TSN_FRER_Port_Stats_t[MAX_MONITOR_PORTS]` | Port reports and per-port read statuses | 6 slots | — | — | Output |

**Initialization example**

```c
S_DP_TSN_FRER_Status object = {0};
```

**API use**

[DP_TSN_FRER_Status](#DP_TSN_FRER_Status).

### 5.1.22 S_DP_TSN_FRER_UnicastMulticast_Rule {#S_DP_TSN_FRER_UnicastMulticast_Rule}

One rule for removing selected physical outputs from a port’s default miss maps. Source `DP_TSN_lib.h:556`.

```c
typedef struct SFrerUnicastMulticastRule {
  uint8_t ucSourcePort;
  uint8_t ucBlockedPortMask;
} S_DP_TSN_FRER_UnicastMulticast_Rule;
```

<span id="table-5-22"></span>

**Table 5-22. Members of `S_DP_TSN_FRER_UnicastMulticast_Rule`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `ucSourcePort` | `uint8_t` | Source physical port | 0–5, legacy value 6 also selects physical 5 | — | — | Input |
| `ucBlockedPortMask` | `uint8_t` | Egress-port mask to clear | 0–0x3F | bitmask | — | Input |

**Initialization example**

```c
S_DP_TSN_FRER_UnicastMulticast_Rule object = {0, 0x02};
```

**API use**

[DP_TSN_FRER_UnicastMulticast](#DP_TSN_FRER_UnicastMulticast).

### 5.1.23 S_DP_TSN_VlanConfig {#S_DP_TSN_VlanConfig}

Convenience configuration object used by the sample application. Pass its members separately to DP_TSN_SetVlanMode. Source `DP_TSN_lib.h:561`.

```c
typedef struct {
  uint16_t m_usVlanId;
  uint16_t m_usPortMap;
} S_DP_TSN_VlanConfig;
```

<span id="table-5-23"></span>

**Table 5-23. Members of `S_DP_TSN_VlanConfig`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_usVlanId` | `uint16_t` | VLAN ID | 1–4094 | — | — | Input |
| `m_usPortMap` | `uint16_t` | Global mode map | 0–0x0FFF | bitmask | — | Input |

**Initialization example**

```c
S_DP_TSN_VlanConfig object = {.m_usVlanId = 100, .m_usPortMap = 0x0FFF};
```

**API use**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode).

### 5.1.24 S_DP_TSN_Vlan_Status_t {#S_DP_TSN_Vlan_Status_t}

Two independent reads with one result and status per read. Source `DP_TSN_lib.h:579`.

```c
typedef struct SDpVlanStatus {
  int32_t mode;
  int32_t type;
  int32_t mode_rv;
  int32_t type_rv;
} S_DP_TSN_Vlan_Status_t;
```

<span id="table-5-24"></span>

**Table 5-24. Members of `S_DP_TSN_Vlan_Status_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `mode` | `int32_t` | Learning/forwarding mode | DP_TSN_VlanMode_t if mode_rv is zero | — | — | Output |
| `type` | `int32_t` | VLAN port type | DP_TSN_VlanPortType_t if type_rv is zero | — | — | Output |
| `mode_rv` | `int32_t` | Mode read status | Zero or SDK error | — | — | Output |
| `type_rv` | `int32_t` | Type read status | Zero or SDK error | — | — | Output |

**Initialization example**

```c
S_DP_TSN_Vlan_Status_t object = {0};
```

**API use**

[DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus).

### 5.1.25 S_DP_TSN_PreemptionConfig_t {#S_DP_TSN_PreemptionConfig_t}

One entry in a six-entry frame preemption batch. DP validates every entry before staging. Source `DP_TSN_lib.h:586`.

```c
typedef struct SPreemptionConfig {
  uint8_t m_ucSupport;
  uint8_t m_ucIgnorePeer;
  uint8_t m_ucVerifyPeriod;
  uint8_t m_ucVerifyDisable;
  uint8_t m_ucExpressQueueMask;
  int32_t m_iPortMac;
  int32_t m_iMinFragmentSize;
} S_DP_TSN_PreemptionConfig_t;
```

<span id="table-5-25"></span>

**Table 5-25. Members of `S_DP_TSN_PreemptionConfig_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ucSupport` | `uint8_t` | Advertise preemption support | Zero off, nonzero on | — | — | Input |
| `m_ucIgnorePeer` | `uint8_t` | Ignore peer support | Zero off, nonzero on | — | — | Input |
| `m_ucVerifyPeriod` | `uint8_t` | Verification period | 1–128 | ms | — | Input |
| `m_ucVerifyDisable` | `uint8_t` | Disable verification | Zero false, nonzero true | — | — | Input |
| `m_ucExpressQueueMask` | `uint8_t` | Express queue selection | 8 bits, bit n selects queue n | bitmask | — | Input |
| `m_iPortMac` | `int32_t` | Physical MAC identifier | DP_TSN_macPort0–DP_TSN_macPort5 | — | — | Input |
| `m_iMinFragmentSize` | `int32_t` | Additional fragment-size encoding | 0–3 for 64, 128, 192, 256 byte non-final fragments | encoded | — | Input |

**Initialization example**

```c
S_DP_TSN_PreemptionConfig_t object = {.m_iPortMac = DP_TSN_macPort0, .m_ucVerifyPeriod = 10,
    .m_ucExpressQueueMask = 0x08, .m_ucSupport = 1};
```

Populate the remaining resource-specific fields using the corresponding complete application in chapter 8 before applying the configuration.

**API use**

[DP_TSN_Set_Preemption](#DP_TSN_Set_Preemption).

### 5.1.26 S_DP_TSN_PreemptionStatus_t {#S_DP_TSN_PreemptionStatus_t}

Per-port frame preemption settings and counters copied from SES. Source `DP_TSN_lib.h:605`.

```c
typedef struct {
  uint32_t m_uiSupported;
  int32_t m_eVerifyStatus; /**< Value from DP_TSN_PreemptionVerifyStatus_t. */
  uint32_t m_uiEnableTx;
  uint32_t m_uiVerifyDisableTx;
  uint32_t m_uiStatusTx;
  uint32_t m_uiVerifyTimeMs;
  uint32_t m_uiAddFragSize;
  uint32_t m_uiFrameAssemblyErrorCount;
  uint32_t m_uiFrameSmdErrorCount;
  uint32_t m_uiFrameAssemblyOkCount;
  uint32_t m_uiFragCountRx;
  uint32_t m_uiFragCountTx;
  uint32_t m_uiHoldCount;
} S_DP_TSN_PreemptionStatus_t;
```

<span id="table-5-26"></span>

**Table 5-26. Members of `S_DP_TSN_PreemptionStatus_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_uiSupported` | `uint32_t` | Local support flag | 0 or 1 | — | — | Output |
| `m_eVerifyStatus` | `int32_t` | Verification state | DP_TSN_PreemptionVerifyStatus_t | — | — | Output |
| `m_uiEnableTx` | `uint32_t` | Transmit enable flag | 0 or 1 | — | — | Output |
| `m_uiVerifyDisableTx` | `uint32_t` | Verify-disable flag | 0 or 1 | — | — | Output |
| `m_uiStatusTx` | `uint32_t` | Transmit active/status flag | 0 or 1 | — | — | Output |
| `m_uiVerifyTimeMs` | `uint32_t` | Verification time | uint32_t | ms | — | Output |
| `m_uiAddFragSize` | `uint32_t` | Additional fragment-size encoding | SDK encoding, normally 0–3 | encoded | — | Output |
| `m_uiFrameAssemblyErrorCount` | `uint32_t` | Frame assembly errors | uint32_t | frames | — | Output |
| `m_uiFrameSmdErrorCount` | `uint32_t` | Start-Merge Delimiter errors | uint32_t | frames | — | Output |
| `m_uiFrameAssemblyOkCount` | `uint32_t` | Successfully reassembled frames | uint32_t | frames | — | Output |
| `m_uiFragCountRx` | `uint32_t` | Received fragments | uint32_t | fragments | — | Output |
| `m_uiFragCountTx` | `uint32_t` | Transmitted fragments | uint32_t | fragments | — | Output |
| `m_uiHoldCount` | `uint32_t` | Hold count | uint32_t | events | — | Output |

**Initialization example**

```c
S_DP_TSN_PreemptionStatus_t object = {0};
```

**API use**

[DP_TSN_Get_PreemptionStatus](#DP_TSN_Get_PreemptionStatus).

### 5.1.27 S_DP_TSN_PSFP_StreamFilterConfig_t {#S_DP_TSN_PSFP_StreamFilterConfig_t}

Desired per-ingress PSFP filter configuration. References refer to separately created hardware resources. Source `DP_TSN_lib.h:625`.

```c
typedef struct {
  uint8_t m_ucPort;                 /* SES port number: 0-5 */
  uint8_t m_ucStreamFilterIndex;    /* Allocated PSFP filter index */
  uint32_t m_uiStreamHandle;
  uint32_t m_uiPriority;
  uint32_t m_uiMaxSduSize;
  uint8_t m_ucBlockOversizeFrame;
  uint8_t m_ucStreamGateRef;        /* 0xFF when no gate is associated */
  uint8_t m_ucFlowMeterRef;         /* 0xFF when no meter is associated */
} S_DP_TSN_PSFP_StreamFilterConfig_t;
```

<span id="table-5-27"></span>

**Table 5-27. Members of `S_DP_TSN_PSFP_StreamFilterConfig_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ucPort` | `uint8_t` | Ingress physical port | 0–5 | — | — | Input |
| `m_ucStreamFilterIndex` | `uint8_t` | Filter index | 0–31 | — | — | Input |
| `m_uiStreamHandle` | `uint32_t` | Stream handle forwarded to SES | SDK-defined uint32_t | — | — | Input |
| `m_uiPriority` | `uint32_t` | Priority specification | 0–7 | — | — | Input |
| `m_uiMaxSduSize` | `uint32_t` | Maximum service data unit | Nonzero uint32_t, hardware bound is SDK-dependent | bytes | — | Input |
| `m_ucBlockOversizeFrame` | `uint8_t` | Enable blocking on oversize frames | Zero false, nonzero true | — | — | Input |
| `m_ucStreamGateRef` | `uint8_t` | Gate reference | SDK index or 0xFF for none | — | — | Conditional |
| `m_ucFlowMeterRef` | `uint8_t` | Flow meter reference | SDK index or 0xFF for none | — | — | Conditional |

**Initialization example**

```c
S_DP_TSN_PSFP_StreamFilterConfig_t object = {.m_ucPort = 2, .m_uiPriority = 4, .m_uiMaxSduSize = 850,
    .m_ucStreamGateRef = UINT8_MAX, .m_ucFlowMeterRef = UINT8_MAX};
```

Populate the remaining resource-specific fields using the corresponding complete application in chapter 8 before applying the configuration.

**API use**

[DP_TSN_PSFP_SetStreamFilter](#DP_TSN_PSFP_SetStreamFilter).

### 5.1.28 S_DP_TSN_PSFP_StreamFilterStatus_t {#S_DP_TSN_PSFP_StreamFilterStatus_t}

Read-back PSFP settings and status flags. Source `DP_TSN_lib.h:636`.

```c
typedef struct {
  uint32_t m_uiStreamHandle;
  uint32_t m_uiPriority;
  uint32_t m_uiMaxSduSize;
  uint8_t m_ucStreamFilterIndex;
  uint8_t m_ucStreamGateRef;
  uint8_t m_ucFlowMeterRef;
  uint8_t m_ucOversizeBlockEnabled;
  uint8_t m_ucValid;
  uint8_t m_ucBlocked;
} S_DP_TSN_PSFP_StreamFilterStatus_t;
```

<span id="table-5-28"></span>

**Table 5-28. Members of `S_DP_TSN_PSFP_StreamFilterStatus_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_uiStreamHandle` | `uint32_t` | Stream handle | SDK-defined uint32_t | — | — | Output |
| `m_uiPriority` | `uint32_t` | Priority specification | SDK priority | — | — | Output |
| `m_uiMaxSduSize` | `uint32_t` | Maximum service data unit | uint32_t | bytes | — | Output |
| `m_ucStreamFilterIndex` | `uint8_t` | Filter index | 0–31 | — | — | Output |
| `m_ucStreamGateRef` | `uint8_t` | Stream gate reference | SDK index or 0xFF | — | — | Output |
| `m_ucFlowMeterRef` | `uint8_t` | Flow meter reference | SDK index or 0xFF | — | — | Output |
| `m_ucOversizeBlockEnabled` | `uint8_t` | Oversize blocking enabled | 0 or 1 | — | — | Output |
| `m_ucValid` | `uint8_t` | Filter validity flag | 0 or 1 | — | — | Output |
| `m_ucBlocked` | `uint8_t` | Filter blocked flag | 0 or 1 | — | — | Output |

**Initialization example**

```c
S_DP_TSN_PSFP_StreamFilterStatus_t object = {0};
```

**API use**

[DP_TSN_PSFP_GetStreamFilterStatus](#DP_TSN_PSFP_GetStreamFilterStatus).

### 5.1.29 S_DP_TSN_StreamConfig_t {#S_DP_TSN_StreamConfig_t}

MAC/VLAN lookup entry with an egress map and optional receive filter. Source `DP_TSN_lib.h:650`.

```c
typedef struct {
  uint8_t m_arrucMacAddress[DP_TSN_MAC_LEN];
  uint16_t m_usVlanId;
  uint8_t m_ucSourceEntry;
  uint8_t m_ucEgressPortMap;
  int16_t m_iReceiveFilterIndex;    /* DP_TSN_STREAM_FILTER_UNUSED if not used */
} S_DP_TSN_StreamConfig_t;
```

<span id="table-5-29"></span>

**Table 5-29. Members of `S_DP_TSN_StreamConfig_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_arrucMacAddress` | `uint8_t[DP_TSN_MAC_LEN]` | Match MAC | 6 octets | bytes | — | Input |
| `m_usVlanId` | `uint16_t` | Match VLAN ID | 0–4094 at DP boundary | — | — | Input |
| `m_ucSourceEntry` | `uint8_t` | Select source MAC matching | Zero destination, nonzero source | — | — | Input |
| `m_ucEgressPortMap` | `uint8_t` | Egress physical port map | 1–0x3F | bitmask | — | Input |
| `m_iReceiveFilterIndex` | `int16_t` | Receive filter index | −1 unused or 0–31 | — | Use −1 explicitly for no filter | Conditional |

**Initialization example**

```c
S_DP_TSN_StreamConfig_t object = {.m_arrucMacAddress = {2, 0, 0, 0, 0x22, 0x22},
    .m_usVlanId = 100, .m_ucEgressPortMap = 1U << 3,
    .m_iReceiveFilterIndex = DP_TSN_STREAM_FILTER_UNUSED};
```

**API use**

[DP_TSN_AddStream](#DP_TSN_AddStream).

### 5.1.30 S_DP_TSN_StreamStatus_t {#S_DP_TSN_StreamStatus_t}

Selected lookup read-back fields. Check validity before interpreting indices. Source `DP_TSN_lib.h:658`.

```c
typedef struct {
  int32_t m_iReadStatus;
  uint8_t m_ucEgressPortMap;
  uint8_t m_ucCutThrough;
  int16_t m_iReceiveFilterIndex;
  uint8_t m_ucReceiveFilterValid;
  int16_t m_iTransmitFilterIndex;
  uint8_t m_ucTransmitFilterValid;
  int16_t m_iSequenceIndex;
  uint8_t m_ucSequenceValid;
} S_DP_TSN_StreamStatus_t;
```

<span id="table-5-30"></span>

**Table 5-30. Members of `S_DP_TSN_StreamStatus_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_iReadStatus` | `int32_t` | Read status | DP/SDK status | — | — | Output |
| `m_ucEgressPortMap` | `uint8_t` | Egress physical port map | SDK-reported | bitmask | — | Output |
| `m_ucCutThrough` | `uint8_t` | Cut-through flag | 0 or 1 | — | — | Output |
| `m_iReceiveFilterIndex` | `int16_t` | Receive filter index | int16_t if valid | — | — | Output |
| `m_ucReceiveFilterValid` | `uint8_t` | Receive filter validity | 0 or 1 | — | — | Output |
| `m_iTransmitFilterIndex` | `int16_t` | Transmit filter index | int16_t if valid | — | — | Output |
| `m_ucTransmitFilterValid` | `uint8_t` | Transmit filter validity | 0 or 1 | — | — | Output |
| `m_iSequenceIndex` | `int16_t` | Sequence index | int16_t if valid | — | — | Output |
| `m_ucSequenceValid` | `uint8_t` | Sequence index validity | 0 or 1 | — | — | Output |

**Initialization example**

```c
S_DP_TSN_StreamStatus_t object = {0};
```

**API use**

[DP_TSN_GetStreamStatus](#DP_TSN_GetStreamStatus).

### 5.1.31 S_DP_TSN_Sched_Operational_Gate_Entry_t {#S_DP_TSN_Sched_Operational_Gate_Entry_t}

One SDK operational gate list entry. The operation is copied as a raw numeric value. Source `DP_TSN_lib.h:681`.

```c
typedef struct {
  uint8_t m_ucGateStateValue;
  uint32_t m_uiTimeIntervalValue;
  uint32_t m_uiOperationName;
} S_DP_TSN_Sched_Operational_Gate_Entry_t;
```

<span id="table-5-31"></span>

**Table 5-31. Members of `S_DP_TSN_Sched_Operational_Gate_Entry_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ucGateStateValue` | `uint8_t` | Gate-state bits | 8 traffic-class bits | bitmask | — | Output |
| `m_uiTimeIntervalValue` | `uint32_t` | Gate interval | uint32_t | ns | — | Output |
| `m_uiOperationName` | `uint32_t` | SDK operation code | SDK model encoding | — | — | Output |

**Initialization example**

```c
S_DP_TSN_Sched_Operational_Gate_Entry_t object = {0};
```

**API use**

[DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational).

### 5.1.32 S_DP_TSN_Sched_Gate_Operational_t {#S_DP_TSN_Sched_Gate_Operational_t}

Operational TAS state, time sample and fixed-size control list returned by DP. Source `DP_TSN_lib.h:687`.

```c
typedef struct {
  uint8_t m_ucConfigPending;
  uint8_t m_ucOperGateStates;
  uint32_t m_uiOperCycleTimeNumerator;
  uint32_t m_uiOperCycleTimeDenominator;
  uint64_t m_ullOperBaseTimeSeconds;
  uint32_t m_uiOperBaseTimeNanoseconds;
  uint64_t m_ullCurrentTimeSeconds;
  uint32_t m_uiCurrentTimeNanoseconds;
  S_DP_TSN_Sched_Operational_Gate_Entry_t m_arrControlList[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES];
} S_DP_TSN_Sched_Gate_Operational_t;
```

<span id="table-5-32"></span>

**Table 5-32. Members of `S_DP_TSN_Sched_Gate_Operational_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ucConfigPending` | `uint8_t` | Pending change flag | 0 or 1 | — | — | Output |
| `m_ucOperGateStates` | `uint8_t` | Operational gate bits | 8 traffic-class bits | bitmask | — | Output |
| `m_uiOperCycleTimeNumerator` | `uint32_t` | Operational cycle time numerator | uint32_t | ratio in seconds | — | Output |
| `m_uiOperCycleTimeDenominator` | `uint32_t` | Operational cycle time denominator | uint32_t | ratio in seconds | — | Output |
| `m_ullOperBaseTimeSeconds` | `uint64_t` | Operational base whole seconds | uint64_t | s | — | Output |
| `m_uiOperBaseTimeNanoseconds` | `uint32_t` | Operational base fractional nanoseconds | SDK timestamp fraction | ns | — | Output |
| `m_ullCurrentTimeSeconds` | `uint64_t` | Current switch whole seconds | uint64_t | s | — | Output |
| `m_uiCurrentTimeNanoseconds` | `uint32_t` | Current switch fractional nanoseconds | SDK timestamp fraction | ns | — | Output |
| `m_arrControlList` | `S_DP_TSN_Sched_Operational_Gate_Entry_t[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES]` | Operational control list slots | 32, count not exposed | — | — | Output |

**Initialization example**

```c
S_DP_TSN_Sched_Gate_Operational_t object = {0};
```

**API use**

[DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational).

### 5.1.33 S_DP_TSN_Sched_Gate_Stats_t {#S_DP_TSN_Sched_Gate_Stats_t}

TAS error/overrun counter snapshot. Source `DP_TSN_lib.h:699`.

```c
typedef struct {
  uint32_t m_uiConfigChangeError;
  uint32_t m_arrTransmissionOverrun[8];
} S_DP_TSN_Sched_Gate_Stats_t;
```

<span id="table-5-33"></span>

**Table 5-33. Members of `S_DP_TSN_Sched_Gate_Stats_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_uiConfigChangeError` | `uint32_t` | Configuration change errors | uint32_t | events | — | Output |
| `m_arrTransmissionOverrun` | `uint32_t[8]` | Per-queue transmission overrun counters | 8 uint32_t values | events | — | Output |

**Initialization example**

```c
S_DP_TSN_Sched_Gate_Stats_t object = {0};
```

**API use**

[DP_TSN_Get_ScheduledTrafficGateStats](#DP_TSN_Get_ScheduledTrafficGateStats).

### 5.1.34 S_DP_TSN_Sched_Gate_Control_Entry_t {#S_DP_TSN_Sched_Gate_Control_Entry_t}

Administrative statement within the Qbv gate control list. Source `DP_TSN_lib.h:712`.

```c
typedef struct {
  DP_TSN_Sched_Op_Name_t m_eOperationName;
  uint32_t m_uiTimeIntervalValue;
  uint8_t m_ucGateStateValue;
} S_DP_TSN_Sched_Gate_Control_Entry_t;
```

<span id="table-5-34"></span>

**Table 5-34. Members of `S_DP_TSN_Sched_Gate_Control_Entry_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_eOperationName` | `DP_TSN_Sched_Op_Name_t` | Gate operation | DP_TSN_Sched_Op_Name_t | — | — | Input |
| `m_uiTimeIntervalValue` | `uint32_t` | Duration of this gate state | uint32_t, SES validates admissibility | ns | — | Input |
| `m_ucGateStateValue` | `uint8_t` | Gate mask for traffic classes | 8 bits, 1 open and 0 closed | bitmask | — | Input |

**Initialization example**

```c
S_DP_TSN_Sched_Gate_Control_Entry_t object = {DP_TSN_SCHED_SET_GATE_STATES, 250000, 0x81};
```

**API use**

[DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams).

### 5.1.35 S_DP_TSN_Sched_Gate_Params_t {#S_DP_TSN_Sched_Gate_Params_t}

Administrative TAS state and control list. The API port argument is authoritative. Source `DP_TSN_lib.h:718`.

```c
typedef struct SSchedGateParams {
  uint8_t m_ucPort;
  uint8_t m_ucGateEnabled;
  uint8_t m_ucConfigChange;
  uint8_t m_ucGuardBandGateEvent;
  uint8_t m_ucGuardBandHoldEvent;
  uint8_t m_ucAdminGateStates;
  uint8_t m_ucControlListLength;
  S_DP_TSN_Sched_Gate_Control_Entry_t m_arrControlList[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES];
  uint32_t m_uiAdminCycleTimeNumerator;
  uint32_t m_uiAdminCycleTimeDenominator;
  uint32_t m_uiAdminCycleTimeExtension;
  uint64_t m_ullAdminBaseTimeSeconds;
  uint32_t m_uiAdminBaseTimeNanoseconds;
} S_DP_TSN_Sched_Gate_Params_t;
```

<span id="table-5-35"></span>

**Table 5-35. Members of `S_DP_TSN_Sched_Gate_Params_t`.**

| Member | Data type | Description | Valid range | Units | Default | Use |
| --- | --- | --- | --- | --- | --- | --- |
| `m_ucPort` | `uint8_t` | Port annotation | Ignored by setter | — | — | Advisory |
| `m_ucGateEnabled` | `uint8_t` | Enable gates | Zero false, nonzero true | — | — | Input |
| `m_ucConfigChange` | `uint8_t` | Request activation | Zero false, nonzero true | — | — | Input |
| `m_ucGuardBandGateEvent` | `uint8_t` | Insert guard band for gate event | Zero false, nonzero true | — | — | Input |
| `m_ucGuardBandHoldEvent` | `uint8_t` | Insert guard band for hold event | Zero false, nonzero true | — | — | Input |
| `m_ucAdminGateStates` | `uint8_t` | Administrative gate mask | 8 bits, 1 open | bitmask | — | Input |
| `m_ucControlListLength` | `uint8_t` | Number of populated list slots | 0–32, nonzero when enabled | entries | — | Input |
| `m_arrControlList` | `S_DP_TSN_Sched_Gate_Control_Entry_t[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES]` | Administrative gate list | 32 slots, prefix is consumed | — | — | Input |
| `m_uiAdminCycleTimeNumerator` | `uint32_t` | Administrative cycle numerator | uint32_t | ratio in seconds | — | Input |
| `m_uiAdminCycleTimeDenominator` | `uint32_t` | Administrative cycle denominator | Nonzero when enabled | ratio in seconds | — | Input |
| `m_uiAdminCycleTimeExtension` | `uint32_t` | Cycle extension | uint32_t, hardware checks feasibility | ns | — | Input |
| `m_ullAdminBaseTimeSeconds` | `uint64_t` | Base time whole seconds | uint64_t | s | — | Input |
| `m_uiAdminBaseTimeNanoseconds` | `uint32_t` | Base time fractional nanoseconds | 0–999999999 | ns | — | Input |

**Initialization example**

```c
S_DP_TSN_Sched_Gate_Params_t object = {.m_ucAdminGateStates = 0xFF};
```

Populate the remaining resource-specific fields using the corresponding complete application in chapter 8 before applying the configuration.

**API use**

[DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams).

## 5.2 Enumerations

### 5.2.1 DP_TSN_MiiMode_t {#DP_TSN_MiiMode_t}

Source `DP_TSN_lib.h:182`.

```c
typedef enum {
  DP_TSN_RMII_MODE = 0,
  DP_TSN_RGMII_MODE = 1,
  DP_TSN_SGMII_MODE = 2,
  DP_TSN_SGMII_MODE_1000_BASE_SX_LX = 3,
  DP_TSN_SGMII_MODE_1000_BASE_KX = 4,
  DP_TSN_SGMII_MODE_100_BASE_FX = 5,
  DP_TSN_INVALID_MII_MODE = 6,
  DP_TSN_MII_MODE_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_MiiMode_t;
```

<span id="table-5-36"></span>

**Table 5-36. Values of `DP_TSN_MiiMode_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_RMII_MODE` | 0 | Reduced media-independent interface |
| `DP_TSN_RGMII_MODE` | 1 | Reduced gigabit media-independent interface |
| `DP_TSN_SGMII_MODE` | 2 | Serial gigabit media-independent interface |
| `DP_TSN_SGMII_MODE_1000_BASE_SX_LX` | 3 | SGMII 1000BASE-SX/LX mode |
| `DP_TSN_SGMII_MODE_1000_BASE_KX` | 4 | SGMII 1000BASE-KX mode |
| `DP_TSN_SGMII_MODE_100_BASE_FX` | 5 | SGMII 100BASE-FX mode |
| `DP_TSN_INVALID_MII_MODE` | 6 | Invalid MII selection |
| `DP_TSN_MII_MODE_LAST_ENTRY` | 2147483647 | Enum width sentinel |

### 5.2.2 DP_TSN_PhyType_t {#DP_TSN_PhyType_t}

Source `DP_TSN_lib.h:193`.

```c
typedef enum {
  DP_TSN_PHY_ADIN1100 = 0,
  DP_TSN_PHY_ADIN1200 = 1,
  DP_TSN_PHY_ADIN1300 = 2,
  DP_TSN_PHY_UNMANAGED = 3,
  DP_TSN_PHY_TYPE_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhyType_t;
```

<span id="table-5-37"></span>

**Table 5-37. Values of `DP_TSN_PhyType_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_PHY_ADIN1100` | 0 | ADIN1100 PHY |
| `DP_TSN_PHY_ADIN1200` | 1 | ADIN1200 PHY |
| `DP_TSN_PHY_ADIN1300` | 2 | ADIN1300 PHY (also triggers drive-strength setting) |
| `DP_TSN_PHY_UNMANAGED` | 3 | Unmanaged PHY |
| `DP_TSN_PHY_TYPE_LAST_ENTRY` | 2147483647 | Enum width sentinel |

### 5.2.3 DP_TSN_PhySpeed_t {#DP_TSN_PhySpeed_t}

Source `DP_TSN_lib.h:201`.

```c
typedef enum {
  DP_TSN_PHY_SPEED_10 = 0,
  DP_TSN_PHY_SPEED_100 = 1,
  DP_TSN_PHY_SPEED_1000 = 2,
  DP_TSN_PHY_SPEED_UNKNOWN = 3,
  DP_TSN_PHY_SPEED_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhySpeed_t;
```

<span id="table-5-38"></span>

**Table 5-38. Values of `DP_TSN_PhySpeed_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_PHY_SPEED_10` | 0 | 10 Mb/s |
| `DP_TSN_PHY_SPEED_100` | 1 | 100 Mb/s |
| `DP_TSN_PHY_SPEED_1000` | 2 | 1000 Mb/s |
| `DP_TSN_PHY_SPEED_UNKNOWN` | 3 | Unknown speed |
| `DP_TSN_PHY_SPEED_LAST_ENTRY` | 2147483647 | Enum width sentinel |

### 5.2.4 DP_TSN_PhyDuplexMode_t {#DP_TSN_PhyDuplexMode_t}

Source `DP_TSN_lib.h:209`.

```c
typedef enum {
  DP_TSN_PHY_DUPLEX_MODE_HALF = 0,
  DP_TSN_PHY_DUPLEX_MODE_FULL = 1,
  DP_TSN_PHY_DUPLEX_UNKNOWN = 2,
  DP_TSN_PHY_DUPLEX_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhyDuplexMode_t;
```

<span id="table-5-39"></span>

**Table 5-39. Values of `DP_TSN_PhyDuplexMode_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_PHY_DUPLEX_MODE_HALF` | 0 | Half duplex |
| `DP_TSN_PHY_DUPLEX_MODE_FULL` | 1 | Full duplex |
| `DP_TSN_PHY_DUPLEX_UNKNOWN` | 2 | Unknown duplex |
| `DP_TSN_PHY_DUPLEX_LAST_ENTRY` | 2147483647 | Enum width sentinel |

### 5.2.5 DP_TSN_PhyMdiMdixConfig_t {#DP_TSN_PhyMdiMdixConfig_t}

Source `DP_TSN_lib.h:216`.

```c
typedef enum {
  DP_TSN_MDIX_UNK = 0,
  DP_TSN_AUTO_MDIX = 1,
  DP_TSN_AUTO_MDI = 2,
  DP_TSN_MDI = 3,
  DP_TSN_MDIX = 4,
  DP_TSN_MDI_MDIX_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhyMdiMdixConfig_t;
```

<span id="table-5-40"></span>

**Table 5-40. Values of `DP_TSN_PhyMdiMdixConfig_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_MDIX_UNK` | 0 | Unknown MDI/MDI-X mode |
| `DP_TSN_AUTO_MDIX` | 1 | Automatic MDIX selection |
| `DP_TSN_AUTO_MDI` | 2 | Automatic MDI selection |
| `DP_TSN_MDI` | 3 | Force MDI |
| `DP_TSN_MDIX` | 4 | Force MDIX |
| `DP_TSN_MDI_MDIX_LAST_ENTRY` | 2147483647 | Enum width sentinel |

### 5.2.6 DP_TSN_PortSpiMode_t {#DP_TSN_PortSpiMode_t}

Source `DP_TSN_lib.h:225`.

```c
typedef enum {
  DP_TSN_SPI_NOT_USED = 0,
  DP_TSN_SPI_SINGLE_MODE = 1,
  DP_TSN_SPI_DUAL_MODE = 2,
  DP_TSN_SPI_QUAD_MODE = 4
} DP_TSN_PortSpiMode_t;
```

<span id="table-5-41"></span>

**Table 5-41. Values of `DP_TSN_PortSpiMode_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_SPI_NOT_USED` | 0 | SPI not selected. Rejected by DP_TSN_Init for an SPI transport |
| `DP_TSN_SPI_SINGLE_MODE` | 1 | Single-lane mode |
| `DP_TSN_SPI_DUAL_MODE` | 2 | Dual-lane mode |
| `DP_TSN_SPI_QUAD_MODE` | 4 | Quad-lane mode |

### 5.2.7 DP_TSN_PortIntfType_t {#DP_TSN_PortIntfType_t}

Source `DP_TSN_lib.h:232`.

```c
typedef enum {
  DP_TSN_PORT_ETH_INTERFACE = 0,
  DP_TSN_PORT_SPI_INTERFACE = 1
} DP_TSN_PortIntfType_t;
```

<span id="table-5-42"></span>

**Table 5-42. Values of `DP_TSN_PortIntfType_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_PORT_ETH_INTERFACE` | 0 | Ethernet driver kind |
| `DP_TSN_PORT_SPI_INTERFACE` | 1 | SPI driver kind. This enum differs from the ucInterfaceFlag selector |

### 5.2.8 DP_TSN_PortFilterOperation_t {#DP_TSN_PortFilterOperation_t}

Source `DP_TSN_lib.h:237`.

```c
typedef enum {
  DP_TSN_FILTER_OP_ADD_SRC_MAC = 0,
  DP_TSN_FILTER_OP_REMOVE_SRC_MAC = 1,
  DP_TSN_FILTER_OP_ADD_DST_MAC = 2,
  DP_TSN_FILTER_OP_REMOVE_DST_MAC = 3,
  DP_TSN_FILTER_OP_ADD_ETYPE = 4,
  DP_TSN_FILTER_OP_REMOVE_ETYPE = 5,
  DP_TSN_FILTER_OP_REMOVE_ALL = 6
} DP_TSN_PortFilterOperation_t;
```

<span id="table-5-43"></span>

**Table 5-43. Values of `DP_TSN_PortFilterOperation_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_FILTER_OP_ADD_SRC_MAC` | 0 | Add source MAC filter |
| `DP_TSN_FILTER_OP_REMOVE_SRC_MAC` | 1 | Remove source MAC filter |
| `DP_TSN_FILTER_OP_ADD_DST_MAC` | 2 | Add destination MAC filter |
| `DP_TSN_FILTER_OP_REMOVE_DST_MAC` | 3 | Remove destination MAC filter |
| `DP_TSN_FILTER_OP_ADD_ETYPE` | 4 | Add EtherType filter |
| `DP_TSN_FILTER_OP_REMOVE_ETYPE` | 5 | Remove EtherType filter |
| `DP_TSN_FILTER_OP_REMOVE_ALL` | 6 | Remove all filter entries |

### 5.2.9 DP_timerMode_t {#DP_timerMode_t}

Source `DP_TSN_lib.h:248`.

```c
typedef enum {
  DP_timerModeTsnOut,
  DP_timerModeFidoOut,
  DP_timerModeFidoIn,
  DP_timerModePeriodicOut,
  DP_timerModeCaptureIn,
  DP_timerModeIntLocalOut,
  DP_timerModeIntSpiOut,
  DP_timerModeIsGpio,
  DP_timerMode1PpsPeriodicOut,
  DP_timerModeLastEntry = 0x7FFFFFFF
} DP_timerMode_t;
```

<span id="table-5-44"></span>

**Table 5-44. Values of `DP_timerMode_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_timerModeTsnOut` | 0 | TSN timer output |
| `DP_timerModeFidoOut` | 1 | FIDO output |
| `DP_timerModeFidoIn` | 2 | FIDO input |
| `DP_timerModePeriodicOut` | 3 | Periodic output |
| `DP_timerModeCaptureIn` | 4 | Capture input mode selected by PPS Init |
| `DP_timerModeIntLocalOut` | 5 | Local interrupt output |
| `DP_timerModeIntSpiOut` | 6 | SPI interrupt output |
| `DP_timerModeIsGpio` | 7 | General-purpose GPIO mode |
| `DP_timerMode1PpsPeriodicOut` | 8 | One PPS periodic output |
| `DP_timerModeLastEntry` | 2147483647 | Enum width sentinel |

### 5.2.10 DP_TSN_gpioTimerSignal_t {#DP_TSN_gpioTimerSignal_t}

Source `DP_TSN_lib.h:262`.

```c
typedef enum {
  DP_gpio0,
  DP_gpio1,
  DP_gpio2,
  DP_gpio3,
  DP_gpio4,
  DP_gpio5,
  DP_gpio6,
  DP_gpio7,
  DP_gpioInvalid,
  DP_signalLastEntry = 0x7FFFFFFF
} DP_TSN_gpioTimerSignal_t;
```

<span id="table-5-45"></span>

**Table 5-45. Values of `DP_TSN_gpioTimerSignal_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_gpio0` | 0 | GPIO 0 |
| `DP_gpio1` | 1 | GPIO 1 |
| `DP_gpio2` | 2 | GPIO 2 |
| `DP_gpio3` | 3 | GPIO 3 |
| `DP_gpio4` | 4 | GPIO 4 |
| `DP_gpio5` | 5 | GPIO 5 |
| `DP_gpio6` | 6 | GPIO 6 |
| `DP_gpio7` | 7 | GPIO 7 |
| `DP_gpioInvalid` | 8 | Invalid GPIO selector |
| `DP_signalLastEntry` | 2147483647 | Enum width sentinel |

### 5.2.11 DP_TSN_gpioTimerstate_t {#DP_TSN_gpioTimerstate_t}

Source `DP_TSN_lib.h:276`.

```c
typedef enum {
  DP_gpioTimerDisabled = 0x00,
  DP_gpioTimerEnabled = 0x01,
  DP_timerStateLastEntry = 0x7FFFFFFF
} DP_TSN_gpioTimerstate_t;
```

<span id="table-5-46"></span>

**Table 5-46. Values of `DP_TSN_gpioTimerstate_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_gpioTimerDisabled` | 0 | Timer GPIO disabled |
| `DP_gpioTimerEnabled` | 1 | Timer GPIO enabled |
| `DP_timerStateLastEntry` | 2147483647 | Enum width sentinel |

### 5.2.12 DP_TSN_GpioOutState_t {#DP_TSN_GpioOutState_t}

Source `DP_TSN_lib.h:282`.

```c
typedef enum {
    DP_clearOutput = 0,
    DP_setOutput = 1
} DP_TSN_GpioOutState_t;
```

<span id="table-5-47"></span>

**Table 5-47. Values of `DP_TSN_GpioOutState_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_clearOutput` | 0 | Drive output low |
| `DP_setOutput` | 1 | Drive output high |

### 5.2.13 DP_TSN_PtpPortState_t {#DP_TSN_PtpPortState_t}

Source `DP_TSN_lib.h:455`.

```c
typedef enum {
  DP_TSN_PTP_PORT_STATE_INITIALIZING = 1,
  DP_TSN_PTP_PORT_STATE_FAULTY = 2,
  DP_TSN_PTP_PORT_STATE_DISABLED = 3,
  DP_TSN_PTP_PORT_STATE_LISTENING = 4,
  DP_TSN_PTP_PORT_STATE_PRE_TRANSMITTER = 5,
  DP_TSN_PTP_PORT_STATE_TRANSMITTER = 6,
  DP_TSN_PTP_PORT_STATE_PASSIVE = 7,
  DP_TSN_PTP_PORT_STATE_UNCALIBRATED = 8,
  DP_TSN_PTP_PORT_STATE_RECEIVER = 9
} DP_TSN_PtpPortState_t;
```

<span id="table-5-48"></span>

**Table 5-48. Values of `DP_TSN_PtpPortState_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_PTP_PORT_STATE_INITIALIZING` | 1 | Initializing |
| `DP_TSN_PTP_PORT_STATE_FAULTY` | 2 | Faulty |
| `DP_TSN_PTP_PORT_STATE_DISABLED` | 3 | Disabled |
| `DP_TSN_PTP_PORT_STATE_LISTENING` | 4 | Listening |
| `DP_TSN_PTP_PORT_STATE_PRE_TRANSMITTER` | 5 | Pre-transmitter |
| `DP_TSN_PTP_PORT_STATE_TRANSMITTER` | 6 | Time transmitter |
| `DP_TSN_PTP_PORT_STATE_PASSIVE` | 7 | Passive |
| `DP_TSN_PTP_PORT_STATE_UNCALIBRATED` | 8 | Uncalibrated |
| `DP_TSN_PTP_PORT_STATE_RECEIVER` | 9 | Time receiver |

### 5.2.14 DP_TSN_FrerNodeType_t {#DP_TSN_FrerNodeType_t}

Source `DP_TSN_lib.h:489`.

```c
typedef enum {
  DP_TSN_FRER_NODE_TALKER = 0,
  DP_TSN_FRER_NODE_LISTENER = 1,
  DP_TSN_FRER_NODE_RELAY = 2
} DP_TSN_FrerNodeType_t;
```

<span id="table-5-49"></span>

**Table 5-49. Values of `DP_TSN_FrerNodeType_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_FRER_NODE_TALKER` | 0 | Talker proxy with sequence generation |
| `DP_TSN_FRER_NODE_LISTENER` | 1 | Listener proxy with vector recovery |
| `DP_TSN_FRER_NODE_RELAY` | 2 | Relay with vector recovery and remove-tag operation |

### 5.2.15 DP_TSN_VlanMode_t {#DP_TSN_VlanMode_t}

Source `DP_TSN_lib.h:566`.

```c
typedef enum {
  DP_TSN_VLAN_NO_LEARN_NO_FORWARD = 0,
  DP_TSN_VLAN_NO_LEARN_FORWARD = 1,
  DP_TSN_VLAN_LEARN_NO_FORWARD = 2,
  DP_TSN_VLAN_LEARN_FORWARD = 3
} DP_TSN_VlanMode_t;
```

<span id="table-5-50"></span>

**Table 5-50. Values of `DP_TSN_VlanMode_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_VLAN_NO_LEARN_NO_FORWARD` | 0 | Learning off and forwarding off |
| `DP_TSN_VLAN_NO_LEARN_FORWARD` | 1 | Learning off and forwarding on |
| `DP_TSN_VLAN_LEARN_NO_FORWARD` | 2 | Learning on and forwarding off |
| `DP_TSN_VLAN_LEARN_FORWARD` | 3 | Learning on and forwarding on |

### 5.2.16 DP_TSN_VlanPortType_t {#DP_TSN_VlanPortType_t}

Source `DP_TSN_lib.h:573`.

```c
typedef enum {
  DP_TSN_VLAN_NOT_MEMBER = 0,
  DP_TSN_VLAN_ACCESS = 1,
  DP_TSN_VLAN_TRUNK = 2
} DP_TSN_VlanPortType_t;
```

<span id="table-5-51"></span>

**Table 5-51. Values of `DP_TSN_VlanPortType_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_VLAN_NOT_MEMBER` | 0 | No VLAN membership type |
| `DP_TSN_VLAN_ACCESS` | 1 | Access port (untagged) |
| `DP_TSN_VLAN_TRUNK` | 2 | Trunk port (tagged) |

### 5.2.17 DP_TSN_PreemptionVerifyStatus_t {#DP_TSN_PreemptionVerifyStatus_t}

Source `DP_TSN_lib.h:596`.

```c
typedef enum {
  DP_TSN_PREEMPT_VERIFY_UNKNOWN = 0,
  DP_TSN_PREEMPT_VERIFY_INITIAL = 1,
  DP_TSN_PREEMPT_VERIFY_VERIFYING = 2,
  DP_TSN_PREEMPT_VERIFY_SUCCEEDED = 3,
  DP_TSN_PREEMPT_VERIFY_FAILED = 4,
  DP_TSN_PREEMPT_VERIFY_DISABLED = 5
} DP_TSN_PreemptionVerifyStatus_t;
```

<span id="table-5-52"></span>

**Table 5-52. Values of `DP_TSN_PreemptionVerifyStatus_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_PREEMPT_VERIFY_UNKNOWN` | 0 | Unknown |
| `DP_TSN_PREEMPT_VERIFY_INITIAL` | 1 | Initial |
| `DP_TSN_PREEMPT_VERIFY_VERIFYING` | 2 | Verifying |
| `DP_TSN_PREEMPT_VERIFY_SUCCEEDED` | 3 | Succeeded |
| `DP_TSN_PREEMPT_VERIFY_FAILED` | 4 | Failed |
| `DP_TSN_PREEMPT_VERIFY_DISABLED` | 5 | Disabled |

### 5.2.18 DP_TSN_mac_t {#DP_TSN_mac_t}

Source `DP_TSN_lib.h:670`.

```c
typedef enum {
  DP_TSN_macPrimary = 0, /**< Primary MAC (Index 0) */
  DP_TSN_macPort0 = 1,   /**< MAC for port 0 (Index 1) */
  DP_TSN_macPort1 = 2,   /**< MAC for port 1 (Index 2) */
  DP_TSN_macPort2 = 3,   /**< MAC for port 2 (Index 3) */
  DP_TSN_macPort3 = 4,   /**< MAC for port 3 (Index 4) */
  DP_TSN_macPort4 = 5,   /**< MAC for port 4 (Index 5) */
  DP_TSN_macPort5 = 6,   /**< MAC for port 5 (Index 6) */
  DP_TSN_macPortLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} DP_TSN_mac_t;
```

<span id="table-5-53"></span>

**Table 5-53. Values of `DP_TSN_mac_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_macPrimary` | 0 | Primary switch MAC enum. Some VLAN setters alias it to port 0 |
| `DP_TSN_macPort0` | 1 | Physical port 0 |
| `DP_TSN_macPort1` | 2 | Physical port 1 |
| `DP_TSN_macPort2` | 3 | Physical port 2 |
| `DP_TSN_macPort3` | 4 | Physical port 3 |
| `DP_TSN_macPort4` | 5 | Physical port 4 |
| `DP_TSN_macPort5` | 6 | Physical port 5 |
| `DP_TSN_macPortLastEntry` | 2147483647 | Enum width sentinel |

### 5.2.19 DP_TSN_Sched_Op_Name_t {#DP_TSN_Sched_Op_Name_t}

Source `DP_TSN_lib.h:704`.

```c
typedef enum {
  DP_TSN_SCHED_SET_AND_RELEASE_MAC = 0,
  DP_TSN_SCHED_SET_AND_HOLD_MAC    = 1,
  DP_TSN_SCHED_SET_GATE_STATES     = 2
} DP_TSN_Sched_Op_Name_t;
```

<span id="table-5-54"></span>

**Table 5-54. Values of `DP_TSN_Sched_Op_Name_t`.**

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DP_TSN_SCHED_SET_AND_RELEASE_MAC` | 0 | Set gate states and release MAC |
| `DP_TSN_SCHED_SET_AND_HOLD_MAC` | 1 | Set gate states and hold MAC |
| `DP_TSN_SCHED_SET_GATE_STATES` | 2 | Set gate states only |

## 5.3 Callback types, aliases and union inventory

DP.H exposes no public union. The SDK models used internally contain private unions.

### 5.3.1 DP_TSN_FirmwareStatusCallback_t {#DP_TSN_FirmwareStatusCallback_t}

Optional firmware callback. The SDK calls it with a progress byte or firmware status. It has no return value. Avoid reentering the firmware loader. Source `DP_TSN_lib.h:175`.

```c
typedef void (*DP_TSN_FirmwareStatusCallback_t)(uint8_t status);
```

### 5.3.2 DP_TSN_PpsEventCallback_t {#DP_TSN_PpsEventCallback_t}

Input-capture callback with SES device ID, event ID and an SDK payload pointer. The compatible capture payload is DP_TSN_PPS_inputCaptureEventParam_t. The SES callback ABI returns int32_t. Source `DP_TSN_lib.h:176`.

```c
typedef int32_t (*DP_TSN_PpsEventCallback_t)(int8_t deviceId, int32_t eventId, void *param);
```

### 5.3.3 DP_TSN_PortInitFunc_t {#DP_TSN_PortInitFunc_t}

Driver-init ABI mirror. Driver setup parameter is transport-specific and the pointers report interface type and source MAC. User callbacks in the public setup are ignored by DP_TSN_Init. Source `DP_TSN_lib.h:326`.

```c
typedef int32_t (*DP_TSN_PortInitFunc_t)(void *param_p,
                                         DP_TSN_PortIntfType_t *intfType_p,
                                         uint8_t *srcMac_p);
```

### 5.3.4 DP_TSN_PortReleaseFunc_t {#DP_TSN_PortReleaseFunc_t}

Transport release ABI mirror. Takes an integer driver interface handle. Source `DP_TSN_lib.h:330`.

```c
typedef int32_t (*DP_TSN_PortReleaseFunc_t)(int intfHandle);
```

### 5.3.5 DP_TSN_PortSendMessageFunc_t {#DP_TSN_PortSendMessageFunc_t}

Transport send ABI mirror. Takes driver interface handle, byte count and message pointer. Source `DP_TSN_lib.h:332`.

```c
typedef int32_t (*DP_TSN_PortSendMessageFunc_t)(int intfHandle, int size,
                                                void *data_p);
```

### 5.3.6 DP_TSN_PortUpdateFilterFunc_t {#DP_TSN_PortUpdateFilterFunc_t}

Transport filter ABI mirror. Takes a driver interface handle, MAC data, EtherType and the selected filter operation. Source `DP_TSN_lib.h:335`.

```c
typedef int32_t (*DP_TSN_PortUpdateFilterFunc_t)(
    int intfHandle, uint8_t *mac_p, uint16_t ethertype,
    DP_TSN_PortFilterOperation_t filterOperation);
```

### 5.3.7 E_DP_TSN_Sched_Op_Name_t {#E_DP_TSN_Sched_Op_Name_t}

Compatibility alias for DP_TSN_Sched_Op_Name_t. Source `DP_TSN_lib.h:710`.

```c
typedef DP_TSN_Sched_Op_Name_t E_DP_TSN_Sched_Op_Name_t;
```

## 5.4 Macros, constants and status index {#macro-index}

The definition column preserves the text following the macro name. Numeric values are shown after constant expression and alias evaluation.

### 5.4.1 Resource limits and selectors

<span id="table-5-55"></span>

**Table 5-55. Resource limits and selectors.**

| Macro | Definition | Value | Meaning | DP.H line |
| --- | --- | --- | --- | --- |
| `DP_TSN_LIB_H` | — | — | Public header include guard. | 3 |
| `DP_TSN_LINK_DOWN` | `0` | 0 | Link state down. | 140 |
| `DP_TSN_LINK_UP` | `1` | 1 | Link state up. | 141 |
| `DP_TSN_UNASSIGNED_ID` | `(-1)` | -1 | Unassigned device/interface handle. | 153 |
| `MAX_MONITOR_PORTS` | `6` | 6 | Size of the public FRER port report array. | 155 |
| `DP_NAME_MAX_LEN` | `(63 + 1)` | 64 | Firmware name storage size including potential terminator. | 157 |
| `DP_PART_NUMBER_LEN` | `(13 + 1)` | 14 | Firmware part-number storage size. | 158 |
| `DP_VERSION_MAX_LEN` | `(11 + 1)` | 12 | Firmware version storage size. | 159 |
| `DP_TSN_MAX_PORTS` | `6` | 6 | Physical port capacity used by the DP wrappers. | 161 |
| `DP_TSN_MAC_LEN` | `6` | 6 | Size of an Ethernet MAC address in bytes. | 162 |
| `DP_TSN_MAX_STR_LEN` | `128` | 128 | Host MAC character array capacity. | 163 |
| `DP_TSN_INTF_SPI` | `1` | 1 | SPI transport selector for S_DP_TSN_Init_t. | 165 |
| `DP_TSN_INTF_ETH` | `2` | 2 | Ethernet transport selector for S_DP_TSN_Init_t. | 166 |
| `DP_TSN_MAX_VLAN_FORWARDING_ENTRIES` | `128` | 128 | Required VLAN forwarding list output capacity. | 168 |
| `DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES` | `32` | 32 | Administrative and operational TAS list capacity. | 169 |
| `DP_TSN_FRER_REMOVAL_DATA_SIZE` | `768U` | 768 | Size in bytes of the opaque caller-owned removal context. | 528 |
| `DP_TSN_STREAM_FILTER_UNUSED` | `(-1)` | -1 | Sentinel for no associated receive filter in DP stream lookup. | 648 |

### 5.4.2 Status and errors

<span id="table-5-56"></span>

**Table 5-56. Status and errors.**

| Macro | Definition | Value | Meaning | DP.H line |
| --- | --- | --- | --- | --- |
| `DP_TSN_OK` | `0` | 0 | Status success. | 14 |
| `DP_TSN_ERROR` | `(-1)` | -1 | Error. | 15 |
| `DP_TSN_PARAM_ERROR` | `(-2)` | -2 | Invalid parameter. | 16 |
| `DP_TSN_MEMORY_ERROR` | `(-3)` | -3 | SDK could not accept the subscription. | 17 |
| `DP_TSN_VERSION_ERROR` | `(-4)` | -4 | DP/SES layout size mismatch. | 18 |
| `DP_TSN_TIMEOUT` | `(-5)` | -5 | Timeout. | 19 |
| `DP_TSN_UNKNOWN` | `(-6)` | -6 | Unknown. | 20 |
| `DP_TSN_DEVICE_NOT_RESPONDING` | `(-7)` | -7 | Device not responding. | 21 |
| `DP_TSN_ALREADY_INITIALIZED` | `(-8)` | -8 | The SDK process was already initialized. | 22 |
| `DP_TSN_NOT_INITIALIZED` | `(-9)` | -9 | Not initialized. | 23 |
| `DP_TSN_WPCAP_DLL_NOT_FOUND` | `(-10)` | -10 | Wpcap dll not found. | 24 |
| `DP_TSN_INVALID_FIRMWARE` | `(-100)` | -100 | Invalid firmware. | 27 |
| `DP_TSN_FIRMWARE_UPDATE_FAILURE` | `(-101)` | -101 | Firmware update failure. | 28 |
| `DP_TSN_DYNAMIC_TABLE_FULL` | `(-102)` | -102 | Dynamic table full. | 29 |
| `DP_TSN_NO_RESOURCES` | `(-103)` | -103 | No resources. | 30 |
| `DP_TSN_DYNAMIC_TABLE_BUSY` | `(-104)` | -104 | Dynamic table busy. | 31 |
| `DP_TSN_EXT_RULE_ALREADY_INSTALLED` | `(-107)` | -107 | Ext rule already installed. | 32 |
| `DP_TSN_FIRMWARE_UPDATE_DISABLED` | `(-108)` | -108 | Firmware update disabled. | 33 |
| `DP_TSN_SECURITY_VER_MISMATCH` | `(-110)` | -110 | Security ver mismatch. | 34 |
| `DP_TSN_ROLLBACK_CTR_FULL` | `(-111)` | -111 | Rollback ctr full. | 35 |
| `DP_TSN_ROLLBACK_INCREMENT_FAIL` | `(-112)` | -112 | Rollback increment fail. | 36 |
| `DP_TSN_WRITE_MISMATCH` | `(-113)` | -113 | Write mismatch. | 37 |
| `DP_TSN_WRITE_PROTECT` | `(-114)` | -114 | Write protect. | 38 |
| `DP_TSN_SEND_ERROR` | `(-120)` | -120 | Send error. | 40 |
| `DP_TSN_BUSY` | `(-121)` | -121 | Busy. | 41 |
| `DP_TSN_BUFFER_ERROR` | `(-122)` | -122 | Buffer error. | 42 |
| `DP_TSN_TX_BUSY` | `(-123)` | -123 | Tx busy. | 43 |
| `DP_TSN_PCAP_ADAPTOR_OPEN_FAIL` | `(-124)` | -124 | Pcap adaptor open fail. | 44 |
| `DP_TSN_PCAP_SEND_PACKET_FAIL` | `(-125)` | -125 | Pcap send packet fail. | 45 |
| `DP_TSN_THREAD_FAIL` | `(-126)` | -126 | Thread fail. | 46 |
| `DP_TSN_MAC_NOT_FOUND` | `(-127)` | -127 | Mac not found. | 47 |
| `DP_TSN_PCAP_FILTER_COMPILE_FAIL` | `(-128)` | -128 | Pcap filter compile fail. | 48 |
| `DP_TSN_PCAP_FILTER_SET_FAIL` | `(-129)` | -129 | Pcap filter set fail. | 49 |
| `DP_TSN_RPC_BAD_REQ_BUF` | `(-200)` | -200 | Rpc bad req buf. | 51 |
| `DP_TSN_RPC_ALREADY_RETURNED` | `(-201)` | -201 | Rpc already returned. | 52 |
| `DP_TSN_RPC_NO_REQ_BUFFERS` | `(-202)` | -202 | Rpc no req buffers. | 53 |
| `DP_TSN_RPC_API_NOT_FOUND` | `(-203)` | -203 | Rpc api not found. | 54 |
| `DP_TSN_RPC_API_FAILURE` | `(-204)` | -204 | Rpc api failure. | 55 |
| `DP_TSN_RPC_API_SUCCESS` | `(-205)` | -205 | SES RPC protocol status. Public DP API success uses DP_TSN_OK. | 56 |
| `DP_TSN_RPC_SEM_ALREADY_RETURNED` | `(-206)` | -206 | Rpc sem already returned. | 57 |
| `DP_TSN_RPC_NO_RES_DATASTORES` | `(-207)` | -207 | Rpc no res datastores. | 58 |
| `DP_TSN_SCHEDULE_TOO_SHORT` | `(-300)` | -300 | Schedule duration too short. | 60 |
| `DP_TSN_SCHEDULE_TOO_LONG` | `(-301)` | -301 | Schedule duration too long. | 61 |
| `DP_TSN_CYCLE_EXTENSION_TOO_LONG` | `(-302)` | -302 | Cycle extension too long. | 62 |
| `DP_TSN_CYCLE_TIME_NOT_PRODUCIBLE` | `(-303)` | -303 | Cycle time cannot be produced by the scheduler. | 63 |
| `DP_TSN_GUARD_BAND_INSERTION_UNSUCCESSFUL` | `(-304)` | -304 | Guard band insertion failed. | 64 |
| `DP_TSN_INVALID_BASETIME` | `(-305)` | -305 | Base time invalid. | 65 |
| `DP_TSN_INVALID_CYCLETIME` | `(-306)` | -306 | Cycle time invalid. | 66 |
| `DP_TSN_LLDP_INVALID_RX_FRAME` | `(-400)` | -400 | Lldp invalid rx frame. | 69 |
| `DP_TSN_LLDP_INVALID_TLV` | `(-401)` | -401 | Lldp invalid tlv. | 70 |
| `DP_TSN_LLDP_TLV_NOT_FOUND` | `(-402)` | -402 | Lldp tlv not found. | 71 |
| `DP_TSN_INVALID_DEVICE` | `(-500)` | -500 | Invalid device. | 73 |
| `DP_TSN_INVALID_INTERFACE` | `(-501)` | -501 | Invalid or ambiguous host interface. | 74 |
| `DP_TSN_PHY_COMMS_ERROR_BITMASK` | `(-502)` | -502 | Base of the documented −502 through −565 PHY port-combination range. | 76 |
| `DP_TSN_NO_INTERFACE_ENTRIES_AVAILABLE` | `(-600)` | -600 | No interface entries available. | 78 |
| `DP_TSN_CANNOT_REMOVE_ASSIGNED_INTERFACE` | `(-601)` | -601 | Cannot remove assigned interface. | 79 |
| `DP_TSN_INTERFACE_INITIALIZATION_FAILED` | `(-602)` | -602 | Interface initialization failed. | 80 |
| `DP_TSN_NO_DEVICE_ENTRY_AVAILABLE` | `(-603)` | -603 | No device entry available. | 81 |
| `DP_TSN_DEVICE_NOT_INITIALIZED` | `(-604)` | -604 | No device is attached on that interface. | 82 |
| `DP_TSN_DEVICE_MAC_MISMATCH` | `(-605)` | -605 | Device mac mismatch. | 83 |
| `DP_TSN_MSTP_PARSE_ERROR` | `(-700)` | -700 | Mstp parse error. | 86 |
| `DP_TSN_MSTP_INTERVALS_UNSORTED` | `(-701)` | -701 | Mstp intervals unsorted. | 87 |
| `DP_TSN_MSTP_INTERVALS_OVERLAP` | `(-702)` | -702 | Mstp intervals overlap. | 88 |
| `DP_TSN_MSTP_INSTANCES_EXCEEDED` | `(-703)` | -703 | Mstp instances exceeded. | 89 |
| `DP_TSN_MSTP_MSTI_NOT_CREATED` | `(-704)` | -704 | Mstp msti not created. | 90 |
| `DP_TSN_MSTP_PORT_NOT_ENABLED` | `(-705)` | -705 | Mstp port not enabled. | 91 |
| `DP_TSN_MSTP_VLAN_ALREADY_ADDED` | `(-706)` | -706 | Mstp vlan already added. | 92 |
| `DP_TSN_OTHER_REDUNDANCY_PROTO_ACTIVE` | `(-800)` | -800 | Other redundancy proto active. | 94 |
| `DP_TSN_VLAN_CONFIG_NOT_ALLOWED` | `(-900)` | -900 | Requested VLAN update conflicts with port configuration. | 96 |
| `DP_TSN_SENDLIST_NOT_CREATED` | `(-1000)` | -1000 | Sendlist not created. | 99 |
| `DP_TSN_SUBLIST_NOT_CREATED` | `(-1001)` | -1001 | Sublist not created. | 100 |
| `DP_TSN_SUBLIST_ALREADY_CREATED` | `(-1002)` | -1002 | Sublist already created. | 101 |
| `DP_TSN_ERROR_MSTP_ENABLED` | `(-1003)` | -1003 | Error mstp enabled. | 102 |
| `DP_TSN_PHY_BUSY` | `(-2000)` | -2000 | Phy busy. | 105 |
| `DP_TSN_PHY_NOT_FOUND` | `(-2001)` | -2001 | Phy not found. | 106 |
| `DP_TSN_UNSUPPORTED_INTERFACE` | `(-3000)` | -3000 | Unsupported transport selector. | 109 |
| `DP_TSN_INVALID_FILE_TYPE` | `(-3001)` | -3001 | Unsupported image extension. | 110 |
| `DP_TSN_FILE_NOT_FOUND` | `(-3002)` | -3002 | Firmware path not found. | 111 |
| `DP_TSN_FILE_OPEN_ERROR` | `(-3003)` | -3003 | Open failed. | 112 |
| `DP_TSN_FILE_READ_ERROR` | `(-3004)` | -3004 | File I/O failed. | 113 |
| `DP_TSN_INVALID_FIRMWARE_SIZE` | `(-3005)` | -3005 | Image size outside range. | 114 |
| `DP_TSN_UNEXPECTED_STATUS` | `(-3006)` | -3006 | Unexpected or unrepresentable SDK result. | 115 |
| `DP_TSN_FWU_STARTED` | `244` | 244 | Fwu started. | 128 |
| `DP_TSN_IMG_BLK_SIZE_INVALID` | `245` | 245 | Img blk size invalid. | 129 |
| `DP_TSN_FWU_ABORTED` | `246` | 246 | Fwu aborted. | 130 |
| `DP_TSN_IMAGE_SIZE_INVALID` | `247` | 247 | Image size invalid. | 131 |
| `DP_TSN_REQUEST_INVALID` | `249` | 249 | Request invalid. | 132 |
| `DP_TSN_FILE_TYPE_INVALID` | `250` | 250 | File type invalid. | 133 |
| `DP_TSN_FW_DEVICE_NOT_RESPONDING` | `251` | 251 | Fw device not responding. | 134 |
| `DP_TSN_FWU_BUSY` | `252` | 252 | Fwu busy. | 135 |
| `DP_TSN_IMG_HASH_INVALID_RESPONSE` | `253` | 253 | Img hash invalid response. | 136 |
| `DP_TSN_SEC_HDR_VALIDATE_FAILED_RESPONSE` | `254` | 254 | Sec hdr validate failed response. | 137 |
| `DP_TSN_ABORTED_BY_DEVICE` | `255` | 255 | Aborted by device. | 138 |
| `DP_TSN_DEVICE_NOT_RESPOND` | `DP_TSN_DEVICE_NOT_RESPONDING` | -7 | Compatibility alias of `DP_TSN_DEVICE_NOT_RESPONDING`. | 144 |
| `DP_TSN_NOT_INTIALIZED` | `DP_TSN_NOT_INITIALIZED` | -9 | Compatibility alias of `DP_TSN_NOT_INITIALIZED`. | 145 |
| `DP_TSN_BUF_ERR` | `DP_TSN_BUFFER_ERROR` | -122 | Compatibility alias of `DP_TSN_BUFFER_ERROR`. | 146 |
| `DP_SUCCESS` | `DP_TSN_OK` | 0 | Compatibility alias of `DP_TSN_OK`. | 149 |
| `DP_FAILED` | `DP_TSN_ERROR` | -1 | Compatibility alias of `DP_TSN_ERROR`. | 150 |

### 5.4.3 Firmware progress milestones

<span id="table-5-57"></span>

**Table 5-57. Firmware progress milestones.**

| Macro | Definition | Value | Meaning | DP.H line |
| --- | --- | --- | --- | --- |
| `DP_TSN_STATUS_FW_UPDATE_INITIAL` | `1` | 1 | Firmware update initial progress milestone. | 118 |
| `DP_TSN_STATUS_BL_HEADER_BIN_START` | `30` | 30 | Bootloader header bin start progress milestone. | 119 |
| `DP_TSN_STATUS_BL_HEADER_BIN_TRANSFERED` | `40` | 40 | Bootloader header bin transferred progress milestone. | 120 |
| `DP_TSN_STATUS_BL_IMAGE_BIN_START` | `50` | 50 | Bootloader image bin start progress milestone. | 121 |
| `DP_TSN_STATUS_BL_IMAGE_BIN_TRANSFERED` | `60` | 60 | Bootloader image bin transferred progress milestone. | 122 |
| `DP_TSN_STATUS_FW_HEADER_BIN_START` | `70` | 70 | Firmware header bin start progress milestone. | 123 |
| `DP_TSN_STATUS_FW_HEADER_BIN_TRANSFERED` | `80` | 80 | Firmware header bin transferred progress milestone. | 124 |
| `DP_TSN_STATUS_FW_IMAGE_BIN_START` | `90` | 90 | Firmware image bin start progress milestone. | 125 |
| `DP_TSN_STATUS_FW_IMAGE_BIN_TRANSFERED` | `100` | 100 | Firmware image bin transferred progress milestone. | 126 |

## 5.5 Bit fields and index conventions

<span id="table-5-58"></span>

**Table 5-58. Bit masks and index conventions.**

| Field or family | Interpretation |
| --- | --- |
| Global VLAN mode map | Bits 2n and 2n+1 are the two-bit mode for zero-based port n. Bits 12–15 must be zero. |
| Stream/FRER egress and miss masks | Bits 0–5 select physical ports. Higher bits are rejected in the documented wrappers. |
| PSFP allocation port mask | Same six physical bits. At least one bit must be set. |
| Qbv masks | Bits 0–7 are traffic classes 0–7 in the SDK model. One means open. |
| Preemption express queue mask | Bits 0–7 select express queues. Zero bits are non-express. |
| GPIO/feature flags | Many byte inputs use zero false and nonzero true. GPIO state, direction and output selectors have the more restrictive domains given above. |
| Physical/MAC/PTP numbers | Physical ports are 0–5. DP MAC enums 1–6 refer to those ports; enum 0 is the primary MAC. PTP link port numbers are 1–6. PTP instance-port indices in reports start at 0. |



# 6. Functional programming guides {#chapter-6}

Use an initialized switch and an isolated test topology for write examples. Follow the chapter 8 compile and execution instructions. Read-back validates configuration and device response. Packet capture, counters and a compatible peer establish dataplane behavior. Each guide links to complete source included in chapter 8.

## 6.1 Host transport attachment and teardown

**Feature reference**

Board management, Ethernet or SPI transport.

**Prerequisites and procedure**

Prepare the physical management connection and port profile. Set unassigned identifiers, attach once, and retain the output IDs. The setup includes switch MAC, port count and transport-specific data.

**API sequence**

DP_TSN_Init → firmware identity/read-back → stop feature work → DP_TSN_DeInit. See the [rollback diagram](#fig-initialization_sequence) and [lifecycle diagram](#fig-application_lifecycle).

**Related objects**

[S_DP_TSN_Init_t](#S_DP_TSN_Init_t), [DP_TSN_PortInit_t](#DP_TSN_PortInit_t), [DP_TSN_EthInitParams_t](#DP_TSN_EthInitParams_t), [DP_TSN_PortSpidevInitParams_t](#DP_TSN_PortSpidevInitParams_t).

**Verification, troubleshooting and limits**

Read the device firmware before programming features. After detach the identifiers should be −1. For a partial attach failure, verify the transport and whether the SES process initialization can be reused. A fresh process avoids already-initialized state.

**Complete C example**

[§8.3 Basic initialization and detach](#example-initialization).

## 6.2 Switch, PHY and physical port diagnostics

**Feature reference**

IEEE 802.3.

**Prerequisites and procedure**

Use the PHY interface mode, speed, duplex, address and delay appropriate for the board. DP applies the port setup at attachment time. There is no public general post-attach PHY setter. Map zero-based link requests and MAC enum counter requests independently.

**API sequence**

DP_TSN_Init → DP_TSN_GetFirmwareVersion → DP_TSN_GetLinkState / DP_TSN_GetPortStatus → DP_TSN_DeInit. See the [API flow diagram](#fig-api_execution).

**Related objects**

[DP_TSN_PortInit_t](#DP_TSN_PortInit_t), [DP_TSN_PhyConfiguration_t](#DP_TSN_PhyConfiguration_t), [S_DP_TSN_AppInfo_t](#S_DP_TSN_AppInfo_t), [S_DP_TSN_PortStatistic_t](#S_DP_TSN_PortStatistic_t).

**Verification, troubleshooting and limits**

Check the link and verify known traffic increments the appropriate counters. If counters fail, confirm the target is a physical MAC enum and check the reported firmware and adapter. Counter rollover details are unspecified.

**Complete C example**

[§8.4 Ethernet port configuration and link read](#example-ports), [§8.13 Statistics and diagnostic monitoring](#example-statistics).

## 6.3 VLAN forwarding, port type and PCP

**Feature reference**

IEEE 802.1Q.

**Prerequisites and procedure**

Plan the VID and port memberships before enabling forwarding. The global map encodes six VLAN modes. Access mode takes one VID and trunk mode an inclusive range. Each setter accepts PCP 0–7. This does not configure the switch queue map.

**API sequence**

DP_TSN_SetVlanMode → DP_TSN_ConfigureAccessPort / DP_TSN_ConfigureTrunkPort → DP_TSN_GetVlanStatus / DP_TSN_GetVlanForwardingList → DP_TSN_ResetVlanPort.

See the [vlan and pcp configuration boundaries diagram](#fig-vlan_classification).

**Related objects**

[S_DP_TSN_VlanConfig](#S_DP_TSN_VlanConfig), [S_DP_TSN_Vlan_Status_t](#S_DP_TSN_Vlan_Status_t), [DP_TSN_VlanMode_t](#DP_TSN_VlanMode_t), [DP_TSN_VlanPortType_t](#DP_TSN_VlanPortType_t).

**Verification, troubleshooting and limits**

Read both status fields and verify tagging and forwarding with test traffic. A global change can be rejected for established access/trunk configuration. On a dedicated board, restore the conflicting port state before applying the mode.

**Complete C example**

[§8.5 VLAN and PCP configuration](#example-vlan).

## 6.4 PTP and domain-0 gPTP configuration

**Feature reference**

IEEE 1588 and IEEE 802.1AS.

**Prerequisites and procedure**

The app supplies link ports 1–6, clock type, domain and delay mechanism. The wrapper sets Ethernet transport and starts the PTP service. For example, type 4 and delay 2 request a relay with instance-specific P2P. The example prepares one instance and reads it immediately. A peer and convergence time are required before claiming synchronization.

**API sequence**

DP_TSN_PTP_Init → DP_TSN_PTP_Status → DP_TSN_PTP_GetSwitchTime → DP_TSN_PTP_DeInit.

![Figure 6. PTP instance and link-specific datasets.](diagrams/ptp_synchronization.svg){#fig-ptp_synchronization width=96%}


**Related objects**

[S_DP_TSN_PtpConfig](#S_DP_TSN_PtpConfig), [S_DP_TSN_PtpStatusReport](#S_DP_TSN_PtpStatusReport), [S_DP_TSN_SwitchTime_t](#S_DP_TSN_SwitchTime_t).

**Verification, troubleshooting and limits**

Verify port state, AS-capable, lock and availability of the one instance offset. Mean link delay is per port. SDK guidance calls for CMLDS initialization for some profiles, including its gPTP sequence. The wrapper performs none; configure external prerequisites where required. It rejects Common P2P and cannot choose UDP transport.

**Complete C example**

[§8.6 Ethernet PTP relay and clock read](#example-gptp).

## 6.5 PPS capture, diagnostic pulse and GPIO

**Feature reference**

Hardware timer and GPIO services.

**Prerequisites and procedure**

Connect a compatible PPS source to a free GPIO and enable rising-edge capture. Use a callback with lifetime covering the capture session. The diagnostic-pulse wrappers forward device commands and have no pin or instance parameter.

**API sequence**

DP_TSN_PPS_InputCapture_Init → DP_TSN_PPS_Timer_Event_Register → copy event payload → stop test pulses and detach. For manual output use DP_TSN_SetGpioDirection → DP_TSN_SetGpioOut.

![Figure 7. PPS rising-edge callback path.](diagrams/pps_capture.svg){#fig-pps_capture width=96%}


**Related objects**

[DP_TSN_gpioConfig_t](#DP_TSN_gpioConfig_t), [DP_TSN_PpsEventCallback_t](#DP_TSN_PpsEventCallback_t), [DP_TSN_PPS_inputCaptureEventParam_t](#DP_TSN_PPS_inputCaptureEventParam_t).

**Verification, troubleshooting and limits**

Verify increasing timer values on successive edges and roughly one-second spacing for PPS. Check pin, wiring and subscription handle if no event arrives. The diagnostic pulse is separate from the general timer layout mirror, and no DP release/subscription handle API exists.

**Complete C example**

[§8.7 PPS input and timestamp retrieval](#example-pps).

## 6.6 Scheduled egress traffic

**Feature reference**

IEEE 802.1Qbv.

**Prerequisites and procedure**

Compute a supported rational cycle and gate list. Set bit n to open traffic class n. For multi-device coordination first establish clock synchronization, then choose a future base time in the device domain. Configure the same port number in the object for clarity, though the separate API port argument is authoritative.

**API sequence**

DP_TSN_GetGateTime → DP_TSN_Set_ScheduledTrafficGateParams → DP_TSN_Get_ScheduledTrafficGateOperational / DP_TSN_Get_ScheduledTrafficGateStats → DP_TSN_Disable_ScheduledTraffic.

See the [example 500 microsecond tas cycle diagram](#fig-tas_schedule).

**Related objects**

[S_DP_TSN_Sched_Gate_Params_t](#S_DP_TSN_Sched_Gate_Params_t), [S_DP_TSN_Sched_Gate_Operational_t](#S_DP_TSN_Sched_Gate_Operational_t), [S_DP_TSN_Sched_Gate_Stats_t](#S_DP_TSN_Sched_Gate_Stats_t).

**Verification, troubleshooting and limits**

Check pending state after the base time, operational gates and change/overrun counts. On schedule rejection verify your hardware time resolution, cycle and intervals. No worst-case configuration latency or time synchronization guarantee is exposed.

**Complete C example**

[§8.8 Time-Aware Shaper](#example-tas).

## 6.7 Frame preemption and express traffic

**Feature reference**

IEEE 802.1Qbu and IEEE 802.3br.

**Prerequisites and procedure**

Plan the express queue mask and link partner capability. Populate six valid physical MAC entries, including verify periods for disabled ports. Support and verify settings stage separately before the common SDK apply.

**API sequence**

DP_TSN_Set_Preemption → DP_TSN_Get_PreemptionStatus → DP_TSN_Disable_Preemption.

![Figure 8. Frame preemption configuration and verification.](diagrams/frame_preemption.svg){#fig-frame_preemption width=45%}


**Related objects**

[S_DP_TSN_PreemptionConfig_t](#S_DP_TSN_PreemptionConfig_t), [S_DP_TSN_PreemptionStatus_t](#S_DP_TSN_PreemptionStatus_t).

**Verification, troubleshooting and limits**

Verify peer state and Tx active flag with compatible traffic. Match the express mask to actual queue mapping. A staging failure leaves the final apply uncalled and may leave pending SDK writes. Reconcile state before a later apply.

**Complete C example**

[§8.9 Frame preemption](#example-preemption).

## 6.8 Ingress stream filtering and policing

**Feature reference**

IEEE 802.1Qci.

**Prerequisites and procedure**

Select ingress ports, request a filter index, then configure the priority, max SDU, oversize policy and optional existing references. Add a lookup if traffic needs explicit receive-filter association.

**API sequence**

DP_TSN_PSFP_AllocateStreamFilter → DP_TSN_PSFP_SetStreamFilter → DP_TSN_AddStream → status → remove reference via device tooling and DP_TSN_PSFP_DisableStreamFilter.

![Figure 9. PSFP lookup and filter associations.](diagrams/psfp_pipeline.svg){#fig-psfp_pipeline width=66%}


**Related objects**

[S_DP_TSN_PSFP_StreamFilterConfig_t](#S_DP_TSN_PSFP_StreamFilterConfig_t), [S_DP_TSN_PSFP_StreamFilterStatus_t](#S_DP_TSN_PSFP_StreamFilterStatus_t), [S_DP_TSN_StreamConfig_t](#S_DP_TSN_StreamConfig_t).

**Verification, troubleshooting and limits**

Check filter validity, blocked state and the lookup receive-filter index. Use matching MAC/VID/PCP traffic. No DP API creates gates, meters or returns a reserved index independently. Device tooling is required to restore state when no DP cleanup call exists.

**Complete C example**

[§8.10 PSFP ingress filter and local stream lookup](#example-psfp).

## 6.9 Static MAC/VID stream lookup

**Feature reference**

IEEE 802.1Q forwarding concepts and local stream configuration.

**Prerequisites and procedure**

Use the static stream setter to bind a MAC/VID to egress ports. The SDK lookup can be source or destination based per the source selector. Optional receive filter must refer to a configured entry. Software does not invoke reservation or controller protocol.

**API sequence**

Prepare eligible VLAN egress and optional filter → DP_TSN_AddStream → DP_TSN_GetStreamStatus → restore lab state through device tooling.

See the [psfp lookup and filter associations diagram](#fig-psfp_pipeline).

**Related objects**

[S_DP_TSN_StreamConfig_t](#S_DP_TSN_StreamConfig_t), [S_DP_TSN_StreamStatus_t](#S_DP_TSN_StreamStatus_t).

**Verification, troubleshooting and limits**

Read egress map and validity fields. When lookup verification fails, check the returned hardware index and both match key fields. No public delete call or DP general FDB manager is provided.

**Complete C example**

[§8.10 PSFP ingress filter and local stream lookup](#example-psfp).

## 6.10 Stream identification, replication and elimination

**Feature reference**

IEEE 802.1CB.

**Prerequisites and procedure**

Select the node role, identifier fields, egress ports and redundant links. For eligible nonzero VIDs, Init sets learning and forwarding globally before adding each stream. Talkers generate sequences and may split. Listeners and relays use vector recovery, with relay configured to remove tags. Review forwarding misses separately.

**API sequence**

Optional DP_TSN_FRER_UnicastMulticast → DP_TSN_FRER_Init → DP_TSN_FRER_Status for recovery indices → DP_TSN_FRER_Remove per saved record.

![Figure 10. FRER sequences and redundant paths.](diagrams/frer_pipeline.svg){#fig-frer_pipeline width=96%}


**Related objects**

[S_DP_TSN_FrerConfig](#S_DP_TSN_FrerConfig), [S_DP_TSN_FrerStreamData](#S_DP_TSN_FrerStreamData), [S_DP_TSN_FRER_Status](#S_DP_TSN_FRER_Status).

**Verification, troubleshooting and limits**

Send matched traffic over redundant paths and check per-port statuses and recovery counters. When a batch fails, retain and remove successful records. VLAN and default-forwarding changes need their own cleanup. Hardware limits per role are unspecified here.

**Complete C example**

[§8.11 FRER talker, listener and cleanup](#example-frer).

## 6.11 BIN and embedded firmware images

**Feature reference**

Device image management.

**Prerequisites and procedure**

Use a matching vendor image and a maintenance session. BIN upload requires one known device on the specified hardware interface; array upload uses the default device. Provide a callback for live statuses if desired.

**API sequence**

DP_TSN_GetFirmwareVersion → DP_TSN_UploadFirmwareFromBin or DP_TSN_ImageLoaderSingleblock_Array → readiness query → recreate feature configuration.

![Figure 11. Firmware transfer and readiness verification.](diagrams/firmware_sequence.svg){#fig-firmware_sequence width=52%}


**Related objects**

[DP_TSN_FirmwareStatusCallback_t](#DP_TSN_FirmwareStatusCallback_t), [S_DP_TSN_AppInfo_t](#S_DP_TSN_AppInfo_t).

**Verification, troubleshooting and limits**

Verify completion status and read the firmware build after the API returns. The callback receipt alone does not mean readiness. On an error check image selection, status, transport and readiness. One shared transfer engine is used; serialize calls.

**Complete C example**

[§8.16 Firmware update from a BIN image](#example-firmware).



## 6.12 SDK-only or absent public functions

DP exposes no general forwarding-database CRUD interface, PCP-to-traffic-class setter, traffic-class-to-queue setter, CBS/Qav setter, SRP protocol control or Qcc centralized controller. It exposes no general packet timestamping API, public CMLDS setup, general PPS waveform configuration, stream-gate or flow-meter lifecycle, static stream lookup deletion, or PPS unsubscription. Some services exist under SES and in the hardware reference. They remain outside the supported DP call sequences unless explicitly integrated and validated through the SDK.

# 7. Detailed API reference {#chapter-7}

Declarations are exact header text with line wrapping allowed by the output formats. Parameters are caller-owned unless the entry states otherwise. SDK status is propagated unless the operation describes a translation or special output contract. Some lower layers return firmware-generated statuses, so the set of device-specific values is **Not specified in the current implementation**. SDK failure meanings and recovery are summarized in chapter 10.

Each example is a C function suitable for a translation unit including `DP_TSN_lib.h` and `stdio.h`. Resources passed to a function are explicit function inputs and must come from the prerequisites described in its entry. The reference functions and the complete applications have independent compiler checks. Hardware output is deployment-dependent.

## 7.1 DP_TSN_Init {#DP_TSN_Init}

**Purpose**

Attach the host transport and initialize the switch ports.

**Function prototype**

```c
int32_t DP_TSN_Init(S_DP_TSN_Init_t *in_pSetup);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-1"></span>

**Table 7-1. Parameters for DP_TSN_Init.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_pSetup` | `S_DP_TSN_Init_t *` | IN/OUT | Writable setup. Inputs are the transport, MAC and port information. The IDs are outputs on success. | Port count 0–6, transport 1 or 2 | — |

**Return values**

<span id="table-7-2"></span>

**Table 7-2. Results for DP_TSN_Init.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_ALREADY_INITIALIZED` | The SDK process was already initialized. | SES_Init rejects repeated global initialization. | Keep using the initial attachment or start a fresh process. |
| `DP_TSN_UNSUPPORTED_INTERFACE` | Unsupported transport selector. | The transport is neither DP_TSN_INTF_SPI nor DP_TSN_INTF_ETH. | Select the actual board transport. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Requires board-specific PHY and MAC settings plus transport permissions.

**Postconditions**

The caller receives valid device and interface IDs only after all steps succeed.

**Detailed operation**

Validate the configuration, transport and port count. Parse the host MAC for Ethernet or stage the SPI device and GPIO strings. Select built-in SES driver functions. Call SES_Init, attach the hardware interface, add the switch, initialize the port array and set high GPIO drive for ADIN1300 ports. In the stock SES build, adding a device can provision firmware on a ROM request or version mismatch. On failure after attach, remove acquired resources in reverse order. A cleanup failure can replace the operation error.

**Programming example**

```c
int32_t example_Init(S_DP_TSN_Init_t *board)
{
    /* Use the board profile from listing 8.2 and own this object until detach. */
    int32_t status = DP_TSN_Init(board);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The caller receives valid device and interface IDs only after all steps succeed.

**Restrictions and limitations**

Zero ports are accepted by DP validation. SES determines whether the requested configuration is usable. The supplied driver function fields are ignored.

**Related APIs**

[DP_TSN_DeInit](#DP_TSN_DeInit), [DP_TSN_Reset](#DP_TSN_Reset)

**Source reference**

`DP_TSN_lib.h:734` and `DP_TSN_lib.c:222`.

## 7.2 DP_TSN_DeInit {#DP_TSN_DeInit}

**Purpose**

Remove the registered switch and release its host interface.

**Function prototype**

```c
int32_t DP_TSN_DeInit(S_DP_TSN_Init_t *in_pSetup);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-3"></span>

**Table 7-3. Parameters for DP_TSN_DeInit.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_pSetup` | `S_DP_TSN_Init_t *` | IN/OUT | Writable caller-owned setup containing the current IDs. | Device −1 or 0–9, interface ≥ −1 | — |

**Return values**

<span id="table-7-4"></span>

**Table 7-4. Results for DP_TSN_DeInit.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use the same initialized setup and stop application work and callbacks before release.

**Postconditions**

Both IDs are -1 on success. This API does not perform a switch reset.

**Detailed operation**

Validate IDs. Skip each unassigned ID. Remove the device first, then the interface. Set each ID to -1 immediately after successful removal, so an interface-removal failure can be retried.

**Programming example**

```c
int32_t example_DeInit(S_DP_TSN_Init_t *in_pSetup)
{
    int32_t status = DP_TSN_DeInit(in_pSetup);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Both IDs are -1 on success. This API does not perform a switch reset.

**Restrictions and limitations**

Device IDs must be below SES_MAX_DEVICES (10). An interface ID above -1 is passed to SES without a DP upper-bound check.

**Related APIs**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_Reset](#DP_TSN_Reset)

**Source reference**

`DP_TSN_lib.h:735` and `DP_TSN_lib.c:337`.

## 7.3 DP_TSN_Reset {#DP_TSN_Reset}

**Purpose**

Request a switch system reset.

**Function prototype**

```c
int32_t DP_TSN_Reset(void);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

This function takes no arguments.

**Return values**

<span id="table-7-5"></span>

**Table 7-5. Results for DP_TSN_Reset.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an isolated or authorized maintenance setup with an attached device.

**Postconditions**

The reset request succeeds. Discard stale feature indices and verify communication before reconfiguration.

**Detailed operation**

Forward to SES_SystemReset. DP neither rewrites the setup IDs nor tracks application-owned PTP or FRER records.

**Programming example**

```c
int32_t example_Reset(void)
{
    /* Run in an approved maintenance session for the attached default device. */
    int32_t status = DP_TSN_Reset();
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The reset request succeeds. Discard stale feature indices and verify communication before reconfiguration.

**Restrictions and limitations**

Persistent settings and readiness after return are Not specified in the current implementation.

**Related APIs**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit)

**Source reference**

`DP_TSN_lib.h:736` and `DP_TSN_lib.c:381`.

## 7.4 DP_TSN_GetLinkState {#DP_TSN_GetLinkState}

**Purpose**

Read link state for a physical port.

**Function prototype**

```c
int32_t DP_TSN_GetLinkState(uint8_t in_ucPort);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-6"></span>

**Table 7-6. Parameters for DP_TSN_GetLinkState.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Physical port number. | 0–5 | — |

**Return values**

<span id="table-7-7"></span>

**Table 7-7. Results for DP_TSN_GetLinkState.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_LINK_DOWN (0)` | Port link down. | Link has not been established. | Check cable, peer and PHY settings if unexpected. |
| `DP_TSN_LINK_UP (1)` | Port link up. | The PHY reports an active link. | Continue with diagnostics or traffic checks. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an initialized switch with the requested port available.

**Postconditions**

The result identifies link up or link down, or carries an error.

**Detailed operation**

Reject ports outside the DP range, convert zero-based port to SES MAC index and return the SDK result unchanged.

**Programming example**

```c
int32_t example_GetLinkState(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_GetLinkState(0);
    if (status < 0)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    else
        puts(status == DP_TSN_LINK_UP ? "Link up" : "Link down");
    return status;
}
```

**Expected result**

The result identifies link up or link down, or carries an error.

**Restrictions and limitations**

Do not treat a positive link-up result as an API failure.

**Related APIs**

[DP_TSN_GetFirmwareVersion](#DP_TSN_GetFirmwareVersion), [DP_TSN_GetPortStatus](#DP_TSN_GetPortStatus)

**Source reference**

`DP_TSN_lib.h:739` and `DP_TSN_lib.c:432`.

## 7.5 DP_TSN_GetFirmwareVersion {#DP_TSN_GetFirmwareVersion}

**Purpose**

Read switch firmware identity.

**Function prototype**

```c
int32_t DP_TSN_GetFirmwareVersion(S_DP_TSN_AppInfo_t *out_sAppInfo);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-8"></span>

**Table 7-8. Parameters for DP_TSN_GetFirmwareVersion.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `out_sAppInfo` | `S_DP_TSN_AppInfo_t *` | OUT | Writable firmware information structure. | One non-NULL object | — |

**Return values**

<span id="table-7-9"></span>

**Table 7-9. Results for DP_TSN_GetFirmwareVersion.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_VERSION_ERROR` | DP/SES layout size mismatch. | The public and SDK structures have different sizes. | Build the library and headers from a matching SDK snapshot. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch with running firmware.

**Postconditions**

Firmware name, part, version, build and information version populate the output.

**Detailed operation**

Check the output pointer and DP/SES ABI size, read SES_GetFirmwareInfo into a temporary then copy the structure on success.

**Programming example**

```c
int32_t example_GetFirmwareVersion(void)
{
    S_DP_TSN_AppInfo_t result = {0};
    int32_t status = DP_TSN_GetFirmwareVersion(&result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Firmware name, part, version, build and information version populate the output.

**Restrictions and limitations**

Use bounded string reads when printing fixed arrays.

**Related APIs**

[DP_TSN_GetLinkState](#DP_TSN_GetLinkState), [DP_TSN_GetPortStatus](#DP_TSN_GetPortStatus)

**Source reference**

`DP_TSN_lib.h:740` and `DP_TSN_lib.c:399`.

## 7.6 DP_TSN_GetPortStatus {#DP_TSN_GetPortStatus}

**Purpose**

Read one physical port's MAC counters.

**Function prototype**

```c
int32_t DP_TSN_GetPortStatus(DP_TSN_mac_t in_ePort, S_DP_TSN_PortStatistic_t *out_sPortStats);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-10"></span>

**Table 7-10. Parameters for DP_TSN_GetPortStatus.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ePort` | `DP_TSN_mac_t` | IN | Physical MAC enum. | DP_TSN_macPort0 through DP_TSN_macPort5 | — |
| `out_sPortStats` | `S_DP_TSN_PortStatistic_t *` | OUT | Writable counter snapshot. | One non-NULL object | — |

**Return values**

<span id="table-7-11"></span>

**Table 7-11. Results for DP_TSN_GetPortStatus.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_VERSION_ERROR` | DP/SES layout size mismatch. | The public and SDK structures have different sizes. | Build the library and headers from a matching SDK snapshot. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and a physical MAC index.

**Postconditions**

The caller receives raw RX and TX counters.

**Detailed operation**

Check ABI sizes before validating arguments. Read SES_GetStatistics into a temporary and copy it on success.

**Programming example**

```c
int32_t example_GetPortStatus(void)
{
    S_DP_TSN_PortStatistic_t result = {0};
    int32_t status = DP_TSN_GetPortStatus(DP_TSN_macPort0, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The caller receives raw RX and TX counters.

**Restrictions and limitations**

Width is 32 bits per counter. Counter reset-on-read and wrap policy are Not specified in the current implementation.

**Related APIs**

[DP_TSN_GetLinkState](#DP_TSN_GetLinkState), [DP_TSN_GetFirmwareVersion](#DP_TSN_GetFirmwareVersion)

**Source reference**

`DP_TSN_lib.h:742` and `DP_TSN_lib.c:453`.

## 7.7 DP_TSN_PTP_Init {#DP_TSN_PTP_Init}

**Purpose**

Create and enable an Ethernet PTP instance.

**Function prototype**

```c
int32_t DP_TSN_PTP_Init(const S_DP_TSN_PtpConfig *in_pConfig, uint32_t *out_puiInstanceIndex);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-12"></span>

**Table 7-12. Parameters for DP_TSN_PTP_Init.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_pConfig` | `const S_DP_TSN_PtpConfig *` | IN | PTP profile and port list. | 1–6 ports, link numbers 1–6, type 0–4, delay 1/2/4/254 | — |
| `out_puiInstanceIndex` | `uint32_t *` | OUT | Allocated instance index, written on success. | One non-NULL object | — |

**Return values**

<span id="table-7-13"></span>

**Table 7-13. Results for DP_TSN_PTP_Init.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Attach the switch and prepare the participating links and peer profile.

**Postconditions**

Return the allocated PTP index through the output argument. Clock convergence takes subsequent network traffic.

**Detailed operation**

Validate the configuration and link ports. Start PTP, accepting SES_ALREADY_INITIALIZED from the start step, then create an Ethernet instance with clock number 0. Read and update its default dataset. Set supplied priorities except for transparent clocks, disable grandmaster capability for relay, then enable each PTP port. Apply PHY correction when its read succeeds. Delete the instance on later failure. If deletion fails its status replaces the original error.

**Programming example**

```c
int32_t example_PTP_Init(const S_DP_TSN_PtpConfig *config, uint32_t *instance)
{
    /* config contains a board clock identity, eligible profile and link ports. */
    int32_t status = DP_TSN_PTP_Init(config, instance);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Return the allocated PTP index through the output argument. Clock convergence takes subsequent network traffic.

**Restrictions and limitations**

DP rejects Common P2P, performs no CMLDS setup, and cannot select UDP transport. Duplicate ports are not rejected by DP.

**Related APIs**

[DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit), [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable), [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable)

**Source reference**

`DP_TSN_lib.h:749` and `DP_TSN_lib.c:488`.

## 7.8 DP_TSN_PTP_DeInit {#DP_TSN_PTP_DeInit}

**Purpose**

Delete a PTP instance.

**Function prototype**

```c
int32_t DP_TSN_PTP_DeInit(uint32_t in_uiInstanceIndex);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-14"></span>

**Table 7-14. Parameters for DP_TSN_PTP_DeInit.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_uiInstanceIndex` | `uint32_t` | IN | Existing instance index from the switch. | SDK-defined index | — |

**Return values**

<span id="table-7-15"></span>

**Table 7-15. Results for DP_TSN_PTP_DeInit.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a live index obtained from setup or the device configuration.

**Postconditions**

The selected instance is deleted. Other indices and the PTP service are not managed by DP in this call.

**Detailed operation**

Forward the index to SES_PtpDeletePtpInstance.

**Programming example**

```c
int32_t example_PTP_DeInit(uint32_t instance)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PTP_DeInit(instance);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The selected instance is deleted. Other indices and the PTP service are not managed by DP in this call.

**Restrictions and limitations**

DP has no public PTP-service stop function.

**Related APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable), [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable)

**Source reference**

`DP_TSN_lib.h:751` and `DP_TSN_lib.c:605`.

## 7.9 DP_TSN_PTP_GetInstanceCount {#DP_TSN_PTP_GetInstanceCount}

**Purpose**

Read the number of PTP instances.

**Function prototype**

```c
int32_t DP_TSN_PTP_GetInstanceCount(uint32_t *out_puiInstanceCount);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-16"></span>

**Table 7-16. Parameters for DP_TSN_PTP_GetInstanceCount.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `out_puiInstanceCount` | `uint32_t *` | OUT | Writable instance count. | One non-NULL object | instances |

**Return values**

<span id="table-7-17"></span>

**Table 7-17. Results for DP_TSN_PTP_GetInstanceCount.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch that exposes PTP status.

**Postconditions**

The output receives a count.

**Detailed operation**

Check the output pointer and forward to SES_PtpGetNumberPtpInstances.

**Programming example**

```c
int32_t example_PTP_GetInstanceCount(void)
{
    uint32_t result = {0};
    int32_t status = DP_TSN_PTP_GetInstanceCount(&result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output receives a count.

**Restrictions and limitations**

A count is not an index enumeration and DP provides no enumeration function.

**Related APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable), [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable)

**Source reference**

`DP_TSN_lib.h:753` and `DP_TSN_lib.c:622`.

## 7.10 DP_TSN_PTP_Status {#DP_TSN_PTP_Status}

**Purpose**

Read PTP instance and port status.

**Function prototype**

```c
int32_t DP_TSN_PTP_Status(uint32_t in_uiInstanceIndex, S_DP_TSN_PtpStatusReport *out_psReport);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-18"></span>

**Table 7-18. Parameters for DP_TSN_PTP_Status.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_uiInstanceIndex` | `uint32_t` | IN | Existing PTP instance index. | SDK-defined index | — |
| `out_psReport` | `S_DP_TSN_PtpStatusReport *` | OUT | Writable report with six port positions. | One non-NULL object | — |

**Return values**

<span id="table-7-19"></span>

**Table 7-19. Results for DP_TSN_PTP_Status.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a live instance index.

**Postconditions**

The report contains port states and one optional instance-level master offset.

**Detailed operation**

Zero the report. Read default and parent datasets, then read each PTP port dataset up to six entries. Convert scaled mean link delay to integer nanoseconds and copy six grandmaster identity bytes into each row. Independently attempt the instance current dataset. Set the availability flag if that read succeeds and scale offset by 65536.

**Programming example**

```c
int32_t example_PTP_Status(uint32_t instance)
{
    S_DP_TSN_PtpStatusReport result = {0};
    int32_t status = DP_TSN_PTP_Status(instance, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The report contains port states and one optional instance-level master offset.

**Restrictions and limitations**

Port-data failures return immediately and can leave partial output. Offset-read failure alone returns success with availability false. CMLDS slots stay zero.

**Related APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit), [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable), [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable)

**Source reference**

`DP_TSN_lib.h:755` and `DP_TSN_lib.c:643`.

## 7.11 DP_TSN_PTP_GetSwitchTime {#DP_TSN_PTP_GetSwitchTime}

**Purpose**

Read the selected PTP clock and time properties.

**Function prototype**

```c
int32_t DP_TSN_PTP_GetSwitchTime(uint32_t in_uiInstanceIndex, S_DP_TSN_SwitchTime_t *out_psTime);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-20"></span>

**Table 7-20. Parameters for DP_TSN_PTP_GetSwitchTime.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_uiInstanceIndex` | `uint32_t` | IN | Existing PTP instance index. | SDK-defined index | — |
| `out_psTime` | `S_DP_TSN_SwitchTime_t *` | OUT | Writable time and time-properties destination. | One non-NULL object | — |

**Return values**

<span id="table-7-21"></span>

**Table 7-21. Results for DP_TSN_PTP_GetSwitchTime.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a live PTP instance index.

**Postconditions**

Raw switch time and its interpretation flags are available.

**Detailed operation**

Zero the output, read the default dataset and copy current seconds, nanoseconds, UTC offset and time-property flags.

**Programming example**

```c
int32_t example_PTP_GetSwitchTime(uint32_t instance)
{
    S_DP_TSN_SwitchTime_t result = {0};
    int32_t status = DP_TSN_PTP_GetSwitchTime(instance, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Raw switch time and its interpretation flags are available.

**Restrictions and limitations**

DP does not convert the timescale to UTC. Check both the timescale and offset-valid indicators before applying UTC conversion.

**Related APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit), [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable), [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable)

**Source reference**

`DP_TSN_lib.h:758` and `DP_TSN_lib.c:713`.

## 7.12 DP_TSN_PTP_DiagnosticPulse_Enable {#DP_TSN_PTP_DiagnosticPulse_Enable}

**Purpose**

Enable the SDK diagnostic time pulse.

**Function prototype**

```c
int32_t DP_TSN_PTP_DiagnosticPulse_Enable(void);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

This function takes no arguments.

**Return values**

<span id="table-7-22"></span>

**Table 7-22. Results for DP_TSN_PTP_DiagnosticPulse_Enable.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and the board’s diagnostic output wiring.

**Postconditions**

The diagnostic pulse is enabled when supported by the device.

**Detailed operation**

Forward to SES_TimeEnableDiagPulse without an instance or pin argument.

**Programming example**

```c
int32_t example_PTP_DiagnosticPulse_Enable(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PTP_DiagnosticPulse_Enable();
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The diagnostic pulse is enabled when supported by the device.

**Restrictions and limitations**

Pin assignment and per-instance selection are Not specified in the current implementation.

**Related APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit), [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable)

**Source reference**

`DP_TSN_lib.h:759` and `DP_TSN_lib.c:754`.

## 7.13 DP_TSN_PTP_DiagnosticPulse_Disable {#DP_TSN_PTP_DiagnosticPulse_Disable}

**Purpose**

Disable the SDK diagnostic time pulse.

**Function prototype**

```c
int32_t DP_TSN_PTP_DiagnosticPulse_Disable(void);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

This function takes no arguments.

**Return values**

<span id="table-7-23"></span>

**Table 7-23. Results for DP_TSN_PTP_DiagnosticPulse_Disable.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch.

**Postconditions**

The diagnostic pulse is disabled.

**Detailed operation**

Forward to SES_TimeDisableDiagPulse without an instance or pin argument.

**Programming example**

```c
int32_t example_PTP_DiagnosticPulse_Disable(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PTP_DiagnosticPulse_Disable();
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The diagnostic pulse is disabled.

**Restrictions and limitations**

General programmable PPS output is outside this DP API.

**Related APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit), [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable)

**Source reference**

`DP_TSN_lib.h:760` and `DP_TSN_lib.c:771`.

## 7.14 DP_TSN_PPS_InputCapture_Init {#DP_TSN_PPS_InputCapture_Init}

**Purpose**

Configure a timer GPIO for PPS input capture.

**Function prototype**

```c
int32_t DP_TSN_PPS_InputCapture_Init(int32_t in_iGpioTimerPin);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-24"></span>

**Table 7-24. Parameters for DP_TSN_PPS_InputCapture_Init.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_iGpioTimerPin` | `int32_t` | IN | Switch timer GPIO number. | DP_gpio0 through DP_gpio7 | — |

**Return values**

<span id="table-7-25"></span>

**Table 7-25. Results for DP_TSN_PPS_InputCapture_Init.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Connect a compatible pulse signal to an available switch GPIO. Use the subscription API to receive data.

**Postconditions**

The selected switch GPIO is configured for rising-edge captures.

**Detailed operation**

Validate GPIO 0–7. Read existing timer configuration. Enable its GPIO, set input direction, choose capture-in and rising edge, then write the configuration.

**Programming example**

```c
int32_t example_PPS_InputCapture_Init(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PPS_InputCapture_Init(DP_gpio7);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The selected switch GPIO is configured for rising-edge captures.

**Restrictions and limitations**

No pin arbitration or electrical validation is performed by DP.

**Related APIs**

[DP_TSN_PPS_Timer_Event_Register](#DP_TSN_PPS_Timer_Event_Register), [DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection), [DP_TSN_SetGpioOut](#DP_TSN_SetGpioOut)

**Source reference**

`DP_TSN_lib.h:762` and `DP_TSN_lib.c:788`.

## 7.15 DP_TSN_PPS_Timer_Event_Register {#DP_TSN_PPS_Timer_Event_Register}

**Purpose**

Subscribe a callback for input-capture events.

**Function prototype**

```c
int32_t DP_TSN_PPS_Timer_Event_Register(DP_TSN_PpsEventCallback_t in_pfCallback);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-26"></span>

**Table 7-26. Parameters for DP_TSN_PPS_Timer_Event_Register.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_pfCallback` | `DP_TSN_PpsEventCallback_t` | IN | Non-NULL callback. Treat the payload as SDK-owned and copy required values during the call. | DP_TSN_PpsEventCallback_t | — |

**Return values**

<span id="table-7-27"></span>

**Table 7-27. Results for DP_TSN_PPS_Timer_Event_Register.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| ≥ 0 | Subscription handle. | Registration succeeded. | Store it if coordinating with SDK tooling. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_MEMORY_ERROR` | SDK could not accept the subscription. | Event service exhausted its subscription resources. | Release an eligible subscription through SDK tooling or restart the session. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Provide a callback with sufficient lifetime and configure a capture GPIO for usable events.

**Postconditions**

The SDK installs or updates an input-capture subscription on success.

**Detailed operation**

Reject NULL and forward the callback to SES_SubscribeEvent for SES_inputCaptureEvent on the default SES device.

**Programming example**

```c
int32_t example_PPS_Timer_Event_Register(DP_TSN_PpsEventCallback_t callback)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PPS_Timer_Event_Register(callback);
    if (status < 0)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    else
        printf("Capture handle %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK installs or updates an input-capture subscription on success.

**Restrictions and limitations**

No public DP unsubscribe API. Callback dispatch concurrency and lifetime guarantees beyond SDK ownership are Not specified in the current implementation.

**Related APIs**

[DP_TSN_PPS_InputCapture_Init](#DP_TSN_PPS_InputCapture_Init), [DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection), [DP_TSN_SetGpioOut](#DP_TSN_SetGpioOut)

**Source reference**

`DP_TSN_lib.h:763` and `DP_TSN_lib.c:825`.

## 7.16 DP_TSN_SetGpioDirection {#DP_TSN_SetGpioDirection}

**Purpose**

Set a switch timer GPIO's enable state and direction.

**Function prototype**

```c
int32_t DP_TSN_SetGpioDirection(DP_TSN_gpioTimerSignal_t pin, const DP_TSN_gpioConfig_t* config);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-28"></span>

**Table 7-28. Parameters for DP_TSN_SetGpioDirection.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `pin` | `DP_TSN_gpioTimerSignal_t` | IN | Switch timer GPIO. | DP_gpio0 through DP_gpio7 | — |
| `config` | `const DP_TSN_gpioConfig_t *` | IN | GPIO state and direction. | Non-NULL. State and direction each 0 or 1 | — |

**Return values**

<span id="table-7-29"></span>

**Table 7-29. Results for DP_TSN_SetGpioDirection.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a free pin configured for the intended board function.

**Postconditions**

The selected pin's configuration is applied if accepted by SES.

**Detailed operation**

Reject invalid pin, state, direction or NULL. Create a local SES GPIO structure, copy state and direction only, and write it.

**Programming example**

```c
int32_t example_SetGpioDirection(void)
{
    DP_TSN_gpioConfig_t gpio = {.m_iState = DP_gpioTimerEnabled, .m_ucDirection = 0};
    int32_t status = DP_TSN_SetGpioDirection(DP_gpio7, &gpio);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The selected pin's configuration is applied if accepted by SES.

**Restrictions and limitations**

DP ignores padding. Direction 1 is input in the PPS path and 0 selects output.

**Related APIs**

[DP_TSN_PPS_InputCapture_Init](#DP_TSN_PPS_InputCapture_Init), [DP_TSN_PPS_Timer_Event_Register](#DP_TSN_PPS_Timer_Event_Register), [DP_TSN_SetGpioOut](#DP_TSN_SetGpioOut)

**Source reference**

`DP_TSN_lib.h:765` and `DP_TSN_lib.c:846`.

## 7.17 DP_TSN_SetGpioOut {#DP_TSN_SetGpioOut}

**Purpose**

Drive an SDK GPIO output low or high.

**Function prototype**

```c
int32_t DP_TSN_SetGpioOut(DP_TSN_gpioTimerSignal_t pin, DP_TSN_GpioOutState_t state);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-30"></span>

**Table 7-30. Parameters for DP_TSN_SetGpioOut.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `pin` | `DP_TSN_gpioTimerSignal_t` | IN | Switch timer GPIO. | DP_gpio0 through DP_gpio7 | — |
| `state` | `DP_TSN_GpioOutState_t` | IN | Output level. | DP_clearOutput (0), DP_setOutput (1) | — |

**Return values**

<span id="table-7-31"></span>

**Table 7-31. Results for DP_TSN_SetGpioOut.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Set the pin to a compatible output mode and confirm pin ownership first.

**Postconditions**

The output level is written.

**Detailed operation**

Validate pin and output enum, translate the output level, then call SES_SetGpioOut.

**Programming example**

```c
int32_t example_SetGpioOut(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_SetGpioOut(DP_gpio7, DP_setOutput);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output level is written.

**Restrictions and limitations**

This call does not configure a timer waveform or switch pin direction.

**Related APIs**

[DP_TSN_PPS_InputCapture_Init](#DP_TSN_PPS_InputCapture_Init), [DP_TSN_PPS_Timer_Event_Register](#DP_TSN_PPS_Timer_Event_Register), [DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection)

**Source reference**

`DP_TSN_lib.h:766` and `DP_TSN_lib.c:877`.

## 7.18 DP_TSN_SetVlanMode {#DP_TSN_SetVlanMode}

**Purpose**

Set learning and forwarding mode across six ports for one VID.

**Function prototype**

```c
int32_t DP_TSN_SetVlanMode(uint16_t in_usVid, uint16_t in_usMap);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-32"></span>

**Table 7-32. Parameters for DP_TSN_SetVlanMode.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_usVid` | `uint16_t` | IN | VLAN ID. | 1–4094 | — |
| `in_usMap` | `uint16_t` | IN | Packed two-bit mode per physical port. | 0–0x0FFF | bitmask |

**Return values**

<span id="table-7-33"></span>

**Table 7-33. Results for DP_TSN_SetVlanMode.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_VLAN_CONFIG_NOT_ALLOWED` | Requested VLAN update conflicts with port configuration. | The SDK rejects a global mode update on an incompatible access or trunk state. | Correct the port configuration or restore the appropriate lab VLAN state. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use attached switch ports. Where the SDK rejects access/trunk constraints, restore an appropriate lab VLAN state first.

**Postconditions**

SES installs the requested per-port mode map for the VID.

**Detailed operation**

Validate VID and the 12-bit map, then call SES_SetVlanMode. Two bits per port select one of the four VLAN modes.

**Programming example**

```c
int32_t example_SetVlanMode(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_SetVlanMode(100, 0x0FFF);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

SES installs the requested per-port mode map for the VID.

**Restrictions and limitations**

Bits 12–15 must be zero. Map 0x0FFF selects learn and forward for all six ports.

**Related APIs**

[DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:768` and `DP_TSN_lib.c:920`.

## 7.19 DP_TSN_GetVlanStatus {#DP_TSN_GetVlanStatus}

**Purpose**

Read the selected VID mode and the port type.

**Function prototype**

```c
int32_t DP_TSN_GetVlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId, S_DP_TSN_Vlan_Status_t *out_psVlanStatus);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-34"></span>

**Table 7-34. Parameters for DP_TSN_GetVlanStatus.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | Physical MAC enum. | DP_TSN_macPort0–DP_TSN_macPort5 | — |
| `in_targetVlanId` | `uint16_t` | IN | VLAN ID. | 1–4094 | — |
| `out_psVlanStatus` | `S_DP_TSN_Vlan_Status_t *` | OUT | Writable status including both read results. | One non-NULL object | — |

**Return values**

<span id="table-7-35"></span>

**Table 7-35. Results for DP_TSN_GetVlanStatus.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and valid VLAN and physical MAC identifiers.

**Postconditions**

Each field with its associated status of zero is available.

**Detailed operation**

Validate the physical MAC, VID and output. Attempt both SDK reads independently. Store each status and return the mode failure first, otherwise the type status.

**Programming example**

```c
int32_t example_GetVlanStatus(void)
{
    S_DP_TSN_Vlan_Status_t result = {0};
    int32_t status = DP_TSN_GetVlanStatus(DP_TSN_macPort0, 100, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Each field with its associated status of zero is available.

**Restrictions and limitations**

DP_TSN_macPrimary is rejected in this read. Failed fields may contain SDK-initialized values. Inspect mode_rv and type_rv.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:770` and `DP_TSN_lib.c:963`.

## 7.20 DP_TSN_ResetVlanPort {#DP_TSN_ResetVlanPort}

**Purpose**

Reset a physical port's VLAN configuration.

**Function prototype**

```c
int32_t DP_TSN_ResetVlanPort(DP_TSN_mac_t in_targetPort);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-36"></span>

**Table 7-36. Parameters for DP_TSN_ResetVlanPort.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | Physical MAC enum, with primary enum aliased to port 0. | DP_TSN_macPrimary through DP_TSN_macPort5 | — |

**Return values**

<span id="table-7-37"></span>

**Table 7-37. Results for DP_TSN_ResetVlanPort.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch. Preserve the prior configuration if rollback matters.

**Postconditions**

The SDK VLAN reset completes for the selected port.

**Detailed operation**

Validate the port, map the legacy primary enum to physical port 0, and call SES_ResetVlanPort.

**Programming example**

```c
int32_t example_ResetVlanPort(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_ResetVlanPort(DP_TSN_macPort0);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK VLAN reset completes for the selected port.

**Restrictions and limitations**

This is port-wide and is not a reset for only one VID.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:771` and `DP_TSN_lib.c:941`.

## 7.21 DP_TSN_SetVlanPortMode {#DP_TSN_SetVlanPortMode}

**Purpose**

Set learning and forwarding for one port and VID.

**Function prototype**

```c
int32_t DP_TSN_SetVlanPortMode(DP_TSN_mac_t in_targetPort, uint16_t in_usVid, DP_TSN_VlanMode_t in_eMode);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-38"></span>

**Table 7-38. Parameters for DP_TSN_SetVlanPortMode.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | MAC enum with legacy primary-to-port-0 mapping. | DP_TSN_macPrimary–DP_TSN_macPort5 | — |
| `in_usVid` | `uint16_t` | IN | VID. | 1–4094 | — |
| `in_eMode` | `DP_TSN_VlanMode_t` | IN | Learning/forwarding mode. | 0–3 | — |

**Return values**

<span id="table-7-39"></span>

**Table 7-39. Results for DP_TSN_SetVlanPortMode.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached port and valid VID.

**Postconditions**

The target VID is programmed for the selected port.

**Detailed operation**

Validate port, VID and mode, apply legacy port mapping, then call the SDK setter.

**Programming example**

```c
int32_t example_SetVlanPortMode(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_SetVlanPortMode(DP_TSN_macPort0, 100, DP_TSN_VLAN_LEARN_FORWARD);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The target VID is programmed for the selected port.

**Restrictions and limitations**

May be constrained by the SDK's current port type or VLAN state.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:772` and `DP_TSN_lib.c:996`.

## 7.22 DP_TSN_SetVlanPortModeAll {#DP_TSN_SetVlanPortModeAll}

**Purpose**

Set the port learning and forwarding mode across VLANs.

**Function prototype**

```c
int32_t DP_TSN_SetVlanPortModeAll(DP_TSN_mac_t in_targetPort, DP_TSN_VlanMode_t in_eMode);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-40"></span>

**Table 7-40. Parameters for DP_TSN_SetVlanPortModeAll.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | MAC enum with legacy primary-to-port-0 mapping. | DP_TSN_macPrimary–DP_TSN_macPort5 | — |
| `in_eMode` | `DP_TSN_VlanMode_t` | IN | Learning/forwarding mode. | 0–3 | — |

**Return values**

<span id="table-7-41"></span>

**Table 7-41. Results for DP_TSN_SetVlanPortModeAll.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and assess the scope before applying a port-wide change.

**Postconditions**

The SDK applies the mode across VLANs for the selected port.

**Detailed operation**

Validate port and mode, apply legacy mapping and call SES_SetVlanPortModeAll.

**Programming example**

```c
int32_t example_SetVlanPortModeAll(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_SetVlanPortModeAll(DP_TSN_macPort0, DP_TSN_VLAN_LEARN_FORWARD);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK applies the mode across VLANs for the selected port.

**Restrictions and limitations**

The operation is broader than DP_TSN_SetVlanPortMode.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:773` and `DP_TSN_lib.c:1021`.

## 7.23 DP_TSN_SetVlanPortType {#DP_TSN_SetVlanPortType}

**Purpose**

Set a VLAN port type, inclusive VID interval and PCP.

**Function prototype**

```c
int32_t DP_TSN_SetVlanPortType(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart, uint16_t in_usVidEnd,
                             uint8_t in_ucPcp, DP_TSN_VlanPortType_t in_eType);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-42"></span>

**Table 7-42. Parameters for DP_TSN_SetVlanPortType.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | MAC enum with legacy mapping. | DP_TSN_macPrimary–DP_TSN_macPort5 | — |
| `in_usVidStart` | `uint16_t` | IN | First VID. | 0–4094, zero only for not-member | — |
| `in_usVidEnd` | `uint16_t` | IN | Last VID, inclusive. | Start through 4094 | — |
| `in_ucPcp` | `uint8_t` | IN | PCP supplied to the port type setter. | 0–7 | — |
| `in_eType` | `DP_TSN_VlanPortType_t` | IN | Port type. | Not member, access or trunk (0–2) | — |

**Return values**

<span id="table-7-43"></span>

**Table 7-43. Results for DP_TSN_SetVlanPortType.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached port. Select access/trunk according to the topology.

**Postconditions**

The SDK updates VLAN port membership/type and its PCP argument.

**Detailed operation**

Check port, type, PCP, and ordering and limits of the range. Reject a starting VID of zero for access/trunk. Map the port then call SES_SetVlanPortType.

**Programming example**

```c
int32_t example_SetVlanPortType(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_SetVlanPortType(DP_TSN_macPort0, 100, 100, 3, DP_TSN_VLAN_ACCESS);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK updates VLAN port membership/type and its PCP argument.

**Restrictions and limitations**

The PCP parameter is not a general PCP-to-queue mapping API. DP allows a range for the direct entry point and SES decides device-specific validity.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:774` and `DP_TSN_lib.c:1043`.

## 7.24 DP_TSN_ConfigureAccessPort {#DP_TSN_ConfigureAccessPort}

**Purpose**

Configure one VID on an untagged/access port.

**Function prototype**

```c
int32_t DP_TSN_ConfigureAccessPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVid, uint8_t in_ucPcp);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-44"></span>

**Table 7-44. Parameters for DP_TSN_ConfigureAccessPort.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | Target MAC enum with legacy mapping. | DP_TSN_macPrimary–DP_TSN_macPort5 | — |
| `in_usVid` | `uint16_t` | IN | Access VID. | 1–4094 | — |
| `in_ucPcp` | `uint8_t` | IN | PCP. | 0–7 | — |

**Return values**

<span id="table-7-45"></span>

**Table 7-45. Results for DP_TSN_ConfigureAccessPort.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached port and an untagged endpoint on it.

**Postconditions**

The SDK configures the access port for the requested VID and PCP.

**Detailed operation**

Invoke DP_TSN_SetVlanPortType with identical start and end VIDs and DP_TSN_VLAN_ACCESS.

**Programming example**

```c
int32_t example_ConfigureAccessPort(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_ConfigureAccessPort(DP_TSN_macPort0, 100, 3);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK configures the access port for the requested VID and PCP.

**Restrictions and limitations**

Inherits DP_TSN_SetVlanPortType validation and SDK errors.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:776` and `DP_TSN_lib.c:1070`.

## 7.25 DP_TSN_ConfigureTrunkPort {#DP_TSN_ConfigureTrunkPort}

**Purpose**

Configure an inclusive tagged VLAN range.

**Function prototype**

```c
int32_t DP_TSN_ConfigureTrunkPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart, uint16_t in_usVidEnd, uint8_t in_ucPcp);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-46"></span>

**Table 7-46. Parameters for DP_TSN_ConfigureTrunkPort.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | Target MAC enum with legacy mapping. | DP_TSN_macPrimary–DP_TSN_macPort5 | — |
| `in_usVidStart` | `uint16_t` | IN | First VID. | 1–4094 | — |
| `in_usVidEnd` | `uint16_t` | IN | Last VID, inclusive. | Start through 4094 | — |
| `in_ucPcp` | `uint8_t` | IN | PCP. | 0–7 | — |

**Return values**

<span id="table-7-47"></span>

**Table 7-47. Results for DP_TSN_ConfigureTrunkPort.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached port and a VLAN-aware peer.

**Postconditions**

The SDK configures the trunk for the range and supplied PCP.

**Detailed operation**

Invoke DP_TSN_SetVlanPortType with the requested interval and DP_TSN_VLAN_TRUNK.

**Programming example**

```c
int32_t example_ConfigureTrunkPort(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_ConfigureTrunkPort(DP_TSN_macPort1, 100, 101, 3);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK configures the trunk for the range and supplied PCP.

**Restrictions and limitations**

Inherits DP_TSN_SetVlanPortType validation and SDK errors.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList)

**Source reference**

`DP_TSN_lib.h:777` and `DP_TSN_lib.c:1088`.

## 7.26 DP_TSN_GetVlanForwardingList {#DP_TSN_GetVlanForwardingList}

**Purpose**

Read the configured list of forwarding VIDs on a port.

**Function prototype**

```c
int32_t DP_TSN_GetVlanForwardingList(DP_TSN_mac_t in_targetPort, uint16_t out_ausVidList[], uint16_t *out_pusVidCount);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-48"></span>

**Table 7-48. Parameters for DP_TSN_GetVlanForwardingList.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_targetPort` | `DP_TSN_mac_t` | IN | MAC enum with legacy mapping. | DP_TSN_macPrimary–DP_TSN_macPort5 | — |
| `out_ausVidList` | `uint16_t []` | OUT | Writable VID array with capacity 128. | Non-NULL, 128 uint16_t elements | VIDs |
| `out_pusVidCount` | `uint16_t *` | OUT | Writable element count. | One non-NULL object | entries |

**Return values**

<span id="table-7-49"></span>

**Table 7-49. Results for DP_TSN_GetVlanForwardingList.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Allocate the public maximum number of entries regardless of expected count.

**Postconditions**

The output includes the list and count on success.

**Detailed operation**

Validate port and both output pointers. Apply the legacy mapping and call the SDK directly. No buffer length argument is sent.

**Programming example**

```c
int32_t example_GetVlanForwardingList(void)
{
    uint16_t vlans[DP_TSN_MAX_VLAN_FORWARDING_ENTRIES] = {0};
    uint16_t count = 0;
    int32_t status = DP_TSN_GetVlanForwardingList(DP_TSN_macPort0, vlans, &count);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output includes the list and count on success.

**Restrictions and limitations**

DP defines DP_TSN_MAX_VLAN_FORWARDING_ENTRIES = 128 and does not accept a smaller buffer or validate its size.

**Related APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort), [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode), [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll), [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort)

**Source reference**

`DP_TSN_lib.h:779` and `DP_TSN_lib.c:1106`.

## 7.27 DP_TSN_FRER_Init {#DP_TSN_FRER_Init}

**Purpose**

Configure one or more FRER talker, listener or relay nodes.

**Function prototype**

```c
int32_t DP_TSN_FRER_Init(const S_DP_TSN_FrerConfig in_arrsConfig[],
                        uint32_t in_uiNumOfNode,
                        S_DP_TSN_FrerStreamData in_out_arrstStreams[]);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-50"></span>

**Table 7-50. Parameters for DP_TSN_FRER_Init.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_arrsConfig` | `const S_DP_TSN_FrerConfig []` | IN | Array of node configurations. | Non-NULL, count entries | — |
| `in_uiNumOfNode` | `uint32_t` | IN | Number of nodes in both arrays. | At least 1. Hardware resources limit usable count | nodes |
| `in_out_arrstStreams` | `S_DP_TSN_FrerStreamData []` | IN/OUT | Zero-initialized caller records or previously cleared records. | Non-NULL, count entries | — |

**Return values**

<span id="table-7-51"></span>

**Table 7-51. Results for DP_TSN_FRER_Init.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and a verified stream/topology plan. Initialize each result to zero before first use.

**Postconditions**

Each successful node has a hardware generation or recovery index and an opaque removal record.

**Detailed operation**

Check both arrays, nonzero count, and vacant removal records. Set each StreamIndex to -1 before configuring. Validate identification and role, optionally program VLAN maps, construct SES descriptors, then dispatch to the role-specific configuration. On success encode the descriptors in the caller record. Flush the dynamic table after the last successful node.

**Programming example**

```c
int32_t example_FRER_Init(S_DP_TSN_FrerStreamData *result)
{
    /* Give each successful result to FRER_Remove, including after a partial failure. */
    S_DP_TSN_FrerConfig config = {
        .m_uiNodeType = DP_TSN_FRER_NODE_TALKER, .m_uiStreamIdType = 2,
        .m_usVlan = 100, .m_arrucSourceMac = {2, 0, 0, 0, 0, 11},
        .m_uiEgressPortMap = 3, .m_ucIngressSplitPort = 5, .m_uiTagged = 1
    };
    int32_t status = DP_TSN_FRER_Init(&config, 1, result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Each successful node has a hardware generation or recovery index and an opaque removal record.

**Restrictions and limitations**

A failed later node or final flush does not invalidate earlier records. VLAN and topology side effects are not rolled back.

**Related APIs**

[DP_TSN_FRER_Remove](#DP_TSN_FRER_Remove), [DP_TSN_FRER_Status](#DP_TSN_FRER_Status), [DP_TSN_FRER_UnicastMulticast](#DP_TSN_FRER_UnicastMulticast)

**Source reference**

`DP_TSN_lib.h:785` and `DP_TSN_lib.c:1328`.

## 7.28 DP_TSN_FRER_Remove {#DP_TSN_FRER_Remove}

**Purpose**

Remove a previously configured FRER node.

**Function prototype**

```c
int32_t DP_TSN_FRER_Remove(S_DP_TSN_FrerStreamData *in_out_pstStream);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-52"></span>

**Table 7-52. Parameters for DP_TSN_FRER_Remove.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_out_pstStream` | `S_DP_TSN_FrerStreamData *` | IN/OUT | One writable live removal record. | Non-NULL, valid role marker and nonnegative index | — |

**Return values**

<span id="table-7-53"></span>

**Table 7-53. Results for DP_TSN_FRER_Remove.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Pass the original successful result for the current switch session.

**Postconditions**

The node's record can be reused after successful removal.

**Detailed operation**

Validate the opaque role marker and nonnegative index. Copy stored descriptors to stack and invoke SES role-specific removal. On success zero the opaque data and set index to -1.

**Programming example**

```c
int32_t example_FRER_Remove(S_DP_TSN_FrerStreamData *stream)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_FRER_Remove(stream);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The node's record can be reused after successful removal.

**Restrictions and limitations**

On failure the record remains available for retry. Do not reuse stale records after reset, detach or firmware reload.

**Related APIs**

[DP_TSN_FRER_Init](#DP_TSN_FRER_Init), [DP_TSN_FRER_Status](#DP_TSN_FRER_Status), [DP_TSN_FRER_UnicastMulticast](#DP_TSN_FRER_UnicastMulticast)

**Source reference**

`DP_TSN_lib.h:791` and `DP_TSN_lib.c:1374`.

## 7.29 DP_TSN_FRER_Status {#DP_TSN_FRER_Status}

**Purpose**

Read listener or relay sequence-recovery counters.

**Function prototype**

```c
int32_t DP_TSN_FRER_Status(const uint32_t in_kuiListenerFrerTableIndex, S_DP_TSN_FRER_Status *out_pDpStruct);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-54"></span>

**Table 7-54. Parameters for DP_TSN_FRER_Status.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_kuiListenerFrerTableIndex` | `const uint32_t` | IN | Sequence recovery table index. | 0–255 accepted by DP, actual index must be allocated | — |
| `out_pDpStruct` | `S_DP_TSN_FRER_Status *` | OUT | Writable report. | One non-NULL object | — |

**Return values**

<span id="table-7-55"></span>

**Table 7-55. Results for DP_TSN_FRER_Status.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a live recovery index from a listener or relay. A talker generation index is a different resource.

**Postconditions**

Successful rows contain 64-bit recovery counters. A partial report can remain useful on error.

**Detailed operation**

Zero the report, validate index width, and query short statistics for six ports. Query full statistics for each port only after its short read succeeds. Store status independently and return the first failure encountered.

**Programming example**

```c
int32_t example_FRER_Status(uint32_t recovery)
{
    S_DP_TSN_FRER_Status result = {0};
    int32_t status = DP_TSN_FRER_Status(recovery, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Successful rows contain 64-bit recovery counters. A partial report can remain useful on error.

**Restrictions and limitations**

The DP field uiStreams stores the requested table index. Six rows do not imply six working ports.

**Related APIs**

[DP_TSN_FRER_Init](#DP_TSN_FRER_Init), [DP_TSN_FRER_Remove](#DP_TSN_FRER_Remove), [DP_TSN_FRER_UnicastMulticast](#DP_TSN_FRER_UnicastMulticast)

**Source reference**

`DP_TSN_lib.h:793` and `DP_TSN_lib.c:1437`.

## 7.30 DP_TSN_FRER_UnicastMulticast {#DP_TSN_FRER_UnicastMulticast}

**Purpose**

Mask selected egress ports out of default unicast and multicast miss forwarding.

**Function prototype**

```c
int32_t DP_TSN_FRER_UnicastMulticast(const S_DP_TSN_FRER_UnicastMulticast_Rule *in_pkRules, const uint8_t in_kucRuleCount);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-56"></span>

**Table 7-56. Parameters for DP_TSN_FRER_UnicastMulticast.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_pkRules` | `const S_DP_TSN_FRER_UnicastMulticast_Rule *` | IN | Array of source port and blocked-mask pairs. | Non-NULL, count entries | — |
| `in_kucRuleCount` | `const uint8_t` | IN | Rule count. | 1–255 at DP boundary | rules |

**Return values**

<span id="table-7-57"></span>

**Table 7-57. Results for DP_TSN_FRER_UnicastMulticast.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a reviewed isolated topology. Save the original miss configuration through SDK tooling if restoration is needed.

**Postconditions**

The specified miss paths are blocked.

**Detailed operation**

Validate the whole rule array. For each rule, read the miss configuration, clear the requested bits, and rewrite it for unicast and multicast while retaining other fields. Stop at the first SDK failure.

**Programming example**

```c
int32_t example_FRER_UnicastMulticast(void)
{
    S_DP_TSN_FRER_UnicastMulticast_Rule rule = {0, 0x02};
    int32_t status = DP_TSN_FRER_UnicastMulticast(&rule, 1);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The specified miss paths are blocked.

**Restrictions and limitations**

Source values 0–5 are zero-based. Value 6 also resolves to physical port 5. Updates are sequential and previous writes are not rolled back.

**Related APIs**

[DP_TSN_FRER_Init](#DP_TSN_FRER_Init), [DP_TSN_FRER_Remove](#DP_TSN_FRER_Remove), [DP_TSN_FRER_Status](#DP_TSN_FRER_Status)

**Source reference**

`DP_TSN_lib.h:794` and `DP_TSN_lib.c:1521`.

## 7.31 DP_TSN_Set_Preemption {#DP_TSN_Set_Preemption}

**Purpose**

Stage and apply a six-entry preemption configuration.

**Function prototype**

```c
int32_t DP_TSN_Set_Preemption(S_DP_TSN_PreemptionConfig_t *in_psPreemptionConfig);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-58"></span>

**Table 7-58. Parameters for DP_TSN_Set_Preemption.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_psPreemptionConfig` | `S_DP_TSN_PreemptionConfig_t *` | IN | Six port settings. All entries must pass validation, even disabled ones. | Non-NULL, six entries. Fragment 0–3 and verify period 1–128 ms | — |

**Return values**

<span id="table-7-59"></span>

**Table 7-59. Results for DP_TSN_Set_Preemption.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Populate all six entries. Use compatible peers for verification.

**Postconditions**

The SDK accepts and applies staged settings. Verify operation separately.

**Detailed operation**

Validate the full array first. For each entry stage support, ignore-peer, minimum fragment setting, verification period/disable, and express mask, then call SES_PREEMPT_ProcessSettings once. An earlier stage error skips the apply call.

**Programming example**

```c
int32_t example_Set_Preemption(void)
{
    S_DP_TSN_PreemptionConfig_t config[DP_TSN_MAX_PORTS] = {0};
    for (int port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        config[port].m_iPortMac = DP_TSN_macPort0 + port;
        config[port].m_ucVerifyPeriod = 10;
        config[port].m_ucExpressQueueMask = 0xFF;
    }
    config[0].m_ucSupport = 1;
    config[0].m_ucExpressQueueMask = 0x08;
    int32_t status = DP_TSN_Set_Preemption(config);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK accepts and applies staged settings. Verify operation separately.

**Restrictions and limitations**

The public pointer is mutable in the signature, but DP only reads it. Uniqueness of port IDs is not checked. Failed staging can leave staged values.

**Related APIs**

[DP_TSN_Disable_Preemption](#DP_TSN_Disable_Preemption), [DP_TSN_Get_PreemptionStatus](#DP_TSN_Get_PreemptionStatus)

**Source reference**

`DP_TSN_lib.h:797` and `DP_TSN_lib.c:1627`.

## 7.32 DP_TSN_Disable_Preemption {#DP_TSN_Disable_Preemption}

**Purpose**

Stage support off and apply settings.

**Function prototype**

```c
int32_t DP_TSN_Disable_Preemption(DP_TSN_mac_t in_iPort);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-60"></span>

**Table 7-60. Parameters for DP_TSN_Disable_Preemption.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_iPort` | `DP_TSN_mac_t` | IN | Physical MAC enum. | DP_TSN_macPort0–DP_TSN_macPort5 | — |

**Return values**

<span id="table-7-61"></span>

**Table 7-61. Results for DP_TSN_Disable_Preemption.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch, with configuration serialized against other preemption changes.

**Postconditions**

The selected port is configured with preemption support off.

**Detailed operation**

Validate the physical MAC, call SES_PREEMPT_SetSupport with false, then process settings if staging succeeded.

**Programming example**

```c
int32_t example_Disable_Preemption(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_Disable_Preemption(DP_TSN_macPort0);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The selected port is configured with preemption support off.

**Restrictions and limitations**

The final SDK apply uses the staged settings subsystem. DP does not first clear other staged changes.

**Related APIs**

[DP_TSN_Set_Preemption](#DP_TSN_Set_Preemption), [DP_TSN_Get_PreemptionStatus](#DP_TSN_Get_PreemptionStatus)

**Source reference**

`DP_TSN_lib.h:798` and `DP_TSN_lib.c:1672`.

## 7.33 DP_TSN_Get_PreemptionStatus {#DP_TSN_Get_PreemptionStatus}

**Purpose**

Read preemption state and counters.

**Function prototype**

```c
int32_t DP_TSN_Get_PreemptionStatus(DP_TSN_mac_t in_port, S_DP_TSN_PreemptionStatus_t *out_pPreemptionStatus);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-62"></span>

**Table 7-62. Parameters for DP_TSN_Get_PreemptionStatus.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_port` | `DP_TSN_mac_t` | IN | Physical MAC enum. | DP_TSN_macPort0–DP_TSN_macPort5 | — |
| `out_pPreemptionStatus` | `S_DP_TSN_PreemptionStatus_t *` | OUT | Writable preemption status. | One non-NULL object | — |

**Return values**

<span id="table-7-63"></span>

**Table 7-63. Results for DP_TSN_Get_PreemptionStatus.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and a physical MAC enum.

**Postconditions**

The output includes support, verification, transmission state and counters.

**Detailed operation**

Validate output, clear it, validate physical MAC, collect SDK statistics, and copy modeled fields on success.

**Programming example**

```c
int32_t example_Get_PreemptionStatus(void)
{
    S_DP_TSN_PreemptionStatus_t result = {0};
    int32_t status = DP_TSN_Get_PreemptionStatus(DP_TSN_macPort0, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output includes support, verification, transmission state and counters.

**Restrictions and limitations**

Verification and transmission activation depend on peer/link behavior.

**Related APIs**

[DP_TSN_Set_Preemption](#DP_TSN_Set_Preemption), [DP_TSN_Disable_Preemption](#DP_TSN_Disable_Preemption)

**Source reference**

`DP_TSN_lib.h:799` and `DP_TSN_lib.c:1700`.

## 7.34 DP_TSN_PSFP_AllocateStreamFilter {#DP_TSN_PSFP_AllocateStreamFilter}

**Purpose**

Obtain an available filter index for a port mask.

**Function prototype**

```c
int32_t DP_TSN_PSFP_AllocateStreamFilter(uint8_t in_ucPortMap, uint8_t *out_pucFilterIndex);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-64"></span>

**Table 7-64. Parameters for DP_TSN_PSFP_AllocateStreamFilter.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPortMap` | `uint8_t` | IN | Ingress port bitmask. | 1–0x3F, bit n corresponds to port n | bitmask |
| `out_pucFilterIndex` | `uint8_t *` | OUT | Selected index. | One non-NULL object, published index 0–31 | — |

**Return values**

<span id="table-7-65"></span>

**Table 7-65. Results for DP_TSN_PSFP_AllocateStreamFilter.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_UNEXPECTED_STATUS` | Unexpected or unrepresentable SDK result. | The result fails the check described under Detailed operation. | Read back the device state and check SDK/firmware compatibility. |
| `DP_TSN_ERROR` | Operation failed. | The SDK could not find or return an index. | Verify the target port mask and free filter entries. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use initialized ingress ports and serialize discovery and configuration.

**Postconditions**

The filter index is available to use in the subsequent configuration step.

**Detailed operation**

Reject a zero or out-of-range port mask and NULL result. Call SES_PSFP_GetStreamFilterIndex, propagate negative errors and reject any returned index of 32 or greater.

**Programming example**

```c
int32_t example_PSFP_AllocateStreamFilter(uint8_t *filter)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PSFP_AllocateStreamFilter(1U << 2, filter);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The filter index is available to use in the subsequent configuration step.

**Restrictions and limitations**

This call performs a free-slot search in the SDK. The SDK also documents a return-index operation. Allocation and release of a reserved slot are SDK-managed. DP exposes no corresponding return-index API, and its allocation-to-activation sequence supplies no concurrency guarantee.

**Related APIs**

[DP_TSN_PSFP_SetStreamFilter](#DP_TSN_PSFP_SetStreamFilter), [DP_TSN_PSFP_DisableStreamFilter](#DP_TSN_PSFP_DisableStreamFilter), [DP_TSN_PSFP_GetStreamFilterStatus](#DP_TSN_PSFP_GetStreamFilterStatus)

**Source reference**

`DP_TSN_lib.h:802` and `DP_TSN_lib.c:1749`.

## 7.35 DP_TSN_PSFP_SetStreamFilter {#DP_TSN_PSFP_SetStreamFilter}

**Purpose**

Write and activate an ingress stream filter.

**Function prototype**

```c
int32_t DP_TSN_PSFP_SetStreamFilter(const S_DP_TSN_PSFP_StreamFilterConfig_t *in_psConfig);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-66"></span>

**Table 7-66. Parameters for DP_TSN_PSFP_SetStreamFilter.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_psConfig` | `const S_DP_TSN_PSFP_StreamFilterConfig_t *` | IN | Filter fields including ingress port and index. | Non-NULL, port 0–5, index 0–31, PCP 0–7, nonzero SDU | — |

**Return values**

<span id="table-7-67"></span>

**Table 7-67. Results for DP_TSN_PSFP_SetStreamFilter.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Obtain a free index for the target port. If using gate or meter references, they must already exist.

**Postconditions**

The selected filter entry becomes active.

**Detailed operation**

Validate pointer, port, index, priority and nonzero max SDU. Map the port and fields into an SES entry, normalize the oversize boolean, and call SES_PSFP_SetStreamFilterActive.

**Programming example**

```c
int32_t example_PSFP_SetStreamFilter(uint8_t filter)
{
    S_DP_TSN_PSFP_StreamFilterConfig_t config = {
        .m_ucPort = 2, .m_ucStreamFilterIndex = filter,
        .m_uiPriority = 4, .m_uiMaxSduSize = 850,
        .m_ucStreamGateRef = UINT8_MAX, .m_ucFlowMeterRef = UINT8_MAX
    };
    int32_t status = DP_TSN_PSFP_SetStreamFilter(&config);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The selected filter entry becomes active.

**Restrictions and limitations**

DP passes gate and meter references through. It does not create or validate the referenced resources.

**Related APIs**

[DP_TSN_PSFP_AllocateStreamFilter](#DP_TSN_PSFP_AllocateStreamFilter), [DP_TSN_PSFP_DisableStreamFilter](#DP_TSN_PSFP_DisableStreamFilter), [DP_TSN_PSFP_GetStreamFilterStatus](#DP_TSN_PSFP_GetStreamFilterStatus)

**Source reference**

`DP_TSN_lib.h:803` and `DP_TSN_lib.c:1786`.

## 7.36 DP_TSN_PSFP_DisableStreamFilter {#DP_TSN_PSFP_DisableStreamFilter}

**Purpose**

Remove a filter entry from one ingress port.

**Function prototype**

```c
int32_t DP_TSN_PSFP_DisableStreamFilter(uint8_t in_ucPort, uint8_t in_ucFilterIndex);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-68"></span>

**Table 7-68. Parameters for DP_TSN_PSFP_DisableStreamFilter.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Physical ingress port. | 0–5 | — |
| `in_ucFilterIndex` | `uint8_t` | IN | Filter index. | 0–31 | — |

**Return values**

<span id="table-7-69"></span>

**Table 7-69. Results for DP_TSN_PSFP_DisableStreamFilter.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Stop traffic or detach the lookup reference with supported device tooling before removing a filter in an active topology.

**Postconditions**

The filter entry is removed for that port.

**Detailed operation**

Validate port and filter index, map the port to a MAC index and call SES_PSFP_RemoveStreamFilter.

**Programming example**

```c
int32_t example_PSFP_DisableStreamFilter(uint8_t filter)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_PSFP_DisableStreamFilter(2, filter);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The filter entry is removed for that port.

**Restrictions and limitations**

This call does not remove the stream lookup entry.

**Related APIs**

[DP_TSN_PSFP_AllocateStreamFilter](#DP_TSN_PSFP_AllocateStreamFilter), [DP_TSN_PSFP_SetStreamFilter](#DP_TSN_PSFP_SetStreamFilter), [DP_TSN_PSFP_GetStreamFilterStatus](#DP_TSN_PSFP_GetStreamFilterStatus)

**Source reference**

`DP_TSN_lib.h:805` and `DP_TSN_lib.c:1828`.

## 7.37 DP_TSN_PSFP_GetStreamFilterStatus {#DP_TSN_PSFP_GetStreamFilterStatus}

**Purpose**

Read filter settings and validity/blocked flags.

**Function prototype**

```c
int32_t DP_TSN_PSFP_GetStreamFilterStatus(uint8_t in_ucPort, uint8_t in_ucFilterIndex, S_DP_TSN_PSFP_StreamFilterStatus_t *out_psStatus);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-70"></span>

**Table 7-70. Parameters for DP_TSN_PSFP_GetStreamFilterStatus.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Physical ingress port. | 0–5 | — |
| `in_ucFilterIndex` | `uint8_t` | IN | Filter index. | 0–31 | — |
| `out_psStatus` | `S_DP_TSN_PSFP_StreamFilterStatus_t *` | OUT | Writable filter status. | One non-NULL object | — |

**Return values**

<span id="table-7-71"></span>

**Table 7-71. Results for DP_TSN_PSFP_GetStreamFilterStatus.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and the target port/index.

**Postconditions**

The output reports the filter configuration and oversize status.

**Detailed operation**

Validate input, zero the output and call the SDK with the given port and index. Copy settings and flags after success.

**Programming example**

```c
int32_t example_PSFP_GetStreamFilterStatus(uint8_t filter)
{
    S_DP_TSN_PSFP_StreamFilterStatus_t result = {0};
    int32_t status = DP_TSN_PSFP_GetStreamFilterStatus(2, filter, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output reports the filter configuration and oversize status.

**Restrictions and limitations**

The public report exposes flags and configuration, with no per-stream packet counters here.

**Related APIs**

[DP_TSN_PSFP_AllocateStreamFilter](#DP_TSN_PSFP_AllocateStreamFilter), [DP_TSN_PSFP_SetStreamFilter](#DP_TSN_PSFP_SetStreamFilter), [DP_TSN_PSFP_DisableStreamFilter](#DP_TSN_PSFP_DisableStreamFilter)

**Source reference**

`DP_TSN_lib.h:806` and `DP_TSN_lib.c:1852`.

## 7.38 DP_TSN_AddStream {#DP_TSN_AddStream}

**Purpose**

Add a MAC/VID stream lookup entry.

**Function prototype**

```c
int32_t DP_TSN_AddStream(const S_DP_TSN_StreamConfig_t *in_psConfig, uint16_t *out_pusStreamLookupIndex);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-72"></span>

**Table 7-72. Parameters for DP_TSN_AddStream.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_psConfig` | `const S_DP_TSN_StreamConfig_t *` | IN | MAC+VID match, ingress lookup source selection, egress and optional receive filter. | Non-NULL. VID 0–4094, mask 1–0x3F, filter −1 or 0–31 | — |
| `out_pusStreamLookupIndex` | `uint16_t *` | OUT | Writable SDK lookup-table index. | One non-NULL object | — |

**Return values**

<span id="table-7-73"></span>

**Table 7-73. Results for DP_TSN_AddStream.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Configure a receive filter first when one is referenced and verify VLAN and egress membership.

**Postconditions**

The SDK publishes the stream lookup index on success.

**Detailed operation**

Validate config and result, VID, egress mask and optional filter index. Copy MAC/VID and source selection. Set unused sequence/transform fields to SES_IGNORE_FIELD. Request no sequence operation and return the SDK result unchanged.

**Programming example**

```c
int32_t example_AddStream(uint16_t *lookup)
{
    S_DP_TSN_StreamConfig_t config = {
        .m_arrucMacAddress = {2, 0, 0, 0, 0x22, 0x22}, .m_usVlanId = 100,
        .m_ucEgressPortMap = 1U << 3,
        .m_iReceiveFilterIndex = DP_TSN_STREAM_FILTER_UNUSED
    };
    int32_t status = DP_TSN_AddStream(&config, lookup);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The SDK publishes the stream lookup index on success.

**Restrictions and limitations**

The public API covers static lookup configuration and no stream deletion, SRP, centralized orchestration or FRER sequencing within this entry point.

**Related APIs**

[DP_TSN_GetStreamStatus](#DP_TSN_GetStreamStatus)

**Source reference**

`DP_TSN_lib.h:807` and `DP_TSN_lib.c:1906`.

## 7.39 DP_TSN_GetStreamStatus {#DP_TSN_GetStreamStatus}

**Purpose**

Read selected fields of a stream lookup entry.

**Function prototype**

```c
int32_t DP_TSN_GetStreamStatus(uint16_t in_usStreamLookupIndex, S_DP_TSN_StreamStatus_t *out_psStatus);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-74"></span>

**Table 7-74. Parameters for DP_TSN_GetStreamStatus.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_usStreamLookupIndex` | `uint16_t` | IN | Hardware lookup index. | SDK-defined within uint16_t | — |
| `out_psStatus` | `S_DP_TSN_StreamStatus_t *` | OUT | Writable lookup status. | One non-NULL object | — |

**Return values**

<span id="table-7-75"></span>

**Table 7-75. Results for DP_TSN_GetStreamStatus.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_UNEXPECTED_STATUS` | Unexpected or unrepresentable SDK result. | The result fails the check described under Detailed operation. | Read back the device state and check SDK/firmware compatibility. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a lookup index from the current hardware table.

**Postconditions**

The output includes egress map, cut-through, and validity and index for both filters and sequence handling.

**Detailed operation**

Validate output, clear it, and call SES_ReadStreamSlt. Preserve the SDK error in m_iReadStatus. Check that returned indices fit int16_t before copying and normalize returned flags.

**Programming example**

```c
int32_t example_GetStreamStatus(uint16_t lookup)
{
    S_DP_TSN_StreamStatus_t result = {0};
    int32_t status = DP_TSN_GetStreamStatus(lookup, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output includes egress map, cut-through, and validity and index for both filters and sequence handling.

**Restrictions and limitations**

DP stores no MAC or VID in the result. Validity flags qualify their corresponding indices.

**Related APIs**

[DP_TSN_AddStream](#DP_TSN_AddStream)

**Source reference**

`DP_TSN_lib.h:808` and `DP_TSN_lib.c:1954`.

## 7.40 DP_TSN_Set_ScheduledTrafficGateParams {#DP_TSN_Set_ScheduledTrafficGateParams}

**Purpose**

Write the TAS administrative gate schedule for one port.

**Function prototype**

```c
int32_t DP_TSN_Set_ScheduledTrafficGateParams(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Params_t *in_psGateParams);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-76"></span>

**Table 7-76. Parameters for DP_TSN_Set_ScheduledTrafficGateParams.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Zero-based physical port. | 0–5 | — |
| `in_psGateParams` | `const S_DP_TSN_Sched_Gate_Params_t *` | IN | Administrative settings and list. | Non-NULL. Length 0–32, enabled 1–32, base ns 0–999999999 | — |

**Return values**

<span id="table-7-77"></span>

**Table 7-77. Results for DP_TSN_Set_ScheduledTrafficGateParams.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_SCHEDULE_TOO_SHORT` | Schedule duration too short. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_SCHEDULE_TOO_LONG` | Schedule duration too long. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_CYCLE_EXTENSION_TOO_LONG` | Cycle extension too long. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_CYCLE_TIME_NOT_PRODUCIBLE` | Cycle time cannot be produced by the scheduler. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_GUARD_BAND_INSERTION_UNSUCCESSFUL` | Guard band insertion failed. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_INVALID_BASETIME` | Base time invalid. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_INVALID_CYCLETIME` | Cycle time invalid. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Read the target port clock, coordinate PTP as required by the deployment, and choose a valid cycle and future base time.

**Postconditions**

The administrative configuration is accepted. Activation is governed by config-change and device time.

**Detailed operation**

Validate port, configuration, list length and base nanoseconds. For enabled gates require a nonempty list and nonzero denominator. Translate operation enums, copy gate/time fields, set unused entries to a neutral set-gates operation and call SES_QbvSetGateParameters.

**Programming example**

```c
int32_t example_Set_ScheduledTrafficGateParams(uint64_t base_seconds, uint32_t base_nanoseconds)
{
    /* Choose the base time in the switch clock domain using GetGateTime. */
    S_DP_TSN_Sched_Gate_Params_t gates = {
        .m_ucPort = 0, .m_ucGateEnabled = 1, .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 0xFF, .m_ucControlListLength = 1,
        .m_arrControlList = {{DP_TSN_SCHED_SET_GATE_STATES, 500000, 0xFF}},
        .m_uiAdminCycleTimeNumerator = 1, .m_uiAdminCycleTimeDenominator = 2000,
        .m_ullAdminBaseTimeSeconds = base_seconds,
        .m_uiAdminBaseTimeNanoseconds = base_nanoseconds
    };
    int32_t status = DP_TSN_Set_ScheduledTrafficGateParams(0, &gates);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The administrative configuration is accepted. Activation is governed by config-change and device time.

**Restrictions and limitations**

The separate port argument wins. The struct m_ucPort is ignored. DP leaves schedule feasibility and granularity checks to SES.

**Related APIs**

[DP_TSN_Disable_ScheduledTraffic](#DP_TSN_Disable_ScheduledTraffic), [DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational), [DP_TSN_GetGateTime](#DP_TSN_GetGateTime), [DP_TSN_Get_ScheduledTrafficGateStats](#DP_TSN_Get_ScheduledTrafficGateStats)

**Source reference**

`DP_TSN_lib.h:810` and `DP_TSN_lib.c:2028`.

## 7.41 DP_TSN_Disable_ScheduledTraffic {#DP_TSN_Disable_ScheduledTraffic}

**Purpose**

Disable TAS and open all traffic-class gates on a port.

**Function prototype**

```c
int32_t DP_TSN_Disable_ScheduledTraffic(uint8_t in_ucPort);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-78"></span>

**Table 7-78. Parameters for DP_TSN_Disable_ScheduledTraffic.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Zero-based physical port. | 0–5 | — |

**Return values**

<span id="table-7-79"></span>

**Table 7-79. Results for DP_TSN_Disable_ScheduledTraffic.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_SCHEDULE_TOO_SHORT` | Schedule duration too short. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_SCHEDULE_TOO_LONG` | Schedule duration too long. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_CYCLE_EXTENSION_TOO_LONG` | Cycle extension too long. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_CYCLE_TIME_NOT_PRODUCIBLE` | Cycle time cannot be produced by the scheduler. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_GUARD_BAND_INSERTION_UNSUCCESSFUL` | Guard band insertion failed. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_INVALID_BASETIME` | Base time invalid. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| `DP_TSN_INVALID_CYCLETIME` | Cycle time invalid. | The SES/device scheduler rejected the configuration. | Check GCL timing, base time, link speed and hardware constraints. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and valid port.

**Postconditions**

Scheduled traffic is disabled and all eight gates are configured open.

**Detailed operation**

Read current administrative gate parameters. If successful, clear gate enable and config change, set admin states to 0xFF, and write back.

**Programming example**

```c
int32_t example_Disable_ScheduledTraffic(void)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_Disable_ScheduledTraffic(0);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Scheduled traffic is disabled and all eight gates are configured open.

**Restrictions and limitations**

Read-modify-write can fail at either SDK call. Serialize against other writers.

**Related APIs**

[DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams), [DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational), [DP_TSN_GetGateTime](#DP_TSN_GetGateTime), [DP_TSN_Get_ScheduledTrafficGateStats](#DP_TSN_Get_ScheduledTrafficGateStats)

**Source reference**

`DP_TSN_lib.h:812` and `DP_TSN_lib.c:2109`.

## 7.42 DP_TSN_Get_ScheduledTrafficGateOperational {#DP_TSN_Get_ScheduledTrafficGateOperational}

**Purpose**

Read operational gate parameters and current time.

**Function prototype**

```c
int32_t DP_TSN_Get_ScheduledTrafficGateOperational(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Operational_t *out_psOperational);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-80"></span>

**Table 7-80. Parameters for DP_TSN_Get_ScheduledTrafficGateOperational.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Zero-based physical port. | 0–5 | — |
| `out_psOperational` | `S_DP_TSN_Sched_Gate_Operational_t *` | OUT | Writable operational report. | One non-NULL object | — |

**Return values**

<span id="table-7-81"></span>

**Table 7-81. Results for DP_TSN_Get_ScheduledTrafficGateOperational.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and valid port.

**Postconditions**

The output exposes operational state, pending state and current time.

**Detailed operation**

Validate inputs and zero the public report, call SES_QbvGetGateOperational, then copy timing and all 32 operational entry slots.

**Programming example**

```c
int32_t example_Get_ScheduledTrafficGateOperational(void)
{
    S_DP_TSN_Sched_Gate_Operational_t result = {0};
    int32_t status = DP_TSN_Get_ScheduledTrafficGateOperational(0, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output exposes operational state, pending state and current time.

**Restrictions and limitations**

The report has no control-list length. Operation codes in its entries are raw SDK model values.

**Related APIs**

[DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams), [DP_TSN_Disable_ScheduledTraffic](#DP_TSN_Disable_ScheduledTraffic), [DP_TSN_GetGateTime](#DP_TSN_GetGateTime), [DP_TSN_Get_ScheduledTrafficGateStats](#DP_TSN_Get_ScheduledTrafficGateStats)

**Source reference**

`DP_TSN_lib.h:813` and `DP_TSN_lib.c:2141`.

## 7.43 DP_TSN_GetGateTime {#DP_TSN_GetGateTime}

**Purpose**

Read current Qbv port time.

**Function prototype**

```c
int32_t DP_TSN_GetGateTime(uint8_t in_ucPort, uint64_t *out_pullSeconds, uint32_t *out_puiNanoseconds);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-82"></span>

**Table 7-82. Parameters for DP_TSN_GetGateTime.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Zero-based physical port. | 0–5 | — |
| `out_pullSeconds` | `uint64_t *` | OUT | Whole seconds output. | One non-NULL object | s |
| `out_puiNanoseconds` | `uint32_t *` | OUT | Subsecond nanoseconds output. | One non-NULL object | ns |

**Return values**

<span id="table-7-83"></span>

**Table 7-83. Results for DP_TSN_GetGateTime.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and valid port.

**Postconditions**

Both outputs contain the same operational sample's current time.

**Detailed operation**

Validate both outputs and call DP_TSN_Get_ScheduledTrafficGateOperational. Copy seconds and nanoseconds only on success.

**Programming example**

```c
int32_t example_GetGateTime(void)
{
    uint64_t seconds = 0;
    uint32_t nanoseconds = 0;
    int32_t status = DP_TSN_GetGateTime(0, &seconds, &nanoseconds);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    else
        printf("%llu s + %lu ns\n", (unsigned long long)seconds,
               (unsigned long)nanoseconds);
    return status;
}
```

**Expected result**

Both outputs contain the same operational sample's current time.

**Restrictions and limitations**

This is a full operational read, including temporary storage for the gate list.

**Related APIs**

[DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams), [DP_TSN_Disable_ScheduledTraffic](#DP_TSN_Disable_ScheduledTraffic), [DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational), [DP_TSN_Get_ScheduledTrafficGateStats](#DP_TSN_Get_ScheduledTrafficGateStats)

**Source reference**

`DP_TSN_lib.h:815` and `DP_TSN_lib.c:2184`.

## 7.44 DP_TSN_Get_ScheduledTrafficGateStats {#DP_TSN_Get_ScheduledTrafficGateStats}

**Purpose**

Read gate configuration and transmission overrun counters.

**Function prototype**

```c
int32_t DP_TSN_Get_ScheduledTrafficGateStats(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Stats_t *out_psStats);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-84"></span>

**Table 7-84. Parameters for DP_TSN_Get_ScheduledTrafficGateStats.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_ucPort` | `uint8_t` | IN | Zero-based physical port. | 0–5 | — |
| `out_psStats` | `S_DP_TSN_Sched_Gate_Stats_t *` | OUT | Writable counter structure. | One non-NULL object | — |

**Return values**

<span id="table-7-85"></span>

**Table 7-85. Results for DP_TSN_Get_ScheduledTrafficGateStats.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an attached switch and valid port.

**Postconditions**

The output contains the change-error counter and eight overrun entries.

**Detailed operation**

Validate inputs, zero output and read SES_QbvGetStats. Copy the change-error and per-queue counters.

**Programming example**

```c
int32_t example_Get_ScheduledTrafficGateStats(void)
{
    S_DP_TSN_Sched_Gate_Stats_t result = {0};
    int32_t status = DP_TSN_Get_ScheduledTrafficGateStats(0, &result);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The output contains the change-error counter and eight overrun entries.

**Restrictions and limitations**

Counter sampling semantics across calls are Not specified in the current implementation.

**Related APIs**

[DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams), [DP_TSN_Disable_ScheduledTraffic](#DP_TSN_Disable_ScheduledTraffic), [DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational), [DP_TSN_GetGateTime](#DP_TSN_GetGateTime)

**Source reference**

`DP_TSN_lib.h:816` and `DP_TSN_lib.c:2214`.

## 7.45 DP_TSN_UploadFirmwareFromBin {#DP_TSN_UploadFirmwareFromBin}

**Purpose**

Load a firmware image from a seekable BIN file.

**Function prototype**

```c
int32_t DP_TSN_UploadFirmwareFromBin(int32_t in_iInterfaceId, const char *in_pBinFileName, DP_TSN_FirmwareStatusCallback_t statusCallback);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-86"></span>

**Table 7-86. Parameters for DP_TSN_UploadFirmwareFromBin.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `in_iInterfaceId` | `int32_t` | IN | Live hardware interface ID from DP_TSN_Init. | Nonnegative, exactly one attached device | — |
| `in_pBinFileName` | `const char *` | IN | NUL-terminated binary image path. The same seekable file is sized and read. | Case-insensitive .bin, 8193–524288 bytes | bytes |
| `statusCallback` | `DP_TSN_FirmwareStatusCallback_t` | IN | Optional progress and status callback. | NULL or DP_TSN_FirmwareStatusCallback_t | — |

**Return values**

<span id="table-7-87"></span>

**Table 7-87. Results for DP_TSN_UploadFirmwareFromBin.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_PARAM_ERROR` | Invalid parameter. | A pointer, count, enum, port, index, range or object field failed validation. | Apply the parameter constraints in this entry. |
| `DP_TSN_INVALID_FILE_TYPE` | Unsupported image extension. | Path does not end in .bin, case-insensitively. | Supply the correct binary image. |
| `DP_TSN_INVALID_INTERFACE` | Invalid or ambiguous host interface. | Interface is invalid or maps to several devices. | Use the initialized interface for exactly one switch. |
| `DP_TSN_DEVICE_NOT_INITIALIZED` | No device is attached on that interface. | Device lookup found no mapped switch. | Attach and validate the switch. |
| `DP_TSN_FILE_NOT_FOUND` | Firmware path not found. | fopen reports ENOENT or ENOTDIR on supported libc. | Correct the path on the target. |
| `DP_TSN_FILE_OPEN_ERROR` | Open failed. | fopen failed for another reason. | Check path type and runtime permissions. |
| `DP_TSN_FILE_READ_ERROR` | File I/O failed. | Scan, read, rewind or finish failed. | Check the file, storage and seekability. |
| `DP_TSN_INVALID_FIRMWARE_SIZE` | Image size outside range. | Image length failed the checks in this entry. | Use a compatible image of the required length. |
| `DP_TSN_UNEXPECTED_STATUS` | Unexpected or unrepresentable SDK result. | The result fails the check described under Detailed operation. | Read back the device state and check SDK/firmware compatibility. |
| `DP_TSN_ERROR` | Operation failed. | A sleep failure in firmware update, or a generic SDK failure where returned. | Check transport and the underlying SDK operation. |
| `DP_TSN_REQUEST_INVALID (249)` | Firmware request rejected. | The loader rejects its request parameters or device. | Verify the device and session. |
| `DP_TSN_FIRMWARE_UPDATE_FAILURE (-101)` | SES transfer failed. | Secure-header validation, image hash verification or an abort state failed the transfer. | Read callback details and use a compatible signed image. |
| `DP_TSN_TIMEOUT (-5)` | Communication timed out. | A device probe or SDK transport wait timed out. | Check the switch reboot and management connection. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use a maintenance window, an attached interface with a single device, and a compatible firmware image.

**Postconditions**

Success means transfer completion was reported and firmware information was read after the reboot wait.

**Detailed operation**

Validate path and extension, find the unique device on the specified interface, open in binary mode and pre-scan in blocks to validate size. Rewind the same stream and run the SDK loader using the built-in bootloader and file data. Validate transfer completion, probe firmware readiness and close the file. A close failure converts success to a file-read error.

**Programming example**

```c
int32_t example_UploadFirmwareFromBin(const S_DP_TSN_Init_t *setup, const char *image)
{
    /* Requires the initialized switch and resources described above. */
    int32_t status = DP_TSN_UploadFirmwareFromBin(setup->iInterfaceId, image, NULL);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

Success means transfer completion was reported and firmware information was read after the reboot wait.

**Restrictions and limitations**

One shared upload state. Do not overlap uploads, reenter through the callback, or use old feature handles after reload.

**Related APIs**

[DP_TSN_ImageLoaderSingleblock_Array](#DP_TSN_ImageLoaderSingleblock_Array)

**Source reference**

`DP_TSN_lib.h:820` and `DP_TSN_lib.c:2570`.

## 7.46 DP_TSN_ImageLoaderSingleblock_Array {#DP_TSN_ImageLoaderSingleblock_Array}

**Purpose**

Upload the firmware and bootloader arrays built into the SES library.

**Function prototype**

```c
int32_t DP_TSN_ImageLoaderSingleblock_Array(DP_TSN_FirmwareStatusCallback_t statusCallback);
```

**Header file**

`DP_TSN_lib.h`

**Parameters**

<span id="table-7-88"></span>

**Table 7-88. Parameters for DP_TSN_ImageLoaderSingleblock_Array.**

| Parameter | Data type | Direction | Description | Valid range | Units |
| --- | --- | --- | --- | --- | --- |
| `statusCallback` | `DP_TSN_FirmwareStatusCallback_t` | IN | Optional callback for progress and status. | NULL or DP_TSN_FirmwareStatusCallback_t | — |

**Return values**

<span id="table-7-89"></span>

**Table 7-89. Results for DP_TSN_ImageLoaderSingleblock_Array.**

| Return value | Meaning | Possible cause | Recovery action |
| --- | --- | --- | --- |
| `DP_TSN_OK (0)` | Operation succeeded. | All required steps completed. | Continue using the postconditions below. |
| `DP_TSN_INVALID_FIRMWARE_SIZE` | Image size outside range. | Image length failed the checks in this entry. | Use a compatible image of the required length. |
| `DP_TSN_UNEXPECTED_STATUS` | Unexpected or unrepresentable SDK result. | The result fails the check described under Detailed operation. | Read back the device state and check SDK/firmware compatibility. |
| `DP_TSN_ERROR` | Operation failed. | A sleep failure in firmware update, or a generic SDK failure where returned. | Check transport and the underlying SDK operation. |
| `DP_TSN_REQUEST_INVALID (249)` | Firmware request rejected. | The loader rejects its request parameters or device. | Verify the device and session. |
| `DP_TSN_FIRMWARE_UPDATE_FAILURE (-101)` | SES transfer failed. | Secure-header validation, image hash verification or an abort state failed the transfer. | Read callback details and use a compatible signed image. |
| `DP_TSN_TIMEOUT (-5)` | Communication timed out. | A device probe or SDK transport wait timed out. | Check the switch reboot and management connection. |
| Underlying SES status | Propagated SDK or device status. | A service, transport or firmware step failed. The exact firmware-specific set is unspecified. | Use the SDK status definitions and chapter 10. Verify state before retrying. |

**Preconditions**

Use an isolated maintenance setup attached as default device 0 and verify compatibility with the embedded image.

**Postconditions**

The default device has completed the transfer and responds to a firmware query.

**Detailed operation**

Check both embedded image lengths, optionally report an invalid-size callback, then call the shared firmware loader using the default SES device and memory data. The common path checks completion notification and verifies firmware readiness.

**Programming example**

```c
int32_t example_ImageLoaderSingleblock_Array(void)
{
    /* Run in an approved maintenance session for the attached default device. */
    int32_t status = DP_TSN_ImageLoaderSingleblock_Array(NULL);
    if (status != DP_TSN_OK)
        fprintf(stderr, "DP TSN status %ld\n", (long)status);
    return status;
}
```

**Expected result**

The default device has completed the transfer and responds to a firmware query.

**Restrictions and limitations**

No device argument or custom image selection. The name does not limit a transfer to one 512-byte read. Uploads share process-wide state.

**Related APIs**

[DP_TSN_UploadFirmwareFromBin](#DP_TSN_UploadFirmwareFromBin)

**Source reference**

`DP_TSN_lib.h:821` and `DP_TSN_lib.c:2636`.



# 8. Complete application programming examples {#chapter-8}

## 8.1 Build, run and adapt

Examples accept the actual host MAC and switch MAC as their first two arguments. The optional firmware utility also accepts an image path. They use the six-port RGMII/ADIN1300 profile from the repository's configuration. Edit the example board profile to match other hardware. Use a dedicated test switch because examples may reconfigure forwarding and board ports. Arguments below marked `HOST_MAC` and `SWITCH_MAC` are shell variables set to the deployed colon-formatted MAC addresses.

```bash
source /home/prahadees/Ti/linux-devkit/environment-setup-aarch64-oe-linux
mkdir -p docs/examples/bin
cp Library/bin/arm64/libtsn.so docs/examples/bin/
for source in docs/examples/example_*.c; do
    name=$(basename "${source%.c}")
    aarch64-oe-linux-gcc --sysroot="$SDKTARGETSYSROOT" -std=gnu11 \
        -Wall -Wextra -pedantic -pthread -mbranch-protection=standard \
        -ILibrary/DP_TSN_inc "$source" -Ldocs/examples/bin \
        -ltsn -lpcap -lgpiod -lm -Wl,-rpath,'$ORIGIN' \
        -o "docs/examples/bin/$name"
done
docs/examples/bin/example_initialization "$HOST_MAC" "$SWITCH_MAC"
```

Run the compiled executables on the ARM64 target with the matching library and dependencies. Start a new process per example. Output shapes below describe what the programs print; they contain no hardware measurements. The first program below is also the quickest way to check that a matching target image is reachable.

## 8.2 Shared board fixture {#example-board}

**Listing 8.2.** [example_board.h](examples/example_board.h).

```c
#ifndef DP_TSN_EXAMPLE_BOARD_H
#define DP_TSN_EXAMPLE_BOARD_H

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DP_TSN_lib.h"

/* Example fixture from the repository config. Adapt the port profile to the board. */
static inline int32_t example_attach(int argc, char **argv, S_DP_TSN_Init_t *setup)
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s HOST_MAC SWITCH_MAC [feature arguments]\n", argv[0]);
        return DP_TSN_PARAM_ERROR;
    }

    *setup = (S_DP_TSN_Init_t){
        .iInterfaceId = DP_TSN_UNASSIGNED_ID,
        .iDeviceId = DP_TSN_UNASSIGNED_ID,
        .ucPortCount = DP_TSN_MAX_PORTS,
        .ucInterfaceFlag = DP_TSN_INTF_ETH
    };
    if (strlen(argv[1]) != 17 || strlen(argv[2]) != 17 ||
        strspn(argv[2], "0123456789abcdefABCDEF:") != 17)
        return DP_TSN_PARAM_ERROR;

    unsigned mac[DP_TSN_MAC_LEN];
    int consumed = 0;
    if (sscanf(argv[2], "%2x:%2x:%2x:%2x:%2x:%2x%n",
               &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5],
               &consumed) != DP_TSN_MAC_LEN || consumed != 17)
        return DP_TSN_PARAM_ERROR;

    memcpy(setup->stEthInitParams.szHostMac, argv[1], 18);
    for (size_t octet = 0; octet < DP_TSN_MAC_LEN; ++octet)
        setup->arrUcPrimaryMac[octet] = (uint8_t)mac[octet];

    static const uint16_t phyAddress[DP_TSN_MAX_PORTS] = {0, 1, 2, 4, 8, 9};
    for (size_t port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        setup->arrStInitializePorts[port] = (DP_TSN_PortInit_t){
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .stMiiClkDelays = {.ucEnableTxDelay = port >= 1 && port <= 3},
            .ucLinkStatusPolarity = port == 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .usPhyAddr = phyAddress[port],
                .eSpeed = port == 1 ? DP_TSN_PHY_SPEED_100 : DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI
            }
        };
    }
    return DP_TSN_Init(setup);
}

static inline int example_finish(S_DP_TSN_Init_t *setup, int32_t status)
{
    int32_t detach = DP_TSN_DeInit(setup);
    if (status != DP_TSN_OK)
        fprintf(stderr, "Operation failed (%" PRId32 ")\n", status);
    if (detach != DP_TSN_OK)
        fprintf(stderr, "Detach failed (%" PRId32 ")\n", detach);
    return status == DP_TSN_OK && detach == DP_TSN_OK ? EXIT_SUCCESS : EXIT_FAILURE;
}
#endif
```



## 8.3 Basic initialization and detach {#example-initialization}

**Objective**

Basic initialization and detach.

**Hardware and network topology**

ARM64 host and matching lab board, one management connection.

**Feature APIs**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_DeInit](#DP_TSN_DeInit). All examples use the board attachment and detach helper.

**Configuration**

Host and switch MAC; port profile in listing 8.2.

**Build and execute**

Build `example_initialization.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_initialization "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Interface <id>, device <id>`

**Verification**

Check both IDs are valid for the session and inspect attachment logs.

**Cleanup**

Detach device and interface using the same object.

**Listing 8.3.** [example_initialization.c](examples/example_initialization.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    printf("Interface %" PRId32 ", device %" PRId32 "\n",
           setup.iInterfaceId, setup.iDeviceId);
    return example_finish(&setup, status);
}
```

## 8.4 Ethernet port configuration and link read {#example-ports}

**Objective**

Ethernet port configuration and link read.

**Hardware and network topology**

Management connection and an active endpoint on physical port 0.

**Feature APIs**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_GetFirmwareVersion](#DP_TSN_GetFirmwareVersion), [DP_TSN_GetLinkState](#DP_TSN_GetLinkState), [DP_TSN_DeInit](#DP_TSN_DeInit). All examples use the board attachment and detach helper.

**Configuration**

Board RGMII, PHY addresses, port speeds and delays.

**Build and execute**

Build `example_ports.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_ports "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Switch <name>, firmware <version>; Port 0 link <state>`

**Verification**

Compare reported link with the physical fixture and the firmware identity with the target build.

**Cleanup**

Detach. Restore different original hardware port settings using the board procedure if required.

**Listing 8.4.** [example_ports.c](examples/example_ports.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Init uses the board-specific RGMII/PHY profile in example_board.h. */
    S_DP_TSN_AppInfo_t firmware = {0};
    status = DP_TSN_GetFirmwareVersion(&firmware);
    if (status == DP_TSN_OK) {
        printf("Switch %.*s, firmware %.*s\n", (int)sizeof(firmware.szName),
               firmware.szName, (int)sizeof(firmware.szVersion), firmware.szVersion);
        int32_t link = DP_TSN_GetLinkState(0);
        if (link < 0)
            status = link;
        else
            printf("Port 0 link %s\n", link == DP_TSN_LINK_UP ? "up" : "down");
    }
    return example_finish(&setup, status);
}
```

## 8.5 VLAN and PCP configuration {#example-vlan}

**Objective**

VLAN and PCP configuration.

**Hardware and network topology**

An untagged endpoint on port 0 and a VLAN-aware endpoint on port 1.

**Feature APIs**

[DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus), [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort). All examples use the board attachment and detach helper.

**Configuration**

VID 100; PCP 3; global learn/forward mode.

**Build and execute**

Build `example_vlan.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_vlan "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`VLAN 100 mode <mode>, port type <type>`

**Verification**

Capture test traffic on the trunk and verify VID, direction and PCP on frames relevant to board policy.

**Cleanup**

Reset both VLAN ports in the lab, detach, and restore any pre-existing VLAN map externally if needed.

**Listing 8.5.** [example_vlan.c](examples/example_vlan.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Use a lab VID. The global map 0x0FFF enables learning/forwarding on six ports. */
    const uint16_t vid = 100;
    S_DP_TSN_Vlan_Status_t report = {0};
    status = DP_TSN_SetVlanMode(vid, 0x0FFF);
    bool accessChanged = false;
    bool trunkChanged = false;
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureAccessPort(DP_TSN_macPort0, vid, 3);
        accessChanged = status == DP_TSN_OK;
    }
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureTrunkPort(DP_TSN_macPort1, vid, vid, 3);
        trunkChanged = status == DP_TSN_OK;
    }
    if (status == DP_TSN_OK)
        status = DP_TSN_GetVlanStatus(DP_TSN_macPort1, vid, &report);
    if (status == DP_TSN_OK)
        printf("VLAN %u mode %" PRId32 ", port type %" PRId32 "\n",
               (unsigned)vid, report.mode, report.type);

    /* Lab teardown clears the affected ports' VLAN configuration. */
    int32_t access = accessChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort0) : DP_TSN_OK;
    int32_t trunk = trunkChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort1) : DP_TSN_OK;
    if (status == DP_TSN_OK)
        status = access != DP_TSN_OK ? access : trunk;
    return example_finish(&setup, status);
}
```

## 8.6 Ethernet PTP relay and clock read {#example-gptp}

**Objective**

Ethernet PTP relay and clock read.

**Hardware and network topology**

Compatible peer on the ports selected by 1-based link numbers 2 and 6, plus the management link.

**Feature APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status), [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime), [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit). All examples use the board attachment and detach helper.

**Configuration**

Domain 0; relay 4; P2P 2; priorities 200/200. Ensure any required SDK profile prerequisites exist.

**Build and execute**

Build `example_gptp.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_gptp "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Instance <index>, <count> ports, time <seconds>.<fraction>`

**Verification**

Observe peer/port states and offset after convergence using status in a longer-running session.

**Cleanup**

Delete the returned instance index and detach.

**Listing 8.6.** [example_gptp.c](examples/example_gptp.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* SES model values 4 = PTP relay and 2 = instance-specific P2P. */
    S_DP_TSN_PtpConfig config = {
        .m_ucDomainNumber = 0, .m_ucPriority1 = 200, .m_ucPriority2 = 200,
        .m_usNumberPtpPorts = 2, .m_arrusLinkPortNumber = {2, 6},
        .m_iInstanceType = 4, .m_iDelayMechanism = 2
    };
    memcpy(config.m_arrucSwitchMac, setup.arrUcPrimaryMac, DP_TSN_MAC_LEN);
    uint32_t instance = 0;
    status = DP_TSN_PTP_Init(&config, &instance);
    if (status == DP_TSN_OK) {
        S_DP_TSN_PtpStatusReport report = {0};
        S_DP_TSN_SwitchTime_t time = {0};
        status = DP_TSN_PTP_Status(instance, &report);
        if (status == DP_TSN_OK)
            status = DP_TSN_PTP_GetSwitchTime(instance, &time);
        if (status == DP_TSN_OK)
            printf("Instance %" PRIu32 ", %d ports, time %" PRIu64 ".%09" PRIu32 "\n",
                   instance, report.m_iNumPorts, time.m_ullSeconds, time.m_uiNanoseconds);
        int32_t deleted = DP_TSN_PTP_DeInit(instance);
        if (status == DP_TSN_OK)
            status = deleted;
    }
    return example_finish(&setup, status);
}
```

## 8.7 PPS input and timestamp retrieval {#example-pps}

**Objective**

PPS input and timestamp retrieval.

**Hardware and network topology**

One compatible pulse source wired to free switch GPIO 7 and common signal ground.

**Feature APIs**

[DP_TSN_PPS_InputCapture_Init](#DP_TSN_PPS_InputCapture_Init), [DP_TSN_PPS_Timer_Event_Register](#DP_TSN_PPS_Timer_Event_Register). All examples use the board attachment and detach helper.

**Configuration**

Rising-edge capture; callback reports syntonized timer 0 in ns.

**Build and execute**

Build `example_pps.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_pps "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Device <id> event <id>, timer 0 <timestamp> ns`

**Verification**

Supply pulses and compare successive timestamps with source cadence.

**Cleanup**

Stop external pulses before detaching. Restore GPIO configuration through board tooling if needed.

**Listing 8.7.** [example_pps.c](examples/example_pps.c).

```c
#include "example_board.h"

static int32_t capture(int8_t device, int32_t event, void *param)
{
    DP_TSN_PPS_inputCaptureEventParam_t data = {0};
    if (param == NULL)
        return DP_TSN_PARAM_ERROR;
    memcpy(&data, param, sizeof(data));
    printf("Device %d event %" PRId32 ", timer 0 %" PRIu64 " ns\n",
           (int)device, event, data.m_ullSynt0Timestamp);
    return DP_TSN_OK;
}

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    status = DP_TSN_PPS_InputCapture_Init(DP_gpio7);
    if (status == DP_TSN_OK) {
        int32_t handle = DP_TSN_PPS_Timer_Event_Register(capture);
        status = handle < 0 ? handle : DP_TSN_OK;
    }
    if (status == DP_TSN_OK) {
        puts("Drive GPIO 7 with a compatible PPS source. Press Enter to detach.");
        (void)getchar();
    }
    return example_finish(&setup, status);
}
```

## 8.8 Time-Aware Shaper {#example-tas}

**Objective**

Time-Aware Shaper.

**Hardware and network topology**

Traffic endpoint on egress port 0. Confirm queue mapping and a usable switch clock.

**Feature APIs**

[DP_TSN_GetGateTime](#DP_TSN_GetGateTime), [DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams), [DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational), [DP_TSN_Disable_ScheduledTraffic](#DP_TSN_Disable_ScheduledTraffic). All examples use the board attachment and detach helper.

**Configuration**

Two 250000 ns windows per 500000 ns cycle; future base time; masks 0x81 and 0x82.

**Build and execute**

Build `example_tas.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_tas "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Pending <flag>, operational gates <mask>`

**Verification**

Wait beyond base time, press Enter, then compare gate state and timestamped traffic.

**Cleanup**

Disable scheduling on the port, open gates and detach.

**Listing 8.8.** [example_tas.c](examples/example_tas.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    const uint8_t port = 0;
    uint64_t seconds = 0;
    uint32_t nanoseconds = 0;
    status = DP_TSN_GetGateTime(port, &seconds, &nanoseconds);
    if (status == DP_TSN_OK && seconds > UINT64_MAX - 2)
        status = DP_TSN_PARAM_ERROR;
    if (status == DP_TSN_OK) {
        S_DP_TSN_Sched_Gate_Params_t schedule = {
            .m_ucPort = port, .m_ucGateEnabled = 1, .m_ucConfigChange = 1,
            .m_ucAdminGateStates = 0xFF, .m_ucControlListLength = 2,
            .m_arrControlList = {
                {DP_TSN_SCHED_SET_GATE_STATES, 250000, 0x81},
                {DP_TSN_SCHED_SET_GATE_STATES, 250000, 0x82}
            },
            .m_uiAdminCycleTimeNumerator = 1, .m_uiAdminCycleTimeDenominator = 2000,
            .m_ullAdminBaseTimeSeconds = seconds + 2,
            .m_uiAdminBaseTimeNanoseconds = nanoseconds
        };
        status = DP_TSN_Set_ScheduledTrafficGateParams(port, &schedule);
        if (status == DP_TSN_OK) {
            puts("Schedule accepted. Wait past the base time, then press Enter.");
            (void)getchar();
            S_DP_TSN_Sched_Gate_Operational_t operational = {0};
            status = DP_TSN_Get_ScheduledTrafficGateOperational(port, &operational);
            if (status == DP_TSN_OK)
                printf("Pending %u, operational gates 0x%02X\n",
                       (unsigned)operational.m_ucConfigPending,
                       (unsigned)operational.m_ucOperGateStates);
            int32_t disabled = DP_TSN_Disable_ScheduledTraffic(port);
            if (status == DP_TSN_OK)
                status = disabled;
        }
    }
    return example_finish(&setup, status);
}
```

## 8.9 Frame preemption {#example-preemption}

**Objective**

Frame preemption.

**Hardware and network topology**

Compatible peer at physical port 0 and traffic mapped to express and preemptable queues.

**Feature APIs**

[DP_TSN_Set_Preemption](#DP_TSN_Set_Preemption), [DP_TSN_Get_PreemptionStatus](#DP_TSN_Get_PreemptionStatus), [DP_TSN_Disable_Preemption](#DP_TSN_Disable_Preemption). All examples use the board attachment and detach helper.

**Configuration**

Six settings; port 0 enables support and selects express mask 0x08; verification period 10 ms.

**Build and execute**

Build `example_preemption.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_preemption "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Verify state <state>, Tx active <flag>`

**Verification**

Repeat read-back after negotiation and verify fragments with a suitable tester.

**Cleanup**

Disable preemption for the experimental port and detach.

**Listing 8.9.** [example_preemption.c](examples/example_preemption.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    S_DP_TSN_PreemptionConfig_t config[DP_TSN_MAX_PORTS] = {0};
    for (size_t port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        config[port].m_iPortMac = DP_TSN_macPort0 + (int)port;
        config[port].m_ucVerifyPeriod = 10;
        config[port].m_ucExpressQueueMask = 0xFF;
    }
    config[0].m_ucSupport = 1;
    config[0].m_ucExpressQueueMask = 0x08;
    status = DP_TSN_Set_Preemption(config);
    if (status == DP_TSN_OK) {
        S_DP_TSN_PreemptionStatus_t report = {0};
        status = DP_TSN_Get_PreemptionStatus(DP_TSN_macPort0, &report);
        if (status == DP_TSN_OK)
            printf("Verify state %" PRId32 ", Tx active %" PRIu32 "\n",
                   report.m_eVerifyStatus, report.m_uiStatusTx);
        int32_t disabled = DP_TSN_Disable_Preemption(DP_TSN_macPort0);
        if (status == DP_TSN_OK)
            status = disabled;
    }
    return example_finish(&setup, status);
}
```

## 8.10 PSFP ingress filter and local stream lookup {#example-psfp}

**Objective**

PSFP ingress filter and local stream lookup.

**Hardware and network topology**

Generator at ingress port 2 and analyzer at egress port 3 in a lab VLAN already prepared for VID 100.

**Feature APIs**

[DP_TSN_PSFP_AllocateStreamFilter](#DP_TSN_PSFP_AllocateStreamFilter), [DP_TSN_PSFP_SetStreamFilter](#DP_TSN_PSFP_SetStreamFilter), [DP_TSN_AddStream](#DP_TSN_AddStream), [DP_TSN_GetStreamStatus](#DP_TSN_GetStreamStatus), [DP_TSN_PSFP_GetStreamFilterStatus](#DP_TSN_PSFP_GetStreamFilterStatus), [DP_TSN_PSFP_DisableStreamFilter](#DP_TSN_PSFP_DisableStreamFilter). All examples use the board attachment and detach helper.

**Configuration**

Priority 4; max SDU 850 bytes; no gate/meter; destination 02:00:00:00:22:22 and VID 100.

**Build and execute**

Build `example_psfp.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_psfp "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Lookup <id>, receive filter <id>; Filter <id> valid <flag>`

**Verification**

Send matching traffic and exercise maximum-SDU handling. Stop traffic before continuing to cleanup.

**Cleanup**

For this isolated run remove the filter and detach. Restore or remove the residual lookup entry with board tooling before further tests.

**Listing 8.10.** [example_psfp.c](examples/example_psfp.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    const uint8_t ingress = 2;
    uint8_t index = 0;
    status = DP_TSN_PSFP_AllocateStreamFilter((uint8_t)(1U << ingress), &index);
    if (status == DP_TSN_OK) {
        S_DP_TSN_PSFP_StreamFilterConfig_t filter = {
            .m_ucPort = ingress, .m_ucStreamFilterIndex = index,
            .m_uiPriority = 4, .m_uiMaxSduSize = 850,
            .m_ucStreamGateRef = UINT8_MAX, .m_ucFlowMeterRef = UINT8_MAX
        };
        status = DP_TSN_PSFP_SetStreamFilter(&filter);
        if (status == DP_TSN_OK) {
            S_DP_TSN_StreamConfig_t stream = {
                .m_arrucMacAddress = {0x02, 0, 0, 0, 0x22, 0x22},
                .m_usVlanId = 100, .m_ucEgressPortMap = (1U << 3),
                .m_iReceiveFilterIndex = index
            };
            uint16_t lookup = 0;
            status = DP_TSN_AddStream(&stream, &lookup);
            if (status == DP_TSN_OK) {
                S_DP_TSN_StreamStatus_t entry = {0};
                status = DP_TSN_GetStreamStatus(lookup, &entry);
                if (status == DP_TSN_OK)
                    printf("Lookup %u, receive filter %d\n",
                           (unsigned)lookup, (int)entry.m_iReceiveFilterIndex);
            }
            S_DP_TSN_PSFP_StreamFilterStatus_t report = {0};
            if (status == DP_TSN_OK)
                status = DP_TSN_PSFP_GetStreamFilterStatus(ingress, index, &report);
            if (status == DP_TSN_OK) {
                printf("Filter %u valid %u. Press Enter to remove the filter.\n",
                       (unsigned)index, (unsigned)report.m_ucValid);
                (void)getchar();
            }
        }
        int32_t removed = DP_TSN_PSFP_DisableStreamFilter(ingress, index);
        if (status == DP_TSN_OK)
            status = removed;
        /* The lookup entry needs separate lab cleanup. DP exposes no delete API. */
    }
    return example_finish(&setup, status);
}
```

## 8.11 FRER talker, listener and cleanup {#example-frer}

**Objective**

FRER talker, listener and cleanup.

**Hardware and network topology**

Talker input on port 5, two redundant paths using ports 0 and 1, and matching listener traffic in reverse. Use loop-safe lab wiring or a test generator.

**Feature APIs**

[DP_TSN_FRER_Init](#DP_TSN_FRER_Init), [DP_TSN_FRER_Status](#DP_TSN_FRER_Status), [DP_TSN_FRER_Remove](#DP_TSN_FRER_Remove). All examples use the board attachment and detach helper.

**Configuration**

Two source-MAC/VLAN identities; VID 100; history 5; reset timeout 10000 as encoded by SES.

**Build and execute**

Build `example_frer.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_frer "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Generation <index>, recovery <index>; Port <id> passed <count>`

**Verification**

Send sequence-tagged test traffic on the redundant links. Compare port counters and confirm duplicates are eliminated.

**Cleanup**

Remove every successful result even after a partial failure. Restore FRER-created VLAN mode if necessary and detach.

**Listing 8.11.** [example_frer.c](examples/example_frer.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Two lab streams use source MAC + VID (SES stream identification type 2). */
    S_DP_TSN_FrerConfig config[] = {
        {.m_uiNodeType = DP_TSN_FRER_NODE_TALKER, .m_uiStreamIdType = 2,
         .m_arrucSourceMac = {0x02, 0, 0, 0, 0, 0x0B}, .m_usVlan = 100,
         .m_uiEgressPortMap = 0x03, .m_ucIngressSplitPort = 5, .m_uiTagged = 1},
        {.m_uiNodeType = DP_TSN_FRER_NODE_LISTENER, .m_uiStreamIdType = 2,
         .m_arrucSourceMac = {0x02, 0, 0, 0, 0, 0x0C}, .m_usVlan = 100,
         .m_uiEgressPortMap = 0x20, .m_usHistoryLength = 5,
         .m_uiResetTimeout = 10000, .m_uiTagged = 1}
    };
    S_DP_TSN_FrerStreamData stream[2] = {{.StreamIndex = -1}, {.StreamIndex = -1}};
    status = DP_TSN_FRER_Init(config, 2, stream);
    if (status == DP_TSN_OK) {
        printf("Generation %" PRId32 ", recovery %" PRId32 "\n",
               stream[0].StreamIndex, stream[1].StreamIndex);
        puts("Send test traffic and press Enter to read listener counters.");
        (void)getchar();
        S_DP_TSN_FRER_Status report = {0};
        status = DP_TSN_FRER_Status((uint32_t)stream[1].StreamIndex, &report);
        for (size_t port = 0; port < report.ucNumPortsPopulated; ++port) {
            const DP_TSN_FRER_Port_Stats_t *row = &report.arrPortStats[port];
            if (row->iReadStatus == DP_TSN_OK)
                printf("Port %u passed %" PRIu64 "\n", (unsigned)row->ucPort, row->ullPassedPkts);
            else
                fprintf(stderr, "Port %u status %" PRId32 "\n", (unsigned)row->ucPort, row->iReadStatus);
        }
    }
    /* Preserve and attempt cleanup for successful elements after partial setup. */
    for (size_t i = 2; i-- > 0;) {
        if (stream[i].StreamIndex < 0)
            continue;
        int32_t removed = DP_TSN_FRER_Remove(&stream[i]);
        if (removed != DP_TSN_OK)
            fprintf(stderr, "FRER removal failed (%" PRId32 ")\n", removed);
        if (status == DP_TSN_OK)
            status = removed;
    }
    return example_finish(&setup, status);
}
```

## 8.12 Combined VLAN and PTP setup {#example-combined}

**Objective**

Combined VLAN and PTP setup.

**Hardware and network topology**

One isolated switch with a trunk peer and PTP peers on the selected links. Use configurations compatible with both services.

**Feature APIs**

[DP_TSN_PTP_Init](#DP_TSN_PTP_Init), [DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode), [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort), [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort), [DP_TSN_PTP_Status](#DP_TSN_PTP_Status). All examples use the board attachment and detach helper.

**Configuration**

VID 100 with PCP 3, domain-0 relay and instance-specific P2P.

**Build and execute**

Build `example_combined.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_combined "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`VLAN 100 configured, PTP instance <index>, <count> ports`

**Verification**

Capture VLAN frames and compare PTP reported ports/roles. Run clock convergence checks separately.

**Cleanup**

Reset VLAN test ports, delete the instance and detach.

**Listing 8.12.** [example_combined.c](examples/example_combined.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    S_DP_TSN_PtpConfig ptp = {
        .m_ucPriority1 = 200, .m_ucPriority2 = 200, .m_usNumberPtpPorts = 2,
        .m_arrusLinkPortNumber = {2, 6}, .m_iInstanceType = 4, .m_iDelayMechanism = 2
    };
    memcpy(ptp.m_arrucSwitchMac, setup.arrUcPrimaryMac, DP_TSN_MAC_LEN);
    uint32_t instance = 0;
    status = DP_TSN_PTP_Init(&ptp, &instance);
    bool ptpActive = status == DP_TSN_OK;
    if (status == DP_TSN_OK)
        status = DP_TSN_SetVlanMode(100, 0x0FFF);
    bool accessChanged = false;
    bool trunkChanged = false;
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureAccessPort(DP_TSN_macPort0, 100, 3);
        accessChanged = status == DP_TSN_OK;
    }
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureTrunkPort(DP_TSN_macPort1, 100, 100, 3);
        trunkChanged = status == DP_TSN_OK;
    }

    S_DP_TSN_PtpStatusReport report = {0};
    if (status == DP_TSN_OK)
        status = DP_TSN_PTP_Status(instance, &report);
    if (status == DP_TSN_OK)
        printf("VLAN 100 configured, PTP instance %" PRIu32 ", %d ports\n",
               instance, report.m_iNumPorts);

    int32_t access = accessChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort0) : DP_TSN_OK;
    int32_t trunk = trunkChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort1) : DP_TSN_OK;
    if (status == DP_TSN_OK)
        status = access != DP_TSN_OK ? access : trunk;
    if (ptpActive) {
        int32_t deleted = DP_TSN_PTP_DeInit(instance);
        if (status == DP_TSN_OK)
            status = deleted;
    }
    return example_finish(&setup, status);
}
```

## 8.13 Statistics and diagnostic monitoring {#example-statistics}

**Objective**

Statistics and diagnostic monitoring.

**Hardware and network topology**

Known traffic on one or more switch ports.

**Feature APIs**

[DP_TSN_GetPortStatus](#DP_TSN_GetPortStatus), [DP_TSN_DeInit](#DP_TSN_DeInit). All examples use the board attachment and detach helper.

**Configuration**

Physical MAC enum starting from DP_TSN_macPort0.

**Build and execute**

Build `example_statistics.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_statistics "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Port <id> RX bytes <count>, TX bytes <count>`

**Verification**

Compare successive samples with traffic known to traverse that port.

**Cleanup**

Detach when the snapshot sequence completes.

**Listing 8.13.** [example_statistics.c](examples/example_statistics.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    for (unsigned port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        S_DP_TSN_PortStatistic_t counters = {0};
        DP_TSN_mac_t mac = (DP_TSN_mac_t)(DP_TSN_macPort0 + port);
        status = DP_TSN_GetPortStatus(mac, &counters);
        if (status != DP_TSN_OK)
            break;
        printf("Port %u RX bytes %" PRIu32 ", TX bytes %" PRIu32 "\n",
               port, counters.uiRxByte, counters.uiTxByte);
    }
    return example_finish(&setup, status);
}
```

## 8.14 Error handling and controlled retry {#example-recovery}

**Objective**

Error handling and controlled retry.

**Hardware and network topology**

A reachable switch with the normal lab attachment.

**Feature APIs**

[DP_TSN_GetLinkState](#DP_TSN_GetLinkState), [DP_TSN_DeInit](#DP_TSN_DeInit). All examples use the board attachment and detach helper.

**Configuration**

Deliberately invalid physical port number 6, followed by port 0.

**Build and execute**

Build `example_recovery.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_recovery "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Out-of-range port rejected. Retrying physical port 0.`

**Verification**

Confirm that the status is rejected before access and that the valid read executes.

**Cleanup**

Detach regardless of the status outcome after successful attachment.

**Listing 8.14.** [example_recovery.c](examples/example_recovery.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Deliberately exercise validation before issuing a valid status read. */
    status = DP_TSN_GetLinkState(DP_TSN_MAX_PORTS);
    if (status == DP_TSN_PARAM_ERROR) {
        puts("Out-of-range port rejected. Retrying physical port 0.");
        int32_t link = DP_TSN_GetLinkState(0);
        status = link < 0 ? link : DP_TSN_OK;
    } else {
        fprintf(stderr, "Unexpected validation result (%" PRId32 ")\n", status);
        status = DP_TSN_UNEXPECTED_STATUS;
    }
    return example_finish(&setup, status);
}
```

## 8.15 Interactive CLI-based API test {#example-cli}

**Objective**

Interactive CLI-based API test.

**Hardware and network topology**

Management connectivity and optional link partner on physical port 0.

**Feature APIs**

[DP_TSN_Init](#DP_TSN_Init), [DP_TSN_GetLinkState](#DP_TSN_GetLinkState), [DP_TSN_DeInit](#DP_TSN_DeInit). All examples use the board attachment and detach helper.

**Configuration**

Select menu 1 for a link read, or 0 for exit.

**Build and execute**

Build `example_cli.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_cli "$HOST_MAC" "$SWITCH_MAC"
```

**Expected console output shape**

`Port 0 link <state>`

**Verification**

Toggle the remote link and repeat option 1. The repository CLI from chapter 3 offers broader coverage.

**Cleanup**

Choose 0 or close stdin to detach.

**Listing 8.15.** [example_cli.c](examples/example_cli.c).

```c
#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    char input[32];
    for (;;) {
        printf("[1] Port 0 link   [0] Exit\nSelect: ");
        fflush(stdout);
        if (fgets(input, sizeof(input), stdin) == NULL || strcmp(input, "0\n") == 0)
            break;
        if (strcmp(input, "1\n") != 0) {
            puts("Enter 1 or 0.");
            continue;
        }
        int32_t link = DP_TSN_GetLinkState(0);
        if (link < 0)
            fprintf(stderr, "Link read failed (%" PRId32 ")\n", link);
        else
            printf("Port 0 link %s\n", link == DP_TSN_LINK_UP ? "up" : "down");
    }
    status = ferror(stdin) ? DP_TSN_ERROR : DP_TSN_OK;
    return example_finish(&setup, status);
}
```

## 8.16 Firmware update from a BIN image {#example-firmware}

**Objective**

Firmware update from a BIN image.

**Hardware and network topology**

Dedicated, recoverable test switch with known-compatible firmware image and exactly one device on its hardware interface.

**Feature APIs**

[DP_TSN_UploadFirmwareFromBin](#DP_TSN_UploadFirmwareFromBin), [DP_TSN_FirmwareStatusCallback_t](#DP_TSN_FirmwareStatusCallback_t). All examples use the board attachment and detach helper.

**Configuration**

Provide an explicit readable .bin argument. Ensure board/image/signature compatibility.

**Build and execute**

Build `example_firmware.c` using §8.1. Run on the configured ARM64 target.

```bash
docs/examples/bin/example_firmware "$HOST_MAC" "$SWITCH_MAC" "$FIRMWARE_BIN"
```

**Expected console output shape**

`Firmware status <value>; Firmware transfer completed and switch responded after reboot.`

**Verification**

Run a separate firmware identity check and verify the intended build before reapplying TSN settings.

**Cleanup**

Detach and reconstruct any needed feature configuration in a fresh process.

**Listing 8.16.** [example_firmware.c](examples/example_firmware.c).

```c
#include "example_board.h"

static void progress(uint8_t status)
{
    printf("Firmware status %u\n", (unsigned)status);
}

int main(int argc, char **argv)
{
    /* Require an explicit file argument before issuing an update. */
    if (argc != 4) {
        fprintf(stderr, "Usage: %s HOST_MAC SWITCH_MAC IMAGE.bin\n", argv[0]);
        return EXIT_FAILURE;
    }

    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    status = DP_TSN_UploadFirmwareFromBin(setup.iInterfaceId, argv[3], progress);
    if (status == DP_TSN_OK)
        puts("Firmware transfer completed and switch responded after reboot.");
    return example_finish(&setup, status);
}
```



# 9. TSN configuration and API dependencies {#chapter-9}

## 9.1 Packet classification and scheduling

![Figure 12. VLAN and PCP configuration boundaries.](diagrams/vlan_classification.svg){#fig-vlan_classification width=100%}


IEEE VLAN concepts distinguish the VID from PCP. The DP type setter takes a VID interval and PCP together. Its global VLAN setter takes a twelve-bit mode map with two bits per physical port. For port *n*, bits *2n* and *2n+1* encode the values defined by `DP_TSN_VlanMode_t`. The map is a forwarding-mode map and differs from an egress bitmap used by streams and FRER.

![Figure 13. Conceptual classification to transmission.](diagrams/egress_queues.svg){#fig-egress_queues width=43%}


The forwarding diagram is conceptual. The DP wrapper does not read or configure PCP-to-queue mapping. Confirm the actual mapping from the switch configuration. Gate-state bit *n* controls traffic class *n*. Express queue bit *n* designates queue *n* for frame preemption. These are separate controls. Preemption influences MAC transmission and interruption of preemptable traffic, while a TAS gate controls eligibility to transmit. The hold/release operations in a gate list map to SES operation enums.

## 9.2 Clock and gate times

![Figure 14. Example 500 microsecond TAS cycle.](diagrams/tas_schedule.svg){#fig-tas_schedule width=96%}


Cycle time is the ratio `numerator / denominator` in seconds. The example uses 1/2000 s and two 250,000 ns intervals. Base time uses the device time domain, and the fractional nanoseconds must be less than one second. Read current time with `DP_TSN_GetGateTime` before computing base time. Verify PTP lock and time properties separately for coordination across switches. The wrapper does not require an instance index to install a Qbv schedule. After the change request, inspect `m_ucConfigPending`, operational base time and overrun/error counters.

## 9.3 Stream lookup, filtering and redundancy

A static lookup matches MAC/VID and selects an egress bitmap. For PSFP, obtain a filter index and activate it before adding a receive-filter reference. An absent gate or meter uses `UINT8_MAX`. An absent lookup receive filter uses `DP_TSN_STREAM_FILTER_UNUSED`. Gate and meter provisioning belong to separate SES functions or device tooling. A FRER stream uses a separate role-specific SDK descriptor and sequence operation. Listener/relay status needs the recovery index. The talker publishes a generation index. FRER removes or flushes dynamic-table state as part of SDK operations, so validate interactions with dynamic forwarding and other configured streams.

## 9.4 Recommended configuration order

| Step | Action | Dependency or verification |
|---|---|---|
| 1 | Attach and verify firmware/links | Confirm MACs, transport permissions, PHY, port numbering and image compatibility. |
| 2 | Prepare topology and forwarding | Install lab VLANs and access/trunk settings. For redundant topology, review miss forwarding before changing its masks. |
| 3 | Establish the time domain | Use the intended PTP profile and read back instance parameters. For coordinated schedules verify synchronization before selecting base times. |
| 4 | Configure ingress stream policy | Obtain filter index, set filter and create the MAC/VID lookup for that filter. Verify index validity and egress map. |
| 5 | Configure preemption and TAS | Coordinate link partners, classify express traffic and program the gate list. Verify operational state after base time. |
| 6 | Program FRER and monitor | Verify that FRER’s all-port VLAN mode is compatible with existing VLAN settings. Preserve every successful record even after a partial error. |
| 7 | Clean up and detach | Use exposed disable/remove calls, restore remaining lab state externally and release the attachment. |

<span id="table-9-1"></span>

**Table 9-1. Recommended order and read-back checkpoints.** The wrapper does not provide a transaction covering these steps. If a later step fails, determine which earlier device writes are still active before retrying.

# 10. Error handling and troubleshooting {#chapter-10}

![Figure 15. Failure handling and partial results.](diagrams/error_handling.svg){#fig-error_handling width=52%}


## 10.1 Status conventions and SDK errors

Most functions report `DP_TSN_OK` (0) for success. `DP_TSN_GetLinkState` returns 0 or 1 for link state. `DP_TSN_PPS_Timer_Event_Register` returns a nonnegative event handle. Firmware callbacks receive progress values up to 100 and update status codes above 100. An upload function can return a positive firmware failure. PTP instance, PSFP filter and lookup indices are returned via output parameters rather than as successful status values.

Most vendor statuses travel unchanged through DP. Public DP names mirror SES values for common errors, RPC, PHY, VLAN, scheduler, transport and interface failures. The error index in chapter 5 lists the exact definitions. SDK sources `SES_codes.h`, `SES_port_api.h`, `RPC_defines.h` and individual headers describe SDK-specific values. A constant's presence does not mean every DP API reachable path can return it. Resolve an unfamiliar status against the deployed firmware and SDK version.

Some operations return the first error and preserve partial output. VLAN reads mode and type independently. FRER status keeps an error per port and FRER setup keeps successfully configured records. Some setup paths return a cleanup failure in preference to an earlier step failure. The caller should log operation, status, resource identifiers and parameters, while redacting unrelated host data. The CLI `DP_TSN_status.c` formats status, and the vendor layer contains `DBG_ERROR` call sites and optional message-tap code. Debug compile flags add symbols. Runtime logging switch behavior is **Not specified in the current implementation** through DP.

## 10.2 Troubleshooting matrix

<span id="table-10-1"></span>

**Table 10-1. Error diagnosis and recovery.**

| Symptom | Possible cause | Diagnostic method | Corrective action |
|---|---|---|---|
| Attach returns `DP_TSN_PARAM_ERROR` | Invalid transport arguments or port count | Inspect MAC syntax, SPI speed/mode and GPIO syntax | Supply exact board values and use the matching transport selector |
| Attach returns `DP_TSN_ALREADY_INITIALIZED` | SES global setup already occurred | Check prior init calls in the process | Reuse the existing attachment or start a fresh process |
| No firmware response | Adapter choice, permissions, reset or SPI IRQ wiring | Check transport logs, device nodes, host and switch MACs, and port wiring | Restore communication and retry from a known device state |
| Read returns timeout | SDK semaphore timed out waiting for a response | Compare individual calls and switch readiness | Restore communication and read back state before repeating a write |
| VLAN returns config-not-allowed | Access/trunk policy conflicts with global mode | Read VLAN mode and type separately | Correct the conflicting port state before applying the mode |
| PTP status shows offset unavailable | Current dataset read failed or offset is unavailable | Check time and port datasets plus peer state | Correct profile or link setup and re-query |
| PTP time is not valid UTC | Missing time property flags or incompatible timescale | Read PTP timescale and UTC offset validity | Use the raw timescale until both properties permit conversion |
| PPS handler receives no events | Wrong pin, absent edge, registration failure | Check compatible pulse on the pin and the nonnegative handle | Fix wiring, set the capture pin and subscribe |
| TAS schedule rejected or pending | Invalid cycle/base timing, infeasible list, or future base | Read gate time, operational state and change errors | Recalculate the cycle, intervals and base time against target constraints |
| Preemption stays inactive | Peer mismatch, verification failure or missing support | Read verify state and frame counters | Align peer settings and express queue mask |
| PSFP cannot obtain a filter index | Port mask invalid or no usable filter | Check target mask and installed filters | Remove only known inactive entries or restore lab state |
| FRER setup only partly successful | Failure during node configuration or flush | Review return and each preserved record | Remove each successful record before retrying configuration |
| Firmware error or missing completion | Invalid image/path, incompatible signature, communication error or reboot delay | Capture statuses and read firmware identity after recovery | Use a compatible image and the board recovery workflow |

# 11. Performance and implementation considerations {#chapter-11}

<span id="table-11-1"></span>

**Table 11-1. Source-derived overhead and capacities.**

| Code path | Source-derived cost or limit | Interpretation |
|---|---|---|
| Init/DeInit | One attach, one device registration, one port-array initialization and up to six ADIN1300 drive settings. Cleanup removes device and then interface. | Total latency depends on transport, firmware and SDK waits. |
| PTP report | Default and parent reads, up to six port requests, and an optional current dataset read. | Up to nine SDK reads and no atomic snapshot across them. |
| VLAN status | Two SDK reads even when the mode read fails. | Read timestamps may differ. |
| FRER configuration | Validates both arrays, then configures one role per node and flushes the dynamic table. | CPU and request count increase with nodes. Table capacity is device-dependent. |
| FRER status | Up to 12 SDK statistics requests for six ports. | Each port reaches the full read only after its short read succeeds. |
| FRER removal data | 768 opaque bytes plus the index and ABI layout per caller record. | Keep one record per live node. CLI allocation strategy is application-specific. |
| Preemption | Up to 36 staging calls followed by one apply for a full six-entry batch. | Serialize changes to avoid interfering with pending settings. |
| Qbv | 32 list entries, eight gate/state bits and eight queue overruns. Gate time uses a full operational read. | Narrow status outputs can require a larger SDK transfer and stack object. |
| VLAN forwarding list | Caller must allocate 128 `uint16_t` entries. | This buffer requirement is not a guarantee of hardware VLAN capacity in all modes. |
| SDK pool and wait | `SES_MAX_DEVICES` is 10 and `SES_MAX_INTERFACES` is 2 in the referenced SDK. Many SES blocking paths use the 1000 ms `SES_PORT_BLOCK_TIMEOUT`. | These constants do not imply DP multi-device addressing or a bound for composite calls. |
| PSFP | 32 filter slots per SDK limit checked by DP. | Allocation and reference conflicts depend on active port masks and device state. |
| Firmware | 512-byte blocks. External binary is scanned and read again. Readiness uses up to three 600 ms sleeps followed by SDK firmware-info probes. | Nominal configured sleep budget is 1.8 s, excluding the loader, probe times and OS scheduling. Interrupted sleeps can shorten it. SES also defines an indefinite device inter-block wait by default. |

DP mostly uses automatic variables and caller storage. The firmware path also uses `fopen`, stdio buffers and process-wide transfer state. Library dependencies allocate resources in the host process, including worker/transport state and RPC buffers. The application's FRER setup uses heap allocations independent of the DP wrapper. Actual stack high-water mark, heap footprint, CPU overhead, jitter, queue scale beyond stated model capacities and configuration latency are **Not specified in the current implementation**. No values in this chapter are hardware performance measurements.

Schedule configuration and bulk status polling outside timing-critical host work. Verify response times, maximum resource counts, protocol convergence and dataplane behavior for the deployed switch/SDK/firmware combination.

# 12. API coverage and traceability {#chapter-12}

All 46 public declarations have a matching implementation and section. The four counts are 46 identified, 46 implemented, 46 documented, and 46 with API-level C examples. Unimplemented declarations total 0. Coverage is 46/46 (100%). Chapter 8 contains 14 complete application programs. DP.H and DP.C refer to the source files defined in §1.3.

<span id="table-12-1"></span>

**Table 12-1. API inventory and traceability.**

| No. | API name | Module | DP.H line | DP.C line | Status | Manual | Example |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | [DP_TSN_Init](#DP_TSN_Init) | Lifecycle | 734 | 222 | Implemented | [§7.1](#DP_TSN_Init) | Yes |
| 2 | [DP_TSN_DeInit](#DP_TSN_DeInit) | Lifecycle | 735 | 337 | Implemented | [§7.2](#DP_TSN_DeInit) | Yes |
| 3 | [DP_TSN_Reset](#DP_TSN_Reset) | Lifecycle | 736 | 381 | Implemented | [§7.3](#DP_TSN_Reset) | Yes |
| 4 | [DP_TSN_GetLinkState](#DP_TSN_GetLinkState) | Port diagnostics | 739 | 432 | Implemented | [§7.4](#DP_TSN_GetLinkState) | Yes |
| 5 | [DP_TSN_GetFirmwareVersion](#DP_TSN_GetFirmwareVersion) | Port diagnostics | 740 | 399 | Implemented | [§7.5](#DP_TSN_GetFirmwareVersion) | Yes |
| 6 | [DP_TSN_GetPortStatus](#DP_TSN_GetPortStatus) | Port diagnostics | 742 | 453 | Implemented | [§7.6](#DP_TSN_GetPortStatus) | Yes |
| 7 | [DP_TSN_PTP_Init](#DP_TSN_PTP_Init) | PTP | 749 | 488 | Implemented | [§7.7](#DP_TSN_PTP_Init) | Yes |
| 8 | [DP_TSN_PTP_DeInit](#DP_TSN_PTP_DeInit) | PTP | 751 | 605 | Implemented | [§7.8](#DP_TSN_PTP_DeInit) | Yes |
| 9 | [DP_TSN_PTP_GetInstanceCount](#DP_TSN_PTP_GetInstanceCount) | PTP | 753 | 622 | Implemented | [§7.9](#DP_TSN_PTP_GetInstanceCount) | Yes |
| 10 | [DP_TSN_PTP_Status](#DP_TSN_PTP_Status) | PTP | 755 | 643 | Implemented | [§7.10](#DP_TSN_PTP_Status) | Yes |
| 11 | [DP_TSN_PTP_GetSwitchTime](#DP_TSN_PTP_GetSwitchTime) | PTP | 758 | 713 | Implemented | [§7.11](#DP_TSN_PTP_GetSwitchTime) | Yes |
| 12 | [DP_TSN_PTP_DiagnosticPulse_Enable](#DP_TSN_PTP_DiagnosticPulse_Enable) | PTP | 759 | 754 | Implemented | [§7.12](#DP_TSN_PTP_DiagnosticPulse_Enable) | Yes |
| 13 | [DP_TSN_PTP_DiagnosticPulse_Disable](#DP_TSN_PTP_DiagnosticPulse_Disable) | PTP | 760 | 771 | Implemented | [§7.13](#DP_TSN_PTP_DiagnosticPulse_Disable) | Yes |
| 14 | [DP_TSN_PPS_InputCapture_Init](#DP_TSN_PPS_InputCapture_Init) | PPS / GPIO | 762 | 788 | Implemented | [§7.14](#DP_TSN_PPS_InputCapture_Init) | Yes |
| 15 | [DP_TSN_PPS_Timer_Event_Register](#DP_TSN_PPS_Timer_Event_Register) | PPS / GPIO | 763 | 825 | Implemented | [§7.15](#DP_TSN_PPS_Timer_Event_Register) | Yes |
| 16 | [DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection) | PPS / GPIO | 765 | 846 | Implemented | [§7.16](#DP_TSN_SetGpioDirection) | Yes |
| 17 | [DP_TSN_SetGpioOut](#DP_TSN_SetGpioOut) | PPS / GPIO | 766 | 877 | Implemented | [§7.17](#DP_TSN_SetGpioOut) | Yes |
| 18 | [DP_TSN_SetVlanMode](#DP_TSN_SetVlanMode) | VLAN | 768 | 920 | Implemented | [§7.18](#DP_TSN_SetVlanMode) | Yes |
| 19 | [DP_TSN_GetVlanStatus](#DP_TSN_GetVlanStatus) | VLAN | 770 | 963 | Implemented | [§7.19](#DP_TSN_GetVlanStatus) | Yes |
| 20 | [DP_TSN_ResetVlanPort](#DP_TSN_ResetVlanPort) | VLAN | 771 | 941 | Implemented | [§7.20](#DP_TSN_ResetVlanPort) | Yes |
| 21 | [DP_TSN_SetVlanPortMode](#DP_TSN_SetVlanPortMode) | VLAN | 772 | 996 | Implemented | [§7.21](#DP_TSN_SetVlanPortMode) | Yes |
| 22 | [DP_TSN_SetVlanPortModeAll](#DP_TSN_SetVlanPortModeAll) | VLAN | 773 | 1021 | Implemented | [§7.22](#DP_TSN_SetVlanPortModeAll) | Yes |
| 23 | [DP_TSN_SetVlanPortType](#DP_TSN_SetVlanPortType) | VLAN | 774 | 1043 | Implemented | [§7.23](#DP_TSN_SetVlanPortType) | Yes |
| 24 | [DP_TSN_ConfigureAccessPort](#DP_TSN_ConfigureAccessPort) | VLAN | 776 | 1070 | Implemented | [§7.24](#DP_TSN_ConfigureAccessPort) | Yes |
| 25 | [DP_TSN_ConfigureTrunkPort](#DP_TSN_ConfigureTrunkPort) | VLAN | 777 | 1088 | Implemented | [§7.25](#DP_TSN_ConfigureTrunkPort) | Yes |
| 26 | [DP_TSN_GetVlanForwardingList](#DP_TSN_GetVlanForwardingList) | VLAN | 779 | 1106 | Implemented | [§7.26](#DP_TSN_GetVlanForwardingList) | Yes |
| 27 | [DP_TSN_FRER_Init](#DP_TSN_FRER_Init) | FRER | 785 | 1328 | Implemented | [§7.27](#DP_TSN_FRER_Init) | Yes |
| 28 | [DP_TSN_FRER_Remove](#DP_TSN_FRER_Remove) | FRER | 791 | 1374 | Implemented | [§7.28](#DP_TSN_FRER_Remove) | Yes |
| 29 | [DP_TSN_FRER_Status](#DP_TSN_FRER_Status) | FRER | 793 | 1437 | Implemented | [§7.29](#DP_TSN_FRER_Status) | Yes |
| 30 | [DP_TSN_FRER_UnicastMulticast](#DP_TSN_FRER_UnicastMulticast) | FRER | 794 | 1521 | Implemented | [§7.30](#DP_TSN_FRER_UnicastMulticast) | Yes |
| 31 | [DP_TSN_Set_Preemption](#DP_TSN_Set_Preemption) | Preemption | 797 | 1627 | Implemented | [§7.31](#DP_TSN_Set_Preemption) | Yes |
| 32 | [DP_TSN_Disable_Preemption](#DP_TSN_Disable_Preemption) | Preemption | 798 | 1672 | Implemented | [§7.32](#DP_TSN_Disable_Preemption) | Yes |
| 33 | [DP_TSN_Get_PreemptionStatus](#DP_TSN_Get_PreemptionStatus) | Preemption | 799 | 1700 | Implemented | [§7.33](#DP_TSN_Get_PreemptionStatus) | Yes |
| 34 | [DP_TSN_PSFP_AllocateStreamFilter](#DP_TSN_PSFP_AllocateStreamFilter) | PSFP | 802 | 1749 | Implemented | [§7.34](#DP_TSN_PSFP_AllocateStreamFilter) | Yes |
| 35 | [DP_TSN_PSFP_SetStreamFilter](#DP_TSN_PSFP_SetStreamFilter) | PSFP | 803 | 1786 | Implemented | [§7.35](#DP_TSN_PSFP_SetStreamFilter) | Yes |
| 36 | [DP_TSN_PSFP_DisableStreamFilter](#DP_TSN_PSFP_DisableStreamFilter) | PSFP | 805 | 1828 | Implemented | [§7.36](#DP_TSN_PSFP_DisableStreamFilter) | Yes |
| 37 | [DP_TSN_PSFP_GetStreamFilterStatus](#DP_TSN_PSFP_GetStreamFilterStatus) | PSFP | 806 | 1852 | Implemented | [§7.37](#DP_TSN_PSFP_GetStreamFilterStatus) | Yes |
| 38 | [DP_TSN_AddStream](#DP_TSN_AddStream) | Stream lookup | 807 | 1906 | Implemented | [§7.38](#DP_TSN_AddStream) | Yes |
| 39 | [DP_TSN_GetStreamStatus](#DP_TSN_GetStreamStatus) | Stream lookup | 808 | 1954 | Implemented | [§7.39](#DP_TSN_GetStreamStatus) | Yes |
| 40 | [DP_TSN_Set_ScheduledTrafficGateParams](#DP_TSN_Set_ScheduledTrafficGateParams) | TAS | 810 | 2028 | Implemented | [§7.40](#DP_TSN_Set_ScheduledTrafficGateParams) | Yes |
| 41 | [DP_TSN_Disable_ScheduledTraffic](#DP_TSN_Disable_ScheduledTraffic) | TAS | 812 | 2109 | Implemented | [§7.41](#DP_TSN_Disable_ScheduledTraffic) | Yes |
| 42 | [DP_TSN_Get_ScheduledTrafficGateOperational](#DP_TSN_Get_ScheduledTrafficGateOperational) | TAS | 813 | 2141 | Implemented | [§7.42](#DP_TSN_Get_ScheduledTrafficGateOperational) | Yes |
| 43 | [DP_TSN_GetGateTime](#DP_TSN_GetGateTime) | TAS | 815 | 2184 | Implemented | [§7.43](#DP_TSN_GetGateTime) | Yes |
| 44 | [DP_TSN_Get_ScheduledTrafficGateStats](#DP_TSN_Get_ScheduledTrafficGateStats) | TAS | 816 | 2214 | Implemented | [§7.44](#DP_TSN_Get_ScheduledTrafficGateStats) | Yes |
| 45 | [DP_TSN_UploadFirmwareFromBin](#DP_TSN_UploadFirmwareFromBin) | Firmware | 820 | 2570 | Implemented | [§7.45](#DP_TSN_UploadFirmwareFromBin) | Yes |
| 46 | [DP_TSN_ImageLoaderSingleblock_Array](#DP_TSN_ImageLoaderSingleblock_Array) | Firmware | 821 | 2636 | Implemented | [§7.46](#DP_TSN_ImageLoaderSingleblock_Array) | Yes |



# 13. Appendices {#chapter-13}

## 13.1 Public API and type indexes

The [full API inventory](#chapter-12) includes all public functions in header order. The [detailed reference](#chapter-7) provides the exact signatures and per-function examples. The [macro index](#macro-index) includes the error-code and firmware-status tables.

**Structures**

- [DP_TSN_DriverFunctions_t](#DP_TSN_DriverFunctions_t)
- [DP_TSN_EthInitParams_t](#DP_TSN_EthInitParams_t)
- [DP_TSN_FRER_Port_Stats_t](#DP_TSN_FRER_Port_Stats_t)
- [DP_TSN_MiiClkConfig_t](#DP_TSN_MiiClkConfig_t)
- [DP_TSN_PPS_gpioTimerConfig_t](#DP_TSN_PPS_gpioTimerConfig_t)
- [DP_TSN_PPS_inputCaptureEventParam_t](#DP_TSN_PPS_inputCaptureEventParam_t)
- [DP_TSN_PhyConfiguration_t](#DP_TSN_PhyConfiguration_t)
- [DP_TSN_PortInit_t](#DP_TSN_PortInit_t)
- [DP_TSN_PortSpidevInitParams_t](#DP_TSN_PortSpidevInitParams_t)
- [DP_TSN_gpioConfig_t](#DP_TSN_gpioConfig_t)
- [S_DP_TSN_AppInfo_t](#S_DP_TSN_AppInfo_t)
- [S_DP_TSN_CmldsStatus](#S_DP_TSN_CmldsStatus)
- [S_DP_TSN_FRER_Status](#S_DP_TSN_FRER_Status)
- [S_DP_TSN_FRER_UnicastMulticast_Rule](#S_DP_TSN_FRER_UnicastMulticast_Rule)
- [S_DP_TSN_FrerConfig](#S_DP_TSN_FrerConfig)
- [S_DP_TSN_FrerStreamData](#S_DP_TSN_FrerStreamData)
- [S_DP_TSN_Init_t](#S_DP_TSN_Init_t)
- [S_DP_TSN_PSFP_StreamFilterConfig_t](#S_DP_TSN_PSFP_StreamFilterConfig_t)
- [S_DP_TSN_PSFP_StreamFilterStatus_t](#S_DP_TSN_PSFP_StreamFilterStatus_t)
- [S_DP_TSN_PortStatistic_t](#S_DP_TSN_PortStatistic_t)
- [S_DP_TSN_PortStatus](#S_DP_TSN_PortStatus)
- [S_DP_TSN_PreemptionConfig_t](#S_DP_TSN_PreemptionConfig_t)
- [S_DP_TSN_PreemptionStatus_t](#S_DP_TSN_PreemptionStatus_t)
- [S_DP_TSN_PtpConfig](#S_DP_TSN_PtpConfig)
- [S_DP_TSN_PtpStatusReport](#S_DP_TSN_PtpStatusReport)
- [S_DP_TSN_Sched_Gate_Control_Entry_t](#S_DP_TSN_Sched_Gate_Control_Entry_t)
- [S_DP_TSN_Sched_Gate_Operational_t](#S_DP_TSN_Sched_Gate_Operational_t)
- [S_DP_TSN_Sched_Gate_Params_t](#S_DP_TSN_Sched_Gate_Params_t)
- [S_DP_TSN_Sched_Gate_Stats_t](#S_DP_TSN_Sched_Gate_Stats_t)
- [S_DP_TSN_Sched_Operational_Gate_Entry_t](#S_DP_TSN_Sched_Operational_Gate_Entry_t)
- [S_DP_TSN_StreamConfig_t](#S_DP_TSN_StreamConfig_t)
- [S_DP_TSN_StreamStatus_t](#S_DP_TSN_StreamStatus_t)
- [S_DP_TSN_SwitchTime_t](#S_DP_TSN_SwitchTime_t)
- [S_DP_TSN_VlanConfig](#S_DP_TSN_VlanConfig)
- [S_DP_TSN_Vlan_Status_t](#S_DP_TSN_Vlan_Status_t)

**Enumerations**

- [DP_TSN_FrerNodeType_t](#DP_TSN_FrerNodeType_t)
- [DP_TSN_GpioOutState_t](#DP_TSN_GpioOutState_t)
- [DP_TSN_MiiMode_t](#DP_TSN_MiiMode_t)
- [DP_TSN_PhyDuplexMode_t](#DP_TSN_PhyDuplexMode_t)
- [DP_TSN_PhyMdiMdixConfig_t](#DP_TSN_PhyMdiMdixConfig_t)
- [DP_TSN_PhySpeed_t](#DP_TSN_PhySpeed_t)
- [DP_TSN_PhyType_t](#DP_TSN_PhyType_t)
- [DP_TSN_PortFilterOperation_t](#DP_TSN_PortFilterOperation_t)
- [DP_TSN_PortIntfType_t](#DP_TSN_PortIntfType_t)
- [DP_TSN_PortSpiMode_t](#DP_TSN_PortSpiMode_t)
- [DP_TSN_PreemptionVerifyStatus_t](#DP_TSN_PreemptionVerifyStatus_t)
- [DP_TSN_PtpPortState_t](#DP_TSN_PtpPortState_t)
- [DP_TSN_Sched_Op_Name_t](#DP_TSN_Sched_Op_Name_t)
- [DP_TSN_VlanMode_t](#DP_TSN_VlanMode_t)
- [DP_TSN_VlanPortType_t](#DP_TSN_VlanPortType_t)
- [DP_TSN_gpioTimerSignal_t](#DP_TSN_gpioTimerSignal_t)
- [DP_TSN_gpioTimerstate_t](#DP_TSN_gpioTimerstate_t)
- [DP_TSN_mac_t](#DP_TSN_mac_t)
- [DP_timerMode_t](#DP_timerMode_t)

**Callbacks and aliases**

- [DP_TSN_FirmwareStatusCallback_t](#DP_TSN_FirmwareStatusCallback_t)
- [DP_TSN_PortInitFunc_t](#DP_TSN_PortInitFunc_t)
- [DP_TSN_PortReleaseFunc_t](#DP_TSN_PortReleaseFunc_t)
- [DP_TSN_PortSendMessageFunc_t](#DP_TSN_PortSendMessageFunc_t)
- [DP_TSN_PortUpdateFilterFunc_t](#DP_TSN_PortUpdateFilterFunc_t)
- [DP_TSN_PpsEventCallback_t](#DP_TSN_PpsEventCallback_t)
- [E_DP_TSN_Sched_Op_Name_t](#E_DP_TSN_Sched_Op_Name_t)



## 13.2 IEEE standards and protocol concepts

| Standard or historical amendment | Concept | Scope of this DP snapshot |
|---|---|---|
| IEEE 802.3 | Ethernet MAC and PHY | Port initialization, physical link and MAC statistics. |
| IEEE 802.1Q | Bridging, VLAN and PCP | VID and mode control, access/trunk and PCP argument. |
| IEEE 1588 and IEEE 802.1AS | PTP and gPTP | Layer 2 PTP create/status/delete and timing properties. Profile limitations are in §§6 and 7. |
| IEEE 802.1Qbv | Time-Aware Shaper | Egress gate schedule, operational time and statistics. |
| IEEE 802.1Qbu and IEEE 802.3br | Frame preemption | Per-port support, peer verification and express mask settings. |
| IEEE 802.1Qci | Per-stream filtering and policing | Per-port filter allocation/configuration/removal/status. Gate and meter lifecycle are outside public DP. |
| IEEE 802.1Qcc | Stream reservation enhancements and configuration | Local static stream MAC/VID lookup exposed. Full reservation/orchestration absent. |
| IEEE 802.1CB | Stream identification, replication and elimination | Talker/listener/relay configuration, recovery counters and removal. |
| IEEE 802.1Qav | Credit-Based Shaper | No corresponding DP API. |

<span id="table-13-1"></span>

**Table 13-1. Standards as feature references.** [IEEE 802.1 TSN Task Group](https://1.ieee802.org/tsn/)

## 13.3 Glossary

<span id="table-13-2"></span>

**Table 13-2. Abbreviations.**

| Term | Meaning |
|---|---|
| ABI | Binary interface between separately compiled C components |
| CMLDS | Common Mean Link Delay Service |
| FCS | Frame Check Sequence |
| FRER | Frame Replication and Elimination for Reliability |
| GCL | Gate Control List |
| gPTP / PTP | Generalized Precision Time Protocol / Precision Time Protocol |
| MAC / PHY | Media Access Control / physical-layer device |
| MSDU / SDU | MAC Service Data Unit / Service Data Unit |
| PCP / VID | Priority Code Point / VLAN Identifier |
| PPS | Pulse Per Second |
| PSFP | Per-Stream Filtering and Policing |
| RPC / SMP | Remote Procedure Call / vendor management packet transport |
| RGMII | Reduced Gigabit Media-Independent Interface |
| SES | Analog Devices switch SDK interface used by DP |
| TAS / TC | Time-Aware Shaper / Traffic Class |
| UTC | Coordinated Universal Time |

## 13.4 Discrepancies and known limits

Clang reports identical function types for all 46 declaration/definition pairs. Parameter-name differences in the following table do not change the C ABI. The application header copy matches DP.H byte-for-byte in the checked snapshot.

<span id="table-13-4"></span>

**Table 13-4. Parameter naming differences without a type mismatch.**

| API | Header parameter | Implementation parameter |
| --- | --- | --- |
| [DP_TSN_Init](#DP_TSN_Init) | `in_pSetup` | `in_out_pstConfig` |
| [DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection) | `pin` | `in_ePin` |
| [DP_TSN_SetGpioDirection](#DP_TSN_SetGpioDirection) | `config` | `in_pkGpioConfig` |
| [DP_TSN_SetGpioOut](#DP_TSN_SetGpioOut) | `pin` | `in_ePin` |
| [DP_TSN_SetGpioOut](#DP_TSN_SetGpioOut) | `state` | `in_eState` |
| [DP_TSN_FRER_UnicastMulticast](#DP_TSN_FRER_UnicastMulticast) | `in_kucRuleCount` | `in_ucRuleCount` |
| [DP_TSN_Disable_Preemption](#DP_TSN_Disable_Preemption) | `in_iPort` | `in_ePort` |
| [DP_TSN_Get_PreemptionStatus](#DP_TSN_Get_PreemptionStatus) | `in_port` | `in_ePort` |
| [DP_TSN_UploadFirmwareFromBin](#DP_TSN_UploadFirmwareFromBin) | `in_pBinFileName` | `in_pkcBinFileName` |
| [DP_TSN_UploadFirmwareFromBin](#DP_TSN_UploadFirmwareFromBin) | `statusCallback` | `in_pfStatusCallback` |
| [DP_TSN_ImageLoaderSingleblock_Array](#DP_TSN_ImageLoaderSingleblock_Array) | `statusCallback` | `in_pfStatusCallback` |

- The public initialization object exposes a driver callback table. DP ignores it and selects built-in Ethernet or SPI functions.
- TAS administrative settings contain a port field. The setter uses the separate function argument, and the operational report lacks an entry count.
- The PTP report retains CMLDS entries for layout. They remain zero. The SDK API has wider profile configurability than the DP initializer.
- For FRER status, the field `uiStreams` is assigned the requested recovery table index. The wrapper populates six row slots including failed rows.
- Legacy VLAN config functions accept `DP_TSN_macPrimary` and map it to physical port 0. VLAN status accepts the physical MAC enums only. The FRER source selector treats 0–5 as zero-based and also accepts 6 for port 5.
- PSFP filter slot return and gate/meter management exist in SES. DP has no corresponding public functions. Stream lookup deletion and PPS unsubscribe are outside the DP interface.
- Default device wrappers coexist with interface/device IDs in the initialization object. Only the BIN loader performs its own unique device selection by interface.
- Synchronous SDK waits and latest hardware/firmware profile behavior are deployment-dependent. Hardware compatibility, latency and protocol conformance were not tested as part of this manual.



## 13.5 Document control and history

Document ID and approval information are **Not assigned in the source**. A DP library product version is **Not specified in the current implementation**. The firmware information API reports the device image version, not a DP library release. Source anchors represent this workspace snapshot. See the separate validation report for hashes and the verification results.

<span id="table-13-3"></span>

**Table 13-3. Document revision history.**

| Date | Revision record |
|---|---|
| 2026-12-07 | Initial source-derived programming and API reference manual. |
