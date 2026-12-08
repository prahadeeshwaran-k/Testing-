# Chat History: Getting Internal Time Inside the ADIN6310 Switch

- **Date / Timestamp**: 2026-09-02 23:29:15 - 23:33:09 IST
- **Target Architecture**: PowerPC Big-Endian (`ppc64e6500` / 32-bit & 64-bit Linux) and x86/ARM Linux Hosts
- **Target Device**: Analog Devices ADIN6310 / ADINx310 TSN Ethernet Switch (ARM Cortex Core, Little-Endian)
- **Interface**: SPI (`spidev0.2` via `SMP_services` / `RPC_client_process`)
- **SDK Release**: ADINx310 SW6.0.1-GA

---

## 1. User Request

```text
can you give me code to get the internal time inside the switch
```

---

## 2. Overview & Architecture

The **ADINx310** (ADIN6310 6-port / ADIN3310 3-port) switch is an Ethernet switch IC controlled over SPI/Ethernet by a host processor. It does not run a general-purpose Linux OS or shell console internally; instead, it maintains internal hardware timers:
1. **IEEE 1588 / 802.1AS PTP Hardware Clock**: Tracks PTP timescale time (`seconds` + `nanoseconds`).
2. **Syntonized Timers A and B (`synt0Timestamp`, `synt1Timestamp`)**: Steerable nanosecond hardware counters used for PTP/TAS synchronisation.
3. **Free-Running Timer (`freeTimestamp`)**: Monotonic nanosecond counter running off the local oscillator.

Depending on the application requirements, there are three primary ways to retrieve switch internal time:
- **Method 1 (Recommended)**: Polling the internal PTP clock on-demand using `SES_PtpGetDefaultDs()`.
- **Method 2**: Querying current TAS schedule gate execution time using `SES_QbvGetGateParameters()`.
- **Method 3**: Capturing hardware timer timestamps on external pin events (GPS 1PPS / trigger) via `SES_inputCaptureEvent`.

---

## 3. Code Implementations

### Method 1: Polling PTP Clock Time via `SES_PtpGetDefaultDs()` (Recommended)

When a PTP instance is active (e.g. instance `0`), the PTP Default Dataset provides the current hardware time in seconds and nanoseconds.

> **Endianness Note (PowerPC Host):** In `ses-tsn-api-srv/src/SES_time_synchronization.c`, `SES_MX_GetDefaultDs()` automatically converts `current_time.seconds` (`le64toh`) and `current_time.nanoseconds` (`le32toh`) to host byte order, ensuring safe operation on Big-Endian hosts.

```c
#include <stdio.h>
#include <time.h>
#include <inttypes.h>
#include "SES_codes.h"
#include "SES_time_synchronization.h"
#include "TSN_ptp.h"

/**
 * @brief  Reads the internal PTP clock time from the switch.
 * @param  instanceIndex: PTP instance index (typically 0)
 * @param  sec_out:       Output pointer to seconds (can be NULL)
 * @param  nsec_out:      Output pointer to nanoseconds (can be NULL)
 * @return SES_OK on success, or error code
 */
int32_t get_switch_ptp_time(uint32_t instanceIndex, uint64_t *sec_out, uint32_t *nsec_out)
{
    TSN_ptp_default_ds_t default_ds;

    int32_t status = SES_PtpGetDefaultDs(instanceIndex, &default_ds);
    if (status != SES_OK) {
        printf("Error: SES_PtpGetDefaultDs failed with status %d\n", status);
        return status;
    }

    if (sec_out)  *sec_out  = default_ds.current_time.seconds;
    if (nsec_out) *nsec_out = default_ds.current_time.nanoseconds;

    // Convert seconds to human-readable UTC date/time
    time_t raw_time = (time_t)default_ds.current_time.seconds;
    struct tm *utc_time = gmtime(&raw_time);
    char time_str[64] = {0};

    if (utc_time) {
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", utc_time);
    }

    printf("Switch Internal Time: %" PRIu64 " s, %" PRIu32 " ns [%s.%09" PRIu32 " UTC]\n",
           default_ds.current_time.seconds,
           default_ds.current_time.nanoseconds,
           time_str,
           default_ds.current_time.nanoseconds);

    return SES_OK;
}
```

