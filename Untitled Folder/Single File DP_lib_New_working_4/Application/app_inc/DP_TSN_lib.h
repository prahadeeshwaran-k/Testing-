
#ifndef DP_TSN_LIB_H
#define DP_TSN_LIB_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Status-returning APIs report DP_TSN_OK on success.
 * DP status names use the same numeric values as the corresponding SES codes.
 * Some firmware update errors are positive. Test for a nonzero status.
 */
/* Common status codes */
#define DP_TSN_OK                                    0
#define DP_TSN_ERROR                                 (-1)
#define DP_TSN_PARAM_ERROR                           (-2)
#define DP_TSN_MEMORY_ERROR                          (-3)
#define DP_TSN_VERSION_ERROR                         (-4)
#define DP_TSN_TIMEOUT                               (-5)
#define DP_TSN_UNKNOWN                               (-6)
#define DP_TSN_DEVICE_NOT_RESPONDING                 (-7)
#define DP_TSN_ALREADY_INITIALIZED                   (-8)
#define DP_TSN_NOT_INITIALIZED                       (-9)
#define DP_TSN_WPCAP_DLL_NOT_FOUND                   (-10)

/* Asset specific error codes */
#define DP_TSN_INVALID_FIRMWARE                      (-100)
#define DP_TSN_FIRMWARE_UPDATE_FAILURE               (-101)
#define DP_TSN_DYNAMIC_TABLE_FULL                    (-102)
#define DP_TSN_NO_RESOURCES                          (-103)
#define DP_TSN_DYNAMIC_TABLE_BUSY                    (-104)
#define DP_TSN_EXT_RULE_ALREADY_INSTALLED            (-107)
#define DP_TSN_FIRMWARE_UPDATE_DISABLED              (-108)
#define DP_TSN_SECURITY_VER_MISMATCH                 (-110)
#define DP_TSN_ROLLBACK_CTR_FULL                     (-111)
#define DP_TSN_ROLLBACK_INCREMENT_FAIL               (-112)
#define DP_TSN_WRITE_MISMATCH                        (-113)
#define DP_TSN_WRITE_PROTECT                         (-114)

#define DP_TSN_SEND_ERROR                            (-120)
#define DP_TSN_BUSY                                  (-121)
#define DP_TSN_BUFFER_ERROR                          (-122)
#define DP_TSN_TX_BUSY                               (-123)
#define DP_TSN_PCAP_ADAPTOR_OPEN_FAIL                (-124)
#define DP_TSN_PCAP_SEND_PACKET_FAIL                 (-125)
#define DP_TSN_THREAD_FAIL                           (-126)
#define DP_TSN_MAC_NOT_FOUND                         (-127)
#define DP_TSN_PCAP_FILTER_COMPILE_FAIL              (-128)
#define DP_TSN_PCAP_FILTER_SET_FAIL                  (-129)

#define DP_TSN_RPC_BAD_REQ_BUF                       (-200)
#define DP_TSN_RPC_ALREADY_RETURNED                  (-201)
#define DP_TSN_RPC_NO_REQ_BUFFERS                    (-202)
#define DP_TSN_RPC_API_NOT_FOUND                     (-203)
#define DP_TSN_RPC_API_FAILURE                       (-204)
#define DP_TSN_RPC_API_SUCCESS                       (-205)
#define DP_TSN_RPC_SEM_ALREADY_RETURNED              (-206)
#define DP_TSN_RPC_NO_RES_DATASTORES                 (-207)

#define DP_TSN_SCHEDULE_TOO_SHORT                    (-300)
#define DP_TSN_SCHEDULE_TOO_LONG                     (-301)
#define DP_TSN_CYCLE_EXTENSION_TOO_LONG              (-302)
#define DP_TSN_CYCLE_TIME_NOT_PRODUCIBLE             (-303)
#define DP_TSN_GUARD_BAND_INSERTION_UNSUCCESSFUL     (-304)
#define DP_TSN_INVALID_BASETIME                      (-305)
#define DP_TSN_INVALID_CYCLETIME                     (-306)

/* LLDP specific error codes */
#define DP_TSN_LLDP_INVALID_RX_FRAME                 (-400)
#define DP_TSN_LLDP_INVALID_TLV                      (-401)
#define DP_TSN_LLDP_TLV_NOT_FOUND                    (-402)

