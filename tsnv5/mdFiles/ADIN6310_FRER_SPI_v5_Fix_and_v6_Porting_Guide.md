# ADIN6310 FRER crash on VxWorks 7

**v5 fix report and porting guide for v6 and later**

| Item | Reference |
|---|---|
| Source examined | `tsnv5`, VxWorks 7 downloadable kernel module (DKM) |
| Hardware | PowerPC e6500, 64-bit big-endian, ADIN6310 connected over SPI |
| Entry point | VxWorks shell → `main` → option 6, FRER setup |
| Failure | `TSN write failed`, instruction access at address zero, `tShell0` restart |
| Evidence | v5 source, saved `log.txt`, PowerPC debug object, and a host test with a simulated SPI device |
| Verification | The v5 host tests passed. The target build, physical SPI transfer, and switch behavior still need board verification. The v6 procedure below is conditional on its source. |

**What broke.** The processor built one FRER configuration request in two stages. First it wrote 1,300 bytes into a 1,024-byte request slot. Then it built a 1,313-byte SPI transfer in a 256-byte local array on the shell task's stack. Both writes exceeded their destinations before the low-level SPI driver received the transfer.

**What fixed the two overruns.** v5 now reserves 1,536 bytes per request and allocates the transmit buffer to fit each transfer. The code also checks sizes, frees temporary buffers, handles failed requests and checks the actual driver callback. The original SPI error still needs a driver status from the board.

## 1. Give this prompt and the target source to an LLM

Copy the following prompt along with this whole file. Give the model the target project directory or a source archive, the active build configuration and, if available, the target log. The guide is self-contained for diagnosis. Applying a patch requires access to the target source.

```text
Inspect the supplied VxWorks ADIN6310 project and port the FRER crash fix
described in this report to the active version. Use the current source and
build configuration as the authority. Treat v5 sizes and paths as examples.

1. Trace the actual talker and listener calls from the menu to the low-level
   SPI transfer, including the registered send callback and response path.
2. Calculate every encoded length and destination capacity for this target.
   Check where each header and the write command are added, who frees each
   buffer and whether the driver finishes using it before returning.
3. Show which v5 defects still exist, which are already fixed, and the evidence.
   Apply the smallest changes that address the confirmed defects. Preserve
   the target API, wire format, endian conversions, error contracts and
   existing FRER configuration. A driver-only patch cannot correct a write
   that already overflowed upstream.
4. Verify cleanup on allocation failure, send failure, timeout, late reply
   and retry. Use the target's existing pool and callback conventions.
5. Build and test what is available. Report changed files and functions,
   measured sizes, test results, outstanding risks and any board checks
   that still need to run. If the target already passes the checks, explain
   the evidence and avoid redundant edits.
```

## 2. Understand the failure

FRER stands for Frame Replication and Elimination for Reliability. In this application, option 6 sets VLAN mode, configures a talker that replicates frames, then configures a listener that removes duplicates. Each configuration is a separate remote procedure call (RPC). Option 7 reads listener statistics using the listener index returned by setup.

The v5 log shows firmware and PTP activity before option 6. The relevant excerpt from `log.txt` is below.

```text
Select an option 6
Configuring FRER streams...
...
        TSN write failed

instruction access
trcStack aborted: error in top frame
Exception next instruction address: 0x0000000000000000
...
Shell task 'tShell0' restarted...
```

The earlier `CCMstpStart failed (-5)` line belongs to the older run. The current v5 option 6 starts with `CCSetVlanMode(100, 0x03F)`. The size defects can be demonstrated independently of MSTP.

### Where the data goes

```text
PowerPC shell task tShell0
  main.c, option 6
    ├─ CCSetVlanMode
    └─ ccConfigureFrerNode, once per talker or listener
          │
          ▼
  ccFrer.c  CopyFrerAndStreamStructsIntoMessage
          │  1,288 bytes of arguments, written into an RPC pool slot
          ▼
  ccRpcClientProcess.c  CCRpcSendRequest
          │  1,300 bytes including reserved RPC header    [overrun 1]
          ▼
  ccSmpStackApi.c  CCSmpSendMessage
          │  1,305 bytes including message header and end marker
          ▼
  ccRouteApi.c  CCRouteSendMessage → InsertSpiHeader
          │  1,312 bytes including alignment and SPI header
          ▼
  ccPortSpiDevInterface.c  CCPortSpiSendMessage
          │  1,313 bytes including the write command     [overrun 2]
          ▼
  vxbCcTsnCommLib.c  sysCcTsnXfer → registered tsnXfer
          ▼
  vxbCcTsnCommDrv.c  vxbDpTsnXfer → vxbSpiDevXfer
          ▼
  ADIN6310
```

