#ifndef DP_TSN_APP_CONFIG_H
#define DP_TSN_APP_CONFIG_H

#include "DP_TSN_lib.h"

/* Configuration for main2.c, initialized from the workspace-root config.json. */
typedef struct {
    uint32_t streamId;
    S_DP_TSN_FrerStreamData data;
} DP_TSN_FrerStream_t;

static S_DP_TSN_Init_t DP_TSN_Config = {
    .ucInterfaceFlag = DP_TSN_INTF_ETH,
    .ucPortCount = DP_TSN_MAX_PORTS,
    .arrUcPrimaryMac = {0x7A, 0xC6, 0xBB, 0x11, 0x11, 0x11},
    .stEthInitParams = {.szHostMac = "04:25:e8:be:a5:9d"},
    .arrStInitializePorts = {
        {
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .ucLinkStatusPolarity = 1,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stMiiClkDelays = {
                .ucEnableRxDelay = 0,
                .ucEnableTxDelay = 0,
                .ucClkSelection = 0,
            },
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .ucPhyPullupCtrl = 0,
                .usPhyAddr = 0,
                .eSpeed = DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI,
            },
        },
        {
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .ucLinkStatusPolarity = 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stMiiClkDelays = {
                .ucEnableRxDelay = 0,
                .ucEnableTxDelay = 1,
                .ucClkSelection = 0,
            },
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .ucPhyPullupCtrl = 0,
                .usPhyAddr = 1,
                .eSpeed = DP_TSN_PHY_SPEED_100,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI,
            },
        },
        {
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .ucLinkStatusPolarity = 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stMiiClkDelays = {
                .ucEnableRxDelay = 0,
                .ucEnableTxDelay = 1,
                .ucClkSelection = 0,
            },
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .ucPhyPullupCtrl = 0,
                .usPhyAddr = 2,
                .eSpeed = DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI,
            },
        },
        {
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .ucLinkStatusPolarity = 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stMiiClkDelays = {
                .ucEnableRxDelay = 0,
                .ucEnableTxDelay = 0,
                .ucClkSelection = 0,
            },
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .ucPhyPullupCtrl = 0,
                .usPhyAddr = 4,
                .eSpeed = DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI,
            },
        },
        {
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .ucLinkStatusPolarity = 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stMiiClkDelays = {
                .ucEnableRxDelay = 0,
                .ucEnableTxDelay = 0,
                .ucClkSelection = 0,
            },
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .ucPhyPullupCtrl = 0,
                .usPhyAddr = 8,
                .eSpeed = DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI,
            },
        },
        {
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .ucLinkStatusPolarity = 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stMiiClkDelays = {
                .ucEnableRxDelay = 0,
                .ucEnableTxDelay = 0,
                .ucClkSelection = 0,
            },
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .ucPhyPullupCtrl = 0,
                .usPhyAddr = 9,
                .eSpeed = DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI,
            },
        },
    },
};

static S_DP_TSN_PtpConfig ptpConfig = {
    .m_arrucSwitchMac = {0x7A, 0xC6, 0xBB, 0x11, 0x11, 0x11},
    .m_ucDomainNumber = 0,
    .m_ucPriority1 = 200,
    .m_ucPriority2 = 200,
    .m_usNumberPtpPorts = 2,
    .m_arrusLinkPortNumber = {2, 6},
    .m_iDelayMechanism = 2,
    .m_iInstanceType = 4,
};

static const S_DP_TSN_VlanConfig VlanConfigs[] = {
    {.m_usVlanId = 1, .m_usPortMap = 0x00F0},
    {.m_usVlanId = 100, .m_usPortMap = 0x0FFF},
    {.m_usVlanId = 200, .m_usPortMap = 0x0FFF},
    {.m_usVlanId = 300, .m_usPortMap = 0x0FFF},
};
static const int vlanCount = sizeof(VlanConfigs) / sizeof(VlanConfigs[0]);