#define DP_TSN_INVALID_DEVICE                        (-500)
#define DP_TSN_INVALID_INTERFACE                     (-501)
/* Note: Reserved range of values is from (-502) to (-565) for all port combinations */
#define DP_TSN_PHY_COMMS_ERROR_BITMASK               (-502)

#define DP_TSN_NO_INTERFACE_ENTRIES_AVAILABLE        (-600)
#define DP_TSN_CANNOT_REMOVE_ASSIGNED_INTERFACE      (-601)
#define DP_TSN_INTERFACE_INITIALIZATION_FAILED       (-602)
#define DP_TSN_NO_DEVICE_ENTRY_AVAILABLE             (-603)
#define DP_TSN_DEVICE_NOT_INITIALIZED                (-604)
#define DP_TSN_DEVICE_MAC_MISMATCH                   (-605)

/* MSTP specific error codes */
#define DP_TSN_MSTP_PARSE_ERROR                      (-700)
#define DP_TSN_MSTP_INTERVALS_UNSORTED               (-701)
#define DP_TSN_MSTP_INTERVALS_OVERLAP                (-702)
#define DP_TSN_MSTP_INSTANCES_EXCEEDED               (-703)
#define DP_TSN_MSTP_MSTI_NOT_CREATED                 (-704)
#define DP_TSN_MSTP_PORT_NOT_ENABLED                 (-705)
#define DP_TSN_MSTP_VLAN_ALREADY_ADDED               (-706)

#define DP_TSN_OTHER_REDUNDANCY_PROTO_ACTIVE         (-800)

#define DP_TSN_VLAN_CONFIG_NOT_ALLOWED               (-900)

/* Sendlist specific error codes */
#define DP_TSN_SENDLIST_NOT_CREATED                  (-1000)
#define DP_TSN_SUBLIST_NOT_CREATED                   (-1001)
#define DP_TSN_SUBLIST_ALREADY_CREATED               (-1002)
#define DP_TSN_ERROR_MSTP_ENABLED                    (-1003)

/* PHY specific error codes */
#define DP_TSN_PHY_BUSY                              (-2000)
#define DP_TSN_PHY_NOT_FOUND                         (-2001)

/* Errors detected by the DP TSN library. */
#define DP_TSN_UNSUPPORTED_INTERFACE                 (-3000)
#define DP_TSN_INVALID_FILE_TYPE                     (-3001)
#define DP_TSN_FILE_NOT_FOUND                        (-3002)
#define DP_TSN_FILE_OPEN_ERROR                       (-3003)
#define DP_TSN_FILE_READ_ERROR                       (-3004)
#define DP_TSN_INVALID_FIRMWARE_SIZE                 (-3005)
#define DP_TSN_UNEXPECTED_STATUS                    (-3006)

/* Firmware update progress values and status codes shared with SES. */
#define DP_TSN_STATUS_FW_UPDATE_INITIAL              1
#define DP_TSN_STATUS_BL_HEADER_BIN_START           30
#define DP_TSN_STATUS_BL_HEADER_BIN_TRANSFERED      40
#define DP_TSN_STATUS_BL_IMAGE_BIN_START            50
#define DP_TSN_STATUS_BL_IMAGE_BIN_TRANSFERED       60
#define DP_TSN_STATUS_FW_HEADER_BIN_START           70
#define DP_TSN_STATUS_FW_HEADER_BIN_TRANSFERED      80
#define DP_TSN_STATUS_FW_IMAGE_BIN_START            90
#define DP_TSN_STATUS_FW_IMAGE_BIN_TRANSFERED      100

#define DP_TSN_FWU_STARTED                         244
#define DP_TSN_IMG_BLK_SIZE_INVALID                 245
#define DP_TSN_FWU_ABORTED                         246
#define DP_TSN_IMAGE_SIZE_INVALID                   247
#define DP_TSN_REQUEST_INVALID                     249
#define DP_TSN_FILE_TYPE_INVALID                   250
#define DP_TSN_FW_DEVICE_NOT_RESPONDING             251
#define DP_TSN_FWU_BUSY                            252
#define DP_TSN_IMG_HASH_INVALID_RESPONSE            253
#define DP_TSN_SEC_HDR_VALIDATE_FAILED_RESPONSE     254
#define DP_TSN_ABORTED_BY_DEVICE                   255

#define DP_TSN_LINK_DOWN 0
#define DP_TSN_LINK_UP   1

