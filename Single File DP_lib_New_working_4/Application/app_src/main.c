#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#include "DP_TSN_lib.h"
#include "DP_TSN_status.h"
#include "DP_TSN_JsonConfigLoader.h"


#define FRER_INVALID_STREAM_ID UINT32_C(0)

typedef struct {
    uint32_t streamId;
    S_DP_TSN_FrerStreamData data;
} DP_TSN_FrerStream_t;

static volatile sig_atomic_t stopSignal;

static uint8_t numberOfRules;
static uint8_t schedGatePortMask;
static int vlanCount;
static int frerCount;
static int preemptionCount;

static S_DP_TSN_Init_t DP_TSN_Config;
static S_DP_TSN_PtpConfig ptpConfig;
static S_DP_TSN_VlanConfig VlanConfigs[DP_TSN_MAX_JSON_VLANS];
static S_DP_TSN_FrerConfig *FrerConfig;
static DP_TSN_FrerStream_t *FrerStreams;
static S_DP_TSN_FRER_UnicastMulticast_Rule arrSUnicastMulticastRules[DP_TSN_MAX_PORTS];
static S_DP_TSN_PreemptionConfig_t PreemptionConfigs[DP_TSN_MAX_PORTS];
static S_DP_TSN_Sched_Gate_Params_t SchedGateConfigs[DP_TSN_MAX_PORTS];

static int32_t DP_Load_json_config(const char *path);
static int signal_setup(void);
static bool read_line(char *line, int size);
static bool read_ptp_index(uint32_t *instance);

static void free_frer_config(void)
{
    free(FrerConfig);
    free(FrerStreams);
    FrerConfig = NULL;
    FrerStreams = NULL;
    frerCount = 0;
}

static void print_firmware_status(uint8_t status)
{
    if (status == DP_TSN_STATUS_FW_IMAGE_BIN_TRANSFERED)
        memset(FrerStreams, 0, (size_t)frerCount * sizeof(*FrerStreams));

    DP_TSN_FirmwareStatusPrint(status);
}

