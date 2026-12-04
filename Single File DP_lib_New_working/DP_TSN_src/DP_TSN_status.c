#include "DP_TSN_status.h"
#include "SES_preemption.h"
#include "TSN_ptp.h"

#include <inttypes.h>
#include <stdio.h>
#include <time.h>

#define PRINT_FIELD(label, format, ...) printf("  %-24s : " format "\n", label, __VA_ARGS__)

static void PrintHeading(const char *title)
{
    printf("\n--- %s ---\n", title);
}

static const char *YesNo(bool value)
{
    return value ? "Yes" : "No";
}

static void PrintReadError(const char *label, int32_t code)
{
    PRINT_FIELD(label, "Unavailable (code %" PRId32 ")", code);
}

static void PrintNamedValue(const char *label, int32_t value,
                            const char *const names[], size_t count)
{
    if ((size_t)value < count && names[value] != NULL) {
        PRINT_FIELD(label, "%s", names[value]);
    } else {
        PRINT_FIELD(label, "Unknown (%" PRId32 ")", value);
    }
}

static void PrintMacPort(DP_TSN_mac_t port)
{
    if (port >= DP_TSN_macPort0 && port <= DP_TSN_macPort5) {
        PRINT_FIELD("Port", "%d", (int)port - DP_TSN_macPort0);
    } else {
        PRINT_FIELD("Port", "Unknown (MAC index %d)", (int)port);
    }
}

static void PrintOptionalIndex(const char *label, int index, bool present)
{
    if (present) {
        PRINT_FIELD(label, "%d", index);
    } else {
        PRINT_FIELD(label, "%s", "None");
    }
}

void DP_TSN_FirmwareStatusPrint(uint8_t status)
{
    const char *message;

    switch (status) {
        case DP_TSN_STATUS_FW_UPDATE_INITIAL:
            message = "Firmware upload initiated";
            break;
        case DP_TSN_STATUS_BL_HEADER_BIN_START:
            message = "Transmitting bootloader header";
            break;
        case DP_TSN_STATUS_BL_HEADER_BIN_TRANSFERED:
            message = "Bootloader header transferred";
            break;
        case DP_TSN_STATUS_BL_IMAGE_BIN_START:
            message = "Uploading bootloader to SRAM";
            break;
        case DP_TSN_STATUS_BL_IMAGE_BIN_TRANSFERED:
            message = "Bootloader uploaded";
            break;
        case DP_TSN_STATUS_FW_HEADER_BIN_START:
            message = "Transmitting application firmware header";
            break;
        case DP_TSN_STATUS_FW_HEADER_BIN_TRANSFERED:
            message = "Application firmware header transferred";
            break;
        case DP_TSN_STATUS_FW_IMAGE_BIN_START:
            message = "Flashing firmware image";
            break;
        case DP_TSN_STATUS_FW_IMAGE_BIN_TRANSFERED:
            message = "Firmware upload completed";
            break;
        case DP_TSN_IMAGE_SIZE_INVALID:
            message = "Invalid firmware image size";
            break;
        case DP_TSN_FW_DEVICE_NOT_RESPONDING:
            message = "ADIN switch is not responding";
            break;
        case DP_TSN_FWU_BUSY:
            message = "Switch firmware update engine is busy";
            break;
        case DP_TSN_SEC_HDR_VALIDATE_FAILED_RESPONSE:
            message = "Switch rejected the secure header";
            break;
        case DP_TSN_IMG_HASH_INVALID_RESPONSE:
            message = "Image hash verification failed";
            break;
        case DP_TSN_FILE_TYPE_INVALID:
            message = "Invalid firmware file type";
            break;
        case DP_TSN_REQUEST_INVALID:
            message = "Invalid firmware update request";
            break;
        case DP_TSN_IMG_BLK_SIZE_INVALID:
            message = "Invalid firmware image block size";
            break;
        case DP_TSN_FWU_ABORTED:
            message = "Firmware update was aborted";
            break;
        case DP_TSN_ABORTED_BY_DEVICE:
            message = "Switch aborted the firmware update";
            break;
        case DP_TSN_FWU_STARTED:
            printf("[FW_UPDATE] Firmware update started\n");
            return;
        default:
            message = status <= 100 ? "Firmware upload in progress" : "Unknown firmware status";
            break;
    }

    if (status <= 100) {
        printf("[FW_UPDATE] %u%% - %s\n", (unsigned int)status, message);
    } else {
        fprintf(stderr, "[FW_UPDATE] ERROR: %s (%u)\n", message, (unsigned int)status);
    }
}