static const S_DP_TSN_FrerConfig FrerConfig[] = {
    {
        .m_uiNodeType = DP_TSN_FRER_NODE_TALKER,
        .m_uiStreamIdType = 2,
        .m_arrucSourceMac = {0x00, 0x08, 0x2D, 0x68, 0x00, 0x0B},
        .m_usVlan = 100,
        .m_uiEgressPortMap = 0x03,
        .m_uiTagged = 1,
        .m_ucTakeNoSequence = 1,
        .m_ucIngressSplitPort = 5,
    },
    {
        .m_uiNodeType = DP_TSN_FRER_NODE_LISTENER,
        .m_uiStreamIdType = 2,
        .m_arrucSourceMac = {0xC0, 0xD6, 0x0A, 0xF9, 0x69, 0xC9},
        .m_usVlan = 100,
        .m_uiEgressPortMap = 0x20,
        .m_uiTagged = 1,
        .m_ucTakeNoSequence = 1,
        .m_usHistoryLength = 5,
        .m_uiResetTimeout = 10000,
    },
    {
        .m_uiNodeType = DP_TSN_FRER_NODE_TALKER,
        .m_uiStreamIdType = 2,
        .m_arrucSourceMac = {0x00, 0x08, 0x2D, 0x68, 0x00, 0x0B},
        .m_usVlan = 200,
        .m_uiEgressPortMap = 0x03,
        .m_uiTagged = 1,
        .m_ucTakeNoSequence = 1,
        .m_ucIngressSplitPort = 5,
    },
    {
        .m_uiNodeType = DP_TSN_FRER_NODE_LISTENER,
        .m_uiStreamIdType = 2,
        .m_arrucSourceMac = {0xC0, 0xD6, 0x0A, 0xF9, 0x69, 0xC9},
        .m_usVlan = 200,
        .m_uiEgressPortMap = 0x20,
        .m_uiTagged = 1,
        .m_ucTakeNoSequence = 1,
        .m_usHistoryLength = 5,
        .m_uiResetTimeout = 10000,
    },
    {
        .m_uiNodeType = DP_TSN_FRER_NODE_TALKER,
        .m_uiStreamIdType = 2,
        .m_arrucSourceMac = {0x00, 0x08, 0x2D, 0x68, 0x00, 0x0B},
        .m_usVlan = 300,
        .m_uiEgressPortMap = 0x03,
        .m_uiTagged = 1,
        .m_ucTakeNoSequence = 1,
        .m_ucIngressSplitPort = 5,
    },
    {
        .m_uiNodeType = DP_TSN_FRER_NODE_LISTENER,
        .m_uiStreamIdType = 2,
        .m_arrucSourceMac = {0xC0, 0xD6, 0x0A, 0xF9, 0x69, 0xC9},
        .m_usVlan = 300,
        .m_uiEgressPortMap = 0x20,
        .m_uiTagged = 1,
        .m_ucTakeNoSequence = 1,
        .m_usHistoryLength = 5,
        .m_uiResetTimeout = 10000,
    },
};
static const int frerCount = sizeof(FrerConfig) / sizeof(FrerConfig[0]);
static DP_TSN_FrerStream_t FrerStreams[sizeof(FrerConfig) / sizeof(FrerConfig[0])];

static S_DP_TSN_FRER_UnicastMulticast_Rule arrSUnicastMulticastRules[] = {
    {.ucSourcePort = 0, .ucBlockedPortMask = 0x02},
    {.ucSourcePort = 1, .ucBlockedPortMask = 0x01},
};
static const uint8_t numberOfRules =
    sizeof(arrSUnicastMulticastRules) / sizeof(arrSUnicastMulticastRules[0]);