/* Aliases matching the SES names exactly. */
#define DP_TSN_DEVICE_NOT_RESPOND DP_TSN_DEVICE_NOT_RESPONDING
#define DP_TSN_NOT_INTIALIZED DP_TSN_NOT_INITIALIZED
#define DP_TSN_BUF_ERR DP_TSN_BUFFER_ERROR

/* Compatibility aliases for existing callers. */
#define DP_SUCCESS DP_TSN_OK
#define DP_FAILED DP_TSN_ERROR

/* Sentinel for an unassigned device or interface ID. */
#define DP_TSN_UNASSIGNED_ID (-1)

#define MAX_MONITOR_PORTS 6

#define DP_NAME_MAX_LEN (63 + 1)
#define DP_PART_NUMBER_LEN (13 + 1)
#define DP_VERSION_MAX_LEN (11 + 1)

#define DP_TSN_MAX_PORTS 6
#define DP_TSN_MAC_LEN 6
#define DP_TSN_MAX_STR_LEN 128

#define DP_TSN_INTF_SPI 1
#define DP_TSN_INTF_ETH 2

#define DP_TSN_MAX_VLAN_FORWARDING_ENTRIES 128
#define DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES 32
/* -------------------------------------------------------------------------- */
/* Type Definitions                                                           */
/* -------------------------------------------------------------------------- */

/* Values 0 through 100 are progress percentages. Higher values are firmware statuses. */
typedef void (*DP_TSN_FirmwareStatusCallback_t)(uint8_t status);
typedef int32_t (*DP_TSN_PpsEventCallback_t)(int8_t deviceId, int32_t eventId, void *param);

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
  bool bAutoNegEnable;
  uint8_t ucPhyPullupCtrl;
  uint16_t usPhyAddr;
  DP_TSN_PhySpeed_t eSpeed;
  DP_TSN_PhyDuplexMode_t eDuplexMode;
  DP_TSN_PhyMdiMdixConfig_t eCrossover;
} DP_TSN_PhyConfiguration_t;

typedef struct {
  uint8_t ucEnableRxDelay;
  uint8_t ucEnableTxDelay;
  uint8_t ucClkSelection;
} DP_TSN_MiiClkConfig_t;

typedef struct {
  uint32_t uiEnablePort;
  DP_TSN_MiiMode_t eMii;
  DP_TSN_MiiClkConfig_t stMiiClkDelays;
  uint8_t ucLinkStatusPolarity;
  DP_TSN_PhyType_t ePhyType;
  DP_TSN_PhyConfiguration_t stPhyConfig;
} DP_TSN_PortInit_t;

