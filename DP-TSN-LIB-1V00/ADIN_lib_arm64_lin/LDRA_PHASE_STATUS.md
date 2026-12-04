# LDRA remediation status

**4 December 2026 · ADIN6310 ARM64 Linux · LDRA 10.3.0 · Model YEA2876_LAD**

Phase 1 is in progress. Source edits address 9 Mandatory findings, with 389 remaining to address. The ARM64 rebuild passed. A fresh LDRA run is pending to confirm the findings cleared by the edits. Phases 2 and 3 are pending Phase 1 sign-off.

## Phase 1 changes

| File | Change | Findings addressed |
|---|---|---:|
| [SES_ROUTE_api.c](ses-route-srv/src/SES_ROUTE_api.c) | Reject a null MAC address before the copy in `SES_ROUTE_SetDeviceMac`. Initialize the frame-element pointer in `SES_ROUTE_SendMessage` and guard it before padding on the two flagged paths. | 2 × 53 D, 1 × 140 D |
| [SES_PORT_ETH_interface.c](ses-linux-port-srv/src/eth/SES_PORT_ETH_interface.c) | Skip interfaces with a null name before either name copy. Initialize both libpcap output pointers and check them before dispatching a received packet. | 2 × 53 D, 2 × 140 D |
| [SES_PORT_SPIDEV_interface.c](ses-linux-port-srv/src/spi/SES_PORT_SPIDEV_interface.c) | Reject null GPIO configuration and guard the SPI receive thread's input before copying it. | 2 × 140 D |

The edits are confined to pointer initialization and input guards in three C files. The snapshot diff showed 26 insertions and 7 deletions.

| LDRA code | Initial | Located in export | Addressed in source | Remaining to address |
|---|---:|---:|---:|---:|
| 496 S | 142 | 142 | 0 | 142 |
| 53 D | 112 | 66 | 4 | 108 |
| 69 D | 107 | 79 | 0 | 107 |
| 140 D | 22 | 20 | 5 | 17 |
| 489 S | 10 | 4 | 0 | 10 |
| 480 S | 3 | 0 | 0 | 3 |
| 647 S | 2 | 0 | 0 | 2 |
| **Total** | **398** | **311** | **9** | **389** |

### Verification

- The existing `make arm64` target built and linked `libtsn.so` with zero errors and zero new warnings. Both builds produced the same 71 existing warnings.
- The baseline and modified libraries had the same 1,025 exported symbols, including matching sizes for exported data objects.
- The configured TI SDK was unavailable. Verification used `aarch64-linux-gnu-gcc` with libpcap and libgpiod from the local Raspberry Pi ARM64 sysroot. Target-SDK verification and hardware testing remain pending.
- The workspace's `.git` directory was empty. The diff summary and whitespace check used `git diff --no-index` against snapshots taken before the edits.

## Phases 2 and 3

| Phase | Status | Remaining work |
|---|---|---|
| Phase 2, local Required fixes | Pending | After Phase 1 sign-off, review data flow, null and bounds checks, control flow, types, and declarations. Process `tsn-model-srv` and `ses-route-srv` first, then `smp-stk`, `ses-proxy-srv`, `ses-linux-port-srv`, and `ses-tsn-api-srv`. Rebuild after each directory group. |
| Phase 3, vendor and ABI triage | Pending | Review unused public APIs, recursion and callback cycles, identifier collisions, array bounds, and RPC/SMP casts. Apply local fixes where behavior is preserved and record justified exceptions in `LDRA_DEVIATION_CANDIDATES.md` with file, line, rule, symbol, and rationale. |

## What is needed to close Phase 1

The HTML export in the sibling `Static_report` directory includes summary totals and partial detail rows. It is missing 87 Mandatory and 3,567 Required locations. The next step is to obtain the complete YEA2876_LAD export with file, line, function, and message for each finding, then finish the Mandatory review and rerun LDRA. The Required rules in Phases 2 and 3 account for 15,433 findings in the original export, of which 11,866 have locations in the saved HTML.

The extraction and tracking files from this run are `/tmp/ldra_violations.json`, `/tmp/ldra_file_counts.tsv`, and `/tmp/ldra_rule_status.tsv`.
