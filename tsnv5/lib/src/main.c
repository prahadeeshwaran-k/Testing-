/* ADIN6310 switch bring-up for the PPC board. */

#include <vxWorks.h>

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sysLib.h>
#include <taskLib.h>

#include "../h/ccCodes.h"
#include "../h/ccEvent.h"
#include "../h/ccFrer.h"
#include "../h/ccFirmwareUpdate.h"
#include "../h/ccPortInterface.h"
#include "../h/ccSwitch.h"
#include "../h/ccTimeSynchronization.h"
#include "../h/ccVlan.h"
#include "../h/ccSwitchTime.h"

#ifdef LINK_FIRMWARE_ARRAY
#include "../h_stock/ccFirmwareUpdateExamples.h"
#include "../h_stock/ccFirmwareUpdateInternal.h"
#endif

typedef struct
{
    uint8_t switchMac[6];
    uint8_t domainNumber;
    uint8_t priority1;
    uint8_t priority2;
    uint16_t numberPtpPorts;
    uint16_t linkPortNumber[6];
    TSN_ptp_instance_type_t instanceType;
    TSN_ptp_delay_mechanism_t delayMechanism;
} PtpConfig_t;

#define CC_PORTMAP_PORT_0 1
#define CC_PORTMAP_PORT_1 2
#define CC_PORTMAP_PORT_2 4
#define CC_PORTMAP_PORT_3 8
#define CC_PORTMAP_PORT_4 16
#define CC_PORTMAP_PORT_5 32

typedef enum
{
    FRER_NODE_TALKER = 0,
    FRER_NODE_LISTENER = 1
} FrerNodeType_t;

typedef struct
{
    FrerNodeType_t nodeType;
    TSN_streamIdFunction_t streamIdType;

    uint8_t sourceMac[6];
    uint8_t destMac[6];
    uint16_t vlan;

    uint8_t activeDestMacDown[6];
    uint8_t activeDestMacUp[6];
    uint16_t vlanUp;

    uint8_t sourceIp[4];
    uint8_t destIp[4];
    uint16_t sourcePort;
    uint16_t destPort;
    TSN_nextProtocol_t nextProtocol;

    uint8_t sourceMacMask[6];
    uint8_t destMacMask[6];
    uint8_t msduMask[4];
    uint8_t msduMatch[4];
    uint16_t msduMaskLength;

    uint32_t egressPortMap;
    uint8_t ingressSplitPort;
    uint16_t historyLength;
    uint32_t resetTimeout;
} FrerConfig_t;

typedef struct
{
    uint8_t sourcePort;
    uint8_t blockedPortMask;
} LoopProtectionRule_t;

enum
{
    CC_MENU_END_OF_INPUT = -1,
    CC_MENU_INVALID_CHOICE = -2,
    CC_MENU_MAX_CHOICE = 13
};

static int32_t EX_ConfigureDynamicLoopPrevention(LoopProtectionRule_t *rules, uint8_t ruleCount);
static int32_t ccConfigureFrerNode(FrerConfig_t *config, int32_t *frerTableIndex);
static int32_t ccGetFrerListenerStatistics(int32_t listenerFrerTableIndex);
static void ccConfigurePtpClock(PtpConfig_t *config, uint32_t *instanceIndex);
static int32_t ccRemovePtpInstance(uint32_t *instanceIndex, bool *configured);
#ifdef LINK_FIRMWARE_ARRAY
static int32_t ccUploadFirmwareFromBin(ccID_t ccId, const char *filename);
static int32_t ccUploadFirmwareFromArray(ccID_t ccId);
#endif
static void ccPrintVlanStatus(unsigned int portCount, uint16_t frerVid);
static void ccPrintFirmwareDetails(void);
static void ccPrintPortStatistics(unsigned int portCount);
static void ccPrintPtpStatus(uint32_t ptpInstance, bool ptpConfigured);
static int ccReadMenuChoice(void);
static void ccStartPpsCapture(ccID_t switchId, bool *subscribed);