typedef struct {
  const char *pSpiDevice;
  const char *pGpioPin;
  uint32_t uiSpeed;
  DP_TSN_PortSpiMode_t eSpiMode;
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

/* Current time and time-scale information reported by a PTP instance. */
typedef struct {
  uint64_t m_ullSeconds;
  uint32_t m_uiNanoseconds;
  int16_t m_iCurrentUtcOffset;
  uint8_t m_ucCurrentUtcOffsetValid;
  uint8_t m_ucPtpTimescale;
  uint8_t m_ucTimeTraceable;
  uint8_t m_ucFrequencyTraceable;
} S_DP_TSN_SwitchTime_t;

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
typedef enum {
  DP_TSN_PTP_PORT_STATE_INITIALIZING = 1,
  DP_TSN_PTP_PORT_STATE_FAULTY = 2,
  DP_TSN_PTP_PORT_STATE_DISABLED = 3,
  DP_TSN_PTP_PORT_STATE_LISTENING = 4,
  DP_TSN_PTP_PORT_STATE_PRE_TRANSMITTER = 5,
  DP_TSN_PTP_PORT_STATE_TRANSMITTER = 6,
  DP_TSN_PTP_PORT_STATE_PASSIVE = 7,
  DP_TSN_PTP_PORT_STATE_UNCALIBRATED = 8,
  DP_TSN_PTP_PORT_STATE_RECEIVER = 9
} DP_TSN_PtpPortState_t;

typedef struct SPortStatus {
  int m_iPortIndex;
  int m_iPortState; /**< Value from DP_TSN_PtpPortState_t. */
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
  S_DP_TSN_CmldsStatus m_arrsCmlds[3]; /**< Retained for struct layout. PTP status leaves it zeroed. */
  double m_dMasterOffsetNs;
  bool m_bMasterOffsetAvailable;
} S_DP_TSN_PtpStatusReport;

typedef enum {
  DP_TSN_FRER_NODE_TALKER = 0,
  DP_TSN_FRER_NODE_LISTENER = 1,
  DP_TSN_FRER_NODE_RELAY = 2
} DP_TSN_FrerNodeType_t;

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

#define DP_TSN_FRER_REMOVAL_DATA_SIZE 768U

/* Caller-owned result. Treat the removal data as opaque and keep it until
 * removal. Discard it after a switch reset, firmware reload, or device detach.
 */
typedef struct {
  int32_t StreamIndex;
  uint8_t m_arrucRemovalData[DP_TSN_FRER_REMOVAL_DATA_SIZE];
} S_DP_TSN_FrerStreamData;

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

typedef enum {
  DP_TSN_VLAN_NO_LEARN_NO_FORWARD = 0,
  DP_TSN_VLAN_NO_LEARN_FORWARD = 1,
  DP_TSN_VLAN_LEARN_NO_FORWARD = 2,
  DP_TSN_VLAN_LEARN_FORWARD = 3
} DP_TSN_VlanMode_t;

typedef enum {
  DP_TSN_VLAN_NOT_MEMBER = 0,
  DP_TSN_VLAN_ACCESS = 1,
  DP_TSN_VLAN_TRUNK = 2
} DP_TSN_VlanPortType_t;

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

typedef enum {
  DP_TSN_PREEMPT_VERIFY_UNKNOWN = 0,
  DP_TSN_PREEMPT_VERIFY_INITIAL = 1,
  DP_TSN_PREEMPT_VERIFY_VERIFYING = 2,
  DP_TSN_PREEMPT_VERIFY_SUCCEEDED = 3,
  DP_TSN_PREEMPT_VERIFY_FAILED = 4,
  DP_TSN_PREEMPT_VERIFY_DISABLED = 5
} DP_TSN_PreemptionVerifyStatus_t;

typedef struct {
  uint32_t m_uiSupported;
  int32_t m_eVerifyStatus; /**< Value from DP_TSN_PreemptionVerifyStatus_t. */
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

/* -------------------------------------------------------------------------- */
/* PSFP stream-filter and stream lookup configuration                         */
/* -------------------------------------------------------------------------- */

typedef struct {
  uint8_t m_ucPort;                 /* SES port number: 0-5 */
  uint8_t m_ucStreamFilterIndex;    /* Allocated PSFP filter index */
  uint32_t m_uiStreamHandle;
  uint32_t m_uiPriority;
  uint32_t m_uiMaxSduSize;
  uint8_t m_ucBlockOversizeFrame;
  uint8_t m_ucStreamGateRef;        /* 0xFF when no gate is associated */
  uint8_t m_ucFlowMeterRef;         /* 0xFF when no meter is associated */
} S_DP_TSN_PSFP_StreamFilterConfig_t;

typedef struct {
  uint32_t m_uiStreamHandle;
  uint32_t m_uiPriority;
  uint32_t m_uiMaxSduSize;
  uint8_t m_ucStreamFilterIndex;
  uint8_t m_ucStreamGateRef;
  uint8_t m_ucFlowMeterRef;
  uint8_t m_ucOversizeBlockEnabled;
  uint8_t m_ucValid;
  uint8_t m_ucBlocked;
} S_DP_TSN_PSFP_StreamFilterStatus_t;

#define DP_TSN_STREAM_FILTER_UNUSED (-1)

typedef struct {
  uint8_t m_arrucMacAddress[DP_TSN_MAC_LEN];
  uint16_t m_usVlanId;
  uint8_t m_ucSourceEntry;
  uint8_t m_ucEgressPortMap;
  int16_t m_iReceiveFilterIndex;    /* DP_TSN_STREAM_FILTER_UNUSED if not used */
} S_DP_TSN_StreamConfig_t;

typedef struct {
  int32_t m_iReadStatus;
  uint8_t m_ucEgressPortMap;
  uint8_t m_ucCutThrough;
  int16_t m_iReceiveFilterIndex;
  uint8_t m_ucReceiveFilterValid;
  int16_t m_iTransmitFilterIndex;
  uint8_t m_ucTransmitFilterValid;
  int16_t m_iSequenceIndex;
  uint8_t m_ucSequenceValid;
} S_DP_TSN_StreamStatus_t;

typedef enum {
  DP_TSN_macPrimary = 0, /**< Primary MAC (Index 0) */
  DP_TSN_macPort0 = 1,   /**< MAC for port 0 (Index 1) */
  DP_TSN_macPort1 = 2,   /**< MAC for port 1 (Index 2) */
  DP_TSN_macPort2 = 3,   /**< MAC for port 2 (Index 3) */
  DP_TSN_macPort3 = 4,   /**< MAC for port 3 (Index 4) */
  DP_TSN_macPort4 = 5,   /**< MAC for port 4 (Index 5) */
  DP_TSN_macPort5 = 6,   /**< MAC for port 5 (Index 6) */
  DP_TSN_macPortLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} DP_TSN_mac_t;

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
  S_DP_TSN_Sched_Operational_Gate_Entry_t m_arrControlList[DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES];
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

int32_t DP_TSN_Init(S_DP_TSN_Init_t *in_pSetup);
int32_t DP_TSN_DeInit(S_DP_TSN_Init_t *in_pSetup);
int32_t DP_TSN_Reset(void);

/* Returns DP_TSN_LINK_DOWN, DP_TSN_LINK_UP, or a negative status code. */
int32_t DP_TSN_GetLinkState(uint8_t in_ucPort);
int32_t DP_TSN_GetFirmwareVersion(S_DP_TSN_AppInfo_t *out_sAppInfo);
/* Read counters for one physical MAC port, DP_TSN_macPort0 through DP_TSN_macPort5. */
int32_t DP_TSN_GetPortStatus(DP_TSN_mac_t in_ePort, S_DP_TSN_PortStatistic_t *out_sPortStats);

/* Starts an Ethernet PTP instance. Link port numbers are 1-based.
 * Common P2P is unsupported by this initializer. PHY correction is applied
 * when the driver can read the PHY delays.
 * Returns a status and writes the instance index only on success.
 */
int32_t DP_TSN_PTP_Init(const S_DP_TSN_PtpConfig *in_pConfig, uint32_t *out_puiInstanceIndex);
/* Deletes the PTP instance identified by the index returned by Init. */
int32_t DP_TSN_PTP_DeInit(uint32_t in_uiInstanceIndex);
/* Reads the number of PTP instances configured on the switch. */
int32_t DP_TSN_PTP_GetInstanceCount(uint32_t *out_puiInstanceCount);
/* Reads the ports, grandmaster and available offset for the given PTP instance index. */
int32_t DP_TSN_PTP_Status(uint32_t in_uiInstanceIndex, S_DP_TSN_PtpStatusReport *out_psReport);

/* Reads the current time for the specified PTP instance. */
int32_t DP_TSN_PTP_GetSwitchTime(uint32_t in_uiInstanceIndex, S_DP_TSN_SwitchTime_t *out_psTime);
int32_t DP_TSN_PTP_DiagnosticPulse_Enable(void);
int32_t DP_TSN_PTP_DiagnosticPulse_Disable(void);

int32_t DP_TSN_PPS_InputCapture_Init(int32_t in_iGpioTimerPin);
int32_t DP_TSN_PPS_Timer_Event_Register(DP_TSN_PpsEventCallback_t in_pfCallback);

int32_t DP_TSN_SetGpioDirection(DP_TSN_gpioTimerSignal_t pin, const DP_TSN_gpioConfig_t* config);
int32_t DP_TSN_SetGpioOut(DP_TSN_gpioTimerSignal_t pin, DP_TSN_GpioOutState_t state);

int32_t DP_TSN_SetVlanMode(uint16_t in_usVid, uint16_t in_usMap);
/* Returns the first error, or DP_TSN_OK when both reads succeed. The output stores both statuses. */
int32_t DP_TSN_GetVlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId, S_DP_TSN_Vlan_Status_t *out_psVlanStatus);
int32_t DP_TSN_ResetVlanPort(DP_TSN_mac_t in_targetPort);
int32_t DP_TSN_SetVlanPortMode(DP_TSN_mac_t in_targetPort, uint16_t in_usVid, DP_TSN_VlanMode_t in_eMode);
int32_t DP_TSN_SetVlanPortModeAll(DP_TSN_mac_t in_targetPort, DP_TSN_VlanMode_t in_eMode);
int32_t DP_TSN_SetVlanPortType(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart, uint16_t in_usVidEnd,
                             uint8_t in_ucPcp, DP_TSN_VlanPortType_t in_eType);
int32_t DP_TSN_ConfigureAccessPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVid, uint8_t in_ucPcp);
int32_t DP_TSN_ConfigureTrunkPort(DP_TSN_mac_t in_targetPort, uint16_t in_usVidStart, uint16_t in_usVidEnd, uint8_t in_ucPcp);
/* The output buffer must hold DP_TSN_MAX_VLAN_FORWARDING_ENTRIES VLAN IDs. */
int32_t DP_TSN_GetVlanForwardingList(DP_TSN_mac_t in_targetPort, uint16_t out_ausVidList[], uint16_t *out_pusVidCount);