void DP_TSN_PTP_StatusPrint(const S_DP_TSN_PtpStatusReport *report)
{
    static const char *const portStates[] = {
        [TSN_ptp_port_state_initializing] = "Initializing",
        [TSN_ptp_port_state_faulty] = "Faulty",
        [TSN_ptp_port_state_disabled] = "Disabled",
        [TSN_ptp_port_state_listening] = "Listening",
        [TSN_ptp_port_state_pre_master] = "Pre-transmitter",
        [TSN_ptp_port_state_master] = "Time transmitter",
        [TSN_ptp_port_state_passive] = "Passive",
        [TSN_ptp_port_state_uncalibrated] = "Uncalibrated",
        [TSN_ptp_port_state_slave] = "Time receiver"
    };

    PrintHeading("PTP Status");
    if (report == NULL) {
        PRINT_FIELD("Report", "%s", "Unavailable");
        return;
    }
    if (report->m_iNumPorts < 0 || report->m_iNumPorts > DP_TSN_MAX_PORTS) {
        PRINT_FIELD("Port count", "Invalid (%d)", report->m_iNumPorts);
        return;
    }

    if (report->m_bMasterOffsetAvailable) {
        PRINT_FIELD("Clock offset", "%+.3f ns", report->m_dMasterOffsetNs);
    } else {
        PRINT_FIELD("Clock offset", "%s", "Unavailable");
    }
    PRINT_FIELD("Ports reported", "%d", report->m_iNumPorts);
    for (int i = 0; i < report->m_iNumPorts; ++i) {
        const S_DP_TSN_PortStatus *port = &report->m_arrsPorts[i];
        const uint8_t *mac = port->m_arrucGrandmasterMac;
        putchar('\n');
        PRINT_FIELD("Port", "%d", port->m_iPortIndex);
        PrintNamedValue("State", port->m_iPortState, portStates,
                        sizeof(portStates) / sizeof(portStates[0]));
        PRINT_FIELD("802.1AS capable", "%s", YesNo(port->m_ucAsCapable));
        PRINT_FIELD("Sync locked", "%s", YesNo(port->m_ucSyncLocked));
        PRINT_FIELD("Mean link delay", "%" PRId64 " ns", port->m_liMeanLinkDelayNs);
        PRINT_FIELD("Grandmaster ID (6 bytes)", "%02X:%02X:%02X:%02X:%02X:%02X",
                    (unsigned)mac[0], (unsigned)mac[1], (unsigned)mac[2],
                    (unsigned)mac[3], (unsigned)mac[4], (unsigned)mac[5]);
    }
}

static bool FormatUtcTime(const S_DP_TSN_SwitchTime_t *time, char *text, size_t size)
{
    int16_t offset = time->m_iCurrentUtcOffset;
    if (!time->m_ucPtpTimescale || !time->m_ucCurrentUtcOffsetValid ||
        time->m_ullSeconds > INT64_MAX ||
        (offset < 0 && time->m_ullSeconds > (uint64_t)(INT64_MAX + offset))) {
        return false;
    }

    int64_t seconds = (int64_t)time->m_ullSeconds - offset;
    time_t timestamp = (time_t)seconds;
    struct tm utc;
    return seconds >= 0 && (int64_t)timestamp == seconds &&
           gmtime_r(&timestamp, &utc) != NULL &&
           strftime(text, size, "%Y-%m-%d %H:%M:%S", &utc) != 0;
}

int32_t DP_TSN_PTP_Time_StatusPrint(const S_DP_TSN_SwitchTime_t *time)
{
    return DP_TSN_PTP_Time_StatusPrintWithIndex(0U, time);
}