/* VxWorks kernel application entry point. Run after VxBus attaches. */
int main(void)
{
    static uint32_t spiInterfaceId = CC_MAX_HW_INTERFACES;
    static ccID_t switchId = INVALID_CC_DEVICE_ID;
    static uint32_t ptpInstance = UINT32_MAX;
    static bool ptpConfigured;
    static bool ppsSubscribed;
    static const CC_portInit_t portConfiguration[] = {
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_LOW, CC_phyUnmanaged, {true, CC_PHY_PULLUP_INTERNAL, 0, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_HIGH, CC_phyADIN1300, {true, CC_PHY_PULLUP_INTERNAL, 1, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_sgmiiMode, {CC_DISABLE_DELAY, CC_ENABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_LOW, CC_phyUnmanaged, {false, CC_PHY_PULLUP_INTERNAL, 2, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_sgmiiMode, {CC_DISABLE_DELAY, CC_ENABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_LOW, CC_phyUnmanaged, {false, CC_PHY_PULLUP_INTERNAL, 4, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_HIGH, CC_phyADIN1300, {true, CC_PHY_PULLUP_INTERNAL, 8, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
        {CC_ENABLE_PORT, CC_rgmiiMode, {CC_DISABLE_DELAY, CC_DISABLE_DELAY, CC_CLK_INTERNAL}, CC_LINK_ACTIVE_HIGH, CC_phyADIN1300, {true, CC_PHY_PULLUP_INTERNAL, 9, CC_phySpeed1000, CC_phyDuplexModeFull, CC_autoMdi}},
    };
    enum
    {
        PORT_COUNT = sizeof(portConfiguration) / sizeof(portConfiguration[0])
    };
    /* Link ports in Untitled Folder/config.h are numbered from 1. */
    uint16_t ptpLinkPorts[] = {2, 6};
    enum
    {
        PTP_PORT_COUNT = sizeof(ptpLinkPorts) / sizeof(ptpLinkPorts[0]),
        PTP_DOMAIN = 0,
        PTP_PRIORITY = 200,
    };
    uint8_t switchMac[CC_MAC_ADDR_BYTES] = {0x7A, 0xC6, 0xBB, 0x11, 0x11, 0x11};
    PtpConfig_t gptpConfig = {
        .switchMac = {0x7A, 0xC6, 0xBB, 0x11, 0x11, 0x11},
        .domainNumber = 0,
        .priority1 = 200,
        .priority2 = 200,
        .numberPtpPorts = 6,
        .linkPortNumber = {1, 2, 3, 4, 5, 6},
        .instanceType = TSN_ptp_instance_type_ptp_relay,
        .delayMechanism = TSN_ptp_delay_mechanism_p2p};

    static int32_t frerTalkerIndex = -1;
    static int32_t frerListenerIndex = -1;

    FrerConfig_t frerConfigs[] = {
        /* Talker: SMAC+VLAN, egress ports 4,5, ingress split port 1 */
        {
            .nodeType = FRER_NODE_TALKER,
            .streamIdType = TSN_smacVlan,
            .sourceMac = {0xC0, 0xD6, 0x0A, 0xF9, 0x69, 0xC9},
            .vlan = 100,
            .egressPortMap = CC_PORTMAP_PORT_4 | CC_PORTMAP_PORT_5,
            .ingressSplitPort = 1,
        },
        /* Listener: SMAC+VLAN, egress port 1, history=5, resetTimeout=0xFFFF */
        {
            .nodeType = FRER_NODE_LISTENER,
            .streamIdType = TSN_smacVlan,
            .sourceMac = {0xC0, 0xD6, 0x0A, 0xF9, 0x6A, 0xD8},
            .vlan = 100,
            .egressPortMap = CC_PORTMAP_PORT_1,
            .historyLength = 5,
            .resetTimeout = 0xFFFF,
        },
    };
    enum
    {
        FRER_CONFIG_COUNT = sizeof(frerConfigs) / sizeof(frerConfigs[0])
    };

    LoopProtectionRule_t loopRules[] = {
        {.sourcePort = 4, .blockedPortMask = 0x20},
        {.sourcePort = 5, .blockedPortMask = 0x10},
    };
    enum
    {
        LOOP_RULE_COUNT = sizeof(loopRules) / sizeof(loopRules[0])
    };

    CC_driverFunctions_t spiDriver = {
        .init_p = CCPortSpiInit,
        .release_p = CCPortSpiRelease,
        .sendMessage_p = CCPortSpiSendMessage,
    };
    const int ticksPerSecond = sysClkRateGet();
    int32_t status;

    if (ticksPerSecond <= 0)
    {
        puts("Switch menu requires a running system clock");
        return CC_ERROR;
    }

    if (spiInterfaceId == CC_MAX_HW_INTERFACES)
    {
        status = CCInit();
        if (status != CC_OK)
        {
            printf("CCInit failed (%d)\n", (int)status);
            return status;
        }

        /* VxWorks uses the SPI device and GPIO configured by the driver. */
        status = CCAddHwInterface(NULL, &spiDriver, &spiInterfaceId);
        if (status != CC_OK)
        {
            printf("CCAddHwInterface failed (%d)\n", (int)status);
            return status;
        }

        status = CCAddDevice(spiInterfaceId, switchMac, &switchId);
        if (status != CC_OK)
        {
            printf("CCAddDevice failed (%d)\n", (int)status);
            return status;
        }

        status = CCInitializePorts(PORT_COUNT, portConfiguration);
        if (status != CC_OK)
        {
            printf("CCInitializePorts failed (%d)\n", (int)status);
            return status;
        }
    }

    status = EX_ConfigureDynamicLoopPrevention(loopRules, LOOP_RULE_COUNT);
    if (status == CC_OK)
    {
        printf("FRER and loop protection configured successfully.\n");
    }

    while (true)
    {
        printf("\nADIN6310 menu\n"
               "[ 1]. Firmware status\n"
               "[ 2]. Port status\n"
               "[ 3]. Reset switch\n"
               "[ 4]. PTP setup\n"
               "[ 5]. PTP status\n"
               "[ 6]. Remove PTP instance\n"
               "[ 7]. PPS\n"
               "[ 8]. Diagnostic pulse\n"
               "[ 9]. VLAN status\n"
               "[10]. FRER setup\n"
               "[11]. FRER status\n"
#ifdef LINK_FIRMWARE_ARRAY
               "[12]. Upload firmware from linked arrays\n"
               "[13]. Upload firmware from .bin\n"
#endif
               "0. Exit\n"
               "Select an option ");

        const int choice = ccReadMenuChoice();
        if (choice == CC_MENU_END_OF_INPUT)
        {
            return CC_OK;
        }

        switch (choice)
        {
        case 1:
            ccPrintFirmwareDetails();
            break;

        case 2:
            ccPrintPortStatistics(PORT_COUNT);
            break;

        case 3:
#if 0
            status = CCRemoveDevice(switchId);
            if (status != CC_OK && status != CC_DEVICE_NOT_INITIALIZED)
            {
                printf("CCRemoveDevice failed (%d)\n", (int)status);
                break;
            }
            switchId = INVALID_CC_DEVICE_ID;

            if (spiInterfaceId != CC_MAX_HW_INTERFACES)
            {
                status = CCRemoveHwInterface(spiInterfaceId);
                if (status != CC_OK)
                {
                    printf("CCRemoveHwInterface failed (%d)\n", (int)status);
                    break;
                }
                spiInterfaceId = CC_MAX_HW_INTERFACES;
            }
#endif
            status = ccRemovePtpInstance(&ptpInstance, &ptpConfigured);
            if (status != CC_OK)
            {
                break;
            }

            status = CCSystemReset();
            if (status != CC_OK)
            {
                printf("CCSystemReset failed (%d)\n", (int)status);
                break;
            }
            ppsSubscribed = false;
            puts("System reset successful. Exiting application.");
            return CC_OK;
            break;

        case 4:
        {
            if (ptpConfigured)
            {
                printf("PTP instance %" PRIu32 " is already initialized\n", ptpInstance);
                break;
            }
            status = ccRemovePtpInstance(&ptpInstance, &ptpConfigured);
            if (status != CC_OK)
            {
                break;
            }

            ccConfigurePtpClock(&gptpConfig, &ptpInstance);
            if (ptpInstance != UINT32_MAX)
            {
                ptpConfigured = true;
            }
            break;
        }

        case 5:
            ccPrintPtpStatus(ptpInstance, ptpConfigured);
            break;

        case 6:
            if (ptpInstance == UINT32_MAX)
            {
                puts("No PTP instance configured by this menu.");
                break;
            }
            ccRemovePtpInstance(&ptpInstance, &ptpConfigured);
            break;

        case 7:
            ccStartPpsCapture(switchId, &ppsSubscribed);
            break;

        case 8:
        {
            printf("\n--- PTP Diagnostic Pulse ---\n"
                   " [1] Enable\n"
                   " [2] Disable\n"
                   " Select: ");
            const int subChoice = ccReadMenuChoice();
            if (subChoice == CC_MENU_END_OF_INPUT)
                break;
            if (subChoice == 1)
            {
                status = CCTimeEnableDiagPulse();
                if (status == CC_OK)
                    printf("SUCCESS: Diagnostic pulse enabled\n");
                else
                    printf("ERROR: Diagnostic pulse enable failed (%" PRId32 ")\n", status);
            }
            else if (subChoice == 2)
            {
                status = CCTimeDisableDiagPulse();
                if (status == CC_OK)
                    printf("SUCCESS: Diagnostic pulse disabled\n");
                else
                    printf("ERROR: Diagnostic pulse disable failed (%" PRId32 ")\n", status);
            }
            else
            {
                printf("Invalid option.\n");
            }
            break;
        }

        case 9:
            ccPrintVlanStatus(PORT_COUNT, frerConfigs[0].vlan);
            break;

        case 10:
        {
            printf("\nConfiguring FRER streams...\n");

            status = CCSetVlanMode(100, 0x03F);
            if (status < CC_OK)
            {
                printf("CCSetVlanMode failed (%" PRId32 ")\n", status);
                break;
            }

            for (uint8_t i = 0; i < FRER_CONFIG_COUNT; i++)
            {
                int32_t tblIdx = -1;
                int32_t rv = ccConfigureFrerNode(&frerConfigs[i], &tblIdx);
                if (rv == CC_OK)
                {
                    if (frerConfigs[i].nodeType == FRER_NODE_TALKER)
                    {
                        frerTalkerIndex = tblIdx;
                        printf("FRER Talker configured, SGA index: %d\n", tblIdx);
                    }
                    else
                    {
                        frerListenerIndex = tblIdx;
                        printf("FRER Listener configured, SRF index: %d\n", tblIdx);
                    }
                }
                else
                {
                    printf("FRER config %d failed (%" PRId32 ")\n", i, rv);
                    break;
                }
            }
            break;
        }

        case 11:
        {
            ccGetFrerListenerStatistics(frerListenerIndex);
            break;
        }

#ifdef LINK_FIRMWARE_ARRAY
        case 12:
            status = ccUploadFirmwareFromArray(switchId);
            if (status != CC_OK)
                printf("Firmware upload failed (%" PRId32 ")\n", status);
            else
            {
                ppsSubscribed = false;
                taskDelay((int)((600LL * ticksPerSecond + 999) / 1000));
            }
            break;

        case 13:
        {
            char filename[512];
            printf("Firmware .bin path ");
            fflush(stdout);
            if (fgets(filename, sizeof(filename), stdin) == NULL)
                break;
            const size_t length = strcspn(filename, "\r\n");
            if (filename[length] == '\0' && !feof(stdin))
            {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;
                puts("Firmware path is too long.");
                break;
            }
            filename[length] = '\0';
            status = ccUploadFirmwareFromBin(switchId, filename);
            if (status != CC_OK)
                printf("Firmware upload failed (%" PRId32 ")\n", status);
            else
            {
                ppsSubscribed = false;
                taskDelay((int)((600LL * ticksPerSecond + 999) / 1000));
            }
            break;
        }

#endif

        case 0:
            status = ccRemovePtpInstance(&ptpInstance, &ptpConfigured);
            if (status != CC_OK)
            {
                break;
            }
            return CC_OK;

        default:
            puts("Select an option from the menu.");
            break;
        }
    }
}

static int32_t EX_ConfigureDynamicLoopPrevention(LoopProtectionRule_t *rules, uint8_t ruleCount)
{
    int32_t rv;
    uint16_t portMap;
    bool cutThrough;
    uint8_t lookupDone;
    uint8_t txFilter;
    bool txFilterValid;
    uint8_t rxFilter;
    bool rxFilterValid;

    for (uint8_t i = 0; i < ruleCount; i++)
    {
        uint8_t currentPort = rules[i].sourcePort;
        uint16_t blockMask = rules[i].blockedPortMask;

        rv = CCGetUnicastMissReturn((CC_mac_t)currentPort, &portMap, &cutThrough, &lookupDone,
                                    &txFilter, &txFilterValid, &rxFilter, &rxFilterValid);
        if (rv == CC_OK)
        {
            portMap &= ~blockMask;
            rv = CCSetUnicastMissReturn((CC_mac_t)currentPort, portMap, cutThrough, lookupDone,
                                        txFilter, txFilterValid, rxFilter, rxFilterValid);
        }
        if (rv != CC_OK)
        {
            printf("Unicast loop protection rule %d failed (%" PRId32 ")\n", i, rv);
            return rv;
        }

        rv = CCGetMulticastMissReturn((CC_mac_t)currentPort, &portMap, &cutThrough, &lookupDone,
                                      &txFilter, &txFilterValid, &rxFilter, &rxFilterValid);
        if (rv == CC_OK)
        {
            portMap &= ~blockMask;
            rv = CCSetMulticastMissReturn((CC_mac_t)currentPort, portMap, cutThrough, lookupDone,
                                          txFilter, txFilterValid, rxFilter, rxFilterValid);
        }
        if (rv != CC_OK)
        {
            printf("Multicast loop protection rule %d failed (%" PRId32 ")\n", i, rv);
            return rv;
        }
    }

    printf("Dynamic Loop Protection Applied for %d rules.\n", ruleCount);
    return CC_OK;
}

static int32_t ccConfigureFrerNode(FrerConfig_t *config, int32_t *frerTableIndex)
{
    int32_t rv = 0;
    TSN_ieee802Dot1cbFrer_t frerParams;
    TSN_ieee802Dot1cbStream_t streamParams;
    TSN_ieee802Dot1cbMaskAndMatch_t maskMatchParams;

    memset(&frerParams, 0, sizeof(TSN_ieee802Dot1cbFrer_t));
    memset(&streamParams, 0, sizeof(TSN_ieee802Dot1cbStream_t));
    memset(&maskMatchParams, 0, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t));

    streamParams.TSN_streamIdentity.identificationType = config->streamIdType;

    switch (config->streamIdType)
    {
    case TSN_nullStream:
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.destinationMac, config->destMac, 6);
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.vlan = config->vlan;
        break;

    case TSN_smacVlan:
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.sourceMac, config->sourceMac, 6);
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.vlan = config->vlan;
        break;

    case TSN_dmacVlan:
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.destinationMac, config->activeDestMacDown, 6);
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.destinationMac, config->activeDestMacUp, 6);
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.vlan = config->vlan;
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.vlan = config->vlanUp;
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.priority = 1;
        break;

    case TSN_ip:
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationMac, config->destMac, 6);
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.vlan = config->vlan;
        for (int i = 0; i < 4; i++)
        {
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipSource.TSN_ipv4Address[i] = config->sourceIp[i];
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipDestination.TSN_ipv4Address[i] = config->destIp[i];
        }
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.dscp = 0x00;
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.nextProtocol = config->nextProtocol;
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.sourcePort = config->sourcePort;
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationPort = config->destPort;
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipv4 = true;
        break;

    case TSN_maskAndMatch:
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMask, config->sourceMacMask, 6);
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMask, config->destMacMask, 6);
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMatch, config->sourceMac, 6);
        memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMatch, config->destMac, 6);
        streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.msduMaskLength = config->msduMaskLength;
        for (int i = 0; i < 4; i++)
        {
            maskMatchParams.msduMask[i] = config->msduMask[i];
            maskMatchParams.msduMatch[i] = config->msduMatch[i];
        }
        break;

    default:
        return CC_PARAM_ERROR;
    }

    streamParams.portMap = (uint8_t)config->egressPortMap;
    streamParams.TSN_HardwareTableIndices.dynTblIdx[0] = -1;
    streamParams.TSN_HardwareTableIndices.dynTblIdx[1] = -1;
    streamParams.TSN_HardwareTableIndices.exTblruleId = -1;
    streamParams.useStreamtable = false;

    frerParams.TSN_HardwareTableIndices.individualRecoveryTblIdx = -1;
    frerParams.TSN_HardwareTableIndices.sequenceGenerationTblIdx = -1;
    frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = -1;
    frerParams.TSN_HardwareTableIndices.txTransformTblIdx = -1;

    if (config->nodeType == FRER_NODE_TALKER)
    {
        frerParams.TSN_sequenceGeneration.reset = false;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = config->ingressSplitPort;

        rv = CCFrerConfigureTalkerProxyForStream(&frerParams, &streamParams, &maskMatchParams);
        if (rv == CC_OK && frerTableIndex != NULL)
        {
            *frerTableIndex = frerParams.TSN_HardwareTableIndices.sequenceGenerationTblIdx;
        }
    }
    else if (config->nodeType == FRER_NODE_LISTENER)
    {
        frerParams.TSN_sequenceRecovery.algorithm = TSN_vector;
        frerParams.TSN_sequenceRecovery.historyLength = config->historyLength;
        frerParams.TSN_sequenceRecovery.resetTimeout = config->resetTimeout;
        frerParams.TSN_sequenceRecovery.takeNoSequence = false;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;

        rv = CCFrerConfigureListenerProxyForStream(&frerParams, &streamParams, &maskMatchParams);
        if (rv == CC_OK && frerTableIndex != NULL)
        {
            *frerTableIndex = frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx;
        }
    }

    return rv;
}