/* Pass one zero-initialized result per configuration. Successful entries
 * keep their removal data even if a later configuration or flush fails.
 * Unconfigured entries have hardware index -1 and empty removal data.
 */
int32_t DP_TSN_FRER_Init(const S_DP_TSN_FrerConfig in_arrsConfig[],
                        uint32_t in_uiNumOfNode,
                        S_DP_TSN_FrerStreamData in_out_arrstStreams[]);
/* Remove using one result returned by Init. Success clears the record and
 * sets its index to -1. On failure the record is available for retry.
 */
int32_t DP_TSN_FRER_Remove(S_DP_TSN_FrerStreamData *in_out_pstStream);
/* Returns the first read error and records a status for each port. */
int32_t DP_TSN_FRER_Status(const uint32_t in_kuiListenerFrerTableIndex, S_DP_TSN_FRER_Status *out_pDpStruct);
int32_t DP_TSN_FRER_UnicastMulticast(const S_DP_TSN_FRER_UnicastMulticast_Rule *in_pkRules, const uint8_t in_kucRuleCount);

/* in_psPreemptionConfig points to an array of DP_TSN_MAX_PORTS entries. */
int32_t DP_TSN_Set_Preemption(S_DP_TSN_PreemptionConfig_t *in_psPreemptionConfig);
int32_t DP_TSN_Disable_Preemption(DP_TSN_mac_t in_iPort);
int32_t DP_TSN_Get_PreemptionStatus(DP_TSN_mac_t in_port, S_DP_TSN_PreemptionStatus_t *out_pPreemptionStatus);

