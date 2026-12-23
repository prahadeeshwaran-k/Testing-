When you select **Option 6 – FRER setup**, a large configuration message is sent from your PowerPC processor to the ADIN6310 switch through SPI.

The problem was that two buffers in your software were too small to hold this message.

## 1. How your FRER configuration travels

```mermaid
flowchart TD
    A["main.c<br/>Option 6 – FRER setup"] --> B["ccFrer.c<br/>Prepare FRER configuration"]
    B --> C["ccRpcClientProcess.c<br/>RPC request buffer<br/>1024 bytes"]
    C --> D["ccSmpStackApi.c<br/>Add SMP header"]
    D --> E["ccRouteApi.c<br/>Add SPI header"]
    E --> F["ccPortSpiDevInterface.c<br/>SPI transmit buffer<br/>256 bytes"]
    F --> G["sysCcTsnXfer()"]
    G --> H["VxWorks SPI driver"]
    H --> I["ADIN6310 Switch"]

    style C fill:#ffcdd2,stroke:#c62828,color:#000
    style F fill:#ffcdd2,stroke:#c62828,color:#000
    style I fill:#c8e6c9,stroke:#2e7d32,color:#000
```

🔴 The two red blocks are where memory corruption occurred.

## 2. Why FRER needs so much memory

I checked the structure sizes from your existing VxWorks PowerPC compiled object file.

| FRER configuration data | Size |
|---|---:|
| `TSN_ieee802Dot1cbFrer_t` | 248 bytes |
| `TSN_ieee802Dot1cbStream_t` | 512 bytes |
| `TSN_ieee802Dot1cbMaskAndMatch_t` | 512 bytes |
| Interface ID and structure lengths | 16 bytes |
| RPC header | 12 bytes |
| **Total RPC request** | **1,300 bytes** |
| SMP header, end marker and padding | 8 bytes |
| SPI header | 4 bytes |
| SPI write command | 1 byte |
| **Total SPI transfer** | **1,313 bytes** |

This explains why firmware status and PTP setup could work while FRER caused a crash. FRER sends a much larger message.

## 3. First change — RPC buffer overflow

File — [ccRpcClientProcess.c](/home/prahadees/PPC-TSN/ADINv6--ppc-/tsnv5/lib/src/ccRpcClientProcess.c:46)

### Before

```c
#define RPC_MAX_REQUEST_DATA_SIZE (1024)
```

Your FRER request needs 1,300 bytes.

```text
            FRER request = 1300 bytes
    ◄──────────────────────────────────────►

    ┌─────────────────────────┬────────────┐
    │                         │            │
    │     RPC BUFFER          │ OVERFLOW   │
    │      1024 bytes         │ 276 bytes  │
    │                         │            │
    └─────────────────────────┴────────────┘
                              ▲
                         Buffer ends
                              │
                    Other memory overwritten
```

### After

```c
static uint8_t RPC_requestBuffers_g
    [RPC_NUM_REQ_BUFFERS][SMP_MAX_TLV_LENGTH];
```

Your existing `SMP_MAX_TLV_LENGTH` is 1,536 bytes.

```text
             RPC buffer = 1536 bytes
    ◄──────────────────────────────────────►

    ┌──────────────────────────────┬───────┐
    │                              │       │
    │       FRER request           │ Free  │
    │        1300 bytes            │ 236 B │
    │                              │       │
    └──────────────────────────────┴───────┘

              ✓ Fits completely
```

I also added a compile-time size check in `ccFrer.c`.

## 4. Second change — SPI stack overflow

**This is the most likely cause of your `tShell0` crash.**

File — [ccPortSpiDevInterface.c](/home/prahadees/PPC-TSN/ADINv6--ppc-/tsnv5/lib/src/ccPortSpiDevInterface.c:897)

Function — `CCPortSpiSendMessage()`

### Before

```c
#define TSN_TX_FRAME_MAX_SIZE 256

UINT8 arrucTxFrame[TSN_TX_FRAME_MAX_SIZE] = {0};

arrucTxFrame[0] = CC_PORT_SPI_WRITE_CMD;

memcpy(arrucTxFrame + 1, pucData, iSize);
```

You created a 256-byte local array on the shell task's stack and attempted to store 1,313 bytes.

### What happens inside stack memory