**Why the shell can restart.** The local transmit array shares the task stack with other function data. Writing 1,057 bytes past the array can damage saved control information. A corrupted return address can send execution to zero. The exception and failed stack trace are consistent with this explanation. The log lacks the saved return address, driver status, transfer length and exact failing operation, so it cannot establish which instruction caused the jump or why the controller reported an error.

**Why a driver-only fix is insufficient in v5.** The first overrun happens while serializing arguments in `ccFrer.c`. The second happens during `memcpy` in the SPI port function. Both precede `sysCcTsnXfer()`. Increasing the shell task's stack size leaves the size of the local array and the RPC slot unchanged.

## 3. Reproduce the byte calculation

The v5 PowerPC debug object reports the sizes below. The configuration serializer sends all three structures, including the entire mask-and-match structure even for a source-MAC plus VLAN stream. Each `PutBv` writes a 32-bit length and then copies the bytes. Four 32-bit words in the arguments cover one interface index and three lengths.

| Step | Bytes added | Running total |
|---|---:|---:|
| Remote interface index | 4 | 4 |
| Length and `TSN_ieee802Dot1cbFrer_t` | 4 + 248 | 256 |
| Length and `TSN_ieee802Dot1cbStream_t` | 4 + 512 | 772 |
| Length and `TSN_ieee802Dot1cbMaskAndMatch_t` | 4 + 512 | **1,288** |
| RPC sequence number, operation and argument length | 12 | **1,300** |
| SMP service, function and length | 4 | 1,304 |
| SMP end marker | 1 | 1,305 |
| Pad to a multiple of four | 3 | 1,308 |
| SPI header | 4 | **1,312** |
| SPI write command `0x40` | 1 | **1,313** |

The totals show size accounting. The RPC header occupies the beginning of the slot, and the command is the first byte on the wire.

```text
Old RPC slot     [12 header | 1,012 arguments] [276 bytes outside slot]
Fixed RPC slot   [12 header | 1,288 arguments | 236 unused] = 1,536

Old SPI array    [1 command |   255 frame    ] [1,057 bytes outside array]
Fixed TX buffer  [1 command | 1,312 frame    ]              = 1,313
```

### v5 wire layout for a direct SPI configuration request

The offsets below start at zero. They let a developer check a captured transmit buffer without guessing whether the command is already present.

| Byte offsets, inclusive | Contents |
|---|---|
| 0 | Write command `0x40` |
| 1–4 | SPI header, padded payload length 1,308 and transfer type with inverted fields |
| 5–8 | SMP service, function and length 1,300 |
| 9–20 | Sequence number, target operation, parameter size 1,288 |
| 21–24 | Remote interface index |
| 25–276 | Length 248 and FRER structure |
| 277–792 | Length 512 and stream structure |
| 793–1308 | Length 512 and mask-and-match structure |
| 1309 | SMP end marker |
| 1310–1312 | Three zero padding bytes |

For v5 statistics reads, the serializer sends only the interface index and one length-prefixed FRER structure. This gives 256 argument bytes, 268 RPC bytes and a 281-byte SPI transfer. A patch restricted to option 6 would leave the old 256-byte transmit array too small for option 7 as well. These statistics sizes follow from the source calculation.

## 4. What changed in the six v5 files

All paths are relative to the project root. Search for the symbols because line numbers change between releases.

### A. Define a shared request capacity

**File** — `lib/h_stock/ccRpcClientProcess.h`

The header includes `ccSmpStackApi.h` for the SMP limit and declares the two related sizes and the response cancellation function.

```c
#define RPC_REQUEST_HEADER_SIZE        (3 * sizeof(uint32_t))
#define RPC_MAX_REQUEST_PARAMETER_SIZE (SMP_MAX_TLV_LENGTH - RPC_REQUEST_HEADER_SIZE)

void CCRpcCancelPendingResponse(RPC_sem_t sem);
```

In v5, `SMP_MAX_TLV_LENGTH` is 1,536 bytes. It limits the value carried inside one SMP type-length-value message. That value contains the complete RPC request. The argument area therefore has 1,524 usable bytes.

### B. Resize the pool and clean up a failed send

**File** — `lib/src/ccRpcClientProcess.c`

