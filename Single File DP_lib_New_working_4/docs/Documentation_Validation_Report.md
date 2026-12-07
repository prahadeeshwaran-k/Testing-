# DP TSN manual validation report

**Snapshot** 7 December 2026  
**Scope** Source traceability, compiler checks, ARM64 linking and document rendering.

## Coverage

| Item | Result |
|---|---:|
| Public function declarations in the canonical header | 46 |
| Matching public definitions in the DP implementation | 46 |
| Public functions exported by the rebuilt ARM64 library | 46 |
| Detailed reference sections with exact prototypes | 46 |
| Public declarations without implementations | 0 |
| API reference coverage | 100% |
| API-level programming snippets | 46 |
| Standalone C application examples | 14 |
| Public typedefs | 61 |
| Structures / unions / enums | 35 / 0 / 19 |
| Enumerators | 102 |
| Macro definitions, including the include guard | 124 |
| SVG figures and numbered tables | 15 / 156 |

## Source and compiler verification

- Clang parsed the complete public header and the translation unit for the DP implementation with the vendored ARM64 SDK include trees. Function names and compiler types matched one to one. The declaration shown in each reference entry was checked against its exact header range. CSV source lines were checked against the actual declaration and definition text. The application header copy matched the canonical header byte for byte.
- Structure and enum declarations came from the source spans identified by Clang. Member names, type spelling and array extents were cross-checked with the AST. Compilation verified the type initialization examples. The C preprocessor macro inventory was checked against the macro index. Static assertions checked the 102 compiled enum values and all 123 value-bearing macros and aliases.
- The functional paths and constraints were reviewed against DP and pertinent SES source and model declarations. The review included startup/rollback, status propagation, multiple-read status reports, callbacks, the firmware routing and loader paths, and port-index conversions. Vendor or firmware return values that are not enumerated by the inspected C boundary remain deployment-dependent.
- Procedure diagrams trace the observed DP/SES calls where applicable. Egress queue mapping and packet pipelines identify conceptual IEEE relationships and the limits of the wrapper. No protocol, timing or throughput measurements are reported.

### Primary source fingerprints

| File | SHA-256 |
|---|---|
| `Library/DP_TSN_src/DP_TSN_lib.c` | `3968a65d028b8f47603b2d5b9417fa07ef1c5c0d9857ca3890bc5cd614fd33e6` |
| `Library/DP_TSN_inc/DP_TSN_lib.h` | `e2757d43ec2c57b1cb5c7356d9a442da354fa6332f776dfeb0c8999a94c33d97` |

The follow-up revision aligns the `DP_TSN_DeInit` parameter name as `in_pSetup` in the implementation, both public header copies, and the manual. The function type is unchanged.

## Target build results

The TI Arago 2025.01 AArch64 GNU toolchain and sysroot were available. A fresh library build succeeded using `make -C Library arm64` with isolated output directories. Both application targets, `dptsnapp` and `dptsnapp2`, built and linked against that fresh output.

| Example source | Compilation | Link against rebuilt libtsn.so |
|---|---|---|
| `example_initialization.c` | Pass | Pass |
| `example_ports.c` | Pass | Pass |
| `example_vlan.c` | Pass | Pass |
| `example_gptp.c` | Pass | Pass |
| `example_pps.c` | Pass | Pass |
| `example_tas.c` | Pass | Pass |
| `example_preemption.c` | Pass | Pass |
| `example_psfp.c` | Pass | Pass |
| `example_frer.c` | Pass | Pass |
| `example_combined.c` | Pass | Pass |
| `example_statistics.c` | Pass | Pass |
| `example_recovery.c` | Pass | Pass |
| `example_cli.c` | Pass | Pass |
| `example_firmware.c` | Pass | Pass |

Examples compiled with GNU C11, `-Wall -Wextra -Werror -pedantic`, the target sysroot and canonical public header. All 46 C reference snippets and 35 type initialization examples also compiled together and linked as an ARM64 verification shared object with `--no-undefined`. The binary export table confirmed the 46 DP symbols. The examples were not executed against switch hardware.

## Findings and limitations

| Finding | Validation disposition |
|---|---|
| Declaration/definition parameter names | 11 name differences. Clang found zero function-type mismatches. The exact names are listed in §13.4. |
| Attachment | Built-in drivers override the unused public callback table. The stock SES add-device path can automatically load firmware. DP propagates the SES already-initialized result on a repeated global attach. |
| PTP / PPS | DP PTP creation is Ethernet-only, rejects Common P2P and does not initialize CMLDS. Status offset is instance-scoped. PPS registration uses a nonnegative handle for success, and DP exposes no unsubscribe function. |
| TAS | Uses the separate port parameter, ignores the in-structure port field, and exposes a fixed operational array without an operative list length. |
| FRER | Status field `uiStreams` stores a recovery table index. Partial successes retain removal context. VLAN and miss-forwarding changes have separate cleanup requirements. |
| PSFP and lookup | The public wrapper programs filters and static stream lookup. DP has no gate/meter lifecycle, independent return-index function, or static lookup deletion API. |
| Target platforms | The PPC64 make route refers to the absent `Library/ADIN_lib_ppc64_lin` tree. The separate Windows demo does not build this DP library. ARM64 was the validated target. |
| Unresolved behavior | Hardware-specific capacity and limits beyond the verified wrapper values, timing guarantees, callback concurrency, deployment-specific firmware results and protocol convergence are not specified or were not exercised. See the affected entries for the applicable restrictions. |

## Document verification and maintenance

The master is `DP_TSN_Software_Programming_API_Manual.md`. The Word document was generated with Pandoc, a document style for A4 pages, native table headers and internal bookmarks. The PDF was exported from that Word document with bundled LibreOffice. The SVG originals are kept beside the master. The figures in the Word/PDF editions were rasterized from those originals. All API snippets and the standalone example listings are selectable C text in the document.

When revising the manual, update the Markdown, examples and coverage CSV together. Rebuild the Word edition with Pandoc using the current Word document as the style reference and a separate output path. Keep the figure paths relative to the Markdown file or supply an explicit Pandoc resource path. Export the resulting Word edition to PDF and recheck the page geometry, heading and figure links, and source locations. Chapter 8 contains the commands for compiling the standalone examples.

The final export contains 137 A4 pages and 15 embedded figures. Every page was rasterized at 120 DPI and checked for valid image data, nonblank content, page numbering, and text/raster bounds. The page contact sheets and representative pages were visually reviewed. The DOCX has 350 bookmarks and 303 distinct internal link destinations, with no unresolved internal Word links. Both editions retain selectable prose and C listings. Long C identifiers can wrap in narrow table cells; the Markdown and CSV preserve their original unwrapped spelling.