```text
              VxWorks tShell0 STACK
        ┌──────────────────────────────┐
        │ SPI transmit array           │
        │ 256 bytes                    │
        ├──────────────────────────────┤
        │ Local variables              │◄── Overwritten
        ├──────────────────────────────┤
        │ Saved registers              │◄── Overwritten
        ├──────────────────────────────┤
        │ Function return address      │◄── May be overwritten
        ├──────────────────────────────┤
        │ Other stack memory           │◄── Overwritten
        └──────────────────────────────┘

        Required memory   = 1313 bytes
        Available memory  =  256 bytes
        Overflow          = 1057 bytes
```

This is a simplified illustration of the stack layout.

When the function finishes, the CPU needs the saved return address to continue execution. If that address is overwritten with zero, the CPU can attempt to execute instructions at address `0x00000000`.

That matches your exception.

```text
TSN write failed
        │
        ▼
Function attempts to return
        │
        ▼
Corrupted return address
        │
        ▼
CPU jumps to 0x0000000000000000
        │
        ▼
Instruction access exception
        │
        ▼
trcStack aborted
        │
        ▼
Shell task 'tShell0' restarted
```

## 5. How I fixed the SPI buffer

I replaced the fixed-size stack array with dynamically allocated memory using your existing `CCPortMalloc()` and `CCPortFree()` functions.

### After

```c
UINT8 *txFrame;

frameSize = CC_PORT_SPI_CMD_SZ + iSize;

status = CCPortMalloc((void **)&txFrame, frameSize);

if (status != CC_PORT_OK)
    return status;

txFrame[0] = CC_PORT_SPI_WRITE_CMD;

memcpy(txFrame + CC_PORT_SPI_CMD_SZ, pucData, iSize);

status = sysCcTsnXfer(frameSize, txFrame, 0, NULL);

CCPortFree(txFrame);
```

### New memory arrangement

```text
       tShell0 STACK                     HEAP MEMORY
    ┌─────────────────┐          ┌─────────────────────┐
    │                 │          │ SPI command  1 byte │
    │ txFrame pointer ├─────────►├─────────────────────┤
    │                 │          │                     │
    ├─────────────────┤          │ SPI message         │
    │ Local variables │          │ 1312 bytes          │
    ├─────────────────┤          │                     │
    │ Saved registers │          └─────────────────────┘
    ├─────────────────┤              Total 1313 bytes
    │ Return address  │                       │
    └─────────────────┘                       ▼
                                      sysCcTsnXfer()
         ✓ Protected                          │
                                              ▼
                                        CCPortFree()
```

Memory is allocated according to the actual message size and released after the SPI transfer.

## 6. Summary of all modified files

| File | Changes |
|---|---|
| `ccRpcClientProcess.c` | Increased RPC buffer capacity from 1,024 to 1,536 bytes and added failed-request cleanup. |
| `ccRpcClientProcess.h` | Defined RPC header size and maximum parameter capacity. |
| `ccFrer.c` | Added compile-time size validation and timeout cleanup. |
| `ccPortSpiDevInterface.c` | Replaced the 256-byte stack array with dynamic allocation and added error diagnostics. |
| `ccRouteApi.c` | Released SPI frame memory after transfer and initialized padding bytes. |
| `vxbCcTsnCommLib.c` | Corrected the function pointer validation to check `tsnXfer` before calling it. |

## 7. Expected result after recompiling

```mermaid
flowchart TD
    A["Option 6 – FRER setup"] --> B["RPC request<br/>1300 / 1536 bytes"]
    B --> C["Dynamic SPI buffer<br/>1313 / 1313 bytes"]
    C --> D["sysCcTsnXfer()"]
    D --> E{Transfer successful?}
    E -->|Yes| F["ADIN6310 processes FRER"]
    E -->|No| G["Print driver error code"]
    F --> H["Receive response"]
    H --> I["Return to menu"]
    G --> I

    style B fill:#c8e6c9,stroke:#2e7d32,color:#000
    style C fill:#c8e6c9,stroke:#2e7d32,color:#000
    style I fill:#c8e6c9,stroke:#2e7d32,color:#000
    style G fill:#fff3cd,stroke:#e6a000,color:#000
```

**The two memory overflows are fixed in the source code.** Host-side simulation passed with the full 1,313-byte FRER transfer.

The actual SPI controller still needs verification on your VxWorks 7 board. If the controller rejects the transfer, the new diagnostic will display something like this.

```text
TSN write failed (1313 bytes, driver status 0x80008002)
```

That error code will help us identify the underlying SPI driver failure while allowing the application to return to the menu.