The earlier definition used `RPC_MAX_REQUEST_DATA_SIZE = 1024`. The corrected pool follows the existing SMP limit.

```c
static uint8_t RPC_requestBuffers_g[RPC_NUM_REQ_BUFFERS][SMP_MAX_TLV_LENGTH];
```

- `CCRpcGetReqBuf()` returns a pointer past the reserved RPC header. `CCRpcReturnReqBuf()` subtracts the same offset to recover the original slot. With eight slots, the change adds 4,096 bytes of static storage.
- `CCRpcSendRequest()` checks the signed argument length against the usable capacity, encodes the three fields with the existing `Put32()` helper and passes the complete RPC length to `CCSmpSendMessage()`.
- It returns the request slot on success, invalid size or send failure. On failure it invalidates the pending response with the same sequence number while holding the response lock. It preserves the send error instead of combining two status codes with a bitwise OR.
- `FindResponseLocked()` allows `CCRpcProcessResponse()` to look up and process a matching response under the same lock. Cancellation uses that lock too, so a late reply cannot claim an already cancelled entry during that lookup.
- `CCRpcCancelPendingResponse()` finds the active response associated with the blocking caller's semaphore. v5 relies on exclusive use of that semaphore until the caller returns it.

**Timing matters.** The send function receives an already serialized request. Its length check alone comes too late to protect the earlier copies. The next change protects the fixed-size FRER serializer.

### C. Check the FRER size before copying and cancel timed-out requests

**File** — `lib/src/ccFrer.c`

The v5 configuration has a fixed maximum. The compiler verifies it against the usable argument area.

```c
_Static_assert(4 * sizeof(uint32_t) + sizeof(TSN_ieee802Dot1cbFrer_t) +
               sizeof(TSN_ieee802Dot1cbStream_t) + sizeof(TSN_ieee802Dot1cbMaskAndMatch_t)
               <= RPC_MAX_REQUEST_PARAMETER_SIZE,
               "FRER configuration exceeds RPC request buffer capacity");
```

Three blocking calls now cancel their pending entry if the response wait fails.

- `CCMxFrerConfigureTalkerProxyForStream()`
- `CCMxFrerConfigureListenerProxyForStream()`
- `CCMxFrerGetSequenceRecoveryStatistics()`

Each follows this order after a successful send.

```c
rv = CCPortWaitSemaphore(sem, CC_PORT_BLOCK_TIMEOUT);
if (rv != CC_PORT_OK) {
    CCRpcCancelPendingResponse(sem);
    retVal = rv;
}
/* Return the semaphore to the pool only after the wait or cancellation. */
```

The response descriptor stores pointers to the caller's output structures and return value. A delayed reply could otherwise write through those pointers after the caller has returned. The v5 change covers the three calls listed here. Check other operations separately if the new application uses them.

### D. Remove the fixed transmit array

**File** — `lib/src/ccPortSpiDevInterface.c`, active VxWorks `CCPortSpiSendMessage()`

The file also contains a disabled Linux implementation under `#if 0`. The active v5 function calls `sysCcTsnXfer()`. The original code used `UINT8 arrucTxFrame[256]`, placed the command in byte zero and copied `iSize` bytes starting at byte one. The corrected function is reproduced below with normalized formatting.

```c
int CCPortSpiSendMessage(int iHandle, int iSize, void *pucData)
{
    UINT8 *txFrame;
    int frameSize;
    int status;

    (void)iHandle;
    if (!g_spiLinkDescription.initialized || g_spiLinkDescription.stopThread)
        return CC_PORT_NOT_INITIALIZED;

    if (pucData == NULL || iSize <= 0 ||
        iSize > CC_PORT_SPI_HEADER_LENGTH + CC_PORT_SPI_MAX_XFER_LENGTH)
        return CC_PORT_INVALID_PARAM;

    frameSize = CC_PORT_SPI_CMD_SZ + iSize;
    status = CCPortMalloc((void **)&txFrame, frameSize);
    if (status != CC_PORT_OK)
        return status;

    txFrame[0] = CC_PORT_SPI_WRITE_CMD;
    memcpy(txFrame + CC_PORT_SPI_CMD_SZ, pucData, iSize);
    status = sysCcTsnXfer(frameSize, txFrame, 0, NULL);
    CCPortFree(txFrame);

    if (status != OK) {
        printf("TSN write failed (%d bytes, driver status 0x%08x)\n",
               frameSize, (unsigned int)status);
        return CC_PORT_SEND_ERROR;
    }
    return CC_PORT_OK;
}
```