---

### Method 2: Reading Current Time via Qbv (TAS Gate Parameters)

If IEEE 802.1Qbv Scheduled Traffic is active, `SES_QbvGetGateParameters()` returns the port's current gate schedule time:

```c
#include <stdio.h>
#include <inttypes.h>
#include "SES_codes.h"
#include "SES_scheduled_traffic.h"

/**
 * @brief  Reads current gate time for a specific switch port under IEEE 802.1Qbv.
 * @param  portNumber: IEEE 802.1Q port number
 * @return SES_OK on success, or error code
 */
int32_t get_switch_qbv_time(TSN_ieee802_dot1q_types_port_number_t portNumber)
{
    TSN_ieee802_dot1q_sched_gate_parameters_t gate;

    int32_t status = SES_QbvGetGateParameters(portNumber, &gate);
    if (status != SES_OK) {
        printf("Error: SES_QbvGetGateParameters failed (%d)\n", status);
        return status;
    }

    printf("Switch Qbv Port %u Time: %" PRIu64 " s, %" PRIu32 " ns\n",
           portNumber,
           gate.current_time.seconds,
           gate.current_time.nanoseconds);

    return SES_OK;
}
```

---

### Method 3: Event-Driven Hardware Timer Capture (GPS 1PPS / GPIO Trigger)

For nanosecond-accurate hardware snapshots at an external electrical edge (e.g., GPS 1PPS connected to Timer 3 / GPIO7):

```c
#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_event.h"

/* Callback triggered on every rising edge of the capture pin */
int32_t sesTimerCaptureCb(sesID_t sesId, int32_t eventID, void *param_p)
{
    if (param_p != NULL) {
        SES_inputCaptureEventParam_t *cap = (SES_inputCaptureEventParam_t *)param_p;

        printf("--- Hardware Timer Snapshot ---\n");
        printf("Free-running Timer : %" PRIu64 " ns\n", cap->freeTimestamp);
        printf("Syntonized Timer A : %" PRIu64 " ns (%" PRIu64 " s + %" PRIu64 " ns)\n",
               cap->synt0Timestamp,
               cap->synt0Timestamp / 1000000000ULL,
               cap->synt0Timestamp % 1000000000ULL);
        printf("Syntonized Timer B : %" PRIu64 " ns\n", cap->synt1Timestamp);
    }
    return SES_OK;
}

/* Configure GPIO7 (Timer 3) for input capture and register callback */
int32_t init_timer_capture(void)
{
    SES_gpioTimerSignal_t signalTimer3 = SES_gpio7;
    SES_gpioTimerConfig_t config;

    memset(&config, 0, sizeof(config));
    if (SES_PORT_OK == SES_GetGpioTimerConfig(signalTimer3, &config, sizeof(config))) {
        config.gpioConfig.state     = SES_gpioTimerEnabled;
        config.gpioConfig.direction = 1;                      /* Input */
        config.timerMode            = SES_timerModeCaptureIn; /* Capture In */
        config.captureEdge          = 1;                      /* Rising edge */
        SES_SetGpioTimerConfig(signalTimer3, &config);
    }

    return SES_SubscribeEvent(SES_inputCaptureEvent, sesTimerCaptureCb);
}
```

---

## 4. Summary Table

| API / Method | Data Fields Returned | Primary Use Case |
|---|---|---|
| `SES_PtpGetDefaultDs()` | `seconds` (uint64), `nanoseconds` (uint32) | On-demand polling of current switch PTP clock |
| `SES_QbvGetGateParameters()` | `seconds` (uint64), `nanoseconds` (uint32) | Verifying schedule time aligned with TSN TAS gates |
| `SES_SubscribeEvent(SES_inputCaptureEvent)` | `synt0Timestamp`, `synt1Timestamp`, `freeTimestamp` (uint64 ns) | Sub-microsecond event latching (GPS 1PPS / hardware trigger) |
