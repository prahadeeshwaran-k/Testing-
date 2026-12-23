# ADIN v6 Driver Library on PowerPC: Event Subsystem Endianness Issues & Resolution

---

## 1. Executive Summary

When running the **ADIN v6 Driver Library** on **PowerPC (Big-Endian)** hosts communicating with the **ADINx310 / ADIN6310 TSN switch (ARM Little-Endian core)** over SPI, two critical endianness issues prevented the event subsystem from functioning:

1. **Callback Registration Mismatch (`eventId` corruption):**
   * The 4-byte `eventId` sent by the switch core over the wire was read directly as host memory without byte swapping.
   * On PowerPC, `SES_inputCaptureEvent` (`17` / `0x00000011`) was read as `0x11000000` (`285,212,672`).
   * The internal table lookup failed, causing all registered event callbacks (including Input Capture and Link events) to **never trigger**.

2. **Event Payload Timestamp & Field Corruption:**
   * Event parameters passed in `eventData_p` (such as `SES_inputCaptureEventParam_t`) retained Little-Endian byte order.
   * On PowerPC, 64-bit nanosecond timestamps (`synt0Timestamp`, `freeTimestamp`, `synt1Timestamp`) and 32-bit fields (`interfaceIdx`, `capture`) were byte-swapped, resulting in garbage values.

This document details the complete mathematical analysis, architecture breakdown, and centralized in-place fix implemented in `ses-tsn-api-srv/src/SES_event.c`.

---

## 2. Architecture & Wire Protocol Overview

```
┌────────────────────────────────────────────────────────┐
│             ADIN6310 Switch (ARM Core)                 │
│                   Little-Endian                        │
└──────────────────────────┬─────────────────────────────┘
                           │
                           │ SPI / SMP Wire Protocol
                           │ (Little-Endian Byte Order)
                           ▼
┌────────────────────────────────────────────────────────┐
│             Host Processor (PowerPC)                   │
│                    Big-Endian                          │
│                                                        │
│  • Reads multi-byte words in MSB-first order           │
│  • Requires explicit le32toh() / le64toh() conversion   │
└────────────────────────────────────────────────────────┘
```

---

## 3. Detailed Root Cause Analysis

### 3.1 Issue 1: Event ID Wire Deserialization

In `ses-tsn-api-srv/src/SES_event_smp_callback.c`, incoming SMP messages for events are handed off to `SES_EventCallback()` in `ses-tsn-api-srv/src/SES_event.c`:

```c
// Original vulnerable code in SES_event.c:
int SES_EventCallback(sesID_t sesId, uint8_t function, uint16_t size, void *data_p)
{
    int32_t *i_p = (int32_t *)data_p;
    int32_t eventId = *i_p++; /* <--- BUG: Raw dereference on Big-Endian */
    int32_t tblIdx = GetEventCallbackIndex(sesId, (SES_eventId_t)eventId);
    ...
}
```

#### Binary / Mathematical Mapping for `eventId`:

| Field | Switch Value (Hex) | Bytes on SPI Wire | PowerPC Loaded Value (Big-Endian) | Expected Host Value |
| :--- | :--- | :--- | :--- | :--- |
| `SES_linkUpEvent` (1) | `0x00000001` | `01 00 00 00` | `0x01000000` (**16,777,216**) | **1** |
| `SES_linkDownEvent` (2) | `0x00000002` | `02 00 00 00` | `0x02000000` (**33,554,432**) | **2** |
| `SES_inputCaptureEvent` (17) | `0x00000011` | `11 00 00 00` | `0x11000000` (**285,212,672**) | **17** |

Because `GetEventCallbackIndex()` looked up `285,212,672` in a table containing `17`, it returned `SES_maxEvents` (not found), and the function silently discarded the event.

---

### 3.2 Issue 2: Event Parameter Payload Endianness

For `SES_inputCaptureEvent`, the payload is defined in `SES_switch.h`:

```c
typedef struct {
  int32_t  interfaceIdx;   /* 4 bytes */
  uint32_t capture;        /* 4 bytes */
  uint64_t freeTimestamp;  /* 8 bytes */
  uint64_t synt0Timestamp; /* 8 bytes */
  uint64_t synt1Timestamp; /* 8 bytes */
} SES_inputCaptureEventParam_t;
```

#### 64-Bit Timestamp Byte Swap Example:

Suppose the hardware captures timestamp `1,000,000,000 ns` (`1.0 s`):
* **Hex value on ARM Core:** `0x000000003B9ACA00`
* **Bytes on Wire:** `00 CA 9A 3B 00 00 00 00`
* **Loaded on PowerPC (without `le64toh`):** `0x00CA9A3B00000000` = **`57,025,837,477,888,000 ns`** (~660 days instead of 1 second!)

---

## 4. Centralized Code Fix

The fix was applied in `ses-tsn-api-srv/src/SES_event.c` inside `SES_EventCallback()`.

