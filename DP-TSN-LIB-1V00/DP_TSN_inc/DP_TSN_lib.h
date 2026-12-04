
#ifndef __DP_TSN_LIB__
#define __DP_TSN_LIB__

#include <stdbool.h>
#include <stdint.h>

#define DP_FAILED -1
#define DP_SUCCESS 0

#define MAX_MONITOR_PORTS 6

#define DP_NAME_MAX_LEN (63 + 1)
#define DP_PART_NUMBER_LEN (13 + 1)
#define DP_VERSION_MAX_LEN (11 + 1)

#define DP_TSN_MAX_PORTS 6
#define DP_TSN_MAC_LEN 6
#define DP_TSN_MAX_STR_LEN 128

#define DP_TSN_INTF_SPI 1
#define DP_TSN_INTF_ETH 2
/* -------------------------------------------------------------------------- */
/* Type Definitions                                                           */
/* -------------------------------------------------------------------------- */

typedef int8_t dpTsnID_t;

/* -------------------------------------------------------------------------- */
/* Enumerations                                                               */
/* -------------------------------------------------------------------------- */

typedef enum {
  DP_TSN_RMII_MODE = 0,
  DP_TSN_RGMII_MODE = 1,
  DP_TSN_SGMII_MODE = 2,
  DP_TSN_SGMII_MODE_1000_BASE_SX_LX = 3,
  DP_TSN_SGMII_MODE_1000_BASE_KX = 4,
  DP_TSN_SGMII_MODE_100_BASE_FX = 5,
  DP_TSN_INVALID_MII_MODE = 6,
  DP_TSN_MII_MODE_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_MiiMode_t;

typedef enum {
  DP_TSN_PHY_ADIN1100 = 0,
  DP_TSN_PHY_ADIN1200 = 1,
  DP_TSN_PHY_ADIN1300 = 2,
  DP_TSN_PHY_UNMANAGED = 3,
  DP_TSN_PHY_TYPE_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhyType_t;

typedef enum {
  DP_TSN_PHY_SPEED_10 = 0,
  DP_TSN_PHY_SPEED_100 = 1,
  DP_TSN_PHY_SPEED_1000 = 2,
  DP_TSN_PHY_SPEED_UNKNOWN = 3,
  DP_TSN_PHY_SPEED_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhySpeed_t;

typedef enum {
  DP_TSN_PHY_DUPLEX_MODE_HALF = 0,
  DP_TSN_PHY_DUPLEX_MODE_FULL = 1,
  DP_TSN_PHY_DUPLEX_UNKNOWN = 2,
  DP_TSN_PHY_DUPLEX_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhyDuplexMode_t;

typedef enum {
  DP_TSN_MDIX_UNK = 0,
  DP_TSN_AUTO_MDIX = 1,
  DP_TSN_AUTO_MDI = 2,
  DP_TSN_MDI = 3,
  DP_TSN_MDIX = 4,
  DP_TSN_MDI_MDIX_LAST_ENTRY = 0x7FFFFFFF
} DP_TSN_PhyMdiMdixConfig_t;

typedef enum {
  DP_TSN_SPI_NOT_USED = 0,
  DP_TSN_SPI_SINGLE_MODE = 1,
  DP_TSN_SPI_DUAL_MODE = 2,
  DP_TSN_SPI_QUAD_MODE = 4
} DP_TSN_PortSpiMode_t;

typedef enum {
  DP_TSN_PORT_ETH_INTERFACE = 0,
  DP_TSN_PORT_SPI_INTERFACE = 1
} DP_TSN_PortIntfType_t;

typedef enum {
  DP_TSN_FILTER_OP_ADD_SRC_MAC = 0,
  DP_TSN_FILTER_OP_REMOVE_SRC_MAC = 1,
  DP_TSN_FILTER_OP_ADD_DST_MAC = 2,
  DP_TSN_FILTER_OP_REMOVE_DST_MAC = 3,
  DP_TSN_FILTER_OP_ADD_ETYPE = 4,
  DP_TSN_FILTER_OP_REMOVE_ETYPE = 5,
  DP_TSN_FILTER_OP_REMOVE_ALL = 6
} DP_TSN_PortFilterOperation_t;

// Mirror of SES_timerMode_t
typedef enum {
  DP_timerModeTsnOut,
  DP_timerModeFidoOut,
  DP_timerModeFidoIn,
  DP_timerModePeriodicOut,
  DP_timerModeCaptureIn,
  DP_timerModeIntLocalOut,
  DP_timerModeIntSpiOut,
  DP_timerModeIsGpio,
  DP_timerMode1PpsPeriodicOut,
  DP_timerModeLastEntry = 0x7FFFFFFF
} DP_timerMode_t;

// Mirror of SES_gpioTimerSignal_t
typedef enum {
  DP_gpio0,
  DP_gpio1,
  DP_gpio2,
  DP_gpio3,
  DP_gpio4,
  DP_gpio5,
  DP_gpio6,
  DP_gpio7,
  DP_gpioInvalid,
  DP_signalLastEntry = 0x7FFFFFFF
} DP_TSN_gpioTimerSignal_t;

// Mirror of SES_gpioTimerstate_t
typedef enum {
  DP_gpioTimerDisabled = 0x00,
  DP_gpioTimerEnabled = 0x01,
  DP_timerStateLastEntry = 0x7FFFFFFF
} DP_TSN_gpioTimerstate_t;

typedef enum {
    DP_clearOutput = 0,
    DP_setOutput = 1
} DP_TSN_GpioOutState_t;

/* -------------------------------------------------------------------------- */
/* Sub-Structures                                                             */
/* -------------------------------------------------------------------------- */

typedef struct {
  bool autoNegEnable;
  uint8_t phyPullupCtrl;
  uint16_t phyAddr;
  DP_TSN_PhySpeed_t speed;
  DP_TSN_PhyDuplexMode_t duplexMode;
  DP_TSN_PhyMdiMdixConfig_t crossover;
} DP_TSN_PhyConfiguration_t;

typedef struct {
  uint8_t enableRxDelay;
  uint8_t enableTxDelay;
  uint8_t clkSelection;
} DP_TSN_MiiClkConfig_t;

typedef struct {
  uint32_t enablePort;
  DP_TSN_MiiMode_t mii;
  DP_TSN_MiiClkConfig_t miiClkDelays;
  uint8_t linkStatusPolarity;
  DP_TSN_PhyType_t phyType;
  DP_TSN_PhyConfiguration_t phyConfig;
} DP_TSN_PortInit_t;

typedef struct {
  const char *spiDevice;
  const char *gpioPin;
  uint32_t speed;
  DP_TSN_PortSpiMode_t spiMode;
} DP_TSN_PortSpidevInitParams_t;

/* -------------------------------------------------------------------------- */
/* Function Pointers for Driver Operations                                    */
/* -------------------------------------------------------------------------- */

typedef int32_t (*DP_TSN_PortInitFunc_t)(void *param_p,
                                         DP_TSN_PortIntfType_t *intfType_p,
                                         uint8_t *srcMac_p);

typedef int32_t (*DP_TSN_PortReleaseFunc_t)(int intfHandle);

typedef int32_t (*DP_TSN_PortSendMessageFunc_t)(int intfHandle, int size,
                                                void *data_p);

typedef int32_t (*DP_TSN_PortUpdateFilterFunc_t)(
    int intfHandle, uint8_t *mac_p, uint16_t ethertype,
    DP_TSN_PortFilterOperation_t filterOperation);

typedef struct {
  DP_TSN_PortInitFunc_t init_p;
  DP_TSN_PortReleaseFunc_t release_p;
  DP_TSN_PortSendMessageFunc_t sendMessage_p;
  DP_TSN_PortUpdateFilterFunc_t updateFilter_p;
} DP_TSN_DriverFunctions_t;

/* -------------------------------------------------------------------------- */
/* Main Initialization Structure                                              */
/* -------------------------------------------------------------------------- */

typedef struct S_DP_TSN_EthInitParams {
  char szHostMac[DP_TSN_MAX_STR_LEN];
} DP_TSN_EthInitParams_t;

typedef struct S_DP_TSN_Init {
  int32_t iInterfaceId;
  int32_t iDeviceId;
  uint8_t ucPortCount;
  uint8_t arrUcPrimaryMac[DP_TSN_MAC_LEN];
  DP_TSN_PortInit_t arrStInitializePorts[DP_TSN_MAX_PORTS];

  uint8_t ucInterfaceFlag;

  DP_TSN_PortSpidevInitParams_t stSpiInitParams;
  DP_TSN_EthInitParams_t stEthInitParams;

  DP_TSN_DriverFunctions_t stDriverFunctions;
} S_DP_TSN_Init_t;

/* -------------------------------------------------------------------------- */
/* Firmware Info Structure                                                    */
/* -------------------------------------------------------------------------- */
typedef struct {
  uint32_t uiAppInfoVersion;    /**< Version of this structure definition */
  uint32_t uiBuildNumber;       /**< Firmware build number */
  char szName[DP_NAME_MAX_LEN]; /**< Name */
  char szPartNum[DP_PART_NUMBER_LEN]; /**< Part number of the device */
  char szVersion[DP_VERSION_MAX_LEN]; /**< Version of the firmware */
} S_DP_TSN_AppInfo_t;

/* -------------------------------------------------------------------------- */
/* Port Status   Structure                                                    */
/* -------------------------------------------------------------------------- */
typedef struct {
  uint32_t uiRxByte;       /**< Bytes received */
  uint32_t uiRxUnicast;    /**< Unicast packets received */
  uint32_t uiRxBroadcast;  /**< Broadcast packets received */
  uint32_t uiRxMulticast;  /**< Multicast packets received */
  uint32_t uiRxAlignError; /**< Frames received with alignment error */
  uint32_t uiRxFcsError;   /**< Frames received with CRC/FCS error */
  uint32_t uiRxLargeError; /**< Frames received with large frame error */
  uint32_t uiRxMacError;   /**< Frames with RX MAC errors */

  uint32_t uiTxByte;       /**< Bytes transmitted */
  uint32_t uiTxUnicast;    /**< Unicast packets transmitted */
  uint32_t uiTxBroadcast;  /**< Broadcast packets transmitted */
  uint32_t uiTxMulticast;  /**< Multicast packets transmitted */
  uint32_t uiTxSingleColl; /**< Frames transmitted after single collision */
  uint32_t uiTxMultiColl;  /**< Frames transmitted after multiple collisions */
  uint32_t uiTxExcessColl; /**< Frames dropped after excessive collisions */
  uint32_t uiTxLateColl;   /**< Frames with a collision after 512 bits */
  uint32_t uiTxDeferred;   /**< Frames delayed by traffic */
  uint32_t uiTxMacError;   /**< Frames with TX MAC errors */
} S_DP_TSN_PortStatistic_t;

// PTP Config Structure
typedef struct SPtpConfig {
  uint8_t m_arrucSwitchMac[6];
  uint8_t m_ucDomainNumber;
  uint8_t m_ucPriority1;
  uint8_t m_ucPriority2;
  uint16_t m_usNumberPtpPorts;
  uint16_t m_arrusLinkPortNumber[6];
  int m_iInstanceType;
  int m_iDelayMechanism;
} S_DP_TSN_PtpConfig;

typedef struct {
  DP_TSN_gpioTimerstate_t m_iState;
  uint8_t m_ucDirection;
  uint8_t m_ucPad[3];
} DP_TSN_gpioConfig_t;

typedef struct {
  DP_TSN_gpioConfig_t m_iGpioConfig;
  DP_timerMode_t m_iTimerMode;
  uint32_t m_uiOutputHighPulseWidth;
  uint32_t m_uiOutputLowPulseWidth;
  uint32_t m_uiOutputPhase;
  uint8_t m_ucOutputTimer;
  uint8_t m_ucActualPinStatus;
  uint8_t m_ucCaptureEdge;
  uint8_t m_ucPad;
} DP_TSN_PPS_gpioTimerConfig_t;

typedef struct {
  int32_t m_iInterfaceIdx;
  uint32_t m_uiCapture;         /**< From input capture channel 0 or 1 */
  uint64_t m_ullFreeTimestamp;  /**< Free-running timer capture in nanoseconds */
  uint64_t m_ullSynt0Timestamp; /**< Syntonized timer 0 capture in nanoseconds */
  uint64_t m_ullSynt1Timestamp; /**< Syntonized timer 1 capture in nanoseconds */
} DP_TSN_PPS_inputCaptureEventParam_t;

// PTP Status
typedef struct SPortStatus {
  int m_iPortIndex;
  int m_iPortState;
  uint8_t m_ucAsCapable;
  uint8_t m_ucSyncLocked;
  int64_t m_liMeanLinkDelayNs;
  uint8_t m_arrucGrandmasterMac[6];
} S_DP_TSN_PortStatus;

typedef struct SCmldsStatus {
  uint8_t m_ucCmldsEnabled;
  int64_t m_liMeanLinkDelayNs;
} S_DP_TSN_CmldsStatus;

typedef struct SPtpStatusReport {
  int m_iNumPorts;
  S_DP_TSN_PortStatus m_arrsPorts[6];
  S_DP_TSN_CmldsStatus m_arrsCmlds[3];
} S_DP_TSN_PtpStatusReport;

typedef struct SFrerConfig {
  uint32_t m_uiNodeType;
  uint32_t m_uiStreamIdType;

  uint8_t m_arrucSourceMac[6];
  uint8_t m_arrucDestMac[6];
  uint16_t m_usVlan;

  uint8_t m_arrucActiveDestMacDown[6];
  uint8_t m_arrucActiveDestMacUp[6];
  uint16_t m_usVlanUp;

  uint8_t m_arrucSourceIp[4];
  uint8_t m_arrucDestIp[4];
  uint16_t m_usSourcePort;
  uint16_t m_usDestPort;
  uint32_t m_uiNextProtocol;

  uint8_t m_arrucSourceMacMask[6];
  uint8_t m_arrucDestMacMask[6];
  uint8_t m_arrucMsduMask[4];
  uint8_t m_arrucMsduMatch[4];
  uint16_t m_usMsduMaskLength;

  uint32_t m_uiEgressPortMap;
  uint8_t m_ucIngressSplitPort;
  uint16_t m_usHistoryLength;
  uint32_t m_uiResetTimeout;
  uint8_t m_ucTakeNoSequence;
  uint32_t m_uiTagged;

} S_DP_TSN_FrerConfig;

typedef struct SDpFrerPortStats {
  uint8_t ucPort;
  uint32_t uiStreams;
  uint64_t ullPassedPkts;
  uint64_t ullDiscardedPkts;
  uint64_t ullOutOfOrderPkts;
  uint64_t ullLostPkts;
  uint64_t ullTaglessPkts;
  uint64_t ullResets;
  uint64_t ullEncoderErrPkts;
  int32_t iReadStatus;
} DP_TSN_FRER_Port_Stats_t;

typedef struct SDpFrerStatus {
  uint8_t ucNumPortsPopulated;
  DP_TSN_FRER_Port_Stats_t arrPortStats[MAX_MONITOR_PORTS];
} S_DP_TSN_FRER_Status;

typedef struct SFrerUnicastMulticastRule {
  uint8_t ucSourcePort;
  uint8_t ucBlockedPortMask;
} S_DP_TSN_FRER_UnicastMulticast_Rule;

typedef struct {
    uint16_t m_usVlanId;
    uint16_t m_usPortMap;
} S_DP_TSN_VlanConfig;

typedef struct SDpVlanStatus {
  int32_t mode;
  int32_t type;
  int32_t mode_rv;
  int32_t type_rv;
} S_DP_TSN_Vlan_Status_t;

typedef struct SPreemptionConfig {
  uint8_t m_ucSupport;
  uint8_t m_ucIgnorePeer;
  uint8_t m_ucVerifyPeriod;
  uint8_t m_ucVerifyDisable;
  uint8_t m_ucExpressQueueMask;
  int32_t m_iPortMac;
  int32_t m_iMinFragmentSize;
} S_DP_TSN_PreemptionConfig_t;

typedef struct {
  uint32_t m_uiSupported;
  int32_t m_eVerifyStatus;
  uint32_t m_uiEnableTx;
  uint32_t m_uiVerifyDisableTx;
  uint32_t m_uiStatusTx;
  uint32_t m_uiVerifyTimeMs;
  uint32_t m_uiAddFragSize;
  uint32_t m_uiFrameAssemblyErrorCount;
  uint32_t m_uiFrameSmdErrorCount;
  uint32_t m_uiFrameAssemblyOkCount;
  uint32_t m_uiFragCountRx;
  uint32_t m_uiFragCountTx;
  uint32_t m_uiHoldCount;
} S_DP_TSN_PreemptionStatus_t;

typedef enum {
  DP_TSN_macPrimary = 0, /**< Primary MAC (Index 0) */
  DP_TSN_macPort0 = 1,   /**< MAC for port 0 (Index 1) */
  DP_TSN_macPort1 = 2,   /**< MAC for port 1 (Index 2) */
  DP_TSN_macPort2 = 3,   /**< MAC for port 2 (Index 3) */
  DP_TSN_macPort3 = 4,   /**< MAC for port 3 (Index 4) */
  DP_TSN_macPort4 = 5,   /**< MAC for port 4 (Index 5) */
  DP_TSN_macPort5 = 6,   /**< MAC for port 5 (Index 6) */
  DP_TSN_macPortLastEntry =
      0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} DP_TSN_mac_t;

int32_t DP_TSN_Init(S_DP_TSN_Init_t *in_pSetup);
int32_t DP_TSN_DeInit(S_DP_TSN_Init_t *setup);
int32_t DP_TSN_Reset(void);

int32_t DP_TSN_GetLinkState(uint8_t in_ucPort);
int32_t DP_TSN_GetFirmwareVersion(S_DP_TSN_AppInfo_t *out_sAppInfo);
int32_t DP_TSN_GetPortStatus(uint8_t in_uiPort,
                             S_DP_TSN_PortStatistic_t *out_sPortStats);

int32_t DP_TSN_PTP_Init(S_DP_TSN_PtpConfig *in_pConfig);
int32_t DP_TSN_PTP_Status(int in_iInput,
                          S_DP_TSN_PtpStatusReport *out_psReport);

int32_t DP_TSN_PPS_InputCapture_Init(int32_t in_iGpioTimerPin);
int32_t DP_TSN_PPS_Timer_Event_Register(void *in_pvCallbackFptr);

int32_t DP_SetGpioDirection(DP_TSN_gpioTimerSignal_t pin, const DP_TSN_gpioConfig_t* config);
int32_t DP_SetGpioOut(DP_TSN_gpioTimerSignal_t pin, DP_TSN_GpioOutState_t state);

int32_t DP_TSN_SetVlanMode(uint16_t in_usVid, uint16_t in_usMap);
void DP_TSN_GetVlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId, S_DP_TSN_Vlan_Status_t *out_psVlanStatus);
int32_t DP_TSN_ResetVlanPort(DP_TSN_mac_t in_targetPort);

int32_t DP_TSN_FRER_Init(const S_DP_TSN_FrerConfig in_arrsConfig[], int32_t out_arriFrerTableIdx[], uint32_t in_uiNumOfNode);
int32_t DP_TSN_FRER_Status(const uint32_t in_kuiListenerFrerTableIndex, S_DP_TSN_FRER_Status *out_pDpStruct);
int32_t DP_TSN_FRER_UnicastMulticast(const S_DP_TSN_FRER_UnicastMulticast_Rule *in_pkRules, const uint8_t in_kucRuleCount);

int32_t DP_TSN_Set_Preemption(S_DP_TSN_PreemptionConfig_t *in_psPreemptionConfig);
int32_t DP_TSN_Disable_Preemption(DP_TSN_mac_t in_iPort);
int32_t DP_TSN_Get_PreemptionStatus(DP_TSN_mac_t in_port, S_DP_TSN_PreemptionStatus_t *out_pPreemptionStatus);

/* -------------------------------------------------------------------------- */
/* Scheduled Traffic (Qbv) Gate Parameters Structure                          */
/* -------------------------------------------------------------------------- */

#define DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES 32

typedef struct {
  uint8_t m_ucGateStateValue;
  uint32_t m_uiTimeIntervalValue;
  uint32_t m_uiOperationName;
} S_DP_TSN_Sched_Operational_Gate_Entry_t;

typedef struct {
  uint8_t m_ucConfigPending;
  uint8_t m_ucOperGateStates;
  uint32_t m_uiOperCycleTimeNumerator;
  uint32_t m_uiOperCycleTimeDenominator;
  uint64_t m_ullOperBaseTimeSeconds;
  uint32_t m_uiOperBaseTimeNanoseconds;
  uint64_t m_ullCurrentTimeSeconds;
  uint32_t m_uiCurrentTimeNanoseconds;
  S_DP_TSN_Sched_Operational_Gate_Entry_t
      m_arrControlList[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES];
} S_DP_TSN_Sched_Gate_Operational_t;

typedef struct {
  uint32_t m_uiConfigChangeError;
  uint32_t m_arrTransmissionOverrun[8];
} S_DP_TSN_Sched_Gate_Stats_t;

typedef enum {
  DP_TSN_SCHED_SET_AND_RELEASE_MAC = 0,
  DP_TSN_SCHED_SET_AND_HOLD_MAC    = 1,
  DP_TSN_SCHED_SET_GATE_STATES     = 2
} DP_TSN_Sched_Op_Name_t;

typedef DP_TSN_Sched_Op_Name_t E_DP_TSN_Sched_Op_Name_t;

typedef struct {
  DP_TSN_Sched_Op_Name_t m_eOperationName;
  uint32_t m_uiTimeIntervalValue;
  uint8_t m_ucGateStateValue;
} S_DP_TSN_Sched_Gate_Control_Entry_t;

typedef struct SSchedGateParams {
  uint8_t m_ucPort;
  uint8_t m_ucGateEnabled;
  uint8_t m_ucConfigChange;
  uint8_t m_ucGuardBandGateEvent;
  uint8_t m_ucGuardBandHoldEvent;
  uint8_t m_ucAdminGateStates;
  uint8_t m_ucControlListLength;
  S_DP_TSN_Sched_Gate_Control_Entry_t m_arrControlList[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES];
  uint32_t m_uiAdminCycleTimeNumerator;
  uint32_t m_uiAdminCycleTimeDenominator;
  uint32_t m_uiAdminCycleTimeExtension;
  uint64_t m_ullAdminBaseTimeSeconds;
  uint32_t m_uiAdminBaseTimeNanoseconds;
} S_DP_TSN_Sched_Gate_Params_t;

int32_t DP_TSN_Set_ScheduledTrafficGateParams(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Params_t *in_psGateParams);
int32_t DP_TSN_Get_ScheduledTrafficGateOperational(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Operational_t *out_psOperational);
int32_t DP_TSN_Get_ScheduledTrafficGateStats(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Stats_t *out_psStats);

int32_t DP_TSN_UploadFirmwareFromBin(int8_t in_sesId, const char *in_pBinFileName);
void DP_TSN_ImageLoaderSingleblock_Array(void);

#endif /* __DP_TSN_LIB__ */