/* Returns DP_TSN_OK and stores the allocated index, or returns a failure status. */
int32_t DP_TSN_PSFP_AllocateStreamFilter(uint8_t in_ucPortMap, uint8_t *out_pucFilterIndex);
int32_t DP_TSN_PSFP_SetStreamFilter(const S_DP_TSN_PSFP_StreamFilterConfig_t *in_psConfig);
/* Removes the filter entry from this zero-based port. */
int32_t DP_TSN_PSFP_DisableStreamFilter(uint8_t in_ucPort, uint8_t in_ucFilterIndex);
int32_t DP_TSN_PSFP_GetStreamFilterStatus(uint8_t in_ucPort, uint8_t in_ucFilterIndex, S_DP_TSN_PSFP_StreamFilterStatus_t *out_psStatus);
int32_t DP_TSN_AddStream(const S_DP_TSN_StreamConfig_t *in_psConfig, uint16_t *out_pusStreamLookupIndex);
int32_t DP_TSN_GetStreamStatus(uint16_t in_usStreamLookupIndex, S_DP_TSN_StreamStatus_t *out_psStatus);

int32_t DP_TSN_Set_ScheduledTrafficGateParams(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Params_t *in_psGateParams);
/* Disables TAS on this zero-based port and opens all traffic-class gates. */
int32_t DP_TSN_Disable_ScheduledTraffic(uint8_t in_ucPort);
int32_t DP_TSN_Get_ScheduledTrafficGateOperational(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Operational_t *out_psOperational);
/* Reads Qbv current time for a zero-based port. Both outputs are required and written on success. */
int32_t DP_TSN_GetGateTime(uint8_t in_ucPort, uint64_t *out_pullSeconds, uint32_t *out_puiNanoseconds);
int32_t DP_TSN_Get_ScheduledTrafficGateStats(uint8_t in_ucPort, S_DP_TSN_Sched_Gate_Stats_t *out_psStats);

/* Pass NULL for a silent upload, or supply a callback to receive updates during the call. */
/* Upload to the single switch attached to the hardware interface returned by DP_TSN_Init. */
int32_t DP_TSN_UploadFirmwareFromBin(int32_t in_iInterfaceId, const char *in_pBinFileName, DP_TSN_FirmwareStatusCallback_t statusCallback);
int32_t DP_TSN_ImageLoaderSingleblock_Array(DP_TSN_FirmwareStatusCallback_t statusCallback);

#endif /* DP_TSN_LIB_H */
