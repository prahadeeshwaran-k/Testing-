/* ADIN6310 switch bring-up for the PPC board. */

#include <vxWorks.h>

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <selectLib.h>
#include <sysLib.h>
#include <taskLib.h>
#include <tickLib.h>
#include <unistd.h>

#include "../h/ccCodes.h"
#include "../h/ccPortInterface.h"
#include "../h/ccSwitch.h"
#include "../h/ccTimeSynchronization.h"

/* VxWorks kernel application entry point. Run after VxBus attaches. */
int main(void)
{
    static uint32_t spiInterfaceId = CC_MAX_HW_INTERFACES;
    static sesID_t switchId = INVALID_CC_DEVICE_ID;
    static bool switchReady;
    static uint32_t ptpInstance = UINT32_MAX;
    static bool ptpConfigured;
    static const CC_portInit_t portConfiguration[] = {
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_LOW, CC_phyUnmanaged, {true, CC_PHY_PULLUP_INTERNAL, 0, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_HIGH, CC_phyADIN1300, {true, CC_PHY_PULLUP_INTERNAL, 1, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_sgmiiMode, {CC_DISABLE_DELAY, CC_ENABLE_DELAY, CC_CLK_INTERNAL},  CC_LINK_ACTIVE_LOW, CC_phyUnmanaged, {false, CC_PHY_PULLUP_INTERNAL, 2, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_sgmiiMode, {CC_DISABLE_DELAY, CC_ENABLE_DELAY, CC_CLK_INTERNAL},  CC_LINK_ACTIVE_LOW, CC_phyUnmanaged, {false, CC_PHY_PULLUP_INTERNAL, 4, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_HIGH, CC_phyADIN1300, {true, CC_PHY_PULLUP_INTERNAL, 8, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_HIGH, CC_phyADIN1300, {true, CC_PHY_PULLUP_INTERNAL, 9, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
    };
    enum { PORT_COUNT = sizeof(portConfiguration) / sizeof(portConfiguration[0]) };
    /* Link ports in Untitled Folder/config.h are numbered from 1. */
    uint16_t ptpLinkPorts[] = {2, 6};
    enum {
        PTP_PORT_COUNT = sizeof(ptpLinkPorts) / sizeof(ptpLinkPorts[0]),
        PTP_DOMAIN = 0,
        PTP_PRIORITY = 200,
        PTP_INTERVAL_SCALE = 65536,
    };
    uint8_t switchMac[CC_MAC_ADDR_BYTES] = {0x7A, 0xC6, 0xBB, 0x11, 0x11, 0x11};
    CC_driverFunctions_t spiDriver = {
        .init_p = CCPortSpiInit,
        .release_p = CCPortSpiRelease,
        .sendMessage_p = CCPortSpiSendMessage,
    };
    const int inputFd = fileno(stdin);
    const int ticksPerSecond = sysClkRateGet();
    int32_t status;

    if (inputFd < 0 || inputFd >= FD_SETSIZE || ticksPerSecond <= 0) {
        puts("Switch menu requires a console and a running system clock");
        return CC_ERROR;
    }

    if (spiInterfaceId == CC_MAX_HW_INTERFACES) {
        status = CCInit();
        if (status != CC_OK) {
            printf("CCInit failed (%d)\n", (int)status);
            return status;
        }

        /* VxWorks uses the SPI device and GPIO configured by the driver. */
        status = CCAddHwInterface(NULL, &spiDriver, &spiInterfaceId);
        if (status != CC_OK) {
            printf("CCAddHwInterface failed (%d)\n", (int)status);
            return status;
        }
    }

    while (true) {
        char choice = '\0';
        char key;
        ssize_t count;

        if (switchId == INVALID_CC_DEVICE_ID) {
            sesID_t deviceId;

            /* CCAddDevice also performs the driver's firmware check. */
            status = CCAddDevice(spiInterfaceId, switchMac, &deviceId);
            if (status != CC_OK) {
                printf("CCAddDevice failed (%d)\n", (int)status);
                return status;
            }
            switchId = deviceId;
        }

        if (!switchReady) {
            status = CCMxInitializePorts(switchId, PORT_COUNT, portConfiguration);
            if (status != CC_OK) {
                printf("CCMxInitializePorts failed (%d)\n", (int)status);
                return status;
            }

            for (unsigned int port = 0; port < PORT_COUNT; ++port) {
                if (portConfiguration[port].phyType != CC_phyADIN1300) {
                    continue;
                }

                status = CCMxSetGpioDriveStrength(switchId, CC_portDriveStrength,
                                                 (CC_gpioSignal_t)port,
                                                 CC_driveStrengthHigh);
                if (status != CC_OK) {
                    printf("Setting drive strength for port %u failed (%d)\n",
                           port, (int)status);
                    return status;
                }
            }
            switchReady = true;
        }

        printf("\nADIN6310 menu\n"
               "1. Firmware status\n"
               "2. Port status\n"
               "3. Reset switch\n"
               "4. PTP setup\n"
               "5. PTP status\n"
               "0. Exit\n"
               "Select an option ");
        fflush(stdout);

        while ((count = read(inputFd, &key, 1)) == 1 && key != '\n') {
            if (key != '\r' && key != ' ' && key != '\t') {
                choice = choice == '\0' ? key : '?';
            }
        }
        if (count == 0) {
            return CC_OK;
        }
        if (count < 0) {
            perror("Console read failed");
            return CC_ERROR;
        }

        switch (choice) {
        case '1': {
            CC_appInfo_t appInfo = {0};

            printf("\nFirmware details\n");
            status = CCMxGetFirmwareInfo(switchId, &appInfo, sizeof(appInfo));
            if (status == CC_OK) {
                /* The firmware returns the structure as raw little-endian bytes. */
                printf("App info version  %" PRIu32 "\n", (uint32_t)_SWAP32(appInfo.appInfoVersion));
                printf("Build number      %" PRIu32 "\n", (uint32_t)_SWAP32(appInfo.buildNumber));
                printf("Name              %.*s\n", CC_NAME_MAX_LEN, appInfo.name);
                printf("Part number       %.*s\n", CC_PART_NUMBER_LEN, appInfo.partNum);
                printf("Version           %.*s\n", CC_VERSION_MAX_LEN, appInfo.version);
            } else {
                printf("CCMxGetFirmwareInfo failed (%d)\n", (int)status);
            }
            break;
        }

        case '2':
            printf("\nSwitch status\n");
            printf("ADIN6310 initialized (%d ports)\n", PORT_COUNT);
            for (unsigned int port = 0; port < PORT_COUNT; ++port) {
                status = CCMxGetLinkState(switchId, (CC_mac_t)(CC_macPort0 + port));
                if (status == 0 || status == 1) {
                    printf("Port %u link %s\n", port, status == 1 ? "up" : "down");
                } else {
                    printf("Port %u link status unavailable (%d)\n", port, (int)status);
                }
            }

            puts("Press Enter to return to the menu");
            while (true) {
                const unsigned long startTick = tickGet();
                fd_set readFds;

                printf("\n--- Port Statistics ---\n");
                printf("%-4s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-11s | %-11s\n",
                       "Port", "RxBytes", "TxBytes", "RxUni", "TxUni", "RxBcast", "TxBcast",
                       "RxMulti", "TxMulti", "RxErr", "TxErr");
                puts("-----+------------+------------+------------+------------+------------+"
                     "------------+------------+------------+-------------+------------");

                for (unsigned int port = 0; port < PORT_COUNT; ++port) {
                    CC_statistic_t portStats = {0};
                    const CC_mac_t mac = (CC_mac_t)(CC_macPort0 + port);

                    status = CCMxGetStatistics(switchId, mac, &portStats, sizeof(portStats));
                    if (status != CC_OK) {
                        printf("%-4u | Statistics unavailable (%d)\n", port, (int)status);
                        continue;
                    }

                    /* The RPC copies the little-endian counters directly into portStats. */
                    const uint64_t rxErrors = (uint64_t)_SWAP32(portStats.rxAlignError) +
                        _SWAP32(portStats.rxFcsError) + _SWAP32(portStats.rxLargeError) +
                        _SWAP32(portStats.rxMacError);
                    const uint64_t txErrors = (uint64_t)_SWAP32(portStats.txSingleColl) +
                        _SWAP32(portStats.txMultiColl) + _SWAP32(portStats.txExcessColl) +
                        _SWAP32(portStats.txLateColl) + _SWAP32(portStats.txDeferred) +
                        _SWAP32(portStats.txMacError);

                    printf("%-4u | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32
                           " | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32
                           " | %-11" PRIu64 " | %-11" PRIu64 "\n",
                           port, (uint32_t)_SWAP32(portStats.rxByte), (uint32_t)_SWAP32(portStats.txByte),
                           (uint32_t)_SWAP32(portStats.rxUnicast), (uint32_t)_SWAP32(portStats.txUnicast),
                           (uint32_t)_SWAP32(portStats.rxBroadcast), (uint32_t)_SWAP32(portStats.txBroadcast),
                           (uint32_t)_SWAP32(portStats.rxMulticast), (uint32_t)_SWAP32(portStats.txMulticast),
                           rxErrors, txErrors);
                }

                const unsigned long elapsedTicks = tickGet() - startTick;
                const int delayTicks = elapsedTicks < (unsigned long)ticksPerSecond
                    ? ticksPerSecond - (int)elapsedTicks : 1;
                const uint64_t delayUs = (uint64_t)delayTicks * 1000000U /
                    (unsigned int)ticksPerSecond;
                struct timeval timeout = {
                    .tv_sec = (long)(delayUs / 1000000U),
                    .tv_usec = (long)(delayUs % 1000000U),
                };

                fflush(stdout);
                FD_ZERO(&readFds);
                FD_SET(inputFd, &readFds);
                const int ready = select(inputFd + 1, &readFds, NULL, NULL, &timeout);
                if (ready == 0) {
                    continue;
                }
                if (ready < 0) {
                    perror("Console wait failed");
                    break;
                }

                do {
                    count = read(inputFd, &key, 1);
                } while (count == 1 && key != '\n');
                if (count == 0) {
                    return CC_OK;
                }
                if (count < 0) {
                    perror("Console read failed");
                    return CC_ERROR;
                }
                break;
            }
            break;

        case '3':
            status = CCMxSystemReset(switchId);
            if (status != CC_OK) {
                printf("CCMxSystemReset failed (%d)\n", (int)status);
                break;
            }

            switchReady = false;
            ptpInstance = UINT32_MAX;
            ptpConfigured = false;
            status = CCRemoveDevice(switchId);
            if (status != CC_OK && status != CC_DEVICE_NOT_INITIALIZED) {
                printf("CCRemoveDevice after reset failed (%d)\n", (int)status);
                return status;
            }
            switchId = INVALID_CC_DEVICE_ID;

            puts("Reset requested. Waiting for the switch to restart");
            fflush(stdout);
            if (taskDelay(ticksPerSecond) != OK) {
                puts("Switch restart wait failed");
                return CC_ERROR;
            }
            break;

        case '4': {
            if (ptpConfigured) {
                printf("PTP instance %" PRIu32 " is already initialized\n", ptpInstance);
                break;
            }
            if (ptpInstance != UINT32_MAX) {
                status = CCMxDeletePtpInstance(switchId, ptpInstance);
                if (status != CC_OK) {
                    printf("PTP instance cleanup failed (%" PRId32 ")\n", status);
                    break;
                }
                ptpInstance = UINT32_MAX;
            }

            status = CCMxPtpStart(switchId);
            if (status != CC_OK && status != CC_ALREADY_INITIALIZED) {
                printf("CCMxPtpStart failed (%" PRId32 ")\n", status);
                break;
            }
            TSN_ptp_init_cmlds_ds_t cmlds = {0};
            memcpy(cmlds.clock_identity, switchMac, sizeof(switchMac));
            cmlds.clock_identity[6] = 0xFF;
            cmlds.clock_identity[7] = 0xFF;
            status = CCMxInitCmlds(switchId, &cmlds);
            if (status != CC_OK) {
                printf("CCMxInitCmlds returned %" PRId32 "\n", status);
            }

            TSN_ptp_init_instance_ds_t instance = {
                .transport_type = ptp_ethernet,
                .clock_number = 0,
                .domain_number = PTP_DOMAIN,
            };
            memcpy(instance.clock_identity, switchMac, sizeof(switchMac));
            uint32_t instanceIndex;
            status = CCMxCreatePtpInstance(switchId, TSN_ptp_instance_type_ptp_relay,
                                          PTP_PORT_COUNT, ptpLinkPorts, &instance, &instanceIndex);
            if (status != CC_OK) {
                printf("CCMxCreatePtpInstance failed (%" PRId32 ")\n", status);
                break;
            }
            ptpInstance = instanceIndex;

            TSN_ptp_default_ds_t defaultDs = {0};
            const char *operation = "CCMxGetDefaultDs";
            status = CCMxGetDefaultDs(switchId, ptpInstance, &defaultDs);
            if (status == CC_OK) {
                /* Get returns raw little-endian bytes; Set takes host-order fields. */
                defaultDs.current_time.seconds = _SWAP64(defaultDs.current_time.seconds);
                defaultDs.current_time.nanoseconds = _SWAP32(defaultDs.current_time.nanoseconds);
                defaultDs.clock_quality.clock_class =
                    (TSN_ptp_clock_class_t)_SWAP32(defaultDs.clock_quality.clock_class);
                defaultDs.clock_quality.clock_accuracy =
                    (TSN_ptp_clock_accuracy_t)_SWAP32(defaultDs.clock_quality.clock_accuracy);
                defaultDs.clock_quality.offset_scaled_log_variance =
                    _SWAP16(defaultDs.clock_quality.offset_scaled_log_variance);
                defaultDs.time_source = (TSN_ptp_time_source_t)_SWAP32(defaultDs.time_source);
                defaultDs.sdo_id = _SWAP16(defaultDs.sdo_id);
                defaultDs.number_ports = _SWAP16(defaultDs.number_ports);
                defaultDs.current_utc_offset =
                    (int16_t)_SWAP16((uint16_t)defaultDs.current_utc_offset);
                defaultDs.instance_type = TSN_ptp_instance_type_ptp_relay;
                defaultDs.instance_enable = true;
                defaultDs.priority1 = PTP_PRIORITY;
                defaultDs.priority2 = PTP_PRIORITY;
                defaultDs.gm_capable = false;
                operation = "CCMxSetDefaultDs";
                status = CCMxSetDefaultDs(switchId, ptpInstance, &defaultDs);
            }

            for (uint16_t port = 0; status == CC_OK && port < PTP_PORT_COUNT; ++port) {
                TSN_ptp_port_ds_t portDs = {0};
                operation = "CCMxGetPortDs";
                status = CCMxGetPortDs(switchId, ptpInstance, port, &portDs);
                if (status != CC_OK) {
                    break;
                }
                portDs.port_identity.port_number = _SWAP16(portDs.port_identity.port_number);
                portDs.port_state = (TSN_ptp_port_state_t)_SWAP32(portDs.port_state);
                portDs.neighbor_rate_ratio = (int32_t)_SWAP32((uint32_t)portDs.neighbor_rate_ratio);
                portDs.mean_link_delay = (int64_t)_SWAP64((uint64_t)portDs.mean_link_delay);
                portDs.delay_asymmetry = (int64_t)_SWAP64((uint64_t)portDs.delay_asymmetry);
                portDs.mean_link_delay_thresh =
                    (int64_t)_SWAP64((uint64_t)portDs.mean_link_delay_thresh);
                uint64_t rateBits;
                memcpy(&rateBits, &portDs.nup, sizeof(rateBits));
                rateBits = _SWAP64(rateBits);
                memcpy(&portDs.nup, &rateBits, sizeof(rateBits));
                memcpy(&rateBits, &portDs.ndown, sizeof(rateBits));
                rateBits = _SWAP64(rateBits);
                memcpy(&portDs.ndown, &rateBits, sizeof(rateBits));
                for (unsigned int i = 0; i < 4; ++i) {
                    portDs.pdelay_truncated_timestamps[i] = _SWAP64(portDs.pdelay_truncated_timestamps[i]);
                }
                portDs.delay_mechanism = TSN_ptp_delay_mechanism_p2p;
                portDs.port_enable = true;
                operation = "CCMxSetPortDs";
                status = CCMxSetPortDs(switchId, ptpInstance, port, &portDs);
                if (status != CC_OK) {
                    break;
                }

                int16_t rxDelay = 0;
                int16_t txDelay = 0;
                int32_t correctionStatus = CCMxGetPhyDelays(switchId, (CC_mac_t)ptpLinkPorts[port],
                                                            &rxDelay, &txDelay);
                if (correctionStatus == CC_OK) {
                    const TSN_ptp_timestamp_correction_port_ds_t correction = {
                        .egress_latency = txDelay,
                        .ingress_latency = rxDelay,
                    };
                    correctionStatus = CCMxSetTimestampCorrectionPortDs(switchId, ptpInstance,
                                                                        port, &correction);
                }
                if (correctionStatus != CC_OK) {
                    printf("PHY timestamp correction unavailable for link port %u (%" PRId32 ")\n",
                           (unsigned int)ptpLinkPorts[port], correctionStatus);
                }
            }

            if (status != CC_OK) {
                printf("%s failed (%" PRId32 ")\n", operation, status);
                status = CCMxDeletePtpInstance(switchId, ptpInstance);
                if (status == CC_OK) {
                    ptpInstance = UINT32_MAX;
                } else {
                    printf("PTP instance cleanup failed (%" PRId32 ")\n", status);
                }
                break;
            }
            ptpConfigured = true;
            printf("PTP relay instance %" PRIu32 " initialized on link ports %u and %u\n",
                   ptpInstance, (unsigned int)ptpLinkPorts[0], (unsigned int)ptpLinkPorts[1]);
            break;
        }

        case '5': {
            static const char *const portStates[] = {
                [TSN_ptp_port_state_initializing] = "Initializing",
                [TSN_ptp_port_state_faulty] = "Faulty",
                [TSN_ptp_port_state_disabled] = "Disabled",
                [TSN_ptp_port_state_listening] = "Listening",
                [TSN_ptp_port_state_pre_master] = "Pre-transmitter",
                [TSN_ptp_port_state_master] = "Time transmitter",
                [TSN_ptp_port_state_passive] = "Passive",
                [TSN_ptp_port_state_uncalibrated] = "Uncalibrated",
                [TSN_ptp_port_state_slave] = "Time receiver",
            };
            uint32_t indexes[TSN_PTP_MAX_NUM_PTP_INSTANCES] = {0};
            uint32_t instanceCount = 0;
            uint32_t instanceIndex = ptpInstance;

            status = CCMxGetPtpInstanceIndexes(switchId, indexes, &instanceCount);
            if (status == CC_OK) {
                printf("PTP instances %" PRIu32 "\n", instanceCount);
                if (instanceCount == 0) {
                    break;
                }
                if (!ptpConfigured) {
                    instanceIndex = _SWAP32(indexes[0]);
                }
            } else {
                printf("CCMxGetPtpInstanceIndexes failed (%" PRId32 ")\n", status);
                if (!ptpConfigured) {
                    break;
                }
            }

            TSN_ptp_default_ds_t defaultDs = {0};
            status = CCMxGetDefaultDs(switchId, instanceIndex, &defaultDs);
            if (status != CC_OK) {
                printf("PTP status unavailable for instance %" PRIu32 " (%" PRId32 ")\n",
                       instanceIndex, status);
                break;
            }
            const uint16_t portCount = _SWAP16(defaultDs.number_ports);
            if (portCount > TSN_PTP_MAX_NUM_PTP_PORTS) {
                printf("Unexpected PTP port count %u\n", (unsigned int)portCount);
                break;
            }
            printf("\nPTP instance %" PRIu32 ", domain %u, %s\n",
                   instanceIndex, (unsigned int)defaultDs.domain_number,
                   defaultDs.instance_enable ? "enabled" : "disabled");

            TSN_ptp_current_ds_t currentDs = {0};
            status = CCMxGetCurrentDs(switchId, instanceIndex, &currentDs);
            if (status == CC_OK) {
                const int64_t offset = (int64_t)_SWAP64((uint64_t)currentDs.offset_from_master);
                const uint64_t magnitude = offset < 0 ? UINT64_C(0) - (uint64_t)offset
                                                      : (uint64_t)offset;
                const uint64_t offsetPs = (magnitude / PTP_INTERVAL_SCALE) * 1000U +
                    ((magnitude % PTP_INTERVAL_SCALE) * 1000U + PTP_INTERVAL_SCALE / 2U) /
                    PTP_INTERVAL_SCALE;
                printf("Clock offset %c%" PRIu64 ".%03" PRIu64 " ns\n",
                       offset < 0 ? '-' : '+', offsetPs / 1000U, offsetPs % 1000U);
            } else {
                printf("Clock offset unavailable (%" PRId32 ")\n", status);
            }

            TSN_ptp_parent_ds_t parentDs = {0};
            status = CCMxGetParentDs(switchId, instanceIndex, &parentDs);
            if (status == CC_OK) {
                printf("Grandmaster ID");
                for (unsigned int byte = 0; byte < sizeof(parentDs.grandmaster_identity); ++byte) {
                    printf("%s%02X", byte == 0 ? " " : ":",
                           (unsigned int)parentDs.grandmaster_identity[byte]);
                }
                putchar('\n');
            } else {
                printf("Grandmaster ID unavailable (%" PRId32 ")\n", status);
            }

            printf("%-8s | %-17s | %-10s | %-6s | %s\n",
                   "PTP port", "State", "AS capable", "Locked", "Mean link delay (ns)");
            for (uint16_t port = 0; port < portCount; ++port) {
                TSN_ptp_port_ds_t portDs = {0};
                status = CCMxGetPortDs(switchId, instanceIndex, port, &portDs);
                if (status != CC_OK) {
                    printf("%-8u | Status unavailable (%" PRId32 ")\n",
                           (unsigned int)port + 1U, status);
                    continue;
                }
                const uint32_t state = _SWAP32(portDs.port_state);
                const char *stateName = state < sizeof(portStates) / sizeof(portStates[0]) &&
                    portStates[state] != NULL ? portStates[state] : "Unknown";
                const int64_t linkDelay = (int64_t)_SWAP64((uint64_t)portDs.mean_link_delay);
                printf("%-8u | %-17s | %-10s | %-6s | %" PRId64 "\n",
                       (unsigned int)port + 1U, stateName, portDs.as_capable ? "Yes" : "No",
                       portDs.sync_locked ? "Yes" : "No", linkDelay / PTP_INTERVAL_SCALE);
            }
            break;
        }

        case '0':
            return CC_OK;

        default:
            puts("Select 0 to 5");
            break;
        }
    }
}