static int32_t ccGetFrerListenerStatistics(int32_t listenerFrerTableIndex)
{
    if (listenerFrerTableIndex == -1)
    {
        return CC_OK;
    }

    int32_t rv = CC_OK;
    TSN_ieee802Dot1cbFrer_t monitorParams;
    uint8_t portsToMonitor[] = {0, 1, 2, 3, 4, 5};
    int numPorts = sizeof(portsToMonitor) / sizeof(portsToMonitor[0]);

    printf("\n--- FRER Listener Stats ---\n");
    printf("%-5s | %-7s | %-11s | %-14s | %-18s | %-9s | %-12s | %-6s | %-20s\n",
           "Port", "Streams", "Passed", "Discarded", "OutOfOrder", "Lost", "Tagless", "Resets", "Encoder-err");
    printf("------+---------+-------------+----------------+--------------------+-----------+--------------+--------+---------------------\n");

    for (int i = 0; i < numPorts; i++)
    {
        memset(&monitorParams, 0, sizeof(monitorParams));
        monitorParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = (uint8_t)listenerFrerTableIndex;
        monitorParams.TSN_sequenceRecovery.port = portsToMonitor[i];

        rv = CCFrerGetSequenceRecoveryStatistics(&monitorParams);

        if (rv == CC_OK)
        {
            printf(" %-4d | %-7d | %-11" PRIu64 " | %-14" PRIu64 " | %-18" PRIu64
                   " | %-9" PRIu64 " | %-12" PRIu64 " | %-6" PRIu64 " | %-20" PRIu64 "\n",
                   monitorParams.TSN_sequenceRecovery.port,
                   listenerFrerTableIndex,
                   monitorParams.TSN_perPortPerStreamCounters.rxPassedPkts,
                   monitorParams.TSN_perPortPerStreamCounters.rxDiscardedPkts,
                   monitorParams.TSN_perPortPerStreamCounters.rxOutOfOrderPkts,
                   monitorParams.TSN_perPortPerStreamCounters.rxLostPkts,
                   monitorParams.TSN_perPortPerStreamCounters.rxTaglessPkts,
                   monitorParams.TSN_perPortPerStreamCounters.rxResets,
                   monitorParams.TSN_perPortPerStreamCounters.encodeErroredPkts);
        }
        else
        {
            printf(" %-4d | Failed to read stats. Error code: %d\n", portsToMonitor[i], (int)rv);
        }
    }
    printf("------+---------+-------------+----------------+--------------------+-----------+--------------+--------+---------------------\n");

    return rv;
}