### Code Implementation

```c
#include "SES_switch.h" /* For event payload structures */

int SES_EventCallback(
  sesID_t sesId,
  uint8_t function,
  uint16_t size,
  void *data_p)
{
  int32_t rv = RPC_ERROR;
  int32_t* i_p = (int32_t*)data_p;

  /* 1. Fix Event ID byte ordering */
  int32_t eventId = (int32_t)le32toh((uint32_t)*i_p++);
  int32_t tblIdx = GetEventCallbackIndex(sesId, (SES_eventId_t)eventId);
  void *eventData_p = (void *)i_p;

  (void)function;
  (void)size;

  if (tblIdx == SES_maxEvents)
    return SES_OK;

  /* 2. Fix Event Payload byte ordering based on event type */
  if (eventData_p != NULL) {
    switch (eventId) {
      case SES_inputCaptureEvent: {
        SES_inputCaptureEventParam_t *param = (SES_inputCaptureEventParam_t *)eventData_p;
        param->interfaceIdx   = (int32_t)le32toh((uint32_t)param->interfaceIdx);
        param->capture        = le32toh(param->capture);
        param->freeTimestamp  = le64toh(param->freeTimestamp);
        param->synt0Timestamp = le64toh(param->synt0Timestamp);
        param->synt1Timestamp = le64toh(param->synt1Timestamp);
        break;
      }
      case SES_linkUpEvent:
      case SES_linkDownEvent: {
        SES_linkEventParam_t *param = (SES_linkEventParam_t *)eventData_p;
        param->interfaceIdx = (int32_t)le32toh((uint32_t)param->interfaceIdx);
        param->port         = (SES_mac_t)le32toh((uint32_t)param->port);
        param->speed        = (SES_phySpeed_t)le32toh((uint32_t)param->speed);
        param->duplex       = (SES_phyDuplexMode_t)le32toh((uint32_t)param->duplex);
        break;
      }
      case SES_networkSyncEvent: {
        SES_syncEventInfo_t *param = (SES_syncEventInfo_t *)eventData_p;
        param->timer = (SES_timer_t)le32toh((uint32_t)param->timer);
        break;
      }
      case SES_txBufferUtilizationAlertEvent: {
        SES_txBufferUtilizationAlertEventParam_t *param = (SES_txBufferUtilizationAlertEventParam_t *)eventData_p;
        param->port                             = le32toh(param->port);
        param->utilizationAlertSetPercent       = le32toh(param->utilizationAlertSetPercent);
        param->utilizationAlertSetBuffers       = le32toh(param->utilizationAlertSetBuffers);
        param->utilizationAlertTriggeredPercent = le32toh(param->utilizationAlertTriggeredPercent);
        param->utilizationAlertTriggeredBuffers = le32toh(param->utilizationAlertTriggeredBuffers);
        break;
      }
      default:
        break;
    }
  }

  /* 3. Dispatch to subscribed callback */
  SES_PORT_WaitSemaphore(SES_eventProtectionSem_g, SES_PORT_INFINITE_TIMEOUT);
  if (SES_registeredEvents_g[sesId][tblIdx].subscriptions_p != NULL) {
    rv = SES_registeredEvents_g[sesId][tblIdx].subscriptions_p(sesId, eventId, eventData_p);
  }
  SES_PORT_SignalSemaphore(SES_eventProtectionSem_g);

  return rv;
}
```

---

## 5. Summary of Supported Events & Converted Fields

| Event Enumeration | Payload Type | Fields Converted |
| :--- | :--- | :--- |
| `SES_inputCaptureEvent` | `SES_inputCaptureEventParam_t` | `interfaceIdx` (32b), `capture` (32b), `freeTimestamp` (64b), `synt0Timestamp` (64b), `synt1Timestamp` (64b) |
| `SES_linkUpEvent` / `SES_linkDownEvent` | `SES_linkEventParam_t` | `interfaceIdx` (32b), `port` (32b), `speed` (32b), `duplex` (32b) |
| `SES_networkSyncEvent` | `SES_syncEventInfo_t` | `timer` (32b) |
| `SES_txBufferUtilizationAlertEvent` | `SES_txBufferUtilizationAlertEventParam_t` | `port` (32b), `utilizationAlertSetPercent` (32b), `utilizationAlertSetBuffers` (32b), `utilizationAlertTriggeredPercent` (32b), `utilizationAlertTriggeredBuffers` (32b) |

---

## 6. Build and Verification

* **Compilation Command:**
  ```bash
  make -C ses-example-app/project
  ```
* **Status:** Clean build with 0 errors and 0 warnings.
* **Portability:** Uses standard POSIX `<endian.h>` (`le32toh`, `le64toh`). On Little-Endian architectures (x86/ARM), these macros expand to zero-cost no-ops. On Big-Endian architectures (PowerPC), they execute fast hardware byte-swaps.
