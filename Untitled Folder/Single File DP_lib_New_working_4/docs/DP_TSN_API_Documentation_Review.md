# DP_TSN API Documentation Review

**Reviewed 7 December 2026**

## Coverage

The Word manual documents all 46 functions declared by the canonical public header. The reviewed implementation built successfully and exported the same 46 function names. The application copy of the header is byte-identical to the canonical copy.

| Chapter | APIs | Enums | Structs | Other typedefs | Macros |
|---|---:|---:|---:|---:|---:|
| 2. Initialization and Deinitialization | 3 | 3 | 4 | 4 | 65 |
| 3. Switch and Port Configuration | 1 | 6 | 3 | 0 | 6 |
| 4. Precision Time Protocol (PTP and gPTP) | 5 | 1 | 5 | 0 | 0 |
| 5. Virtual Local Area Network (VLAN) | 9 | 2 | 2 | 0 | 2 |
| 6. Frame Replication and Elimination for Reliability (FRER) | 4 | 1 | 5 | 0 | 3 |
| 7. Frame Preemption (FP) | 3 | 1 | 2 | 0 | 0 |
| 8. Time-Aware Shaper (TAS) | 5 | 1 | 5 | 1 | 8 |
| 9. Per-Stream Filtering and Policing (PSFP) | 4 | 0 | 2 | 0 | 0 |
| 10. Static Stream Lookup | 2 | 0 | 2 | 0 | 4 |
| 11. Diagnostics and Statistics | 1 | 0 | 1 | 0 | 0 |
| 12. PPS Capture, Diagnostic Pulse and GPIO | 6 | 4 | 3 | 1 | 0 |
| 13. Firmware Information and Updates | 3 | 0 | 1 | 1 | 36 |
| **Total** | **46** | **19** | **35** | **7** | **124** |

- The 19 enums contain **102 enumerators**, all documented. The 35 structures contain **228 members**, all documented. The **61 typedefs** comprise the enum and structure aliases plus six function pointer types and one compatibility alias.
- The **124 macros** include one include guard and **123 value-bearing definitions or aliases**. Compiler assertions validated the 123 values and all 102 enum values.
- Every function prototype was compared verbatim with the canonical header. Type declarations preserve the header's C tokens, with one comment in the PSFP configuration rephrased as “Physical port number.” The manual excludes lower-level names, headers and calls.
- Legacy status macros remain searchable in their closest functional chapters. CBS, stream reservation, independent queue mapping, and administrative gate and meter lifecycles have no public function declarations in this header. VLAN priority, preemption queue masks and TAS class gate masks appear with the APIs that actually configure them.

## Sources reviewed

| Reference | Use |
|---|---|
| `docs/DP_TSN_Software_Programming_API_Manual.original.docx` | Original Word content and scope |
| `docs/DP_TSN_Software_Programming_API_Manual.md` and `docs/examples/` | Existing type descriptions, examples and maintenance context |
| `../ADINv6--ppc-/DP_TSN_lib_Developer_Guide.md` | Board setup and protocol examples. Its backup copy is byte-identical. |
| `Library/DP_TSN_inc/DP_TSN_lib.h` | Authoritative declarations, member spelling, public limits and status names |
| `Library/DP_TSN_src/DP_TSN_lib.c` | Attachment, argument validation, sequence and cleanup behavior |
| Vendored model and status declarations | Verified numeric selectors and implementation limits used by public structures |

| File | SHA-256 |
|---|---|
| Original Word manual | `1cb756e9df3c5618b88ecaf45a5a0620429ea21d3e71954df1f4f5b324bff44c` |
| Canonical public header | `e2757d43ec2c57b1cb5c7356d9a442da354fa6332f776dfeb0c8999a94c33d97` |
| Current C implementation | `22ecf99fbe6e7d58f1b6d229356de711a636e9114a1d998535955b7994f75177` |
| Sibling Developer Guide | `0a37a5618f3b491590aa0208bd5ed1acac28c2350b3d11e47302b6a6c6039503` |

## Dependency and source discrepancies