In this version `iSize` already includes the SPI header and padding. Adding one command byte produces the complete transfer. The guard runs before addition, allocation and copying. The software payload limit is 4,092 bytes, derived from a 12-bit length field and four-byte alignment. The controller's actual transfer limit must be checked independently.

### E. Define buffer ownership and clear padding

**File** — `lib/src/ccRouteApi.c`

`InsertSpiHeader()` rounds the SMP payload up to the SPI block length. It now clears the trailing padding after copying the message.

```c
memset(*txBuff_p + CC_PORT_SPI_HEADER_LENGTH + smpBuffSize, 0, pad_to_block);
```

In the direct-device path, `CCRouteSendMessage()` frees the frame created by `InsertSpiHeader()` after the synchronous send callback returns, on either outcome. The v5 SPI callback borrows that input. It allocates and frees a separate command-prefixed transmit buffer.

| v5 storage | Success | Failed transfer |
|---|---|---|
| RPC request slot | RPC returns it to the pool | RPC returns it to the pool |
| SMP message | Route frees it | SMP frees it after the route error |
| SPI frame from `InsertSpiHeader` | Route frees it | Route frees it |
| Command-prefixed TX allocation | SPI port frees it | SPI port frees it |
| Pending response | Receive path completes it | RPC invalidates it |

An allocation failure needs cleanup only for resources already acquired. A driver that queues work or uses DMA after returning needs a completion-based lifetime. Check that contract before adopting this ownership table.

### F. Check the callback that the driver invokes

**File** — `drv/src/vxbCcTsnCommLib.c`, `sysCcTsnXfer()`

The old guard checked `tsnWrite` and subsequently called `tsnXfer`. The corrected guard checks `tsnXfer` and returns the existing invalid-function status when the table or callback is missing.

```c
else if ((tsnHandle.pCcTsnFunc == NULL) ||
         (tsnHandle.pCcTsnFunc->tsnXfer == NULL)) {
    iRetVal = DP_E_LIB_INV_FUNC_HANDLE;
}
```

This guards a possible null call. The original log already printed the message emitted after a failed transfer returned, which makes the stack overwrite a stronger explanation for that specific crash.

## 5. How to adapt the fix to v6 or a later release

### Find the active implementation

Run these searches from the new project root. Check the Workbench project, build log, preprocessor branches and linked objects to identify the code that actually runs.

```sh
rg -n 'FRER setup|Configure(Talker|Listener)ProxyForStream|CopyFrerAndStreamStructsIntoMessage|PutBv' -g '*.[ch]'
rg -n 'GetReqBuf|ReturnReqBuf|SendRequestByElements|SendRequest|MAX_REQUEST|MAX_TLV|requestBuffers' -g '*.[ch]'
rg -n 'InsertSpiHeader|AttachSpiCommand|SPI_WRITE_CMD|TX_FRAME_MAX|SendMessage|sysCcTsnXfer|vxbSpiDevXfer' -g '*.[ch]'
rg -n 'ResponseDataStore|reservedForUse|ReturnPoolSem|ProcessResponse|CancelPendingResponse' -g '*.[ch]'
```

A related SES implementation in the surrounding repository illustrates the version differences. These are search clues. Verify each one against the target build.

| Area | v5 CC implementation | Alternative seen in the SES source |
|---|---|---|
| Request storage | Header and parameters share one slot | `ses-proxy-srv/src/RPC_client_process.c` allocates 1,536-byte buffers and adds a separate header element in `RPC_SendRequestByElements` |
| FRER serializer | `lib/src/ccFrer.c` | `ses-tsn-api-srv/src/SES_frer.c` also has `CopyFrerAndStreamStructsIntoMessage` |
| SPI command | Port prepends `0x40` | `ses-route-srv/src/SES_ROUTE_api.c` calls `AttachSpiCommand` on the client side |
| Frame release | Route frees its frame after the synchronous callback | `ses-linux-port-srv/src/spi/SES_PORT_SPIDEV_interface.c` frees its input on the normal transfer path |
| Pending reply | v5 uses a valid flag | Some implementations track reservation and validity separately |

Copying v5 code into an implementation with these differences could subtract a header from the wrong address, insert a second command byte, double-free a buffer or leave a response slot reserved.

### Recalculate lengths using the target ABI