static void ccConfigurePtpClock(PtpConfig_t *config, uint32_t *instanceIndex)
{
    int32_t rv = 0;
    TSN_ptp_default_ds_t default_ds;
    TSN_ptp_port_ds_t port_ds;
    TSN_ptp_timestamp_correction_port_ds_t ds_p;
    int16_t rxDelay_p = 0;
    int16_t txDelay_p = 0;

    if (CC_OK != CCPtpStart())
    {
        printf("PTP initialization failed !!\n");
        return;
    }

    TSN_ptp_init_instance_ds_t init_s = {
        .clock_identity = {
            config->switchMac[0], config->switchMac[1], config->switchMac[2],
            config->switchMac[3], config->switchMac[4], config->switchMac[5],
            0x00, 0x00},
        .clock_number = 0,
        .domain_number = config->domainNumber};

    if (config->instanceType == TSN_ptp_instance_type_ptp_relay ||
        config->delayMechanism == TSN_ptp_delay_mechanism_p2p)
    {
        TSN_ptp_init_cmlds_ds_t initDs = {
            .clock_identity = {
                config->switchMac[0], config->switchMac[1], config->switchMac[2],
                config->switchMac[3], config->switchMac[4], config->switchMac[5],
                0xff, 0xff}};
        CCPtpInitCmlds(&initDs);
    }

    rv = CCPtpCreatePtpInstance(config->instanceType, config->numberPtpPorts,
                                config->linkPortNumber, &init_s, instanceIndex);
    if (rv != CC_OK)
    {
        printf("Failed to create PTP Instance: %" PRId32 "\n", rv);
        return;
    }

    CCPtpGetDefaultDs(*instanceIndex, &default_ds);
    default_ds.instance_type = config->instanceType;
    default_ds.instance_enable = 1;

    if (config->instanceType != TSN_ptp_instance_type_e2e_tc)
    {
        default_ds.priority1 = config->priority1;
        default_ds.priority2 = config->priority2;
    }

    if (config->instanceType == TSN_ptp_instance_type_ptp_relay)
    {
        default_ds.gm_capable = 0;
    }

    CCPtpSetDefaultDs(*instanceIndex, &default_ds);

    for (uint16_t p = 0; p < config->numberPtpPorts; p++)
    {
        CCPtpGetPortDs(*instanceIndex, p, &port_ds);
        port_ds.delay_mechanism = config->delayMechanism;
        port_ds.port_enable = 1;
        CCPtpSetPortDs(*instanceIndex, p, &port_ds);

        if (CCGetPhyDelays((CC_mac_t)config->linkPortNumber[p],
                           &rxDelay_p, &txDelay_p) == CC_OK)
        {
            ds_p.egress_latency = txDelay_p;
            ds_p.ingress_latency = rxDelay_p;
            CCPtpSetTimestampCorrectionPortDs(*instanceIndex, p, &ds_p);
        }
    }
    printf("Successfully configured PTP Instance type: %d\n", (int)config->instanceType);
}