static S_DP_TSN_PreemptionConfig_t PreemptionConfigs[DP_TSN_MAX_PORTS] = {
    [0] = {
        .m_iPortMac = DP_TSN_macPort0,
        .m_ucSupport = 1,
        .m_ucIgnorePeer = 1,
        .m_iMinFragmentSize = 0,
        .m_ucVerifyPeriod = 10,
        .m_ucVerifyDisable = 0,
        .m_ucExpressQueueMask = 0x08,
    },
    [1] = {
        .m_iPortMac = DP_TSN_macPort1,
        .m_ucSupport = 1,
        .m_ucIgnorePeer = 1,
        .m_iMinFragmentSize = 0,
        .m_ucVerifyPeriod = 10,
        .m_ucVerifyDisable = 0,
        .m_ucExpressQueueMask = 0x08,
    },
    [2] = {
        .m_iPortMac = DP_TSN_macPort2,
        .m_ucSupport = 0,
        .m_ucIgnorePeer = 0,
        .m_iMinFragmentSize = 0,
        .m_ucVerifyPeriod = 10,
        .m_ucVerifyDisable = 0,
        .m_ucExpressQueueMask = 0xFF,
    },
    [3] = {
        .m_iPortMac = DP_TSN_macPort3,
        .m_ucSupport = 0,
        .m_ucIgnorePeer = 0,
        .m_iMinFragmentSize = 0,
        .m_ucVerifyPeriod = 10,
        .m_ucVerifyDisable = 0,
        .m_ucExpressQueueMask = 0xFF,
    },
    [4] = {
        .m_iPortMac = DP_TSN_macPort4,
        .m_ucSupport = 0,
        .m_ucIgnorePeer = 0,
        .m_iMinFragmentSize = 0,
        .m_ucVerifyPeriod = 10,
        .m_ucVerifyDisable = 0,
        .m_ucExpressQueueMask = 0xFF,
    },
    [5] = {
        .m_iPortMac = DP_TSN_macPort5,
        .m_ucSupport = 0,
        .m_ucIgnorePeer = 0,
        .m_iMinFragmentSize = 0,
        .m_ucVerifyPeriod = 10,
        .m_ucVerifyDisable = 0,
        .m_ucExpressQueueMask = 0xFF,
    },
};
static const int preemptionCount = 2;

static const S_DP_TSN_Sched_Gate_Params_t SchedGateConfigs[DP_TSN_MAX_PORTS] = {
    [0] = {
        .m_ucPort = 0,
        .m_ucGateEnabled = 1,
        .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 255,
        .m_uiAdminCycleTimeNumerator = 1,
        .m_uiAdminCycleTimeDenominator = 2000,
        .m_ucGuardBandGateEvent = 0,
        .m_ucGuardBandHoldEvent = 0,
        .m_uiAdminCycleTimeExtension = 0,
        .m_ullAdminBaseTimeSeconds = 0,
        .m_uiAdminBaseTimeNanoseconds = 0,
        .m_ucControlListLength = 4,
        .m_arrControlList = {
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 100000,
                .m_ucGateStateValue = 0x84,
            },
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 150000,
                .m_ucGateStateValue = 0x82,
            },
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 250000,
                .m_ucGateStateValue = 0x81,
            },
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 0,
                .m_ucGateStateValue = 0x80,
            },
        },
    },
    [1] = {
        .m_ucPort = 1,
        .m_ucGateEnabled = 1,
        .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 255,
        .m_uiAdminCycleTimeNumerator = 1,
        .m_uiAdminCycleTimeDenominator = 2000,
        .m_ucGuardBandGateEvent = 0,
        .m_ucGuardBandHoldEvent = 0,
        .m_uiAdminCycleTimeExtension = 0,
        .m_ullAdminBaseTimeSeconds = 0,
        .m_uiAdminBaseTimeNanoseconds = 0,
        .m_ucControlListLength = 4,
        .m_arrControlList = {
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 100000,
                .m_ucGateStateValue = 0x84,
            },
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 150000,
                .m_ucGateStateValue = 0x82,
            },
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 250000,
                .m_ucGateStateValue = 0x81,
            },
            {
                .m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES,
                .m_uiTimeIntervalValue = 0,
                .m_ucGateStateValue = 0x80,
            },
        },
    },
    [2] = {
        .m_ucPort = 2,
        .m_ucGateEnabled = 1,
        .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 255,
        .m_uiAdminCycleTimeNumerator = 1,
        .m_uiAdminCycleTimeDenominator = 2000,
    },
    [3] = {
        .m_ucPort = 3,
        .m_ucGateEnabled = 1,
        .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 255,
        .m_uiAdminCycleTimeNumerator = 1,
        .m_uiAdminCycleTimeDenominator = 2000,
    },
    [4] = {
        .m_ucPort = 4,
        .m_ucGateEnabled = 1,
        .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 255,
        .m_uiAdminCycleTimeNumerator = 1,
        .m_uiAdminCycleTimeDenominator = 2000,
    },
    [5] = {
        .m_ucPort = 5,
        .m_ucGateEnabled = 1,
        .m_ucConfigChange = 1,
        .m_ucAdminGateStates = 255,
        .m_uiAdminCycleTimeNumerator = 1,
        .m_uiAdminCycleTimeDenominator = 2000,
    },
};
static const uint8_t schedGatePortMask = (1U << 0) | (1U << 1);

#endif