1. Build the target with debug information or inspect its current debug objects. Verify the selected firmware API, compiler, packing options, enum widths and architecture. Target `sizeof` values determine raw structure lengths. A field-by-field encoder requires the sum of encoded fields instead.
2. Follow each argument writer. Count every prefix, optional field and array. For variable-length data, check available space before writing each prefix and payload. With unsigned lengths, first verify `used <= capacity`, then require `added <= capacity - used`.
3. Check whether the request pointer points to a slot base, to the argument area after reserved space, or to an element chain. Count the header exactly once in the message length. Reserve it in the slot only when it actually shares that slot.
4. Compute padding at the layer that applies it. Verify sizes against the pool, protocol length fields, any intermediate copy, the port's API and the SPI controller. Reject oversized messages before copying or narrowing a length. If the protocol itself is too small, use a documented larger-message mechanism only when both endpoints support it.
5. Preserve the existing serialization and hardware settings. A shorter transfer obtained by dropping the mask structure or splitting an SPI transaction can change the command seen by the switch. Check the firmware contract before changing that format.

For an ELF object containing DWARF debug information, this command helps locate the three v5 types. Follow each typedef's `DW_AT_type` to its structure's `DW_AT_byte_size`. Replace the path and type names for the new project.

```sh
readelf --debug-dump=info path/to/ccFrer.o | rg -B 2 -A 6 'TSN_ieee802Dot1cb(Frer|Stream|MaskAndMatch)_t'
```

If the same encoder and framing rules apply, use these equations. Otherwise derive equivalent equations from the target.

```text
args        = interface_index_bytes + sum(length_prefix_bytes + blob_bytes)
rpc         = rpc_header_bytes + args
smp         = smp_header_bytes + rpc + end_marker_bytes
padding     = (block_bytes - (smp mod block_bytes)) mod block_bytes
port_input  = spi_header_bytes + smp + padding
wire_bytes  = command_bytes + port_input
```

### Decide where the target needs changes

| Finding in the new source | Action |
|---|---|
| Request slot already fits and has a valid pre-copy bound | Keep the existing storage model. Verify the boundary case. |
| Serialization can overrun its destination | Size the slot for the supported message and enforce capacity before writing. Use a compile-time assertion for fixed layouts or checked writes for variable lengths. |
| Port adds a command to a fixed array | Validate the complete length, then use an appropriately sized allocation or an existing bounded per-transfer pool. |
| Route supplies a complete command-prefixed frame | Send that frame exactly once under the existing ownership contract. |
| Driver is asynchronous or retains its input | Keep the buffer valid until completion and release it exactly once, including failure paths. |
| A send fails or a caller times out | Retire the matching request before recycling its semaphore or letting output pointers expire. Prefer the target's request identity and cancellation API. |
| Send succeeds but the switch rejects the request | Check the matched firmware API, operation ID, field sizes and byte order using a valid capture. `PutBv` copies raw bytes. Scalar conversion alone does not convert fields inside a blob. |

For concurrent callers, verify unique sequence numbers, complete descriptor initialization before publication, and cancellation racing with receive processing. A semaphore is a suitable lookup key only while it uniquely identifies the pending operation. Check every registered SPI transport before changing a shared route function's ownership rules.

## 6. Verify the port

### What was tested on v5

A temporary host harness compiled the actual FRER, RPC, SMP, routing, memory, SPI port and transfer wrapper code with Clang AddressSanitizer and UndefinedBehaviorSanitizer. It used stub VxWorks services and a simulated transfer callback. Allocation wrappers counted successful allocations and frees. LeakSanitizer was disabled because the host environment prevented it from running.

| Host case | Observed result |
|---|---|
| Missing device, missing transfer callback, null data, negative length and `INT_MAX` | Returned errors before a transfer |
| RPC parameter length one byte above 1,524 | Rejected at send, request slot reusable |
| 12 forced TX allocation failures | Each returned `CC_PORT_BUF_ERR`, allocation count returned to zero |
| 12 forced transfer failures and late responses | Each send returned `CC_PORT_SEND_ERROR`, each late response was rejected |
| 12 simulated listener timeouts and late responses | Each wait returned `CC_PORT_TIMEOUT`, each late response was rejected |
| Successful talker and listener after failures | Both 1,313-byte requests completed with simulated table indices 3 and 4. Outstanding tracked allocations ended at zero. |

The run exercised 26 calls to the simulated SPI transfer. The allocation failures occurred before that callback. The test checked the write command, service, parameter size, end marker, padding and simulated response processing. It ran sequentially. It did not exercise real interrupt timing, simultaneous tasks or the board's SPI controller.