static int32_t ccRemovePtpInstance(uint32_t *instanceIndex, bool *configured)
{
    if (*instanceIndex == UINT32_MAX)
    {
        return CC_OK;
    }

    const int32_t status = CCPtpDeletePtpInstance(*instanceIndex);
    if (status != CC_OK)
    {
        printf("Failed to remove PTP instance %" PRIu32 " (%" PRId32 ")\n",
               *instanceIndex, status);
        return status;
    }

    printf("Removed PTP instance %" PRIu32 "\n", *instanceIndex);
    *instanceIndex = UINT32_MAX;
    *configured = false;
    return CC_OK;
}

#ifdef LINK_FIRMWARE_ARRAY
typedef struct
{
    FILE *file;
    uint32_t firmwareRemaining;
    uint32_t bootloaderOffset;
} FirmwareBinUpload_t;

/* CCImageLoader invokes setup and block callbacks synchronously. */
static FirmwareBinUpload_t *firmwareBinUpload;

static void ccPrintFirmwareUploadStatus(uint8_t status)
{
    const char *message;
    switch (status)
    {
    case CC_STATUS_FW_UPDATE_INITIAL:
        message = "Firmware upload initiated";
        break;
    case CC_STATUS_BL_HEADER_BIN_START:
        message = "Transmitting bootloader header";
        break;
    case CC_STATUS_BL_HEADER_BIN_TRANSFERED:
        message = "Bootloader header transferred";
        break;
    case CC_STATUS_BL_IMAGE_BIN_START:
        message = "Uploading bootloader to SRAM";
        break;
    case CC_STATUS_BL_IMAGE_BIN_TRANSFERED:
        message = "Bootloader uploaded";
        break;
    case CC_STATUS_FW_HEADER_BIN_START:
        message = "Transmitting firmware header";
        break;
    case CC_STATUS_FW_HEADER_BIN_TRANSFERED:
        message = "Firmware header transferred";
        break;
    case CC_STATUS_FW_IMAGE_BIN_START:
        message = "Flashing firmware image";
        break;
    case CC_STATUS_FW_IMAGE_BIN_TRANSFERED:
        message = "Firmware upload completed";
        break;
    case CC_IMAGE_SIZE_INVALID:
        message = "Invalid firmware image size";
        break;
    case CC_DEVICE_NOT_RESPONDING:
        message = "Switch is not responding";
        break;
    case CC_FWU_BUSY:
        message = "Firmware update engine is busy";
        break;
    case CC_SEC_HDR_VALIDATE_FAILED_RESPONSE:
        message = "Switch rejected the secure header";
        break;
    case CC_IMG_HASH_INVALID_RESPONSE:
        message = "Image hash verification failed";
        break;
    case CC_FILE_TYPE_INVALID:
        message = "Invalid firmware file type";
        break;
    case CC_REQUEST_INVALID:
        message = "Invalid firmware update request";
        break;
    case CC_IMG_BLK_SIZE_INVALID:
        message = "Invalid firmware block size";
        break;
    case CC_FWU_ABORTED:
        message = "Firmware update aborted";
        break;
    case CC_ABORTED_BY_DEVICE:
        message = "Switch aborted the firmware update";
        break;
    case CC_FWU_STARTED:
        puts("[FW_UPDATE] Firmware update started");
        return;
    default:
        message = status <= 100 ? "Firmware upload in progress" : "Unknown firmware status";
        break;
    }

    if (status <= 100)
        printf("[FW_UPDATE] %u%% - %s\n", (unsigned int)status, message);
    else
        fprintf(stderr, "[FW_UPDATE] ERROR: %s (%u)\n", message, (unsigned int)status);
}