int main(int argc, char **argv)
{
    if (argc > 2)
    {
        fprintf(stderr, "Usage: %s [config.json]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (DP_Load_json_config(argc == 2 ? argv[1] : "config.json") != DP_TSN_OK)
        return EXIT_FAILURE;

    if (signal_setup() != 0)
    {
        perror("sigaction");
        free_frer_config();
        return EXIT_FAILURE;
    }

    int32_t rv = DP_TSN_Init(&DP_TSN_Config);
    if (rv != DP_TSN_OK)
    {
        fprintf(stderr, "TSN initialization failed (%" PRId32 ")\n", rv);
        free_frer_config();
        return EXIT_FAILURE;
    }

    printf("TSN initialization succeeded\n");
    printf("Press Ctrl+C to exit or Ctrl+\\ to reset and exit.\n");

    bool ptpConfigured = false;
    uint32_t ptpIdx = 0;
    uint64_t nextFrerStreamId = 1U;
    const char whitespace[] = " \t\r\v\f";
    char input[64];
    char *end;

    while (!stopSignal)
    {
        printf("\n====================================\n"
               "        DP TSN API TEST MENU        \n"
               "====================================\n"
               " SWITCH AND PORTS\n"
               " [ 1] Switch Status\n"
               " [ 2] Port Status\n"
               " [ 3] Port Link State\n"
               "\n"
               " VLAN\n"
               " [ 4] VLAN Status\n"
               " [ 5] VLAN Setup\n"
               " [ 6] VLAN Reset\n"
               "\n"
               " PTP AND PPS\n"
               " [ 7] PTP Status\n"
               " [ 8] Switch Time\n"
               " [ 9] PTP Setup\n"
               " [10] PPS Setup\n"
               " [11] PTP Diagnostic Pulse\n"
               " [12] PTP DeInit\n"
               "\n"
               " FRER\n"
               " [13] FRER Status/Test\n"
               " [14] FRER Setup\n"
               " [15] Remove FRER Stream\n"
               "\n"
               " FRAME PREEMPTION\n"
               " [16] Preemption Status\n"
               " [17] Preemption Setup\n"
               " [18] Disable Preemption\n"
               "\n"
               " SCHEDULED TRAFFIC (TAS / Qbv)\n"
               " [19] TAS Status\n"
               " [20] Gate Time\n"
               " [21] TAS Setup\n"
               " [22] Disable Scheduled Traffic\n"
               "\n"
               " FIRMWARE\n"
               " [23] Firmware Upload from BIN\n"
               " [24] Firmware Upload from Array\n"
               "\n"
               " [ 0] Exit\n"
               "====================================\n"
               " Select Option: ");
        if (!read_line(input, sizeof(input)))
            break;
        unsigned long long choice = strtoull(input, &end, 10);
        if (end == input || end[strspn(end, whitespace)] || strpbrk(input, "+-") || choice > 24)
        {
            printf("Invalid option. Please select 0-24.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            S_DP_TSN_AppInfo_t appInfo = {0};
            rv = DP_TSN_GetFirmwareVersion(&appInfo);
            if (rv == DP_TSN_OK)
                DP_TSN_APP_StatusPrint(&appInfo);
            else
                printf("ERROR: Failed to read switch status (%" PRId32 ")\n", rv);
            break;
        }

        case 2:
            for (DP_TSN_mac_t port = DP_TSN_macPort0; port <= DP_TSN_macPort5; ++port)
            {
                S_DP_TSN_PortStatistic_t stats;
                rv = DP_TSN_GetPortStatus(port, &stats);
                if (rv == DP_TSN_OK)
                    DP_TSN_Port_StatusPrint(port, &stats);
                else
                    printf("ERROR: Port %d counters unavailable (%" PRId32 ")\n",
                           (int)port - DP_TSN_macPort0, rv);
            }
            break;

        case 3:
            puts("\n--- PORT LINK STATE ---");
            for (uint8_t port = 0; port < DP_TSN_MAX_PORTS; ++port)
            {
                int32_t state = DP_TSN_GetLinkState(port);
                if (state == 0 || state == 1)
                    printf("Port %u: %s\n", port, state == 1 ? "Up" : "Down");
                else
                    printf("Port %u: Link state unavailable (%" PRId32 ")\n", port, state);
            }
            break;

        case 4:
            printf("\n--- VLAN STATUS ---\n");
            if (vlanCount == 0)
                printf("No VLANs configured in JSON.\n");
            for (int vlan = 0; vlan < vlanCount; ++vlan)
            {
                uint16_t vlanId = VlanConfigs[vlan].m_usVlanId;
                for (int port = 0; port < DP_TSN_MAX_PORTS; ++port)
                {
                    DP_TSN_mac_t mac = DP_TSN_macPort0 + port;
                    S_DP_TSN_Vlan_Status_t status = {
                        .mode_rv = DP_TSN_PARAM_ERROR,
                        .type_rv = DP_TSN_PARAM_ERROR};
                    rv = DP_TSN_GetVlanStatus(mac, vlanId, &status);
                    if (rv != DP_TSN_OK)
                        printf("ERROR: VLAN %u status on port %d (%" PRId32 ")\n",
                               vlanId, port, rv);
                    DP_TSN_Print_VlanStatus(mac, vlanId, &status);
                }
            }
            break;

        case 5:
            printf("\n--- VLAN SETUP ---\n");
            if (vlanCount == 0)
                printf("No VLANs configured in JSON.\n");
            for (int i = 0; i < vlanCount; ++i)
            {
                const S_DP_TSN_VlanConfig *config = &VlanConfigs[i];
                rv = DP_TSN_SetVlanMode(config->m_usVlanId, config->m_usPortMap);
                if (rv == DP_TSN_OK)
                    printf("SUCCESS: VLAN %u configured\n", config->m_usVlanId);
                else
                    printf("ERROR: VLAN %u configuration failed (%" PRId32 ")\n",
                           config->m_usVlanId, rv);
            }
            break;

        case 6:
            printf("\n--- VLAN RESET ---\n");
            for (int i = 0; i < DP_TSN_MAX_PORTS; ++i)
            {
                if (DP_TSN_ResetVlanPort(DP_TSN_macPort0 + i) == DP_TSN_OK)
                    printf("Port [%d]: VLAN reset OK\n", i);
                else
                    printf("Port [%d]: VLAN reset FAILED\n", i);
            }
            break;

        case 7:
        {
            uint32_t instanceCount;
            rv = DP_TSN_PTP_GetInstanceCount(&instanceCount);
            if (rv == DP_TSN_OK)
            {
                printf("PTP instances: %" PRIu32 "\n", instanceCount);
                if (instanceCount == 0)
                    break;
            }

            S_DP_TSN_PtpStatusReport ptpReport = {0};
            uint32_t instance = ptpConfigured ? ptpIdx : 0;
            rv = DP_TSN_PTP_Status(instance, &ptpReport);
            if (rv == DP_TSN_OK)
                DP_TSN_PTP_StatusPrint(&ptpReport);
            else
                printf("ERROR: PTP status unavailable for instance %" PRIu32 " (%" PRId32 ")\n",
                       instance, rv);
            break;
        }

        case 8:
        {
            puts("\n--- SWITCH TIME ---");
            puts("Enter the PTP instance index to read its time:");
            uint32_t instance;
            if (!read_ptp_index(&instance))
                break;

            S_DP_TSN_SwitchTime_t time;
            rv = DP_TSN_PTP_GetSwitchTime(instance, &time);
            if (rv != DP_TSN_OK)
                printf("ERROR: PTP instance %" PRIu32 " time unavailable (%" PRId32 ")\n", instance, rv);
            else
                DP_TSN_PTP_Time_StatusPrintWithIndex(instance, &time);
            break;
        }

        case 9:
        {
            printf("\n--- PTP SETUP ---\n");
            if (ptpConfigured)
            {
                printf("PTP instance %" PRIu32 " is already initialized.\n", ptpIdx);
                break;
            }
            rv = DP_TSN_PTP_Init(&ptpConfig, &ptpIdx);
            if (rv == DP_TSN_OK)
            {
                ptpConfigured = true;
                printf("SUCCESS: PTP initialized (instance %" PRIu32 ")\n", ptpIdx);
            }
            else
            {
                printf("ERROR: PTP init failed (%" PRId32 ")\n", rv);
            }
            break;
        }

        case 10:
            printf("\n--- PPS SETUP ---\n");
            if (DP_TSN_PPS_InputCapture_Init(DP_gpio7) != DP_TSN_OK)
            {
                printf("ERROR: PPS init failed\n");
                break;
            }
            printf("SUCCESS: PPS input capture initialized\n");
            rv = DP_TSN_PPS_Timer_Event_Register(DP_TSN_PPS_Timer_eventCb);
            if (rv >= 0)
                printf("SUCCESS: PPS callback registered (handle %" PRId32 ")\n", rv);
            else
                printf("ERROR: PPS callback registration failed (%" PRId32 ")\n", rv);
            break;

        case 11:
        {
            printf("\n--- PTP DIAGNOSTIC PULSE ---\n"
                   " [1] Enable\n"
                   " [2] Disable\n"
                   " Select: ");
            if (!read_line(input, sizeof(input)))
                break;
            unsigned long long option = strtoull(input, &end, 10);
            if (option < 1 || option > 2 || end[strspn(end, whitespace)] || strpbrk(input, "+-"))
            {
                printf("Invalid option. Please select 1 or 2.\n");
                break;
            }
            rv = option == 1 ? DP_TSN_PTP_DiagnosticPulse_Enable()
                             : DP_TSN_PTP_DiagnosticPulse_Disable();
            if (rv == DP_TSN_OK)
                printf("SUCCESS: Diagnostic pulse %s\n", option == 1 ? "enabled" : "disabled");
            else
                printf("ERROR: Diagnostic pulse update failed (%" PRId32 ")\n", rv);
            break;
        }

        case 12:
        {
            puts("\n--- PTP DEINIT ---");
            puts("Enter the PTP instance index to deinitialize.");
            uint32_t instance;
            if (!read_ptp_index(&instance))
                break;

            if (DP_TSN_PTP_DeInit(instance) == DP_TSN_OK)
            {
                if (instance == ptpIdx)
                    ptpConfigured = false;
                printf("SUCCESS: PTP instance %" PRIu32 " deinitialized\n", instance);
            }
            else
            {
                printf("ERROR: PTP deinit failed (instance %" PRIu32 ")\n", instance);
            }
            break;
        }

        case 13:
        {
            bool listenerFound = false;
            for (int node = 0; node < frerCount; ++node)
            {
                const DP_TSN_FrerStream_t *stream = &FrerStreams[node];
                if (stream->streamId == FRER_INVALID_STREAM_ID || stream->data.StreamIndex < 0 ||
                    FrerConfig[node].m_uiNodeType == DP_TSN_FRER_NODE_TALKER)
                    continue;

                listenerFound = true;
                S_DP_TSN_FRER_Status status = {0};
                printf("\nFRER stream ID %" PRIu32 ", recovery index %" PRId32 "\n",
                       stream->streamId, stream->data.StreamIndex);
                rv = DP_TSN_FRER_Status((uint32_t)stream->data.StreamIndex, &status);
                if (rv != DP_TSN_OK)
                    printf("ERROR: FRER status read failed (%" PRId32 ")\n", rv);
                DP_TSN_FRER_StatusPrint(&status);
            }
            if (!listenerFound)
                printf("No active FRER recovery streams. Run option 14 first.\n");
            break;
        }

        case 14:
        {
            printf("\n--- FRER SETUP ---\n");
            bool active = false;
            for (int i = 0; i < frerCount; ++i)
                active |= FrerStreams[i].streamId != FRER_INVALID_STREAM_ID;
            if (active)
            {
                printf("FRER streams are already active. Run option 15 before setup.\n");
                break;
            }
            if (nextFrerStreamId + (uint32_t)frerCount - 1U > UINT32_MAX)
            {
                printf("ERROR: FRER stream IDs exhausted\n");
                break;
            }
            S_DP_TSN_FrerStreamData *configured = calloc((size_t)frerCount, sizeof(*configured));
            if (configured == NULL)
            {
                printf("ERROR: Unable to allocate FRER setup results\n");
                break;
            }

            if (numberOfRules > 0 &&
                DP_TSN_FRER_UnicastMulticast(arrSUnicastMulticastRules, numberOfRules) != DP_TSN_OK)
            {
                printf("ERROR: FRER topology configuration failed\n");
                free(configured);
                break;
            }

            rv = DP_TSN_FRER_Init(FrerConfig, (uint32_t)frerCount, configured);
            for (int i = 0; i < frerCount; ++i)
            {
                if (configured[i].StreamIndex < 0)
                    continue;

                DP_TSN_FrerStream_t *stream = &FrerStreams[i];
                stream->streamId = (uint32_t)nextFrerStreamId++;
                stream->data = configured[i];
                printf("FRER node %d: stream ID %" PRIu32 ", hardware index %" PRId32 "\n",
                       i + 1, stream->streamId, stream->data.StreamIndex);
            }
            free(configured);
            if (rv == DP_TSN_OK)
                printf("SUCCESS: FRER configured\n");
            else
                printf("ERROR: FRER init failed (%" PRId32 "). Use option 15 to remove any active streams.\n", rv);
            break;
        }

        case 15:
        {
            printf("\n--- REMOVE FRER STREAM ---\n"
                   " [1] Remove one stream by ID\n"
                   " [2] Remove all streams\n"
                   " Select: ");
            if (!read_line(input, sizeof(input)))
                break;
            unsigned long long option = strtoull(input, &end, 10);
            if (option < 1 || option > 2 || end[strspn(end, whitespace)] || strpbrk(input, "+-"))
            {
                puts("Invalid option. Please select 1 or 2.");
                break;
            }

            bool removeAll = option == 2;
            unsigned long long selectedId = FRER_INVALID_STREAM_ID;
            if (!removeAll)
            {
                printf("Enter the FRER stream ID to remove: ");
                if (!read_line(input, sizeof(input)))
                    break;
                selectedId = strtoull(input, &end, 10);
                if (end == input || end[strspn(end, whitespace)] || strpbrk(input, "+-") ||
                    selectedId == FRER_INVALID_STREAM_ID || selectedId > UINT32_MAX)
                {
                    puts("ERROR: Invalid FRER stream ID");
                    break;
                }
            }

            bool found = false;
            for (int i = 0; i < frerCount; ++i)
            {
                DP_TSN_FrerStream_t *stream = &FrerStreams[i];
                uint32_t streamId = stream->streamId;
                if (streamId == FRER_INVALID_STREAM_ID ||
                    (!removeAll && selectedId != streamId))
                    continue;

                found = true;
                rv = DP_TSN_FRER_Remove(&stream->data);
                if (rv == DP_TSN_OK)
                {
                    stream->streamId = FRER_INVALID_STREAM_ID;
                    printf("SUCCESS: FRER stream %" PRIu32 " removed\n", streamId);
                }
                else
                {
                    printf("ERROR: FRER stream %" PRIu32 " removal failed (%" PRId32 ")\n",
                           streamId, rv);
                }
            }
            if (!found)
                printf("No matching FRER streams are active.\n");
            break;
        }

        case 16:
            printf("\n--- PREEMPTION STATUS ---\n");
            for (int port = 0; port < DP_TSN_MAX_PORTS; ++port)
            {
                DP_TSN_mac_t mac = DP_TSN_macPort0 + port;
                S_DP_TSN_PreemptionStatus_t status;
                rv = DP_TSN_Get_PreemptionStatus(mac, &status);
                if (rv == DP_TSN_OK)
                    DP_TSN_Preemption_StatusPrint(mac, &status);
                else
                    printf("ERROR: Port %d preemption status unavailable (%" PRId32 ")\n", port, rv);
            }
            break;

        case 17:
            printf("\n--- PREEMPTION SETUP ---\n");
            if (preemptionCount == 0)
                printf("No preemption ports configured in JSON.\n");
            else if (DP_TSN_Set_Preemption(PreemptionConfigs) == DP_TSN_OK)
                printf("SUCCESS: Preemption configured\n");
            else
                printf("ERROR: Preemption config failed\n");
            break;

        case 18:
        {
            printf("\n--- DISABLE PREEMPTION ---\n"
                   "Enter MAC port (1-%d): ",
                   DP_TSN_MAX_PORTS);
            if (!read_line(input, sizeof(input)))
                break;
            unsigned long long port = strtoull(input, &end, 10);
            if (end == input || end[strspn(end, whitespace)] || strpbrk(input, "+-") ||
                port < 1 || port > DP_TSN_MAX_PORTS)
            {
                printf("ERROR: Invalid MAC port\n");
                break;
            }
            if (DP_TSN_Disable_Preemption((DP_TSN_mac_t)port) == DP_TSN_OK)
                printf("SUCCESS: Preemption disabled on MAC port %llu\n", port);
            else
                printf("ERROR: Failed to disable preemption on MAC port %llu\n", port);
            break;
        }

        case 19:
            printf("\n--- TAS STATUS ---\n");
            for (uint8_t port = 0; port < DP_TSN_MAX_PORTS; ++port)
            {
                S_DP_TSN_Sched_Gate_Operational_t status;
                rv = DP_TSN_Get_ScheduledTrafficGateOperational(port, &status);
                if (rv == DP_TSN_OK)
                    DP_TSN_Qbv_StatusPrint(port, &status);
                else
                    printf("ERROR: Port %u TAS status unavailable (%" PRId32 ")\n", port, rv);
            }
            break;

        case 20:
        {
            printf("\n--- GATE TIME (Qbv) ---\n"
                   "Enter TAS port (0-%d): ",
                   DP_TSN_MAX_PORTS - 1);
            if (!read_line(input, sizeof(input)))
                break;
            unsigned long long port = strtoull(input, &end, 10);
            if (end == input || end[strspn(end, whitespace)] || strpbrk(input, "+-") ||
                port >= DP_TSN_MAX_PORTS)
            {
                printf("ERROR: Invalid TAS port\n");
                break;
            }

            uint64_t seconds;
            uint32_t nanoseconds;
            rv = DP_TSN_GetGateTime((uint8_t)port, &seconds, &nanoseconds);
            if (rv == DP_TSN_OK)
                DP_TSN_Qbv_Time_StatusPrint((uint8_t)port, seconds, nanoseconds);
            else
                printf("ERROR: TAS port %llu gate time unavailable (%" PRId32 ")\n", port, rv);
            break;
        }

        case 21:
            printf("\n--- TAS SETUP ---\n");
            if (schedGatePortMask == 0)
                printf("No scheduled traffic config loaded.\n");
            for (uint8_t port = 0; port < DP_TSN_MAX_PORTS; ++port)
            {
                if (!(schedGatePortMask & (1U << port)))
                    continue;
                const S_DP_TSN_Sched_Gate_Params_t *config = &SchedGateConfigs[port];
                if (DP_TSN_Set_ScheduledTrafficGateParams(port, config) == DP_TSN_OK)
                    printf("SUCCESS: TAS gate params set (Port %u)\n", port);
                else
                    printf("FAILED: TAS gate params (Port %u)\n", port);
            }
            break;

        case 22:
        {
            printf("\n--- DISABLE SCHEDULED TRAFFIC (TAS) ---\n"
                   "Enter TAS port (0-%d): ",
                   DP_TSN_MAX_PORTS - 1);
            if (!read_line(input, sizeof(input)))
                break;
            unsigned long long port = strtoull(input, &end, 10);
            if (end == input || end[strspn(end, whitespace)] || strpbrk(input, "+-") ||
                port >= DP_TSN_MAX_PORTS)
            {
                printf("ERROR: Invalid TAS port\n");
                break;
            }
            if (DP_TSN_Disable_ScheduledTraffic((uint8_t)port) == DP_TSN_OK)
                printf("SUCCESS: Scheduled traffic disabled on TAS port %llu\n", port);
            else
                printf("ERROR: Failed to disable scheduled traffic on TAS port %llu\n", port);
            break;
        }

        case 23:
        case 24:
            if (choice == 23)
            {
                char path[4096];
                printf("Enter firmware file path: ");
                if (!read_line(path, sizeof(path)))
                    break;
                if (path[0] == '\0')
                {
                    puts("ERROR: Enter a firmware file path.");
                    break;
                }
                rv = DP_TSN_UploadFirmwareFromBin(DP_TSN_Config.iInterfaceId, path, print_firmware_status);
            }
            else
            {
                rv = DP_TSN_ImageLoaderSingleblock_Array(print_firmware_status);
            }
            if (rv == DP_TSN_OK)
                ptpConfigured = false;
            else
                DP_TSN_FirmwareStatusPrint(DP_TSN_FirmwareResultStatus(rv));
            break;

        case 0:
            break;
        }

        if (choice == 0 || feof(stdin) || ferror(stdin))
            break;
    }

    int exitStatus = EXIT_SUCCESS;
    if (ferror(stdin) && !stopSignal)
    {
        perror("Reading menu input");
        exitStatus = EXIT_FAILURE;
    }
    if (stopSignal == SIGQUIT)
    {
        rv = DP_TSN_Reset();
        if (rv == DP_TSN_OK)
            printf("\nSwitch reset succeeded\n");
        else
        {
            fprintf(stderr, "\nSwitch reset failed (%" PRId32 ")\n", rv);
            exitStatus = EXIT_FAILURE;
        }
    }

    if (ptpConfigured && stopSignal != SIGQUIT)
    {
        rv = DP_TSN_PTP_DeInit(ptpIdx);
        if (rv != DP_TSN_OK)
        {
            fprintf(stderr, "PTP deinitialization failed (%" PRId32 ")\n", rv);
            exitStatus = EXIT_FAILURE;
        }
    }

    rv = DP_TSN_DeInit(&DP_TSN_Config);
    if (rv != DP_TSN_OK)
    {
        fprintf(stderr, "TSN deinitialization failed (%" PRId32 ")\n", rv);
        exitStatus = EXIT_FAILURE;
    }
    free_frer_config();
    return exitStatus;
}

static int32_t DP_Load_json_config(const char *path)
{
    char *buffer = NULL;
    if (read_file(path, &buffer) != DP_TSN_OK)
    {
        fprintf(stderr, "Failed to read configuration file %s\n", path);
        return DP_TSN_ERROR;
    }

    cJSON *root = cJSON_ParseWithOpts(buffer, NULL, true);
    free(buffer);

    const char *failedSection = NULL;
    const cJSON *frer = cJSON_GetObjectItem(root, "frer");

    if (!cJSON_IsObject(root))
        failedSection = "JSON object";
    else if (DP_TSN_GetJsonRootConfig(root, &DP_TSN_Config) != DP_TSN_OK)
        failedSection = "switch";
    else if (DP_TSN_GetJsonPTPConfig(root, &ptpConfig) != DP_TSN_OK)
        failedSection = "PTP";
    else if (cJSON_GetObjectItem(root, "vlanConfig") != NULL &&
             DP_TSN_GetJsonVlanConfig(root, VlanConfigs, &vlanCount) != DP_TSN_OK)
        failedSection = "VLAN";
    else if (!cJSON_IsArray(frer) || cJSON_GetArraySize(frer) <= 0)
        failedSection = "FRER (at least one node required)";
    else if (DP_TSN_GetJsonUniCastMultiCastConfig(root, arrSUnicastMulticastRules, &numberOfRules) != DP_TSN_OK)
        failedSection = "FRER topology";
    else if (DP_TSN_GetJsonPreemptionConfig(root, PreemptionConfigs, &preemptionCount) != DP_TSN_OK)
        failedSection = "preemption";
    else if (DP_TSN_LoadJsonSchedGatePorts(root, SchedGateConfigs, &schedGatePortMask) != DP_TSN_OK)
        failedSection = "scheduled traffic";
    else if (cJSON_GetObjectItem(root, "vlanConfig") == NULL)
    {
        /* Preserve the original menu defaults for configurations without a VLAN section. */
        VlanConfigs[0] = (S_DP_TSN_VlanConfig){.m_usVlanId = 100, .m_usPortMap = 0x0FFF};
        vlanCount = 1;
    }

    if (failedSection == NULL)
    {
        size_t nodeCount = (size_t)cJSON_GetArraySize(frer);
        FrerConfig = calloc(nodeCount, sizeof(*FrerConfig));
        FrerStreams = calloc(nodeCount, sizeof(*FrerStreams));
        if (FrerConfig == NULL || FrerStreams == NULL)
        {
            fputs("Unable to allocate FRER configuration and stream records\n", stderr);
            free_frer_config();
            cJSON_Delete(root);
            return DP_TSN_MEMORY_ERROR;
        }
        if (DP_TSN_GetJsonFRERConfig(root, FrerConfig, nodeCount, &frerCount) != DP_TSN_OK)
        {
            free_frer_config();
            failedSection = "FRER";
        }
    }

    cJSON_Delete(root);
    if (failedSection != NULL)
    {
        fprintf(stderr, "Invalid %s configuration in %s\n", failedSection, path);
        return DP_TSN_ERROR;
    }
    return DP_TSN_OK;
}

static void handle_stop_signal(int signalNumber)
{
    stopSignal = signalNumber;
}

static int signal_setup(void)
{
    struct sigaction action = {0};
    action.sa_handler = handle_stop_signal;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGINT, &action, NULL) != 0)
        return -1;
    return sigaction(SIGQUIT, &action, NULL);
}


static bool read_line(char *line, int size)
{
    fflush(stdout);
    if (stopSignal || fgets(line, size, stdin) == NULL)
        return false;

    size_t length = strcspn(line, "\n");
    if (length == (size_t)size - 1)
    {
        int ch = getchar();
        if (ch != '\n' && ch != EOF)
        {
            /* Discard an overlong line so it cannot become another menu choice. */
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            length = 0;
        }
    }

    if (length > 0 && line[length - 1] == '\r')
        --length;
    line[length] = '\0';
    return !stopSignal;
}

static bool read_ptp_index(uint32_t *instance)
{
    char input[64];
    char *end;

    if (!read_line(input, sizeof(input)))
        return false;

    unsigned long long index = strtoull(input, &end, 10);
    if (end == input || end[strspn(end, " \t\r\v\f")] ||
        strpbrk(input, "+-") || index > UINT32_MAX)
    {
        puts("ERROR: Invalid instance index");
        return false;
    }

    *instance = (uint32_t)index;
    return true;
}