The e6500 GCC syntax check used a Linux cross-toolchain and VxWorks stubs. A native Workbench build requires the matching Wind River environment and VSB. This workspace lacked the v5 VSB configuration at `../vsb-dpxmc6003-0930/h/config/auto.conf`.

### Repeatable test plan for the target version

Use the target's normal blocking talker and listener APIs. Keep real serialization and routing in the test. Substitute the transfer callback or the lowest available hardware boundary. Derive the expected lengths independently from section 3 or the new protocol.

```text
Initialize the request pool, response table, test route and mock transport.
Record free slots, available semaphores and outstanding allocations.
For each failure type, run more iterations than the largest relevant pool.
    Inject allocation failure, send failure or a missing response.
    Check the returned status and that all counts return to baseline.
    Where a sequence was transmitted, inject a delayed reply for it.
    Verify that the reply cannot modify a later caller's result.
Restore successful responses for talker and listener.
Check exactly one command byte, all length fields, padding and table indices.
Exercise statistics and a small request such as firmware status.
```

Additional checks for a new version include exact capacity, one byte over capacity, zero length, a paused response during timeout, and two overlapping requests with different sequence numbers. Place a canary in the next pool slot to detect writes across slot boundaries. A sanitizer may treat the entire two-dimensional pool as one allocation.

### Board acceptance

1. Clean-build the correct DKM in Wind River Workbench against the board's VSB. Verify the linked object list includes the intended FRER serializer, RPC client, route, SPI port and driver wrapper.
2. Start from a clean target session after the earlier memory corruption. Follow the project's normal module load and VxBus attach sequence. In the saved v5 session that was `ld < tsnv5.out`, `vxbDrvAdd(&vxbTsnDrv)`, then `main`. Use the actual module and registration procedure for the target.
3. Check firmware status, then select FRER setup. Record the operation, transfer length, status and returned talker SGA and listener SRF indices. The v5 menu prints a line for each successful configuration. A startup message about loop protection alone cannot confirm both operations.
4. Select FRER status after successful listener setup. Check that the menu returns and firmware status still works. For a functional FRER check, use the configured streams and verify replication and duplicate elimination with traffic and counters.
5. If a transfer fails, capture the full diagnostic and verify that the shell stays alive. A successful SPI write and a valid switch response are separate acceptance checks.

### Interpreting failures after the memory fix

An example of the new v5 diagnostic is shown below. The original log did not contain this status value.

```text
TSN write failed (1313 bytes, driver status 0x80008002)
```

| v5 observation | Meaning and next check |
|---|---|
| Driver `0x80001001` | Missing device instance. Check device attachment and registration. |
| Driver `0x80001002` | Missing callback table or `tsnXfer`. Check the registered function table. |
| Driver `0x80008002` | `vxbDpTsnXfer` mapped a failed `vxbSpiDevXfer` call to this code. Capture the underlying controller error and actual TX length. The code alone cannot identify a particular transfer limit. |
| Port `-120` | `CC_PORT_SEND_ERROR`. Read the preceding hexadecimal driver status. |
| Port `-122` | `CC_PORT_BUF_ERR`. Check allocation and cleanup. |
| Wait `-5` | `CC_PORT_TIMEOUT` when returned by the response wait. Trace the interrupt, receive task and matching sequence number. Identify the originating function before interpreting a numeric code. |
| Instruction access at zero persists | Capture the faulting task's registers, link register, stack pointer, module symbols and last operation. Inspect remaining copies, callback targets and late response writes. |

Use the target's error headers when translating codes. In v5 the relevant definitions are in `drv/h_stock/vxbCcTsnCommError.h`, `lib/h/ccPortApi.h` and `lib/h_stock/ccRpcDefines.h`.

## 7. Record the result for the next release

Fill in this table when finishing a port. Keep hardware observations separate from simulated results.

| Evidence | v5 reference | New target |
|---|---|---|
| Build and firmware | PPCE6500 LP64 SMP, logged firmware version 005 build 329 | |
| FRER, stream, mask sizes | 248, 512, 512 bytes | |
| Argument size and usable capacity | 1,288 of 1,524 bytes | |
| RPC total and storage model | 1,300 of 1,536 bytes, shared header and payload slot | |
| Port input and complete TX | 1,312 and 1,313 bytes | |
| Command insertion and TX release | SPI port adds command, route owns input, synchronous port owns TX copy | |
| Failure and retry tests | Host simulation passed | |
| Board result and captured driver status | Pending | |
| Files changed and justification | Six v5 files in section 4 | |