static bool ccValidFirmwareImage(const uint8_t *header, uint32_t size, uint32_t maxPayload)
{
    if (size <= CC_SEC_HDR_SIZE || size > CC_SEC_HDR_SIZE + maxPayload)
        return false;

    const uint8_t *field = header + CC_IMAGE_SIZE_OFFSET;
    const uint32_t payloadSize = (uint32_t)field[0] | ((uint32_t)field[1] << 8) |
                                 ((uint32_t)field[2] << 16) | ((uint32_t)field[3] << 24);
    return payloadSize == size - CC_SEC_HDR_SIZE;
}

static int32_t ccSetFirmwareBinSource(void *param)
{
    firmwareBinUpload = param;
    return CC_OK;
}

static int32_t ccReadFirmwareBinBlock(uint8_t *block, uint32_t *size, CC_imageType_t imageType)
{
    if (block == NULL || size == NULL || firmwareBinUpload == NULL)
        return CC_PARAM_ERROR;

    FirmwareBinUpload_t *upload = firmwareBinUpload;
    if (imageType == CC_imageTypeBootloader)
    {
        const uint32_t remaining = g_ccBootloaderLength - upload->bootloaderOffset;
        if (remaining == 0)
            return CC_IMAGE_SIZE_INVALID;
        *size = remaining < CC_UPDATE_BLOCK_SIZE ? remaining : CC_UPDATE_BLOCK_SIZE;
        memcpy(block, g_ccBootloader + upload->bootloaderOffset, *size);
        upload->bootloaderOffset += *size;
        return CC_OK;
    }

    if (imageType != CC_imageTypeFirmware)
        return CC_PARAM_ERROR;
    if (upload->firmwareRemaining == 0)
        return CC_IMAGE_SIZE_INVALID;

    const uint32_t chunk = upload->firmwareRemaining < CC_UPDATE_BLOCK_SIZE ? upload->firmwareRemaining : CC_UPDATE_BLOCK_SIZE;
    if (fread(block, 1, chunk, upload->file) != chunk)
    {
        fprintf(stderr, "[FW_UPDATE] Could not read the next firmware block\n");
        return CC_ERROR;
    }
    upload->firmwareRemaining -= chunk;
    *size = chunk;
    return CC_OK;
}

static int32_t ccUploadFirmwareFromBin(ccID_t ccId, const char *filename)
{
    if (filename == NULL || filename[0] == '\0')
        return CC_PARAM_ERROR;

    const char *extension = strrchr(filename, '.');
    if (extension == NULL || strcasecmp(extension, ".bin") != 0)
        return CC_FILE_TYPE_INVALID;
    if (!ccValidFirmwareImage(g_ccBootloader, g_ccBootloaderLength, CC_SRAM_IMAGE_MAX_LENGTH))
        return CC_IMAGE_SIZE_INVALID;

    FILE *file = fopen(filename, "rb");
    if (file == NULL)
    {
        perror(filename);
        return CC_ERROR;
    }

    int32_t status = CC_ERROR;
    uint8_t header[CC_IMAGE_SIZE_OFFSET + sizeof(uint32_t)];
    const long size = fseek(file, 0, SEEK_END) == 0 ? ftell(file) : -1;
    if (size < 0)
    {
        fprintf(stderr, "[FW_UPDATE] Could not determine file size\n");
    }
    else if (size <= CC_SEC_HDR_SIZE || size > (long)(CC_SEC_HDR_SIZE + CC_FW_IMAGE_MAX_LENGTH))
    {
        status = CC_IMAGE_SIZE_INVALID;
    }
    else if (fseek(file, 0, SEEK_SET) != 0 ||
             fread(header, 1, sizeof(header), file) != sizeof(header) ||
             fseek(file, 0, SEEK_SET) != 0)
    {
        fprintf(stderr, "[FW_UPDATE] Could not read the firmware header\n");
    }
    else if (!ccValidFirmwareImage(header, (uint32_t)size, CC_FW_IMAGE_MAX_LENGTH))
    {
        status = CC_IMAGE_SIZE_INVALID;
    }
    else
    {
        FirmwareBinUpload_t upload = {.file = file, .firmwareRemaining = (uint32_t)size};
        status = CCImageLoader(ccId, ccPrintFirmwareUploadStatus, ccSetFirmwareBinSource,
                               &upload, ccReadFirmwareBinBlock);
        firmwareBinUpload = NULL;
    }

    fclose(file);
    return status;
}

static int32_t ccUploadFirmwareFromArray(ccID_t ccId)
{
    if (!ccValidFirmwareImage(g_ccBootloader, g_ccBootloaderLength, CC_SRAM_IMAGE_MAX_LENGTH) ||
        !ccValidFirmwareImage(g_ccFirmware, g_ccFirmwareLength, CC_FW_IMAGE_MAX_LENGTH))
        return CC_IMAGE_SIZE_INVALID;

    return CCImageLoader(ccId, ccPrintFirmwareUploadStatus, NULL, NULL,
                         GetImageBlockFromCharacterArray);
}
#endif