int32_t DP_TSN_PTP_Time_StatusPrintWithIndex(uint32_t instanceIndex,
                                           const S_DP_TSN_SwitchTime_t *time)
{
    PrintHeading("Switch PTP Time");
    PRINT_FIELD("Instance index", "%" PRIu32, instanceIndex);
    if (time == NULL) {
        PRINT_FIELD("Clock data", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }

    PRINT_FIELD("Raw switch time", "%" PRIu64 " s + %" PRIu32 " ns",
                time->m_ullSeconds, time->m_uiNanoseconds);
    PRINT_FIELD("PTP timescale", "%s", YesNo(time->m_ucPtpTimescale));
    if (time->m_ucCurrentUtcOffsetValid) {
        PRINT_FIELD("UTC offset", "%d s", (int)time->m_iCurrentUtcOffset);
    } else {
        PRINT_FIELD("UTC offset", "%s", "Unavailable");
    }
    PRINT_FIELD("Time traceable", "%s", YesNo(time->m_ucTimeTraceable));
    PRINT_FIELD("Frequency traceable", "%s", YesNo(time->m_ucFrequencyTraceable));

    char text[32];
    if (FormatUtcTime(time, text, sizeof(text))) {
        PRINT_FIELD("UTC calendar time", "%s.%09" PRIu32 " UTC", text, time->m_uiNanoseconds);
    } else {
        PRINT_FIELD("UTC calendar time", "%s", "Unavailable");
    }

    return DP_SUCCESS;
}

int32_t DP_TSN_Qbv_Time_StatusPrint(uint8_t port, uint64_t seconds, uint32_t nanoseconds)
{
    PrintHeading("Switch Qbv Time");
    PRINT_FIELD("Port", "%u", (unsigned)port);

    PRINT_FIELD("Current time", "%" PRIu64 " s + %" PRIu32 " ns",
                seconds, nanoseconds);
    return DP_SUCCESS;
}

int32_t DP_TSN_Qbv_StatusPrint(uint8_t port, const S_DP_TSN_Sched_Gate_Operational_t *status)
{
    PrintHeading("Scheduled Traffic Gate Status");
    PRINT_FIELD("Port", "%u", (unsigned)port);

    if (status == NULL) {
        PRINT_FIELD("Operational gate parameters", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }

    PRINT_FIELD("Configuration pending", "%s", YesNo(status->m_ucConfigPending));
    PRINT_FIELD("Operational gate states", "0x%02X", (unsigned)status->m_ucOperGateStates);
    PRINT_FIELD("Operational cycle time", "%" PRIu32 "/%" PRIu32 " s",
                status->m_uiOperCycleTimeNumerator, status->m_uiOperCycleTimeDenominator);
    PRINT_FIELD("Operational base time", "%" PRIu64 " s + %" PRIu32 " ns",
                status->m_ullOperBaseTimeSeconds, status->m_uiOperBaseTimeNanoseconds);
    PRINT_FIELD("Current time", "%" PRIu64 " s + %" PRIu32 " ns",
                status->m_ullCurrentTimeSeconds, status->m_uiCurrentTimeNanoseconds);
    return DP_SUCCESS;
}

int32_t DP_TSN_PPS_Timer_eventCb(int8_t deviceId, int32_t eventId, void *param)
{
    static uint64_t previousTimestamp;
    const uint64_t nanosecondsPerSecond = UINT64_C(1000000000);
    const DP_TSN_PPS_inputCaptureEventParam_t *capture = param;

    PrintHeading("PPS Input Capture");
    PRINT_FIELD("Device ID", "%d", (int)deviceId);
    PRINT_FIELD("Event ID", "%" PRId32, eventId);
    if (capture == NULL) {
        PRINT_FIELD("Capture data", "%s", "Unavailable");
        return DP_SUCCESS;
    }

    uint64_t timestamp = capture->m_ullSynt0Timestamp;
    PRINT_FIELD("Interface index", "%" PRId32, capture->m_iInterfaceIdx);
    PRINT_FIELD("Capture channel", "%" PRIu32, capture->m_uiCapture);
    PRINT_FIELD("Free-running timestamp", "%" PRIu64 " ns", capture->m_ullFreeTimestamp);
    PRINT_FIELD("Syntonized 0 timestamp", "%" PRIu64 " ns (%" PRIu64 " s + %" PRIu64 " ns)",
                timestamp, timestamp / nanosecondsPerSecond, timestamp % nanosecondsPerSecond);
    PRINT_FIELD("Syntonized 1 timestamp", "%" PRIu64 " ns", capture->m_ullSynt1Timestamp);
    if (previousTimestamp != 0 && timestamp >= previousTimestamp &&
        timestamp - previousTimestamp <= INT64_MAX) {
        int64_t interval = (int64_t)(timestamp - previousTimestamp);
        PRINT_FIELD("Syntonized 0 interval", "%" PRId64 " ns", interval);
        PRINT_FIELD("Offset from 1 s", "%+" PRId64 " ns", interval - INT64_C(1000000000));
    }
    previousTimestamp = timestamp;

    return DP_SUCCESS;
}

int32_t DP_TSN_APP_StatusPrint(const S_DP_TSN_AppInfo_t *info)
{
    PrintHeading("Firmware Details");
    if (info == NULL) {
        PRINT_FIELD("Firmware details", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }

    PRINT_FIELD("Name", "%.*s", (int)sizeof(info->szName), info->szName);
    PRINT_FIELD("Part number", "%.*s", (int)sizeof(info->szPartNum), info->szPartNum);
    PRINT_FIELD("Firmware version", "%.*s", (int)sizeof(info->szVersion), info->szVersion);
    PRINT_FIELD("Build number", "%" PRIu32, info->uiBuildNumber);
    PRINT_FIELD("App info version", "%" PRIu32, info->uiAppInfoVersion);
    return DP_SUCCESS;
}

int32_t DP_TSN_Port_StatusPrint(uint8_t port, const S_DP_TSN_PortStatistic_t *stats)
{
    PrintHeading("Port Statistics");
    PRINT_FIELD("Port", "%u", (unsigned)port);
    if (stats == NULL) {
        PRINT_FIELD("Counters", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }

    uint64_t rxErrors = (uint64_t)stats->uiRxAlignError + stats->uiRxFcsError +
                        stats->uiRxLargeError + stats->uiRxMacError;
    uint64_t txErrors = (uint64_t)stats->uiTxSingleColl + stats->uiTxMultiColl +
                        stats->uiTxExcessColl + stats->uiTxLateColl +
                        stats->uiTxDeferred + stats->uiTxMacError;

    PRINT_FIELD("Counter", "%12s %12s", "Receive", "Transmit");
    PRINT_FIELD("Bytes", "%12" PRIu32 " %12" PRIu32, stats->uiRxByte, stats->uiTxByte);
    PRINT_FIELD("Unicast packets", "%12" PRIu32 " %12" PRIu32, stats->uiRxUnicast, stats->uiTxUnicast);
    PRINT_FIELD("Broadcast packets", "%12" PRIu32 " %12" PRIu32, stats->uiRxBroadcast, stats->uiTxBroadcast);
    PRINT_FIELD("Multicast packets", "%12" PRIu32 " %12" PRIu32, stats->uiRxMulticast, stats->uiTxMulticast);
    PRINT_FIELD("Error counters (sum)", "%12" PRIu64 " %12" PRIu64, rxErrors, txErrors);
    return DP_SUCCESS;
}

void DP_TSN_Print_VlanStatus(DP_TSN_mac_t port, uint16_t vlanId, const S_DP_TSN_Vlan_Status_t *status)
{
    static const char *const modes[] = {
        [DP_TSN_VLAN_NO_LEARN_NO_FORWARD] = "Learning off, forwarding off",
        [DP_TSN_VLAN_NO_LEARN_FORWARD] = "Learning off, forwarding on",
        [DP_TSN_VLAN_LEARN_NO_FORWARD] = "Learning on, forwarding off",
        [DP_TSN_VLAN_LEARN_FORWARD] = "Learning on, forwarding on"
    };
    static const char *const portTypes[] = {
        [DP_TSN_VLAN_NOT_MEMBER] = "Not a member",
        [DP_TSN_VLAN_ACCESS] = "Access (untagged)",
        [DP_TSN_VLAN_TRUNK] = "Trunk (tagged)"
    };

    PrintHeading("VLAN Status");
    PrintMacPort(port);
    PRINT_FIELD("VLAN ID", "%u", (unsigned)vlanId);

    if (status == NULL) {
        PRINT_FIELD("VLAN data", "%s", "Unavailable");
        return;
    }

    if (status->mode_rv == DP_SUCCESS) {
        PrintNamedValue("VLAN mode", status->mode & 0x03, modes, sizeof(modes) / sizeof(modes[0]));
    } else {
        PrintReadError("VLAN mode", status->mode_rv);
    }
    if (status->type_rv == DP_SUCCESS) {
        PrintNamedValue("Port type", status->type, portTypes, sizeof(portTypes) / sizeof(portTypes[0]));
    } else {
        PrintReadError("Port type", status->type_rv);
    }
}

int32_t DP_TSN_FRER_StatusPrint(const S_DP_TSN_FRER_Status *report)
{
    PrintHeading("FRER Listener Statistics");
    if (report == NULL) {
        PRINT_FIELD("Report", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }
    if (report->ucNumPortsPopulated > MAX_MONITOR_PORTS) {
        PRINT_FIELD("Port count", "Invalid (%u)", (unsigned)report->ucNumPortsPopulated);
        return DP_TSN_PARAM_ERROR;
    }

    PRINT_FIELD("Ports reported", "%u", (unsigned)report->ucNumPortsPopulated);
    for (uint8_t i = 0; i < report->ucNumPortsPopulated; ++i) {
        const DP_TSN_FRER_Port_Stats_t *port = &report->arrPortStats[i];

        putchar('\n');
        PRINT_FIELD("Port", "%u", (unsigned)port->ucPort);
        if (port->iReadStatus != DP_SUCCESS) {
            PrintReadError("Counters", port->iReadStatus);
            continue;
        }

        PRINT_FIELD("Streams", "%" PRIu32, port->uiStreams);
        PRINT_FIELD("Packets passed", "%" PRIu64, port->ullPassedPkts);
        PRINT_FIELD("Packets discarded", "%" PRIu64, port->ullDiscardedPkts);
        PRINT_FIELD("Out-of-order packets", "%" PRIu64, port->ullOutOfOrderPkts);
        PRINT_FIELD("Packets lost", "%" PRIu64, port->ullLostPkts);
        PRINT_FIELD("Tagless packets", "%" PRIu64, port->ullTaglessPkts);
        PRINT_FIELD("Resets", "%" PRIu64, port->ullResets);
        PRINT_FIELD("Encoder error packets", "%" PRIu64, port->ullEncoderErrPkts);
    }

    return DP_SUCCESS;
}

void DP_TSN_Preemption_StatusPrint(DP_TSN_mac_t port, const S_DP_TSN_PreemptionStatus_t *status)
{
    static const char *const verificationStates[] = {
        [SES_verifyStatusUnknown] = "Unknown",
        [SES_verifyStatusInitial] = "Initial",
        [SES_verifyStatusVerifying] = "Verifying",
        [SES_verifyStatusSucceeded] = "Succeeded",
        [SES_verifyStatusFailed] = "Failed",
        [SES_verifyStatusDisabled] = "Disabled"
    };

    PrintHeading("Frame Preemption Status");
    PrintMacPort(port);

    if (status == NULL) {
        PRINT_FIELD("Preemption status", "%s", "Unavailable");
        return;
    }

    PRINT_FIELD("Supported", "%s", YesNo(status->m_uiSupported));
    PRINT_FIELD("Transmit enabled", "%s", YesNo(status->m_uiEnableTx));
    PRINT_FIELD("Transmit state", "%s", status->m_uiStatusTx ? "Active" : "Inactive");
    PRINT_FIELD("Verification enabled", "%s", YesNo(!status->m_uiVerifyDisableTx));
    PrintNamedValue("Verification state", status->m_eVerifyStatus, verificationStates,
                    sizeof(verificationStates) / sizeof(verificationStates[0]));
    PRINT_FIELD("Verification interval", "%" PRIu32 " ms", status->m_uiVerifyTimeMs);
    if (status->m_uiAddFragSize <= 3) {
        PRINT_FIELD("Min. non-final fragment", "%" PRIu32 " bytes",
                    (status->m_uiAddFragSize + 1) * UINT32_C(64));
    } else {
        PRINT_FIELD("Min. non-final fragment", "Unknown (%" PRIu32 ")", status->m_uiAddFragSize);
    }
    PRINT_FIELD("Frame assembly errors", "%" PRIu32, status->m_uiFrameAssemblyErrorCount);
    PRINT_FIELD("Frame SMD errors", "%" PRIu32, status->m_uiFrameSmdErrorCount);
    PRINT_FIELD("Frames reassembled", "%" PRIu32, status->m_uiFrameAssemblyOkCount);
    PRINT_FIELD("Fragments received", "%" PRIu32, status->m_uiFragCountRx);
    PRINT_FIELD("Fragments transmitted", "%" PRIu32, status->m_uiFragCountTx);
    PRINT_FIELD("Hold events", "%" PRIu32, status->m_uiHoldCount);
}

int32_t DP_TSN_PSFP_StreamFilter_StatusPrint(uint8_t port, const S_DP_TSN_PSFP_StreamFilterStatus_t *status)
{
    PrintHeading("PSFP Stream Filter Status");
    PRINT_FIELD("Port", "%u", (unsigned)port);
    if (status == NULL) {
        PRINT_FIELD("Filter status", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }

    PRINT_FIELD("Filter index", "%u", (unsigned)status->m_ucStreamFilterIndex);

    PRINT_FIELD("Stream handle", "%" PRIu32, status->m_uiStreamHandle);
    PRINT_FIELD("Priority", "%" PRIu32, status->m_uiPriority);
    PRINT_FIELD("Maximum SDU", "%" PRIu32 " bytes", status->m_uiMaxSduSize);
    PRINT_FIELD("Oversize blocking", "%s", status->m_ucOversizeBlockEnabled ? "Enabled" : "Disabled");
    PrintOptionalIndex("Stream gate reference", status->m_ucStreamGateRef, status->m_ucStreamGateRef != UINT8_MAX);
    PrintOptionalIndex("Flow meter reference", status->m_ucFlowMeterRef, status->m_ucFlowMeterRef != UINT8_MAX);
    PRINT_FIELD("Valid", "%s", YesNo(status->m_ucValid));
    PRINT_FIELD("Blocked", "%s", YesNo(status->m_ucBlocked));
    return DP_SUCCESS;
}

int32_t DP_TSN_Stream_StatusPrint(uint16_t lookupIndex, const S_DP_TSN_StreamStatus_t *status)
{
    PrintHeading("802.1Qcc Stream Lookup Status");
    PRINT_FIELD("Stream lookup index", "%u", (unsigned)lookupIndex);

    if (status == NULL) {
        PRINT_FIELD("Lookup status", "%s", "Unavailable");
        return DP_TSN_PARAM_ERROR;
    }

    PRINT_FIELD("Egress port map", "0x%02X", (unsigned)status->m_ucEgressPortMap);
    PRINT_FIELD("Cut-through forwarding", "%s", status->m_ucCutThrough ? "Enabled" : "Disabled");
    PrintOptionalIndex("Receive filter index", status->m_iReceiveFilterIndex, status->m_ucReceiveFilterValid);
    PrintOptionalIndex("Transmit filter index", status->m_iTransmitFilterIndex, status->m_ucTransmitFilterValid);
    PrintOptionalIndex("Sequence operation index", status->m_iSequenceIndex, status->m_ucSequenceValid);
    return DP_SUCCESS;
}