| Area | Verified behavior and disposition |
|---|---|
| PTP setup and reporting | The previous manual says the initializer performs no CMLDS setup. The active implementation attempts it for relay or P2P mode and continues if it fails. Direct Common P2P selection is rejected. Timestamp correction failures are also nonfatal. PTP status leaves the CMLDS array zeroed and can return success with the master offset unavailable. The revised manual describes these separately. `DP_TSN_lib.c:592–733, 789–849`. |
| Port selectors | The older guide mixes zero-based physical ports, one-based PTP link numbers and physical MAC enum values. VLAN write/reset/list paths accept the primary selector as an alias of port 0, but status requires a physical MAC. FRER miss rules use zero-based values and also accept 6 for port 5. Preemption uses physical MAC selectors in all six records. The manual documents these conventions at their call sites. `DP_TSN_lib.c:1055–1266, 1645–1687, 1780–1817`. |
| FRER setup and monitoring | A failed node or flush can leave earlier records live. Removal needs the caller-owned opaque record, and VLAN or forwarding side effects can persist. FRER status reports the recovery index in `uiStreams`, and six reported rows represent attempted reads. The guide's six-rule limit is not enforced by the DP entry point, whose count is uint8_t and must be nonzero. `DP_TSN_lib.c:1283–1637, 1674–1723`. |
| Preemption and TAS | Preemption validates all entries, including disabled ports. A stage failure can leave pending settings. The TAS setter uses the standalone port argument and the operational read has no active list length. The guide's fixed best-effort queue, required explicit terminator and blanket exclusion of express queues were not adopted as public requirements. `DP_TSN_lib.c:1780–1841, 2181–2364`. |
| PSFP and lookup | The public filter allocation provides an index before activation. Gate and meter references require existing resources. A lookup that still points to a filter complicates teardown because the public API offers no independent index release and no lookup removal. The PSFP example validates filter creation and removal in isolation. The static lookup chapter explains association order and the cleanup gap. `DP_TSN_lib.c:1902–2158`. |
| Attach and firmware routing | The initialization record contains both IDs and a callback table. The implementation ignores the supplied callback table. Device detach may succeed before interface release fails. Most protocol calls target the default attached switch, while the BIN upload resolves exactly one device by interface ID. The embedded upload selects the default device. `DP_TSN_lib.c:222–369, 2608–2629, 2723–2802`. |

### Public declarations that could improve abstraction

| Declaration | Developer review |
|---|---|
| `S_DP_TSN_Init_t.stDriverFunctions` and its callback/types | The declarations expose a customization surface that `DP_TSN_Init` ignores. Mark it reserved, or introduce real transport customization in a versioned API. |
| `S_DP_TSN_PtpConfig.m_iInstanceType` and `.m_iDelayMechanism` | The header uses raw integers. The accepted values were verified from the implementation and model. Add public typed selectors and clarify link-delay service availability and failure reporting. |
| `S_DP_TSN_FrerConfig` selectors for identification, next protocol and tagging | Raw numeric selectors and the no-split sentinel require knowledge beyond the header. Publish DP_TSN constants or enums for the verified choices. |
| `S_DP_TSN_PtpStatusReport.m_arrsCmlds` and `DP_TSN_PPS_gpioTimerConfig_t` | The report slots stay zero and no public function accepts the timer configuration struct. Clarify reserved versus usable fields in the public declarations. |
| `S_DP_TSN_PSFP_StreamFilterConfig_t` gate and meter references | The header admits references without a public resource-creation API. Publish the no-resource sentinel and clarify ownership and lifetime for preconfigured resources. |
| `S_DP_TSN_Sched_Gate_Params_t.m_ucPort` and operational schedule fields | The input contains a second port selector that the function ignores. The output lacks an entry count and exposes an untyped operation code. Clarify or revise these contracts in a compatible API version. |
| `DP_TSN_FRER_Port_Stats_t.uiStreams` and `DP_TSN_FRER_UnicastMulticast` | The field echoes the recovery index. The topology rules change miss masks without a restore operation. A descriptive alias and a symmetric restore API would improve ownership and teardown. |
| `DP_TSN_PpsEventCallback_t` and `DP_TSN_PPS_Timer_Event_Register` | The callback payload uses `void *`. The API returns a handle but supplies no unsubscribe call. Publish the event payload lifetime and provide a matching release when supported. |
| Default-device operations | Reset and most protocol operations accept no explicit target. Firmware BIN upload and embedded upload use different target selection. Clarify the supported session and multi-device model. |