static void ccPrintVlanStatus(unsigned int portCount, uint16_t frerVid)
{
    static const char *const types[] = {
        [CC_vlanNotMember] = "Not member",
        [CC_vlanAccess] = "Access",
        [CC_vlanTrunk] = "Trunk",
    };
    static const char *const modes[] = {
        [CC_vlanNoLearn_NoForward] = "Disabled",
        [CC_vlanNoLearn_Forward] = "Forward only",
        [CC_vlanLearn_NoForward] = "Learn only",
        [CC_vlanLearn_Forward] = "Learn + forward",
    };

    printf("\n--- VLAN status (FRER VLAN %u) ---\n", (unsigned int)frerVid);
    puts("Port | Type       | FRER VLAN mode  | Count | Forwarded VLAN IDs");
    puts("-----+------------+-----------------+-------+-------------------");
    for (unsigned int port = 0; port < portCount; ++port)
    {
        const CC_mac_t mac = (CC_mac_t)(CC_macPort0 + port);
        CC_vlanPortType_t type = CC_vlanPortTypeLastEntry;
        CC_vlanMode_t mode = CC_vlanModeLastEntry;
        uint16_t vids[CC_VLAN_FORWARDING_LIST_BYTES / sizeof(uint16_t)] = {0};
        uint16_t count = 0;

        const int32_t typeStatus = CCGetVlanPortType(mac, &type);
        const int32_t modeStatus = CCGetVlanPortMode(mac, frerVid, &mode);
        const int32_t listStatus = CCGetVlanForwardingList(mac, vids, &count);

        const char *typeName = typeStatus == CC_OK && (unsigned int)type < sizeof(types) / sizeof(types[0])
                                   ? types[type]
                                   : "Unknown";
        const char *modeName = modeStatus == CC_OK && (unsigned int)mode < sizeof(modes) / sizeof(modes[0])
                                   ? modes[mode]
                                   : "Unknown";
        printf("%-4u | %-10s | %-15s | ", port, typeName, modeName);
        if (listStatus != CC_OK)
        {
            printf("    - | List unavailable (%" PRId32 ")\n", listStatus);
        }
        else
        {
            printf("%5u | ", (unsigned int)count);
            if (count == 0)
                printf("None");
            for (uint16_t i = 0; i < count; ++i)
                printf("%s%u", i == 0 ? "" : ", ", (unsigned int)vids[i]);
            putchar('\n');
        }
        if (typeStatus != CC_OK)
            printf("     CCGetVlanPortType failed (%" PRId32 ")\n", typeStatus);
        if (modeStatus != CC_OK)
            printf("     CCGetVlanPortMode failed (%" PRId32 ")\n", modeStatus);
    }
}

static void ccPrintFirmwareDetails(void)
{
    CC_appInfo_t appInfo = {0};

    printf("\nFirmware details\n");
    const int32_t status = CCGetFirmwareInfo(&appInfo, sizeof(appInfo));
    if (status == CC_OK)
    {
        printf("App info version  %" PRIu32 "\n", appInfo.appInfoVersion);
        printf("Build number      %" PRIu32 "\n", appInfo.buildNumber);
        printf("Name              %.*s\n", CC_NAME_MAX_LEN, appInfo.name);
        printf("Part number       %.*s\n", CC_PART_NUMBER_LEN, appInfo.partNum);
        printf("Version           %.*s\n", CC_VERSION_MAX_LEN, appInfo.version);
    }
    else
    {
        printf("CCGetFirmwareInfo failed (%d)\n", (int)status);
    }
}

static void ccPrintPortStatistics(unsigned int portCount)
{
    printf("\n--- Port Statistics ---\n");
    printf("%-4s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-11s | %-11s\n",
           "Port", "RxBytes", "TxBytes", "RxUni", "TxUni", "RxBcast", "TxBcast", "RxMulti", "TxMulti", "RxErr", "TxErr");
    puts("-----+------------+------------+------------+------------+------------+------------+------------+------------+-------------+------------");

    for (unsigned int port = 0; port < portCount; ++port)
    {
        CC_statistic_t portStats = {0};
        const CC_mac_t mac = (CC_mac_t)(CC_macPort0 + port);

        const int32_t status = CCGetStatistics(mac, &portStats, sizeof(portStats));
        if (status != CC_OK)
        {
            printf("%-4u | Statistics unavailable (%d)\n", port, (int)status);
            continue;
        }

        const uint64_t rxErrors = (uint64_t)portStats.rxAlignError +
                                  portStats.rxFcsError + portStats.rxLargeError +
                                  portStats.rxMacError;
        const uint64_t txErrors = (uint64_t)portStats.txSingleColl +
                                  portStats.txMultiColl + portStats.txExcessColl +
                                  portStats.txLateColl + portStats.txDeferred +
                                  portStats.txMacError;

        printf("%-4u | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32
               " | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32 " | %-10" PRIu32
               " | %-11" PRIu64 " | %-11" PRIu64 "\n",
               port, portStats.rxByte, portStats.txByte,
               portStats.rxUnicast, portStats.txUnicast,
               portStats.rxBroadcast, portStats.txBroadcast,
               portStats.rxMulticast, portStats.txMulticast,
               rxErrors, txErrors);
    }
}

static void ccPrintPtpStatus(uint32_t ptpInstance, bool ptpConfigured)
{
    enum
    {
        PTP_INTERVAL_SCALE = 65536
    };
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

    int32_t status = CCPtpGetPtpInstanceIndexes(indexes, &instanceCount);
    if (status == CC_OK)
    {
        printf("PTP instances %" PRIu32 "\n", instanceCount);
        if (instanceCount == 0)
        {
            return;
        }
        if (!ptpConfigured)
        {
            instanceIndex = indexes[0];
        }
    }
    else
    {
        printf("CCPtpGetPtpInstanceIndexes failed (%" PRId32 ")\n", status);
        if (!ptpConfigured)
        {
            return;
        }
    }

    TSN_ptp_default_ds_t defaultDs = {0};
    status = CCPtpGetDefaultDs(instanceIndex, &defaultDs);
    if (status != CC_OK)
    {
        printf("PTP status unavailable for instance %" PRIu32 " (%" PRId32 ")\n",
               instanceIndex, status);
        return;
    }
    const uint16_t portCount = defaultDs.number_ports;
    if (portCount > TSN_PTP_MAX_NUM_PTP_PORTS)
    {
        printf("Unexpected PTP port count %u\n", (unsigned int)portCount);
        return;
    }
    printf("\nPTP instance %" PRIu32 ", domain %u, %s\n",
           instanceIndex, (unsigned int)defaultDs.domain_number,
           defaultDs.instance_enable ? "enabled" : "disabled");

    TSN_ptp_current_ds_t currentDs = {0};
    status = CCPtpGetCurrentDs(instanceIndex, &currentDs);
    if (status == CC_OK)
    {
        const int64_t offset = currentDs.offset_from_master;
        const uint64_t magnitude = offset < 0 ? UINT64_C(0) - (uint64_t)offset
                                              : (uint64_t)offset;
        const uint64_t offsetPs = (magnitude / PTP_INTERVAL_SCALE) * 1000U +
                                  ((magnitude % PTP_INTERVAL_SCALE) * 1000U + PTP_INTERVAL_SCALE / 2U) /
                                      PTP_INTERVAL_SCALE;
        printf("Clock offset %c%" PRIu64 ".%03" PRIu64 " ns\n",
               offset < 0 ? '-' : '+', offsetPs / 1000U, offsetPs % 1000U);
    }
    else
    {
        printf("Clock offset unavailable (%" PRId32 ")\n", status);
    }

    TSN_ptp_parent_ds_t parentDs = {0};
    status = CCPtpGetParentDs(instanceIndex, &parentDs);
    if (status == CC_OK)
    {
        printf("Grandmaster ID");
        for (unsigned int byte = 0; byte < sizeof(parentDs.grandmaster_identity); ++byte)
        {
            printf("%s%02X", byte == 0 ? " " : ":",
                   (unsigned int)parentDs.grandmaster_identity[byte]);
        }
        putchar('\n');
    }
    else
    {
        printf("Grandmaster ID unavailable (%" PRId32 ")\n", status);
    }

    printf("%-8s | %-17s | %-10s | %-6s | %s\n",
           "PTP port", "State", "AS capable", "Locked", "Mean link delay (ns)");
    for (uint16_t port = 0; port < portCount; ++port)
    {
        TSN_ptp_port_ds_t portDs = {0};
        status = CCPtpGetPortDs(instanceIndex, port, &portDs);
        if (status != CC_OK)
        {
            printf("%-8u | Status unavailable (%" PRId32 ")\n",
                   (unsigned int)port + 1U, status);
            continue;
        }
        const uint32_t state = portDs.port_state;
        const char *stateName = state < sizeof(portStates) / sizeof(portStates[0]) &&
                                        portStates[state] != NULL
                                    ? portStates[state]
                                    : "Unknown";
        const int64_t linkDelay = portDs.mean_link_delay;
        printf("%-8u | %-17s | %-10s | %-6s | %" PRId64 "\n",
               (unsigned int)port + 1U, stateName, portDs.as_capable ? "Yes" : "No",
               portDs.sync_locked ? "Yes" : "No", linkDelay / PTP_INTERVAL_SCALE);
    }
}

static int ccReadMenuChoice(void)
{
    char line[32];
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL)
        return CC_MENU_END_OF_INPUT;

    if (strchr(line, '\n') == NULL && !feof(stdin))
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        return CC_MENU_INVALID_CHOICE;
    }

    char *end;
    const long choice = strtol(line, &end, 10);
    if (end == line || choice < 0 || choice > CC_MENU_MAX_CHOICE)
        return CC_MENU_INVALID_CHOICE;
    if (end[strspn(end, " \t\r\n")] != '\0')
        return CC_MENU_INVALID_CHOICE;
    return (int)choice;
}

static int32_t ccPpsEventCallback(ccID_t switchId, int32_t eventId, void *param)
{
    static bool havePrevious;
    static uint64_t previousSynt0;
    const uint64_t nsPerSecond = UINT64_C(1000000000);
    const CC_inputCaptureEventParam_t *capture = param;

    if (eventId != CC_inputCaptureEvent || capture == NULL)
        return CC_PARAM_ERROR;

    printf("\n--- PPS input capture ---\n"
           "Device         %d\n"
           "Event ID       %" PRId32 " (CC_inputCaptureEvent)\n"
           "Interface      %" PRId32 "\n"
           "Capture        %" PRIu32 "\n"
           "Free timestamp %" PRIu64 " ns\n"
           "Synt0          %" PRIu64 " ns (%" PRIu64 " s + %" PRIu64 " ns)\n"
           "Synt1          %" PRIu64 " ns\n",
           (int)switchId, eventId, capture->interfaceIdx, capture->capture,
           capture->freeTimestamp, capture->synt0Timestamp,
           capture->synt0Timestamp / nsPerSecond, capture->synt0Timestamp % nsPerSecond,
           capture->synt1Timestamp);

    if (havePrevious && capture->synt0Timestamp >= previousSynt0)
    {
        const uint64_t delta = capture->synt0Timestamp - previousSynt0;
        const bool early = delta < nsPerSecond;
        const uint64_t deviation = early ? nsPerSecond - delta : delta - nsPerSecond;
        printf("Delta synt0    %" PRIu64 " ns (offset from 1 s %c%" PRIu64 " ns)\n",
               delta, early ? '-' : '+', deviation);
    }
    else if (havePrevious)
    {
        puts("Synt0 moved backward. Restarting PPS interval measurement.");
    }
    previousSynt0 = capture->synt0Timestamp;
    havePrevious = true;
    return CC_OK;
}

static void ccStartPpsCapture(ccID_t switchId, bool *subscribed)
{
    const CC_gpioTimerSignal_t signal = CC_gpio7; /* Timer 3 */
    CC_gpioTimerConfig_t config = {0};
    int32_t status = CCMxGetGpioTimerConfig(switchId, signal, &config, sizeof(config));
    if (status != CC_OK)
    {
        printf("Could not read PPS timer configuration (%" PRId32 ")\n", status);
        return;
    }

    if (!*subscribed)
    {
        /* Register before enabling input capture so the first event can be received. */
        status = CCMxSubscribeEvent(switchId, CC_inputCaptureEvent, ccPpsEventCallback);
        if (status < 0)
        {
            printf("Could not subscribe to PPS capture events (%" PRId32 ")\n", status);
            return;
        }
        *subscribed = true;
    }

    config.gpioConfig.state = CC_gpioTimerEnabled;
    config.gpioConfig.direction = 1; /* Input */
    config.timerMode = CC_timerModeCaptureIn;
    config.captureEdge = 1; /* Rising edge */
    status = CCMxSetGpioTimerConfig(switchId, signal, &config);
    if (status != CC_OK)
    {
        printf("Could not enable PPS capture (%" PRId32 ")\n", status);
        return;
    }

    puts("PPS capture enabled on GPIO7 (Timer 3). Waiting for rising edges.");
}