### Signature spelling differences

The documented prototypes retain every name and qualifier from the header. The following 11 parameter-name differences have no effect on the C function type.

| API | Header name | Implementation name |
|---|---|---|
| `DP_TSN_Init` | `in_pSetup` | `in_out_pstConfig` |
| `DP_TSN_SetGpioDirection` | `pin` | `in_ePin` |
| `DP_TSN_SetGpioDirection` | `config` | `in_pkGpioConfig` |
| `DP_TSN_SetGpioOut` | `pin` | `in_ePin` |
| `DP_TSN_SetGpioOut` | `state` | `in_eState` |
| `DP_TSN_FRER_UnicastMulticast` | `in_kucRuleCount` | `in_ucRuleCount` |
| `DP_TSN_Disable_Preemption` | `in_iPort` | `in_ePort` |
| `DP_TSN_Get_PreemptionStatus` | `in_port` | `in_ePort` |
| `DP_TSN_UploadFirmwareFromBin` | `in_pBinFileName` | `in_pkcBinFileName` |
| `DP_TSN_UploadFirmwareFromBin` | `statusCallback` | `in_pfStatusCallback` |
| `DP_TSN_ImageLoaderSingleblock_Array` | `statusCallback` | `in_pfStatusCallback` |

### Verification gaps

- Exhaustive downstream device and firmware error sets vary by deployment. The manual lists verified wrapper conditions and identifiable propagated results. It labels the remaining return paths as device or communication statuses.
- Board-specific PHY pull-up and clock-selector encodings, GPIO electrical limits and diagnostic pulse routing require board documentation. Callback dispatch concurrency and the state of a subscription after detach remain unspecified by the public contract.
- FRER timeout units follow the older guide's millisecond convention. The C implementation passes the numeric field through and supplies 65535 for zero. Timing resolution and supported hardware bounds require a target check.
- The public TAS contract leaves effective time granularity, admissible cycle durations and unused operational list encoding device-dependent. FPGA or firmware-specific timing, protocol convergence and packet forwarding were not exercised. Likewise, filter allocation concurrency, reset persistence and counter rollover policies need hardware confirmation.
- Static lookup deletion, release of an allocated PSFP index before activation, FRER miss-map restoration, and explicit PPS unsubscription have no dedicated public entry points.

## Example validation

| Listings | Host C11 syntax | ARM64 build and link | Hardware execution |
|---|---|---|---|
| 12 complete chapter examples and shared board fixture | Pass | Pass | Pending |
| 46 function usage snippets | Pass | Pass against the rebuilt shared library, with undefined symbols rejected | Pending |
| 35 structure initialization examples | Pass | Pass in the same verification build | Pending |

The examples were checked using `-std=c11 -Wall -Wextra -Werror -pedantic`. The ARM64 library was rebuilt from the reviewed source into temporary directories using the project's TI SDK toolchain. The standalone examples include the public header through the board fixture. Chapter snippets use the same public header and standard C headers. Bench validation is still required for board connectivity, timing, synchronization, forwarding, cleanup and firmware operations.

## Word structure and layout

The manual opens with a short introduction and a two-level, clickable Word table of contents. Twelve functional chapters use native headings and page breaks, with data types and status definitions placed alongside their APIs. Each chapter closes with a calling sequence and runnable C example. The manual uses editable listings, repeated table headers, unsplit table rows, page numbers and internal links.

The final Word file rendered to **94 A4 pages** in LibreOffice. Every rendered page was checked for clipping, margin overflow and page number presence. The **104 contents entries** were checked against their rendered destinations, and all internal Word hyperlinks were checked for a valid anchor. The review is separate from the customer manual. The earlier Markdown and PDF editions remain available as source references and reflect the prior edition.

The original Word file was preserved as `DP_TSN_Software_Programming_API_Manual.original.docx` before the revised edition was written.
