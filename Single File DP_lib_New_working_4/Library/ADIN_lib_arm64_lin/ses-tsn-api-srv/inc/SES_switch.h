/*
 * Copyright (c) 2020 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_SWITCH_H_
#define SES_SWITCH_H_

// Includes *******************************************************************
#include <stdbool.h>

#include "SES_interface_management.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define SES_MAX_INTERFACES (2) /**< Maximum number of interfaces in system */

/** Including NULL terminator (generic string, no restrictions
 *  other than length)
 */
#define SES_NAME_MAX_LEN      (63 + 1)

/** Including NULL terminator (Sxyyyyyyy format) */
#define SES_PART_NUMBER_LEN   (13 + 1)

/** Including NULL terminator */
#define SES_VERSION_MAX_LEN   (11 + 1)

/** Maximum number of extended static routes, fields, etc. */
#define SES_MAX_EXT_STATIC_ROUTES               16
#define SES_MAX_EXT_STATIC_ROUTE_FIELDS         8

#define SES_ENABLE_DELAY                 ((uint8_t)0x01) /**< Enable rgmii tx/rx delays */
#define SES_DISABLE_DELAY                ((uint8_t)0x00) /**< Disable rgmii tx/rx delays */

#define SES_CLK_EXTERNAL                 ((uint8_t)0x01) /**< RMII external clock */
#define SES_CLK_INTERNAL                 ((uint8_t)0x00) /**< RMII internal clock */

#define SES_ENABLE_PORT                  ((uint8_t)0x01) /**< Enable port/phy */
#define SES_DISABLE_PORT                 ((uint8_t)0x00) /**< Disable port/phy */

#define SES_LINK_ACTIVE_HIGH             ((uint8_t)0x00) /**< Link status polarity active high */
#define SES_LINK_ACTIVE_LOW              ((uint8_t)0x01) /**< Link status polarity active low */

#define SES_PHY_PULLUP_INTERNAL          ((uint8_t)0x00) /**< PHY pull up control internal */
#define SES_PHY_PULLUP_EXTERNAL          ((uint8_t)0x01) /**< PHY pull up control external */
#define SES_PHY_PULLUP_DONOT_DISABLE     ((uint8_t)0x02) /**< PHY pull up control do not disable */

#define SES_IGNORE_FIELD                 (-1)

#define SES_DYNTBL_NO_ENTRY              (-1)
#define SES_DYNTBL_NO_VLAN               (0x0FFF)
#define SES_DYNTBL_VLAN_EXACT_MATCH      (0x0FFF)

#define SES_MAC_ADDR_BYTES               (6)

/** Following are the bits for the supported lookup modes on an Rx port
 *  Toggle the bits to enable or disable the respective modes
 */
#define SES_RX_PORT_SRC_LOOKUP           ((uint8_t)0x01) /**< Enable source lookup mode */
#define SES_RX_PORT_EXT_LOOKUP           ((uint8_t)0x02) /**< Enable extended lookup mode */
#define SES_RX_PORT_8021D_LOOKUP         ((uint8_t)0x04) /**< Enable 802.1D lookup mode */


#ifndef SES_MAX_PORT_ARRAY_ALLOCATION
#define SES_MAX_PORT_ARRAY_ALLOCATION   (6)
#endif

// ----------------------------------------------------------------------------
/* Enumerations go here*/

/** @brief This type is used to indicate the MII interface used */
typedef enum {
  SES_rmiiMode,                     /**< RMII Fast Ethernet */
  SES_rgmiiMode,                    /**< RGMII Gigabit Ethernet */
  SES_sgmiiMode,                    /**< SGMII */
  SES_sgmiiMode1000BaseSxLx,        /**< SGMII fiber optic Gigabit Ethernet*/
  SES_sgmiiMode1000BaseKx,          /**< SGMII backplane Gigabit Ethernet*/
  SES_sgmiiMode100BaseFx,           /**< SGMII Fast Ethernet over fiber optic cables*/
  SES_invalidMiiMode,               /**< Invalid Mode */
  SES_miiModeLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_miiMode_t;

/** @brief This type is used to identify the DLL delay mode */
typedef enum {
  SES_delayMode0,                      /**< 2 ns delay */
  SES_delayMode1,                      /**< 1.69 ns delay */
  SES_delayMode2,                      /**< 1.875 ns delay */
  SES_delayMode3,                      /**< 2.275 ns delay */
  SES_delayMode4,                      /**< 2.550 ns delay */
  SES_delayModeLastEntry = 0x7FFFFFFF  /** Entry is only used to ensure 4Byte size */
} SES_dllMode_t;

/** @brief This type is used to identify different phy actions */
typedef enum {
  SES_phyNoAction,              /**< No action to perform */
  SES_phyPowerUp,               /**< Phy action is to power up */
  SES_phyPowerDown,             /**< Phy action is to power down */
  SES_phyLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_phyAction_t;

/** @brief This type is used to inform the SES which PHY is used */
typedef enum {
  SES_phyADIN1100,                  /**< ADI T1L phy, use for both ADIN1100 and ADIN1101 */
  SES_phyADIN1200,                  /**< ADI 10/100 phy */
  SES_phyADIN1300,                  /**< ADI 10/100/1000 phy, use for both ADIN1300 and ADIN1320 */
  SES_phyUnmanaged,                 /**< User Managed Phy */
  SES_phyTypeLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_phyType_t;

/** @brief This type is used to identify different phy speed settings */
typedef enum {
  SES_phySpeed10,                    /**< Slow - 10 Mbps */
  SES_phySpeed100,                   /**< Fast - 100 Mbps */
  SES_phySpeed1000,                  /**< Gigabit - 1000 Mbps */
  SES_phySpeedUnknown,               /**< Unknown Speed */
  SES_phySpeedLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_phySpeed_t;

/** @brief This type is used to identify different phy duplex mode settings */
typedef enum {
  SES_phyDuplexModeHalf,              /**< Half Duplex */
  SES_phyDuplexModeFull,              /**< Full Duplex */
  SES_phyDuplexUnknown,               /**< Unknown Duplex mode */
  SES_phyDuplexLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_phyDuplexMode_t;

/** @brief This type is used to identify different mac ports */
typedef enum {
  SES_macPrimary,                   /**< Primary MAC */
  SES_macPort0,                     /**< MAC for port 0 */
  SES_macPort1,                     /**< MAC for port 1 */
  SES_macPort2,                     /**< MAC for port 2 */
  SES_macPort3,                     /**< MAC for port 3 */
  SES_macPort4,                     /**< MAC for port 4 */
  SES_macPort5,                     /**< MAC for port 5 */
  SES_macPortLastEntry = 0x7FFFFFFF /**< entry is only used to ensure 4Byte size */
} SES_mac_t;

/** @brief This type is used to configure the PHY for crossover settings */
typedef enum {
  SES_mdixUnk,                      /**< Unknown cross over configuration */
  SES_autoMdix,                     /**< Auto detect with MDI Crossover on priority */
  SES_autoMdi,                      /**< Auto detect with MDI on priority */
  SES_mdi,                          /**< Forced MDI Parallel */
  SES_mdix,                         /**< Forced MDI Crossover */
  SES_mdiMdixLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_phyMdiMdixConfig_t;

/** @brief This type is used to identify GPIO/Timer signals
 *  This is limited to only GPIO 0,1,2 and 3 and all timers
 */
typedef enum {
  SES_gpio0,                       /**< GPIO only */
  SES_gpio1,                       /**< GPIO only */
  SES_gpio2,                       /**< GPIO only */
  SES_gpio3,                       /**< GPIO only */
  SES_gpio4,                       /**< GPIO4 or TIMER0 */
  SES_gpio5,                       /**< GPIO5 or TIMER1 */
  SES_gpio6,                       /**< GPIO6 or TIMER2 */
  SES_gpio7,                       /**< GPIO7 or TIMER3 */
  SES_gpioInvalid,                 /**< Allows range check without warning */
  SES_signalLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_gpioTimerSignal_t;

/** @brief This type is used to identify GPIO output value i.e. set or clear */
typedef enum {
  SES_clearOutput,                      /**< Clear GPIO output */
  SES_setOutput,                        /**< Set GPIO output */
  SES_outputLevelLastEntry = 0x7FFFFFFF /**< Entry is only used to ensure 4Byte size */
} SES_gpioOutputLevel_t;

/** @brief This type is used to identify GPIO or Timer state */
typedef enum {
  SES_gpioTimerDisabled = 0x00,         /**< Pin is disabled */
  SES_gpioTimerEnabled  = 0x01,         /**< Pin is enabled */
  SES_timerStateLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} SES_gpioTimerstate_t;

/** @brief This type is used to identify modes for Timers 0, 1, 2 and 3 */
typedef enum {
  SES_timerModeTsnOut,                 /**< TSN Out mode - All timers */
  SES_timerModeFidoOut,                /**< Fido Out mode - All timers */
  SES_timerModeFidoIn,                 /**< Fido In mode - Timer 3 only */
  SES_timerModePeriodicOut,            /**< Periodic Out mode - Timers 2 and 3 only */
  SES_timerModeCaptureIn,              /**< Capture In mode - Timers 2 and 3 only */
  SES_timerModeIntLocalOut,            /**< Interrupt Local Out - Timer 0 only */
  SES_timerModeIntSpiOut,              /**< Interrupt SPI Out - Timer 0 only */
  SES_timerModeIsGpio,                 /**< GPIO - Acts as GPIO pin */
  SES_timerMode1PpsPeriodicOut,        /**< One Pulse per Second Out mode - Timers 2 and 3 only */
  SES_timerModeLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} SES_timerMode_t;

/** @brief This type is used in defining the dynamic table lookup type */
typedef enum {
  SES_dynamicTblLookupBasic,                  /**< lookup on destination address only */
  SES_dynamicTblLookupSrc,                    /**< destination lookup done. Go for source address lookup */
  SES_dynamicTblLookupExt,                    /**< destination lookup done. Go for extended lookup */
  SES_dynamicTblLookupSrcExt,                 /**< destination lookup done. Go for source + extended lookup */
  SES_dynamicTblLookupLastEntry = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} SES_dynTblLookup_t;

/** @brief This type is used in defining the dynamic table sequence management type */
typedef enum {
  dynamicTblSequenceGeneration,        /**< Sequence generation algorithm */
  dynamicTblIndividualRecovery,        /**< Individual recovery function */
  dynamicTblNoSequenceOp,              /**< No operation */
  dynamicTblSequenceLast = 0x7FFFFFFF  /**< Entry is only used to ensure 4Byte size */
} SES_dynTblSeqMgmt_t;

/** @brief This type is used in defining the dynamic table learning mode */
typedef enum {
  SES_standardMode,                    /**< Standard learning mode */
  SES_prpMode,                         /**< PRP learning mode */
  SES_hsrMode,                         /**< HSR learning mode */
  SES_learnModeLastEntry = 0x7FFFFFFF  /**< Entry is used to ensure 4Byte size */
} SES_learningMode_t;

/** @brief This type is used in defining the port timer or AE timer used for the 1588 timer */
typedef enum {
  SES_port0Timer,
  SES_port1Timer,
  SES_port2Timer,
  SES_port3Timer,
  SES_port4Timer,
  SES_port5Timer,
  SES_portAeTimer,
  SES_portTimerLastEntry = 0x7FFFFFFF
} SES_portTimer_t;

/** @brief This type is used in using either syntonized timer or the free-running timer*/
typedef enum {
  SES_syntTimerA,
  SES_syntTimerB,
  SES_freeTimer,
  SES_timerLastEntry = 0x7FFFFFFF
} SES_timer_t;

/** @brief This type is used to identify the MDIO frequency */
typedef enum {
  SES_freq2_5Mhz = 25,
  SES_freq1_25Mhz = 50,
  SES_freq625Khz = 100,
  SES_freq500Khz = 125,
  SES_freq250Khz = 250,
  SES_mdioFreqLastEntry = 0x7FFFFFFF  /** Entry is only used to ensure 4Byte size */
} SES_mdioFreq_t;

// ----------------------------------------------------------------------------
/* Typedefs go here*/
/** @brief This data structure is used to pass interface description */
typedef struct {
  int32_t handle;       /**< handle value */
  char name[40];        /**< name of interface, defined as an array for RPC functionality */
  uint32_t identifier;  /**< unique interface ID */
  uint32_t numPorts;    /**< Number of ports on this interface */
} SES_interfaceDescriptor_t;

/*Note: Do not re-arrange the following structures
* Changing the arrangement would impact structure padding which in turn
* impacts the RPC call
*/
/** @brief This data structure is used to pass port statistics */
typedef struct {
  uint32_t rxByte;        /**< Bytes received */
  uint32_t rxUnicast;     /**< Unicast packets received */
  uint32_t rxBroadcast;   /**< Broadcast packets received */
  uint32_t rxMulticast;   /**< Multicast packets received */
  uint32_t rxAlignError;  /**< Frames received with alignment error */
  uint32_t rxFcsError;    /**< Frames received with CRC/FCS error */
  uint32_t rxLargeError;  /**< Frames received with large frame error */
  uint32_t rxMacError;    /**< Frames with RX MAC errors */

  uint32_t txByte;        /**< Bytes transmitted */
  uint32_t txUnicast;     /**< Unicast packets transmitted */
  uint32_t txBroadcast;   /**< Broadcast packets transmitted */
  uint32_t txMulticast;   /**< Multicast packets transmitted */
  uint32_t txSingleColl;  /**< Frames transmitted after single collision */
  uint32_t txMultiColl;   /**< Frames transmitted after multiple collisions */
  uint32_t txExcessColl;  /**< Frames dropped after excessive collisions */
  uint32_t txLateColl;    /**< Frames with a collision after 512 bits */
  uint32_t txDeferred;    /**< Frames delayed by traffic */
  uint32_t txMacError;    /**< Frames with TX MAC errors */
} SES_statistic_t;

/** @brief This data structure is used to initialize all ports on SES and the PHYs managed by ports */
typedef struct {
  SES_phyType_t type;               /**< Tells which phy is used (ignored for SES_SetPhyConfig) */
  uint32_t autoNegEnable;           /**< Use this to Enable/Disable auto negotiation */
  SES_phySpeed_t speed;             /**< Use this to force the speed on a phy */
  SES_phyDuplexMode_t duplexMode;   /**< Use this to force duplex mode on a phy */
  SES_phyMdiMdixConfig_t crossover; /**< Configure the MDI crossover settings */
} SES_phyConfig_t; /**< PHY Configuration */

/** @brief This structure is used to configure (enable/disable) DLL delays if RGMII interface
 * is used or to select the clock source if RMII interface is used on a port
 */
typedef struct {
  uint8_t enableRxDelay;  /**< configure the DLL delays, 0 = disabled, 1 = enabled (For RGMII interface only) */
  uint8_t enableTxDelay;  /**< configure the DLL delays, 0 = disabled, 1 = enabled (For RGMII interface only) */
  uint8_t clkSelection;   /**< configure clock selection, 0 = internal, 1 = external (For RMII interface only) */
} SES_miiClkConfig_t;

/** @brief This data structure is used to set port attributes */
typedef struct {
  bool autoNegEnable;               /**< Use this to Enable/Disable auto negotiation */
  uint8_t phyPullupCtrl;            /**< desired pull up config for phy at initialization */
  uint16_t phyAddr;                 /**< inform the SES about phy address */
  SES_phySpeed_t speed;             /**< desired speed of phy/port at initialization */
  SES_phyDuplexMode_t duplexMode;   /**< desired duplex mode of phy/port at initialization */
  SES_phyMdiMdixConfig_t crossover; /**< desired cable config for phy at initialization */
} SES_phyConfiguration_t;

/** @brief This data structure is used to pass phy configuration settings */
typedef struct {
  uint32_t enablePort;              /**< desired port & phy state at initialization */
  SES_miiMode_t mii;                /**< inform the port about media interface used */
  SES_miiClkConfig_t miiClkDelays;  /**< configure DLL delays for clock source */
  uint8_t linkStatusPolarity;       /**< 1 = active low, 0 = active high */
  SES_phyType_t phyType;            /**< inform the SES the PHY type used */
  SES_phyConfiguration_t phyConfig; /**< inform the SES of the PHY configuration */
} SES_portInit_t;

/** @brief This data structure is used to represent firmware information */
typedef struct {
  uint32_t appInfoVersion;            /**< Version of this structure definition */
  uint32_t buildNumber;               /**< Firmware build number */
  char name[SES_NAME_MAX_LEN];        /**< Name */
  char partNum[SES_PART_NUMBER_LEN];  /**< Part number of the device */
  char version[SES_VERSION_MAX_LEN];  /**< Version of the firmware */
} SES_appInfo_t;

/** @brief This data structure is used to pass GPIO configuration parameters
 *  state: 0 is disabled, 1 is enabled
 *  direction: 0 is output, 1 is input
 */
typedef struct {
  SES_gpioTimerstate_t state; /**< State of the timer/gpio */
  uint8_t direction;          /**< Direction of the gpio pin*/
  uint8_t pad[3];
} SES_gpioConfig_t;

/** @brief This data structure is used to pass GPIO/Timer configuration
 *  parameters.
 *  Apart from the SES_gpioConfig_t, this struct has timer mode and parameters
 *  for the periodic output if the timer mode is periodic out.
 *  Note: the same syntonized timer must be used for both periodic outputs.
 *  This structure also has parameters for triggering input capture on
 *  rising or falling edge
 *
 */
typedef struct {
  SES_gpioConfig_t gpioConfig;    /**< Gpio configuration parameters */
  SES_timerMode_t timerMode;      /**< Timer mode used for a pin */
  uint32_t outputHighPulseWidth;  /**< High pulse-width time in nanoseconds */
  uint32_t outputLowPulseWidth;   /**< Low pulse-width time in nanoseconds */
  uint32_t outputPhase;           /**< Output phase shift in nanoseconds */
  uint8_t outputTimer;            /**< Syntonized timer 0 or 1 */
  uint8_t actualPinStatus;        /**< Actual status of GPIO pin i.e. high/low */
  uint8_t captureEdge;            /**< Input capture on rising (1) or falling (0) edge */
  uint8_t pad;
} SES_gpioTimerConfig_t;

/** @brief This data structure provides context for link events generated by SES.
 */
typedef struct {
  int32_t interfaceIdx;       /**< ETH interface used to access link info  */
  bool link;                  /**< Link on port */
  uint8_t pad[3];
  SES_mac_t port;             /**< Port that generated change */
  SES_phySpeed_t speed;       /**< Current speed from PHY */
  SES_phyDuplexMode_t duplex; /**< Current duplex from PHY */
}SES_linkEventParam_t;

typedef struct {
  int32_t interfaceIdx;
  uint32_t capture; /* From input capture channel 0 or 1 */
  uint64_t freeTimestamp; /* Free-running timer capture in nanoseconds */
  uint64_t synt0Timestamp; /* Syntonized timer 0 capture in nanoseconds */
  uint64_t synt1Timestamp; /* Syntonized timer 1 capture in nanoseconds */
} SES_inputCaptureEventParam_t;

/*
 * This type is used by the GetStoreAndForwardMask and SetStoreAndForwardMask
 * functions to specify if Cut-Through is allowed for each queue.
 * The hardware reset value is, Cut-Through is allowed for all queues.
 */
typedef struct {
  bool cutThroughAllowedQueue_0; /*If true, Cut-Through is allowed*/
  bool cutThroughAllowedQueue_1;
  bool cutThroughAllowedQueue_2;
  bool cutThroughAllowedQueue_3;
  bool cutThroughAllowedQueue_4;
  bool cutThroughAllowedQueue_5;
  bool cutThroughAllowedQueue_6;
  bool cutThroughAllowedQueue_7;
} SES_queueFrameSwitching_t;

/** @brief This structure provides context for sync events generated by SES */
typedef struct {
  SES_timer_t timer;    /**< Free-running timer or Syntonized timer A or B   */
  bool syncState;       /**< True if device is synced  */
} SES_syncEventInfo_t;

/** @brief dynamic table entry */
typedef struct {
  uint8_t  macAddress[SES_MAC_ADDR_BYTES];
  uint16_t vlanID;
  uint8_t  portMap;
  uint8_t  pad;
} SES_dynTblEntry_t;

/**
 *  @enum SES_typeDriveSignal_t
 *  @brief Enumeration of drive strength signal types used in SES GPIO configuration.
 * 
 *  This enum defines the categories of drive strength settings applicable to different
 *  signal types in the SES system. Drive strength determines the output current capability
 *  of a GPIO pin, which can affect signal integrity and compatibility with external devices.
 * 
 *  The signal types are grouped as follows:
 *
 *  - `SES_gpioDriveStrength`:
 *     The Drive Strength setting specific to each of the GPIO signals(from SES_GP_0 to SES_GP_7)
 *     along with the FIDO related signals(SES_FIDO_ACTIVITY_0 and _1)
 *     as well as SPI related signals are aligned to this value.
 * 
 *  - `SES_portDriveStrength`:
 *     The Drive strength setting of the port signals are configured on passing this value
 *
 *  - `SES_miscDriveStrength`:
 *     The drive strength setting of miscellaneous or special purpose signals like that of 
 *     MDIO activity, Serial Wire Debug etc. will be configured
 *     on passing this value
 *   
 *  - `SES_typeDriveStrengthLastEntry`:
 *      Reserved value used to indicate an invalid or uninitialized state.
 *
 * These identifiers are used to select the appropriate drive strength configuration
 * during GPIO setup and signal tuning.
 *
 */
typedef enum {
  SES_gpioDriveStrength = 0,
  SES_portDriveStrength,
  SES_miscDriveStrength,
  SES_typeDriveStrengthLastEntry = 0x7FFFFFFF
} SES_typeDriveSignal_t;

/** @brief drive strength */
typedef enum {
  SES_driveStrengthHigh = 0,
  SES_driveStrengthNormal,
  SES_driveStrengthLow,
  SES_driveStrengthVeryLow,
  SES_driveStrengthMax = 0x7FFFFFFF
} SES_driveStrength_t;

/**
 *  @enum SES_gpioSignal_t
 *  @brief Enumeration of GPIO signal identifiers used in the SES system.
 *
 *  This enum defines symbolic names for various GPIO signals mapped to specific functions
 *  or ports in the SES hardware. These identifiers are used to configure and control
 *  GPIO behavior in firmware. The values are grouped based on their functional roles
 *
 *  -14 signals that support for configuration general-purpose I/O operation, muxed 
 *  with other functions and port mapping
 *  -2 signals for FIDO activity,
 *  -4 signals for the configuration of the Timers and 
 *  -7 signals for the configuration of the SPI in different modes
 *
 *  General Purpose (GP) signals mapped to specific ports and debug 
 *  interfaces (e.g., MDC, MDIO, JTAG serial debug)
 *
 *  SES_GP_0_PORT_0_MDC is for GPIO 0 and is muxed with MDC and with PORT 0 selection
 *  SES_GP_1_PORT_1_MDIO is for GPIO 1 and is muxed with MDIO and with  PORT 1 selection
 *
 *  SES_GP_2 to SES_GP_5 is muxed with serial wire debug pins(TCK, TMS, TDI and TDO) as well
 *  as the rest of the ports available
 *  SES_GP_2_PORT_2_TCK is for GPIO 2 and is muxed with PORT 2 selection
 *  SES_GP_3_PORT_3_TMS is for GPIO 3 and is muxed with PORT 3 selection
 *  SES_GP_4_PORT_4_TDI is for GPIO 4 and is muxed with PORT 4 selection
 *  SES_GP_5_PORT_5_TDO is for GPIO 5 and is muxed with PORT 5 selection
 *  SES_GP_6 is for GPIO 6 
 *  SES_GP_7 is for GPIO 7
 *  SES_GP_8 is for GPIO 8
 *  SES_GP_9 is for GPIO 9
 *  SES_GP_10 is for GPIO 10
 *  SES_GP_11 is for GPIO 11
 *  SES_GP_12 is for GPIO 12
 *  SES_GP_13 is for GPIO 13
 *  FIDO activity indicators
 *  SES_FIDO_ACTIVITY_0
 *  SES_FIDO_ACTIVITY_1
 *  The SES_SWITCH_0 to SES_SWITCH_3 signals are switch inputs and are for timer configuration of the 
 *   4 timers(TIMER_0 to TIMER_3)
 *  SES_SWITCH_0 for TIMER_0
 *  SES_SWITCH_1 for TIMER_1
 *  SES_SWITCH_2 for TIMER_2
 *  SES_SWITCH_3 for TIMER_3
 *  The rest of 7 signals are for selecting SPI functionalities (not muxed to 
 *  any other signals) and supports SPI in single, dual and quad communication mode
 *  including chip select, clock, and data lines.
 *
 *  SES_SPI_SS for chip select
 *  SES_SPI_SCLK for SPI clock
 *  SES_SPI_SIO0 Serial I/O 0 for quad SPI or serial data input(SDI) for single SPI
 *  SES_SPI_SIO1 Serial I/O 1 for quad SPI or serial data output(SDO) for single SPI
 *  SES_SPI_SIO2 Serial I/O 2 for quad SPI
 *  SES_SPI_SIO3 Serial I/O 3 for quad SPI
 *  SES_SPI_GENERAL as general SPI signal identifier for operations that apply to all SPI I/O
 *   
 *  An invalid signal identifier (`SES_GP_INVALID`) used for error handling or uninitialized states.
 *
 *  Each enum value corresponds to a unique signal ID used internally for GPIO configuration.
 */
typedef enum {
  SES_GP_0_PORT_0_MDC = 0x00,
  SES_GP_1_PORT_1_MDIO = 0x01,
  SES_GP_2_PORT_2_TCK = 0x02,
  SES_GP_3_PORT_3_TMS = 0x03,
  SES_GP_4_PORT_4_TDI = 0x04,
  SES_GP_5_PORT_5_TDO = 0x05,
  SES_GP_6 = 0x06,
  SES_GP_7 = 0x07,
  SES_GP_8 = 0x08,
  SES_GP_9 = 0x09,
  SES_GP_10 = 0x0a,
  SES_GP_11 = 0x0b,
  SES_GP_12 = 0x0c,
  SES_GP_13 = 0x0d,

  SES_FIDO_ACTIVITY_0 = 0x12,
  SES_FIDO_ACTIVITY_1 = 0x13,
  SES_SWITCH_0 = 0x14,
  SES_SWITCH_1 = 0x15,
  SES_SWITCH_2 = 0x16,
  SES_SWITCH_3 = 0x17,

  SES_SPI_SS = 0x18,
  SES_SPI_SCLK = 0x19,
  SES_SPI_SIO0 = 0x1a,
  SES_SPI_SIO1 = 0x1b,
  SES_SPI_SIO2 = 0x1c,
  SES_SPI_SIO3 = 0x1d,
  SES_SPI_GENERAL = 0x20,   /* for functions that apply to all SPI I/O */
  SES_GP_INVALID = 0x7FFFFFFF
} SES_gpioSignal_t;

/** @brief This data structure is used to pass the extended statistics for a port */
typedef struct {
  uint32_t queueDropCount[8];
  /**< Number of dropped packets for transmit queues 0 through 7 */
  uint32_t maxNumbOfBuffers;
  /**< Highest number of buffers used (0-219) */
  uint32_t curNumbOfBuffers;
  /**< Current number of buffers in use (0-219) */

  /** Once an IRQ statistic is set, it remains set until actively cleared,
   * indicating an interrupt occurred even if it has already been serviced. */
  uint32_t bufferLimitIrq;
  /**< Set to 1 if the buffer limit of 219 is reached */
  uint32_t bufferParityErrorIrq;
  /**< Set to 1 if a buffer parity error occurred */
  uint32_t bufferAllocateIrq;
  /**< Set to 1 if a buffer could not be allocated */
  uint32_t bufferReturnErrorIrq;
  /**< Set to 1 if a buffer could not be returned */
} SES_extendedStatistics_t;

/** @brief This structure provides context for the TX Buffer Utilization
 * Alert event generated by SES */
typedef struct {
  uint32_t port;
  /**< Port that generated the buffer utilization alert */
  uint32_t utilizationAlertSetPercent;
  /**< Buffer usage limit in percent to generate the event */
  uint32_t utilizationAlertSetBuffers;
  /**< Buffer usage limit in number of buffers to generate the event */
  uint32_t utilizationAlertTriggeredPercent;
  /**< Buffer usage in percent at which the event was triggered */
  uint32_t utilizationAlertTriggeredBuffers;
  /**< Buffer usage in number of buffers at which the event was triggered */
} SES_txBufferUtilizationAlertEventParam_t;

/* Low level ethernet interface statistics.
 * NOTE: This structure must be updated if SES_DRV_ethStatistics_t changes
 */
typedef struct {
  uint32_t sentMessageCount;
  /**< Number of frames sent by the SES encoder */
  uint32_t encoderNotReadyCount;
  /**< Number of transmit errors due to encoder not ready */
  uint32_t sendFailCount;
  /**< Number of encoder transmit failures */
  uint32_t receivedLPMessageCount[SES_MAX_PORT_ARRAY_ALLOCATION];
  /**< Number of low-priority frames received by collector */
  uint32_t receivedHPMessageCount[SES_MAX_PORT_ARRAY_ALLOCATION];
  /**< Number of high-priority frames received by collector */
  uint32_t hpBufferGetFailCount;
  /**< Number of buffer allocation failures for high-priority collector channel */
  uint32_t lpBufferGetFailCount;
  /**< Number of buffer allocation failures for low-priority collector channel */
  uint32_t hpReceiveFailCount;
  /**< Number of collector receive failures on high-priority collector channel */
  uint32_t lpReceiveFailCount;
  /**< Number of collector receive failures on low-priority collector channel */
  uint32_t bufferLowThrottleCount;
  /**< Number of times the collector was throttled */
} SES_ethStatistics_t;

/* Low level SPI interface statistics.
 * NOTE: This structure must be updated if SES_CORE_spiStatistics_t changes
 */
typedef struct {
  uint32_t spiMode;
  /**< Interface SPI mode - 0: standard SPI, 2: Dual SPI, 4: Quad SPI */
  uint32_t spiEnabled;
  /**< SPI enable 0: disabled, 1: enabled */
  uint32_t spiIrqCount;
  /**< Number of SPI interrupts */
  uint32_t sentMessageCount;
  /**< Number of messages sent from SES to the MCU */
  uint32_t receivedMessageCount;
  /**< Number of messages received by SES from the MCU */
  uint32_t bufferGetFailCount;
  /**< Number of buffer allocation failures */
  uint32_t errorReadLengthCount;
  /**< Number of invalid read length errors in SPI transfer from SES */
  uint32_t errorWriteLengthCount;
  /**< Number of invalid write length errors in SPI transfer to SES */
  uint32_t errorInvalidCommandCount;
  /**< Number of invalid command errors detected by hardware. Not a read or write */
  uint32_t errorInvalidHeaderCount;
  /**< Number of SPI transfer header errors from MCU */
  uint32_t errorReadQUnderflowCount;
  /**< Number of read queue underflow errors in SPI transfer from SES to MCU */
  uint32_t errorWriteQOverflowCount;
  /**< Number of write queue overflow errors in SPI transfer from MCU to SES */
  uint32_t errorBusErrorCount;
  /**< Number of AHB hardware bus errors */
  uint32_t errorReadQDMAerrorCount;
  /**< Number of read queue DMA errors */
  uint32_t errorWriteQDMAerrorCount;
  /**< Number of write queue DMA errors */
  uint32_t errorMaxLengthCount;
  /**< Number of errors where the SPI transfer length in excess of 2560 */
  uint32_t errorDmaBlockedCount;
  /**< Number of writes attempted when DMA is blocked */
  uint32_t errorBufferPreAllocFailCount;
  /**< Number of times preallocation failed */
  uint32_t lastError;
  /**< The most recently recorded error */
  uint32_t spiReqDMA;
  /**< Number of read queue DMA complete interrupts */
  uint32_t spiRespDMA;
  /**< Number of write queue DMA complete interrupts */
} SES_spiStatistics_t;

// ----------------------------------------------------------------------------

// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here*/
// ----------------------------------------------------------------------------
/* Globals go here*/
// ----------------------------------------------------------------------------
/* Static globals go here*/
// End Global Variables *******************************************************

// Functions ******************************************************************

/**
 * @brief   Software initialization of the interface
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_Init(void);

/**
 * @brief     Get the SES boot loader's firmware information
 *
 * @param[out]   firmwareInfo_p: firmware info structure
 * @param[in]    size:  structure size
 *
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     if arguments are invalid
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetBootloaderFirmwareInfo(SES_appInfo_t* firmwareInfo_p,
                                      int32_t size);

/**
 *
 * @brief       Get the link status (up/down) of the port that corresponds to
 *              the indicated MAC
 *
 * @param[in]   mac: MAC identifier
 *
 * @return              Status
 *   - #SES_PARAM_ERROR invalid parameter passed in
 *   - == 0             link down on corresponding port
 *   - == 1             link up on corresponding port
 *
 */
int32_t SES_GetLinkState(SES_mac_t mac);

/**
 *
 * @brief       Get MAC address(es) from the SES
 *
 * @param[in]   mac: starting MAC for which MAC address(es) should be retrieved
 * @param[out]  addrBuf_p: pointer to buffer into which MAC address(es)
 *                         should be copied
 * @param[in]   len: number of bytes to be copied to addrBuf_p
 *                   (must be an integer multiple of 6)
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetMacAddress(SES_mac_t mac, uint8_t* addrBuf_p, int32_t len);

/**
 *
 * @brief       Set the active address of the MAC
 *
 * @param[in]   mac: MAC identifier
 * @param[in]   addrBuf_p:  pointer to address buffer
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SetMacAddress(SES_mac_t mac, const uint8_t* addrBuf_p);

/**
 *
 * @brief       Get the active config. of the PHY associated with the MAC
 *
 * @param[in]   mac: MAC identifier
 * @param[out]  phyConfig_p: pointer to PHY config.
 * @param[in]   size: size of PHY config data
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetPhyConfig(SES_mac_t mac,
                         SES_phyConfig_t* phyConfig_p,
                         int32_t size);

/**
 *
 * @brief       Get the auto negotiation status of the PHY associated with the MAC
 *
 * @param[in]   mac: MAC identifier
 * @param[out]  partnerAutoNegStatus_p: Link Partner auto negotiation status
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetLinkPartnerAutoNegStatus(SES_mac_t mac,
                                        uint8_t* partnerAutoNegStatus_p);

/**
 *
 * @brief       Set the active config. of the PHY associated with the MAC
 *
 * @param[in]   mac: MAC identifier
 * @param[in]   phyConfig_p: pointer to PHY config.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SetPhyConfig(SES_mac_t mac, const SES_phyConfig_t* phyConfig_p);

/**
 *
 * @brief       Enable/disable the PHY and port
 *
 * @param[in]   mac: Used to indicate MAC number
 * @param[in]   phyCommand: phyAction: Sets the PHYs state for the interface
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SetPhyState(SES_mac_t mac, SES_phyAction_t phyCommand);

/**
 *
 * @brief       Get the state of the port and PHY
 *
 * @param[in]   mac: Used to indicate MAC number
 * @param[out]  phyCommand_p: pointer to be filled in with the state
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetPhyState(SES_mac_t mac, SES_phyAction_t* phyCommand_p);

/**
 *
 * @brief       Get the MII interface used on the port
 *
 * @param[in]   mac: MAC identifier
 * @param[out]  miiInterface_p: pointer to be filled in with the mii interface
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetPortMediaInterface(SES_mac_t mac,
                                  SES_miiMode_t* miiInterface_p);

/**
 * @brief       Initialize the the ports on SES that corresponds to
 *              the indicated MAC
 *
 * @param[in]   initializePorts_p: pointer to the SES_portInit_t structure that
 *                                 holds all information to initialize SES ports
 * @param[in]   portCount: Configure number of ports available on this device
 *              Valid port count is either 3 or 6, anything else is invalid
 *
 * @return                             Status
 *   - #SES_OK                         success
 *   - #SES_PARAM_ERROR                invalid parameter passed in
 *   - #SES_ERROR                      failure
 *   - #SES_PHY_COMMS_ERROR_BITMASK    Bitmask indicating which PHY(s) had communication errors during initialization
 *
 */
int32_t SES_InitializePorts(uint32_t portCount,
                            const SES_portInit_t* initializePorts_p);

/**
 * @brief Configure the direction of GPIOs on SES (GPIO 0,1,2 and 3)
 *
 * @param[in]   signal:   GPIO pin to configure
 * @param[in]   config_p: Pointer to the SES_gpioConfig_t that holds
 *                        the configuration for the chosen GPIO pin
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 */
int32_t SES_SetGpioDirection(SES_gpioTimerSignal_t signal,
                             const SES_gpioConfig_t* config_p);

/**
 * @brief Set/clear the GPIO pin configured as output
 *
 * @param[in]   signal: GPIO pin to configure
 * @param[in]   value: Desired output value (Set/clear)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_SetGpioOut(SES_gpioTimerSignal_t signal,
                       SES_gpioOutputLevel_t value);

/**
 * @brief Get the configuration of chosen GPIO/Timer
 *        Covers GPIO 0, 1, 2 and 3 and Timers 0, 1, 2 and 3
 *
 * @param[in]   signal: GPIO/Timer pin whose configuration is to be fetched
 * @param[out]  config_p: Pointer to the SES_gpioTimerConfig_t that holds
 *                        the configuration for the chosen GPIO or Timer pin
 * @param[in]   size: size of SES_gpioTimerConfig_t structure to be filled with
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_GetGpioTimerConfig(SES_gpioTimerSignal_t signal,
                               SES_gpioTimerConfig_t* config_p,
                               int32_t size);

/**
 * @brief Configure the Timers on SES
 *        i.e. (Timers 0, 1, 2 and 3) or (GPIO 4, 5, 6, and 7)
 *
 * @param[in]   signal: GPIO pin to configure
 * @param[in]   config_p: Pointer to the SES_gpioTimerConfig_t that holds
 *                        the configuration for the chosen GPIO or Timer pin
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_SetGpioTimerConfig(SES_gpioTimerSignal_t signal,
                               const SES_gpioTimerConfig_t* config_p);

/**
 * @brief Read data from specific PHY registers using MDIO read functionality
 *
 * @note  Supported only for PHYs which are connected to SES via MDIO interface
 *
 * @param[in]   mac:  MAC identifier
 * @param[in]   regAddr:  32 bit PHY register address to read data
 * When accessing Clause 45 registers the register address should be concatenated
 * with the device address as in the example.e.g. 0x1F8008 where 1F is the device address
 * and 8008 is the register address
 * @param[out]  data_p: pointer to be filled in with PHY register data
 *
 * @return
 *   - #SES_OK             on success
 *   - #SES_PARAM_ERROR    if arguments are invalid
 *   - #SES_ERROR          on failure
 *   - #SES_PHY_BUSY       if PHY is busy
 *   - #SES_PHY_NOT_FOUND  if PHY is not found
 */
int32_t SES_ReadPhyReg(SES_mac_t mac, uint32_t regAddr, uint16_t* data_p);

/**
 * @brief Write data to specific PHY registers using MDIO write functionality
 *
 * @note  Supported only for PHYs which are connected to SES via MDIO interface
 *
 * @param[in]   mac:  MAC identifier
 * @param[in]   regAddr:  32 bit PHY register address to write data
 * When accessing Clause 45 registers the register address should be concatenated
 * with the device address as in the example.e.g. 0x1F8008 where 1F is the device address
 * and 8008 is the register address
 * @param[in]   data: 16 bit data to be written into the chosen PHY register
 *
 * @return
 *   - #SES_OK             on success
 *   - #SES_PARAM_ERROR    if arguments are invalid
 *   - #SES_ERROR          on failure
 *   - #SES_PHY_BUSY       if PHY is busy
 *   - #SES_PHY_NOT_FOUND  if PHY is not found
 */
int32_t SES_WritePhyReg(SES_mac_t mac, uint32_t regAddr, uint16_t data);

/**
 * @brief Set the MDIO clock speed
 *
 * @param[in]   speed: Clock speed
 *                     Valid values:
 *                      - SES_freq250Khz  = 250  (250 kHz)
 *                      - SES_freq500Khz  = 125  (500 kHz)
 *                      - SES_freq625Khz  = 100  (625 kHz)
 *                      - SES_freq1_25Mhz = 50   (1.25 MHz)
 *                      - SES_freq2_5Mhz  = 25   (2.5 MHz)
 *
 * @return
 *   - #SES_OK             on success
 *   - #SES_PARAM_ERROR    if arguments are invalid
 *   - #SES_ERROR          on failure
 */
int32_t SES_MdioSetClockSpeed(SES_mdioFreq_t speed);

/**
 *
 * @brief Get the firmware information
 *
 * @param[out]   firmwareInfo_p: firmware info structure
 * @param[in]    size:  structure size
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetFirmwareInfo(SES_appInfo_t* firmwareInfo_p, int32_t size);

/**
 *
 * @brief     Get the statistics for the MAC
 *
 * @param[in]   mac: MAC identifier
 * @param[out]  stat_p: pointer to statistics
 * @param[in]   size: size of PHY stats data
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetStatistics(SES_mac_t mac, SES_statistic_t* stat_p, int32_t size);

/**
 *
 * @brief       Clear select statistics for the MAC
 *
 * @param[in]   mac: MAC identifier
 * @param[in]   stat_p: pointer to statistics, a non-zero value clears the
 *                      respective counter
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_ClearStatistics(SES_mac_t mac, const SES_statistic_t* stat_p);

/**
 *
 * @brief       Add the specified static table entry
 *
 * @note        The static table entry added using this function cannot be read
 * back using SES_ReadStaticTableEntry() since index of the entry is not
 * returned by this function.
 *
 * @param[in]   macAddr_p: pointer to location containing 6 byte MAC address
 * @param[in]   vlanId: VLAN associated with MAC address
 * @param[in]   portMap: egress port indicator
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_AddStaticTableEntry(uint8_t* macAddr_p,
                                uint16_t vlanId,
                                uint8_t portMap);

/**
 *
 * @brief       Read the specified static table entry. This function is not
 *              available in PRP/HSR mode. Calls to this function when in
 *              PRP/HSR mode will return SES_ERROR.
 *
 * @param[in]    index: index of static table entry
 * @param[out]   macAddr_p: pointer to location containing 6 byte MAC address
 * @param[out]   macMask_p: pointer to location containing 6 byte MAC mask
 * @param[out]   vlanID_p: pointer to location containing VLAN associated
 *                         with MAC address
 * @param[out]   vlanMask_p: pointer to location containing VLAN mask
 *                           associated with MAC address
 * @param[out]   sourceEntry_p: pointer to location containing source entry
 *                              value
 * @param[out]   override_p: pointer to location containing override value
 * @param[out]   sourceOverride_p: pointer to location containing
 *                                 source override value
 * @param[out]   hsrOrPrpSupervisory_p: pointer to value of hsrOrPrpSupervisory
 * @param[out]   lookupType_p: pointer to value of control source/extended
 *                           lookups on per-entry basis
 * @param[out]   portMap_p: pointer to location containing egress port
 *                          indicator
 * @param[out]   sendToAE_p: pointer to flag if set, forward the frame to the
 *                           Assist Engine (For ADI internal use)
 * @param[out]   danp_p: pointer to value if set, the frame is from a DANP
 * @param[out]   cutThrough_p: pointer to location containing cut through value
 * @param[out]   syntTimestamp_p: pointer to value of syntTimestamp
 *                                (For ADI internal use)
 * @param[out]   localTimestamp_p: pointer to value of localTimestamp
 *                                 (For ADI internal use)
 * @param[out]   sequenceMgmt_p: pointer to value of sequenceMgmt
 * @param[out]   rxSequenceSet_p: pointer to receive sequence ID
 * @param[out]   transmitFilter_p: pointer to value of transmit transform entry
 * @param[out]   receiveFilter_p: pointer to receive filter entry.
 *                                Used in PSFP.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_ReadStaticTableEntry(int index,
                                 uint8_t* macAddr_p,
                                 uint8_t* macMask_p,
                                 uint16_t* vlanID_p,
                                 uint16_t* vlanMask_p,
                                 int* sourceEntry_p,
                                 int* override_p,
                                 int* sourceOverride_p,
                                 int* hsrOrPrpSupervisory_p,
                                 SES_dynTblLookup_t* lookupType_p,
                                 uint8_t* portMap_p,
                                 int* sendToAE_p,
                                 int* danp_p,
                                 int* cutThrough_p,
                                 int* syntTimestamp_p,
                                 int* localTimestamp_p,
                                 SES_dynTblSeqMgmt_t* sequenceMgmt_p,
                                 int32_t* rxSequenceSet_p,
                                 int32_t* transmitFilter_p,
                                 int32_t* receiveFilter_p);

/**
 * @brief       Add a static table entry with different control settings
 *
 * @param[in]   lookupPriority: Priority of static entry to be inserted.
 *              Setting to 0 (low priority) will place the entry toward the
 *              bottom of static table or set to 1 (high priority) to place
 *              towards top.
 *              Priority is not used in PRP/HSR mode and will be ignored.
 * @param[in]   macAddr_p: pointer to a 6-byte string representing MAC
 *                     address for the entry
 * @param[in]   macMask_p: pointer to a 6-byte string representing a mask
 *                     to be applied to MAC address match criteria:
 *                     0 in a bit position -> don't care, 1 -> match bit
 *                     if NULL, driver will use exact match (all bits)
 * @param[in]   vlanId: VLAN ID for entry -- use SES_DYNTBL_NO_VLAN to
 *                  match frames with no VLAN header
 * @param[in]   vlanMask: mask for the bits in the VLAN ID to match
 *                    0 in a bit position -> don't care, 1 -> match bit
 *                    use SES_DYNTBL_VLAN_EXACT_MATCH if exact match is
 *                    desired
 * @param [in]  sourceEntry: 0 -> match on destination address,
 *                           1 -> match on source address
 * @param[in]   override: override blocked/learning state on a port
 * @param[in]   sourceOverride: 0 -> use dest lookup result for port mapping
 *                              1 -> use source lookup result for port mapping
 * @param[in]   hsrOrPrpSupervisory: if set, treat frame as a supervisory frame
 *                               in PRP or HSR
 * @param[in]   lookupType: control source/extended lookups on per-entry basis
 * @param[in]   portMap: set of ports (7:0) to forward a matching frame to.
 *                       Bits 6 and 7 are reserved.
 * @param[in]   sendToAE: if set, forward the frame to the Assist Engine.
 *                        (For ADI internal use)
 * @param[in]   danp: if set, the frame is from a DANP
 * @param[in]   cutThrough: if set, treat the frame as cutThrough on receiving
 *                          port (and transmit port if all other conditions are
 *                          met)
 * @param[in]   syntTimestamp: if set, capture a syntonized timestamp on
 *                             receipt (For ADI internal use)
 * @param[in]   localTimestamp: if set, capture a local (free-running)
 *                              timestamp (For ADI internal use)
 * @param[in]   sequenceMgmt: control sequence operation on receive port
 * @param[in]   rxSequenceSet: receive sequence ID to associate with matching
 *                             frames. Valid range is 0 to 255.
 * @param[in]   transmitFilter: transmit transform entry to associate with
 *                              matching frames. Use SES_DYNTBL_NO_ENTRY
 *                              if no association is desired.
 * @param[in]   receiveFilter: receive filter entry to associate with matching
 *                         frames. Use SES_DYNTBL_NO_ENTRY if no association is
 *                         desired. Used in PSFP.
 * @param[out]   index_p: pointer to location into which static entry index
 *                        will be copied. In PRP/HSR mode, the static table
 *                        index will not be copied.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_AddStaticTableEntryEx(uint8_t lookupPriority,
                                  uint8_t* macAddr_p,
                                  uint8_t* macMask_p,
                                  uint16_t vlanId,
                                  uint16_t vlanMask,
                                  uint8_t sourceEntry,
                                  uint8_t override,
                                  uint8_t sourceOverride,
                                  uint8_t hsrOrPrpSupervisory,
                                  SES_dynTblLookup_t lookupType,
                                  uint8_t portMap,
                                  uint8_t sendToAE,
                                  uint8_t danp,
                                  uint8_t cutThrough,
                                  uint8_t syntTimestamp,
                                  uint8_t localTimestamp,
                                  SES_dynTblSeqMgmt_t sequenceMgmt,
                                  int32_t rxSequenceSet,
                                  int32_t transmitFilter,
                                  int32_t receiveFilter,
                                  int32_t* index_p);

/**
 *
 * @brief       Remove the specified static table entry
 *
 * @param[in]   macAddr_p: pointer to location containing 6 byte MAC address
 * @param[in]   vlanId: VLAN associated with MAC address
 * @param[in]   sourceEntry: entry to be removed is: 0 -- destination MAC entry
 *                                                   1 -- source MAC entry
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_RmStaticTableEntry(uint8_t* macAddr_p,
                               uint16_t vlanId,
                               int32_t sourceEntry);

/**
 *
 * @brief       Remove the specified static table entry. This function is not
 *              available in PRP/HSR mode. Calls to this function when in
 *              PRP/HSR mode will return SES_ERROR.
 *
 * @param[in]   index: static table index of entry
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_RmStaticTableEntryByIndex(int32_t index);

/**
 *
 * @brief       Set the dynamic table age out period. In PRP/HSR mode, this
 *              sets the lreDupListResideMaxTime.
 *
 * @param[in]   ageOutMs: time to age out entries in the dynamic table
 *              minimum age out period - 2 seconds
 *              maximum age out period - 4 hours
 *              default age out period - 5 minutes
 *              In PRP/HSR mode, minimum age out period - 1 millisecond
 *                               maximum age out period - 400 milliseconds
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SetDynamicTblAgeOutPeriod(uint32_t ageOutMs);

/**
 *
 * @brief       Get the dynamic table age out period
 *
 * @param[out]  ageOutMs_p: time to age out entries in the dynamic table
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetDynamicTblAgeOutPeriod(uint32_t* ageOutMs_p);

/**
 *
 * @brief       Get the dynamic table entries count
 *
 * @param[out]  entryCount_p: pointer to entries count
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetDynTblEntryUsage(uint16_t *entryCount_p);

/**
 * @brief       Get the learning mode of switch
 *
 * @param[out]  mode_p: pointer to learning mode
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetLearnMode(SES_learningMode_t *mode_p);

/**
 * @brief  Read all the valid entries of the dynamic table. This function is not
 *         available in PRP/HSR mode. Calls to this function when in PRP/HSR mode will
 *         return SES_ERROR.
 *
 * @note   Ensure that `dynTblEntry_p` points to a buffer large enough to hold the requested
 *         number of entries.
 * @note   The reads should be coherent, i.e., the first read operation should start from the
 *         beginning (startIndex set to 0), to ensure the internal buffers are properly allocated
 *         and initialized, followed by any subsequent reads for the subset of valid entries in
 *         the table. Until the table is fully read the entries retrived are the snapshot of the
 *         initial read operation.
 *
 * @param[in]   startIndex: start index of the dynamic table read
 * @param[in]   lastIndex: last index of the dynamic table read
 * @param[out]  dynTblEntry_p: pointer to the array of dynamic table entries
 * @param[out]  validEntries_p: pointer to the value of valid dynamic table entries
 *
 *
 * @return #SES_OK             success
 * @return #SES_ERROR          failure
 * @return #SES_PARAM_ERROR    failure
 *
 */
int32_t SES_ReadDynamicTable(int startIndex,
                             int lastIndex,
                             SES_dynTblEntry_t *dynTblEntry_p,
                             uint16_t *validEntries_p);

/**
 *
 * @brief       Flush the dynamic table. This function is not available in
 *              PRP/HSR mode. Calls to this function when in PRP/HSR mode will
 *              return SES_ERROR.
 *
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_FlushDynamicTable(void);

/**
 *
 * @brief       Flush the dynamic table. This function is not available in
 *              PRP/HSR mode. Calls to this function when in PRP/HSR mode
 *              return SES_ERROR.
 *
 * @param[in]   all: flag to flush all dynamic entries
 * @param[in]   portMap: a bitmap of ports to flush
 * @param[in]   setAndOp: flag to do an AND/OR.
 *              If this option is set, the entry is freed if the entry's port
 *              map matches the given port map AND the entry's VLAN ID
 *              matches the given VLAN ID.
 *              If this option is not set, the entry is freed if the entry's
 *              port map matches the given port map OR the entry's VLAN ID
 *              matches the given VLAN ID.
 * @param[in]   vlanID: VLAN ID to match
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_FlushDynamicTableEx(bool all,
                                uint8_t portMap,
                                bool setAndOp,
                                uint16_t vlanID);

/**
 *
 * @brief Add a simple extended static route
 *
 * @param[in]   ethertype: ethertype to match
 * @param[in]   data_p: pointer to data to match
 * @param[in]   mask_p: pointer to mask information
 * @param[in]   txFilter: tx filter 0-255 to apply
 *              if SES_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *              if SES_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *              if SES_IGNORE_FIELD, hardware will apply result from
 *              dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *              if SES_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                            0 -> sequence generation
 *                            1 -> individual recovery
 * @param[out]  routeNum_p: pointer to location in which route number
 *              will be copied
 *
 * @note Only the first 14 bytes pointed to by data_p and mask_p will be evaluated
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     NULL field data or mask pointer
 *   - #SES_ERROR           failure
 */
int32_t SES_AddExtendedStaticRoute_Simple(uint16_t ethertype,
                                          uint8_t *data_p,
                                          uint8_t *mask_p,
                                          int txFilter,
                                          int rxFilter,
                                          int portMap,
                                          int saveSyntonized,
                                          int saveFreerunning,
                                          int cutThrough,
                                          int override,
                                          int srcOverride,
                                          int supervisory,
                                          int seqRecovery,
                                          int sequenceRecoveryMode,
                                          int *routeNum_p);

/**
 *
 * @brief Add a TCP or UDP IPv4 extended static route
 *
 * @param[in]   dscp: Differentiated Services Code Point field to match
 * @param[in]   nextProto: next protocol field to match (6 for TCP, 17 for UDP)
 * @param[in]   srcIpAddr: source IPv4 address field to match
 * @param[in]   dstIpAddr: destination IPv4 address field to match
 * @param[in]   srcPort: TCP/UDP source port field to match
 * @param[in]   dstPort: TCP/UDP source port field to match
 * @param[in]   txFilter: tx filter 0-255 to apply
 *              if SES_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *              if SES_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *              if SES_IGNORE_FIELD, hardware will apply result from
 *              dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *              if SES_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                            0 -> sequence generation
 *                            1 -> individual recovery
 * @param[out]  routeNum_p: pointer to location in which route number
 *              will be copied
 *
 * @note The supplied source/destination IP addresses and source/destination
 *       port numbers should be provided in host byte order. They will be
 *       converted to network byte order as appropriate.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_ERROR           failure
 */
int32_t SES_AddExtendedStaticRoute_IPv4TcpUdp(uint8_t dscp,
                                              uint8_t nextProto,
                                              uint32_t srcIpAddr,
                                              uint32_t dstIpAddr,
                                              uint16_t srcPort,
                                              uint16_t dstPort,
                                              int txFilter,
                                              int rxFilter,
                                              int portMap,
                                              int saveSyntonized,
                                              int saveFreerunning,
                                              int cutThrough,
                                              int override,
                                              int srcOverride,
                                              int supervisory,
                                              int seqRecovery,
                                              int sequenceRecoveryMode,
                                              int *routeNum_p);

/**
 *
 * @brief Add a TCP or UDP IPv6 extended static route
 *
 * @param[in]   diffSer: Differentiated Services field to match
 * @param[in]   nextHeader: next header field to match (6 for TCP, 17 for UDP)
 * @param[in]   srcIpAddr_p: pointer to source IPv6 address field to match
 * @param[in]   dstIpAddr_p: pointer to destination IPv6 address field to match
 * @param[in]   srcPort: TCP/UDP source port field to match
 * @param[in]   dstPort: TCP/UDP source port field to match
 * @param[in]   txFilter: tx filter 0-255 to apply
 *              if SES_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *              if SES_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *              if SES_IGNORE_FIELD, hardware will apply result from
 *              dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *              if SES_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                            0 -> sequence generation
 *                            1 -> individual recovery
 * @param[out]  routeNum_p: pointer to location in which route number
 *              will be copied
 *
 * @note The supplied source/destination IP addresses and source/destination
 *       port numbers should be provided in host byte order. They will be
 *       converted to network byte order as appropriate.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_ERROR           failure
 */
int32_t SES_AddExtendedStaticRoute_IPv6TcpUdp(uint8_t diffSer,
                                              uint8_t nextHeader,
                                              uint8_t *srcIpAddr_p,
                                              uint8_t *dstIpAddr_p,
                                              uint16_t srcPort,
                                              uint16_t dstPort,
                                              int txFilter,
                                              int rxFilter,
                                              int portMap,
                                              int saveSyntonized,
                                              int saveFreerunning,
                                              int cutThrough,
                                              int override,
                                              int srcOverride,
                                              int supervisory,
                                              int seqRecovery,
                                              int sequenceRecoveryMode,
                                              int *routeNum_p);

/**
 * Set the port map for a previously-installed extended lookup entry
 *
 * @param[in]   routeNum: Number of route to be removed
 * @param[in]   portMap: new port map for the indicated route
 * @param[in]   sendToAe: flag indicating whether to send to the AE
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if route number is invalid or unrecognized
 */
int32_t SES_SetExtendedLookupEntryPortMap(int routeNum, uint8_t portMap, bool sendToAe);

/**
 * Get the port map for a previously-installed extended lookup entry
 *
 * @param[in]    entryId: Number of extended lookup entry
 * @param[out]   portMap_p: Pointer to port map
 * @param[out]   sendToAe_p: Optional Pointer to flag indicating whether to send to the AE
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if entry ID is invalid or unrecognized
 */
int32_t SES_GetExtendedLookupEntryPortMap(uint32_t entryId, uint8_t *portMap_p, bool *sendToAe_p);

/**
 *
 * @brief  Set an extended lookup rule with the field definitions defined by
 *         field offsets and field sizes.
 *
 * @note   If a rule with the same Ethertype has already been set, and the
 *         field count, offsets and sizes match, the set request will be ignored.
 *         Otherwise a parameter error will be returned.
 *
 *         IPV4 and IPV6 rules are installed at the startup of AE. The rules are as follows:
 *         IPv4 superset rule offsets and sizes
 *         This rule will use a total of 2 extended table rows
 *         0: DSCP: offset:1, size:1
 *         1: Protocol offset:9, size:1
 *         2: Src and Dest Addr offset:12, size:8
 *         3: Src and Dest Port offset:20, size:4
 *         4: IPv4 UDP data inspect offset:28, size:7
 *
 *         IPv6 superset rule offsets and sizes
 *         This rule will use a total of 4 extended table rows
 *         0: DSCP: offset:0, size:2 (needs to be masked 0x0F,0xC0)
 *         1: Protocol offset:6, size:1
 *         2: Src Addr offset:8, size:16
 *         3: Dst Addr offset:24, size:16
 *         4: Src and Dest Port offset:40, size:4
 *         5: IPv6 UDP data inspect offset:48, size:8
 *         6: IPv6 TCP data inspect offset:60, size:9
 *
 * @param[in]   ethertype: ethertype to match
 * @param[in]   fieldOffsets_p: pointer to array of field offsets to be matched
 *                              relative to start of Ethernet payload section
 * @param[in]   fieldSizes_p: pointer to array of field sizes to be matched at
 *                            the indicated offsets
 * @param[in]   fieldCount: number of frame fields being defined
 *
 * @return
 *   - #SES_OK                          on success
 *   - #SES_ERROR                       on failure
 *   - #SES_PARAM_ERROR                 if rule parameter is invalid
 *   - #SES_NO_RESOURCES                if no more rule entries are available
 *   - #SES_EXT_RULE_ALREADY_INSTALLED  if rule has already been set and matches
 *                                      the set request
 *
 */
int32_t SES_SetExtLookupRule(uint16_t ethertype,
                             uint16_t *fieldOffsets_p,
                             uint16_t *fieldSizes_p,
                             int fieldCount);

/**
 *
 * @brief  Install an extended table entry that conforms to an already-set
 *         extended lookup rule for the given ethertype. The data and mask
 *         arrays will be placed into the extended table as specified by
 *         the fieldOffsets and fieldSizes.
 *
 * @param[in]   ethertype: ethertype to match for this extended lookup entry
 * @param[in]   fieldCount: number of frame fields being defined
 * @param[in]   fieldOffsets_p: pointer to array of field offsets to be matched
 *                              relative to start of Ethernet payload section
 * @param[in]   fieldSizes_p: pointer to array of field sizes to be matched at
 *                            the indicated offsets
 * @param[in]   fieldData_p: pointer to packed field data to be matched
 * @param[in]   fieldMask_p: pointer to packed field masks
 * @param[in]   txFilter: tx filter 0-255 to apply
 *                        if ETH_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *                        if ETH_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *                       if ETH_IGNORE_FIELD, hardware will apply result from
 *                       dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *                           if ETH_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                                    0 -> sequence generation
 *                                    1 -> individual recovery
 * @param[out]  extendedTableIndex_p: pointer to location in which the extended
 *                                    table entry number will be copied
 *
 * @return
 *   - #SES_OK           on success
 *   - #SES_ERROR        on failure
 *   - #SES_PARAM_ERROR  if arguments are invalid
 *
 */
int32_t SES_InstallExtLookupEntry(uint16_t ethertype,
                                  int fieldCount,
                                  uint16_t *fieldOffsets_p,
                                  uint16_t *fieldSizes_p,
                                  uint8_t *fieldData_p,
                                  uint8_t *fieldMask_p,
                                  int txFilter,
                                  int rxFilter,
                                  int portMap,
                                  int saveSyntonized,
                                  int saveFreerunning,
                                  int cutThrough,
                                  int override,
                                  int srcOverride,
                                  int supervisory,
                                  int seqRecovery,
                                  int sequenceRecoveryMode,
                                  int *extendedTableIndex_p);

/**
 *
 * @brief  Remove a previously-installed extended table entry
 *
 * @param[in]   extendedTableIndex: Index of table entry to be removed
 *
 * @return
 *   - #SES_OK           on success
 *   - #SES_ERROR        on failure
 *   - #SES_PARAM_ERROR  invalid argument
 *
 */
int32_t SES_UninstallExtLookupEntry(int extendedTableIndex);

/**
 *
 * @brief  Remove a previously-installed extended lookup rule
 *
 * @param[in]   ethertype: Ethertype of rule to be removed
 *
 * @return
 *   - #SES_OK           on success
 *   - #SES_ERROR        on failure
 *   - #SES_PARAM_ERROR  invalid argument
 *
 */
int32_t SES_RemoveExtLookupRule(uint16_t ethertype);

/**
 *
 * @brief       Retrieve the RX and TX delays from the phy
 *
 * @param[in]   mac: Port identifier
 * @param[in]   rxDelay_p: pointer to be filled in
 * @param[in]   txDelay_p: pointer to be filled in
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetPhyDelays(SES_mac_t mac,
                         int16_t *rxDelay_p,
                         int16_t *txDelay_p);

/**
 *
 * @brief       Get the interface indexes from the SES ethernet-interface-manager-srv
 *
 * @param[in]   interfaceArray: Interface array list
 * @param[in]   arrayLength: length of the array
 *
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetInterfaces(SES_interfaceDescriptor_t interfaceArray[],
                          int32_t arrayLength);

/**
 *
 * @brief       Software reset of the SES assist engine.
 *
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SystemReset(void);

/**
 *
 * @brief       Get the MTU size
 *
 * @param[in]   mac: MAC identifier
 * @param[out]  size_p: MTU size
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_GetMtuSize(SES_mac_t mac, uint16_t *size_p);

/**
 *
 * @brief       Set the MTU size
 *
 * @param[in]   mac: MAC identifier
 * @param[in]   size: MTU size
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_SetMtuSize(SES_mac_t mac, uint16_t size);

/**
 * @brief        Get the Store-and-Forward Mask for a port
 *
 * @param [in]   mac: MAC identifier
 * @param [in]   mask_p: pointer to the SES_queueFrameSwitching_t structure to
 *                       specify if Cut-Through is allowed for queues 0 through 7
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_GetStoreAndForwardMask(SES_mac_t mac,
                               SES_queueFrameSwitching_t *mask_p);

/**
 * @brief        Set the Store-and-Forward Mask for a port
 *
 * @param [in]   mac: MAC identifier
 * @param [in]   mask_p: pointer to the SES_queueFrameSwitching_t structure to
 *                       specify if Cut-Through is allowed for queues 0 through 7
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_SetStoreAndForwardMask(SES_mac_t mac,
                               SES_queueFrameSwitching_t *mask_p);

/**
 * @brief Get forwarding configuration for unicast miss on receive port.
 *
 * @param [in] mac           -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [out] portMap_p    -- pointer to grouping of physical switch ports,
 *                             bit 0 indicates port 0, bit 5 indicates port 5
 *
 * @param [out] sendToAe_p   -- location to store indicator forward to AE
 *
 * @param [out] cutThrough_p -- false - treat packet as store and forward
 *                              true  - treat packet as cut through
 *
 * @param [out] lookupDone_p -- 00 - lookup is not complete,
 *                                   proceed with a source and extended lookup
 *                              01 - lookup is not complete,
 *                                   proceed with a source lookup
 *                              10 - lookup is not complete,
 *                                   proceed with a extended lookup
 *                              11 - lookup is complete (DONE)
 *
 * @param [out] txFilter_p      -- Tx Filter index (0-255)
 *
 * @param [out] txFilterValid_p -- false - Tx filter is invalid
 *                                 true  - Tx filter is valid
 *
 * @param [out] rxFilter_p      -- rx Filter index (0-255)
 *
 * @param [out] rxFilterValid_p -- false - Rx filter is invalid
 *                                 true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_GetUnicastMissReturn(SES_mac_t mac,
                                 uint8_t *portMap_p,
                                 bool *sendToAe_p,
                                 bool *cutThrough_p,
                                 uint8_t *lookupDone_p,
                                 uint8_t *txFilter_p,
                                 bool *txFilterValid_p,
                                 uint8_t *rxFilter_p,
                                 bool *rxFilterValid_p);
/**
 * @brief        Set forwarding configuration for unicast miss on receive port.
 *
 * @param [in] mac        -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [in] portMap    -- grouping of physical switch ports,
 *                           bit 0 indicates port 0, bit 5 indicates port 5
 *
 * @param [in] sendToAe   -- indicates misses should be forwarded to AE
 *
 * @param [in] cutThrough -- false - treat packet as store and forward
 *                           true  - treat packet as cut through
 *
 * @param [in] lookupDone -- 00 - lookup is not complete,
 *                                proceed with a source and extended lookup
 *                           01 - lookup is not complete,
 *                                proceed with a source lookup
 *                           10 - lookup is not complete,
 *                                proceed with a extended lookup
 *                           11 - lookup is complete (DONE)
 *
 * @param [in] txFilter      -- Tx Filter index (0-255)
 *
 * @param [in] txFilterValid -- false - Tx filter is invalid
 *                              true  - Tx filter is valid
 *
 * @param [in] rxFilter      -- rx Filter index (0-255)
 *
 * @param [in] rxFilterValid -- false - Rx filter is invalid
 *                              true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_SetUnicastMissReturn(SES_mac_t mac,
                                 uint8_t portMap,
                                 bool sendToAe,
                                 bool cutThrough,
                                 uint8_t lookupDone,
                                 uint8_t txFilter,
                                 bool txFilterValid,
                                 uint8_t rxFilter,
                                 bool rxFilterValid);

/**
 * @brief Get forwarding configuration for multicast miss on receive port.
 *
 * @param [in]  mac          -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [out] portMap_p    -- pointer to grouping of physical switch ports,
 *                              bit 0 indicates port 0, bit 5 indicates port 5
 *
 * @param [out] sendToAe_p   -- location to store indicator of forward to AE
 *
 * @param [out] cutThrough_p -- false - treat packet as store and forward
 *                              true  - treat packet as cut through
 *
 * @param [out] lookupDone_p -- 00 - lookup is not complete,
 *                                   proceed with a source and extended lookup
 *                              01 - lookup is not complete,
 *                                   proceed with a source lookup
 *                              10 - lookup is not complete,
 *                                   proceed with a extended lookup
 *                              11 - lookup is complete (DONE)
 *
 * @param [out] txFilter_p      -- Tx Filter index (0-255)
 *
 * @param [out] txFilterValid_p -- false - Tx filter is invalid
 *                                 true  - Tx filter is valid
 *
 * @param [out] rxFilter_p      -- rx Filter index (0-255)
 *
 * @param [out] rxFilterValid_p -- false - Rx filter is invalid
 *                                 true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_GetMulticastMissReturn(SES_mac_t mac,
                                   uint8_t *portMap_p,
                                   bool *sendToAe_p,
                                   bool *cutThrough_p,
                                   uint8_t *lookupDone_p,
                                   uint8_t *txFilter_p,
                                   bool *txFilterValid_p,
                                   uint8_t *rxFilter_p,
                                   bool *rxFilterValid_p);
/**
 * @brief        Set forwarding configuration for multicast miss on receive port.
 *
 * @param [in] mac        -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [in] portMap    -- grouping of physical switch ports,
 *                           bit 0 indicates port 0, bit 5 indicats port 5
 *
 * @param [in] sendToAe   -- indicates miss should be forwarded to the AE
 *
 * @param [in] cutThrough -- false - treat packet as store and forward
 *                           true  - treat packet as cut through
 *
 * @param [in] lookupDone -- 00 - lookup is not complete,
 *                                proceed with a source and extended lookup
 *                           01 - lookup is not complete,
 *                                proceed with a source lookup
 *                           10 - lookup is not complete,
 *                                proceed with a extended lookup
 *                           11 - lookup is complete (DONE)
 *
 * @param [in] txFilter      -- Tx Filter index (0-255)
 *
 * @param [in] txFilterValid -- false - Tx filter is invalid
 *                              true  - Tx filter is valid
 *
 * @param [in] rxFilter      -- rx Filter index (0-255)
 *
 * @param [in] rxFilterValid -- false - Rx filter is invalid
 *                              true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_SetMulticastMissReturn(SES_mac_t mac,
                                   uint8_t portMap,
                                   bool sendToAe,
                                   bool cutThrough,
                                   uint8_t lookupDone,
                                   uint8_t txFilter,
                                   bool txFilterValid,
                                   uint8_t rxFilter,
                                   bool rxFilterValid);

/**
 * @brief        Set the minimum frame length on a Rx port. Default value is
 * 64 bytes.
 *
 * @param [in]   port:  port identifier
 * @param [in]   byteLength:  frame length in bytes, range is 8 - 256 bytes.
 *
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_SetRxPortMinFrameLength(SES_mac_t port, int32_t byteLength);

/**
* @brief       Set lookup mode for a receive port
*
* @param[in]   mac: MAC identifier of the Rx port where this has to be applied
* @param[in]   lookupMode: Lookup mode configuration
* This parameter is a bitmap. bit 0 -> source lookup, bit 1 -> extended lookup,
* bit 2 -> 802.1D mode. Other bits are don't care.
* Set the respective bit to 0 to Disable, 1 to Enable
* More than one bit can be set at a time
* Its recommended to call SES_GetRxPortLookupMode API before calling this API
*
* @return
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*/
int32_t SES_SetRxPortLookupMode(SES_mac_t mac,
                                uint8_t lookupMode);

/**
* @brief       Get the lookup mode configuration for the receive port
*
* @param[in]  mac: MAC identifier of Rx port whose configuration has to be read
* @param[out] lookupMode_p: Pointer for the lookup mode settings
* This parameter is a bitmap. bit 0 -> source lookup, bit 1 -> extended lookup,
* bit 2 -> 802.1D mode. Other bits are don't care.
* 0 indicates disabled and 1 indicates enabled
*
* @return
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*/
int32_t SES_GetRxPortLookupMode(SES_mac_t mac,
                                uint8_t *lookupMode_p);

/**
 * @brief Set Cut Through Min Byte Count
 *
 * @param[in]  mac:  port identifier
 * @param[in]  minByteCount: min byte count value to configure
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
extern int32_t SES_SetCutThroughMinByteCount(SES_mac_t mac,
                                             uint8_t minByteCount);

/**
 * @brief Get Cut Through Min Byte Count
 *
 * @param[in]  mac: port identifier
 * @param[in]  minByteCount_p: pointer to retrieve min byte count value
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
extern int32_t SES_GetCutThroughMinByteCount(SES_mac_t mac,
                                             uint8_t *minByteCount_p);

/**
 *
 * @brief     Set the value of the port syntonized or free-running timer and
 *            which syntonized port timer will be used for the 1588 timer when
 *            it runs off a syntonized timer
 *
 * @param[in] portTimer : port 0-5 or AE
 * @param[in] timer : free-running timer or syntonized timer A or B
 * @param[in] nsec : nanoseconds part of time
 * @param[in] sec : whole seconds part of time
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_SetPortTimer(SES_portTimer_t portTimer,
                         SES_timer_t timer,
                         uint32_t nsec,
                         uint32_t sec);

/**
 * @brief     Set timer value for 1588 timer and value of every port timer
 *            configured to run off of this 1588 timer for synchronization
 *
 * @param[in] timer : syntonized timer A or B
 * @param[in] nsec : nanoseconds part of time
 * @param[in] sec : whole seconds part of time
 * @param[in] updateOnlyPortTimers : ignores the timer value supplied, synchronize
 * the port timers with the current value of the source
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_Set1588Timer(SES_timer_t timer, uint32_t nsec, uint32_t sec, bool updateOnlyPortTimers);

/**
 * @brief  Get signal drive strength
 *
 * @param [in]  signalType  type of signal (GPIO, PORT, or MISC)
 * @param [in]  signal      signal for drive strength
 * @param [out] strength_p  drive strength of the given signal
 *
 * @retval int32_t          ETH_OK      Success
 *                          ETH_ERROR   Error
 */
int32_t SES_GetGpioDriveStrength(SES_typeDriveSignal_t signalType,
                                 SES_gpioSignal_t signal,
                                 SES_driveStrength_t *strength_p);

/**
 * @brief  Set signal drive strength
 *
 * @param [in] signalType   type of signal (GPIO, PORT, or MISC)
 * @param [in] signal       signal for drive strength
 * @param [in] strength     drive strength for the given signal
 *
 * @retval int32_t          ETH_OK      Success
 *                          ETH_ERROR   Error
 */
int32_t SES_SetGpioDriveStrength(SES_typeDriveSignal_t signalType,
                                 SES_gpioSignal_t signal,
                                 SES_driveStrength_t strength);

/**
 * @brief      Set the Rx DLL delay on a port. Rx delay must have been enabled
 *             at start up, else an error is returned.
 *
 * @param [in]  mac:  MAC identifier
 * @param [in]  rxDelayMode:  Rx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_SetRxDelay(SES_mac_t mac, SES_dllMode_t rxDelayMode);

/**
 * @brief      Set the Tx DLL delay on a port. Tx delay must have been enabled
 *             at start up, else an error is returned.
 *
 * @param [in]  mac:  MAC identifier
 * @param [in]  txDelayMode:  Tx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_SetTxDelay(SES_mac_t mac, SES_dllMode_t txDelayMode);

/**
 * @brief      Get the Rx DLL delay mode on a port. Rx delay must have been enabled
 *             at start up, else an error is returned.
 *
 * @param [in]   mac: MAC indentifier
 * @param [out]  rxDelayMode_p:  Rx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_GetRxDelay(SES_mac_t mac, SES_dllMode_t *rxDelayMode_p);

/**
 * @brief      Get the Tx DLL delay mode on a port. Tx delay must have been enabled
 *             at start up, else an error is returned.
 *
 * @param [in]   mac: MAC identifier
 * @param [out]  txDelayMode_p:  Tx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_GetTxDelay(SES_mac_t mac, SES_dllMode_t *txDelayMode_p);

/**
 * @brief  Compares the security version within programmed firmware to the
 *         rollback counter on the device
 *
 * @return
 *   - #SES_OK                      match
 *   - #SES_ERROR                   error
 *   - #SES_MEMORY_ERROR            not enough memory for response datastore
 *   - #SES_TIMEOUT                 timeout response
 *   - #SES_RPC_NO_REQ_BUFFERS      not enough memory for request message
 *   - #SES_SECURITY_VER_MISMATCH   security version and rollback counter
 *                                  mismatch
 */
int32_t SES_CheckSecurityVersion(void);

/**
 * @brief  Sets the rollback counter to user flash security version value from
 *         the secure boot header. If the rollback counter and security version
 *         in user flash are the same, then an ERROR is returned. After rollback
 *         counter update, the device management flash info space is locked to
 *         prevent writes until reset.
 *
 * @return
 *   - #SES_OK                       success
 *   - #SES_ERROR                    error or security version and rollback
 *                                   counter equal
 *   - #SES_PARAM_ERROR              invalid argument
 *   - #SES_MEMORY_ERROR             not enough memory for response datastore
 *   - #SES_TIMEOUT                  timeout response
 *   - #SES_RPC_NO_REQ_BUFFERS       not enough memory for request message
 *   - #SES_ROLLBACK_CTR_FULL        rollback counter reached maximum value
 *   - #SES_ROLLBACK_INCREMENT_FAIL  rollback counter did not increment
 *   - #SES_WRITE_MISMATCH           write line of flash failed
 *   - #SES_WRITE_PROTECT            flash user space blocked from write
 */
int32_t SES_UpdateSecurityVersion(void);

/**
 * @brief  Gets the security version of the local firmware image
 *
 * @param  [out]  versionInfo_p:  Pointer to security version value
 *
 * @return
 *   - #SES_OK                      success
 *   - #SES_ERROR                   error
 *   - #SES_PARAM_ERROR             invalid argument
 */
int32_t SES_GetSecurityVersionInfo(uint32_t *versionInfo_p);

/**
 * @brief        Get the extended statistics for a port
 *
 * @param [in]   mac:     Transmit port mac (1-6)
 * @param [in]   stats_p: Pointer to the SES_extendedStatistics_t structure to
 *                        store the extended statistics
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_GetExtendedStatistics(SES_mac_t mac,
                                  SES_extendedStatistics_t *stats_p);

/**
 * @brief        Clear the extended statistics for a port
 *
 * @param [in]   mac:     Transmit port mac (1-6)
 * @param [in]   stats_p: Pointer to the SES_extendedStatistics_t structure to
 *                        specify for which member to clear the extended statistics.
 *                        For each member:
 *                        0 -> dont clear
 *                        1 -> clear
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_ClearExtendedStatistics(SES_mac_t mac,
                                    const SES_extendedStatistics_t* stat_p);

/**
 * @brief        Set the buffer usage notification limit for a port
 *
 * @param [in]   mac:                Transmit port mac (1-6)
 * @param [in]   percentUtilization: Specifies the buffer usage in percent
 *                                   at which to post an event
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_SetBufferUsageNotificationLimit(SES_mac_t mac,
                                            int32_t percentUtilization);

/**
 * @brief        Get interface software statistics
 *
 * @param [in]   ethStats_p: Pointer to buffer to store collector & encoder interface statistics
 * @param [in]   spiStats_p: Pointer to buffer to store SPI interface statistics
 * @param [in]   clearLocal
 *
 * @return
 *   - #ETH_OK            on success
 *   - #ETH_ERROR         on failure
 *   - #ETH_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_GetSoftwareInterfaceStatistics(SES_ethStatistics_t *ethStats_p,
                                           SES_spiStatistics_t *spiStats_p,
                                           int32_t clearLocal);

// End Fun
/**
 *
 * @brief       Get the link status (up/down) of the port that corresponds to
 *              the indicated MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 *
 * @return              Status
 *   - #SES_PARAM_ERROR invalid parameter passed in
 *   - == 0             link down on corresponding port
 *   - == 1             link up on corresponding port
 *
 */
int32_t SES_MX_GetLinkState(sesID_t sesId, SES_mac_t mac);

/**
 *
 * @brief       Get MAC address(es) from the SES
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: starting MAC for which MAC address(es) should be retrieved
 * @param[out]  addrBuf_p: pointer to buffer into which MAC address(es)
 *                         should be copied
 * @param[in]   len: number of bytes to be copied to addrBuf_p
 *                   (must be an integer multiple of 6)
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetMacAddress(sesID_t sesId,
                             SES_mac_t mac,
                             uint8_t *addrBuf_p,
                             int32_t len);

/**
 *
 * @brief       Set the active address of the MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[in]   addrBuf_p:  pointer to address buffer
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SetMacAddress(sesID_t sesId,
                             SES_mac_t mac,
                             const uint8_t *addrBuf_p);

/**
 *
 * @brief       Get the active config. of the PHY associated with the MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[out]  phyConfig_p: pointer to PHY config.
 * @param[in]   size: size of PHY config data
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetPhyConfig(sesID_t sesId,
                            SES_mac_t mac,
                            SES_phyConfig_t *phyConfig_p,
                            int32_t size);

/**
 *
 * @brief       Get the auto negotiation status of the PHY associated with the MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[out]  partnerAutoNegStatus_p: Link Partner auto negotiation status
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetLinkPartnerAutoNegStatus(sesID_t sesId,
                                           SES_mac_t mac,
                                           uint8_t* partnerAutoNegStatus_p);

/**
 *
 * @brief       Set the active config. of the PHY associated with the MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[in]   phyConfig_p: pointer to PHY config.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SetPhyConfig(sesID_t sesId,
                            SES_mac_t mac,
                            const SES_phyConfig_t *phyConfig_p);

/**
 *
 * @brief       Enable/disable the PHY and port
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: Used to indicate Port number
 * @param[in]   phyCommand: phyAction: Sets the PHYs state for the interface
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SetPhyState(sesID_t sesId,
                           SES_mac_t mac,
                           SES_phyAction_t phyCommand);

/**
 *
 * @brief       Get the state of the port and PHY
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: Used to indicate Port number
 * @param[out]  phyCommand_p: pointer to be filled in with the state
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetPhyState(sesID_t sesId,
                           SES_mac_t mac,
                           SES_phyAction_t *phyCommand_p);

/**
 *
 * @brief       Get the MII interface used on the port
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[out]  miiInterface_p: pointer to be filled in with the mii interface
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetPortMediaInterface(sesID_t sesId,
                                     SES_mac_t mac,
                                     SES_miiMode_t *miiInterface_p);

/**
 * @brief       Initialize the the ports on SES that corresponds to
 *              the indicated MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   initializePorts_p: pointer to the SES_portInit_t structure that
 *                                 holds all information to initialize SES ports
 * @param[in]   portCount: Configure number of ports available on this device
 *              Valid port count is either 3 or 6, anything else is invalid
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_InitializePorts(sesID_t sesId,
                               uint32_t portCount,
                               const SES_portInit_t *initializePorts_p);

/**
 * @brief Configure the direction of GPIOs on SES (GPIO 0,1,2 and 3)
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   signal: GPIO pin to configure
 * @param[in]   config_p: Pointer to the SES_gpioConfig_t that holds
 *                        the configuration for the chosen GPIO pin
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 */
int32_t SES_MX_SetGpioDirection(sesID_t sesId,
                                SES_gpioTimerSignal_t signal,
                                const SES_gpioConfig_t *config_p);

/**
 * @brief Set/clear the GPIO pin configured as output
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   signal: GPIO pin to configure
 * @param[in]   value: Desired output value (Set/clear)
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_SetGpioOut(sesID_t sesId,
                          SES_gpioTimerSignal_t signal,
                          SES_gpioOutputLevel_t value);

/**
 * @brief Get the configuration of chosen GPIO/Timer
 *        Covers GPIO 0, 1, 2 and 3 and Timers 0, 1, 2 and 3
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   signal: GPIO/TImer pin whose configuration is to be fetched
 * @param[out]  config_p: Pointer to the SES_gpioTimerConfig_t that holds
 *                        the configuration for the chosen GPIO or Timer pin
 * @param[in]   size: size of SES_gpioTimerConfig_t structure to be filled with
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_GetGpioTimerConfig(sesID_t sesId,
                                  SES_gpioTimerSignal_t signal,
                                  SES_gpioTimerConfig_t *config_p,
                                  int32_t size);

/**
 * @brief Configure the Timers on SES
 *        i.e. (Timers 0, 1, 2 and 3) or (GPIO 4, 5, 6, and 7)
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   signal: GPIO pin to configure
 * @param[in]   config_p: Pointer to the SES_gpioTimerConfig_t that holds
 *                        the configuration for the chosen GPIO or Timer pin
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_SetGpioTimerConfig(sesID_t sesId,
                                  SES_gpioTimerSignal_t signal,
                                  const SES_gpioTimerConfig_t *config_p);

/**
 * @brief Read data from specific PHY registers using MDIO read functionality
 *
 * @note  Supported only for PHYs which are connected to SES via MDIO interface
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac:  MAC identifier
 * @param[in]   regAddr:  32 bit PHY register address to read data
 * When accessing Clause 45 registers the register address should be concatenated
 * with the device address as in the example.e.g. 0x1F8008 where 1F is the device address
 * and 8008 is the register address
 * @param[out]  data_p: pointer to be filled in with PHY register data
 *
 * @return
 *   - #SES_OK             on success
 *   - #SES_PARAM_ERROR    if arguments are invalid
 *   - #SES_ERROR          on failure
 *   - #SES_PHY_BUSY       if PHY is busy
 *   - #SES_PHY_NOT_FOUND  if PHY is not found
 */
int32_t SES_MX_ReadPhyReg(sesID_t sesId,
                          SES_mac_t mac,
                          uint32_t regAddr,
                          uint16_t *data_p);

/**
 * @brief Write data to specific PHY registers using MDIO write functionality
 *
 * @note  Supported only for PHYs which are connected to SES via MDIO interface
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac:  MAC identifier
 * @param[in]   regAddr:  32 bit PHY register address to write data
 * When accessing Clause 45 registers the register address should be concatenated
 * with the device address as in the example.e.g. 0x1F8008 where 1F is the device address
 * and 8008 is the register address
 * @param[in]   data: 16 bit data to be written into the chosen PHY register
 *
 * @return
 *   - #SES_OK             on success
 *   - #SES_PARAM_ERROR    if arguments are invalid
 *   - #SES_ERROR          on failure
 *   - #SES_PHY_BUSY       if PHY is busy
 *   - #SES_PHY_NOT_FOUND  if PHY is not found
 */
int32_t SES_MX_WritePhyReg(sesID_t sesId,
                           SES_mac_t mac,
                           uint32_t regAddr,
                           uint16_t data);

/**
 * @brief Set the MDIO clock speed
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   speed: Clock speed
 *                     Valid values:
 *                     - SES_freq250Khz  = 250  (250 kHz)
 *                     - SES_freq500Khz  = 125  (500 kHz)
 *                     - SES_freq625Khz  = 100  (625 kHz)
 *                     - SES_freq1_25Mhz = 50   (1.25 MHz)
 *                     - SES_freq2_5Mhz  = 25   (2.5 MHz)
 *
 * @return
 *   - #SES_OK             on success
 *   - #SES_PARAM_ERROR    if arguments are invalid
 *   - #SES_ERROR          on failure
 */
int32_t SES_MX_MdioSetClockSpeed(sesID_t sesId,
                                 SES_mdioFreq_t speed);

/**
 *
 * @brief Get the firmware information
 *
 * @param[in]    sesId: ID of target SES device
 * @param[out]   firmwareInfo_p: firmware info structure
 * @param[in]    size:  structure size
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetFirmwareInfo(sesID_t sesId,
                               SES_appInfo_t *firmwareInfo_p,
                               int32_t size);

/**
 *
 * @brief     Get the statistics for the MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[out]  stat_p: pointer to statistics
 * @param[in]   size: size of PHY stats data
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetStatistics(sesID_t sesId,
                             SES_mac_t mac,
                             SES_statistic_t *stat_p,
                             int32_t size);

/**
 *
 * @brief       Clear select statistics for the MAC
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: MAC identifier
 * @param[in]   stat_p: pointer to statistics, a non-zero value clears the
 *                      respective counter
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_ClearStatistics(sesID_t sesId,
                               SES_mac_t mac,
                               const SES_statistic_t *stat_p);

/**
 *
 * @brief       Add the specified static table entry
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   macAddr_p: pointer to location containing 6 byte MAC address
 * @param[in]   vlanId: VLAN associated with MAC address
 * @param[in]   portMap: egress port indicator
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_AddStaticTableEntry(sesID_t sesId,
                                   uint8_t *macAddr_p,
                                   uint16_t vlanId,
                                   uint8_t portMap);

/**
 *
 * @brief       Read the specified static table entry. This function is not
 *              available in PRP/HSR mode. Calls to this function when in
 *              PRP/HSR mode will return SES_ERROR.
 *
 * @param[in]    sesId: ID of target SES device
 * @param[in]    index: index of static table entry
 * @param[out]   macAddr_p: pointer to location containing 6 byte MAC address
 * @param[out]   macMask_p: pointer to location containing 6 byte MAC mask
 * @param[out]   vlanID_p: pointer to location containing VLAN associated
 *                         with MAC address
 * @param[out]   vlanMask_p: pointer to location containing VLAN mask
 *                           associated with MAC address
 * @param[out]   sourceEntry_p: pointer to location containing source entry
 *                              value
 * @param[out]   override_p: pointer to location containing override value
 * @param[out]   sourceOverride_p: pointer to location containing
 *                                 source override value
 * @param[out]   hsrOrPrpSupervisory_p: pointer to value of hsrOrPrpSupervisory
 * @param[out]   lookupType_p: pointer to value of control source/extended
 *                           lookups on per-entry basis
 * @param[out]   portMap_p: pointer to location containing egress port
 *                          indicator
 * @param[out]   sendToAE_p: pointer to flag if set, forward the frame to the
 *                           Assist Engine (For ADI internal use)
 * @param[out]   danp_p: pointer to value if set, the frame is from a DANP
 * @param[out]   cutThrough_p: pointer to location containing cut through value
 * @param[out]   syntTimestamp_p: pointer to value of syntTimestamp
 *                                (For ADI internal use)
 * @param[out]   localTimestamp_p: pointer to value of localTimestamp
 *                                 (For ADI internal use)
 * @param[out]   sequenceMgmt_p: pointer to value of sequenceMgmt
 * @param[out]   rxSequenceSet_p: pointer to receive sequence ID
 * @param[out]   transmitFilter_p: pointer to value of transmit transform entry
 * @param[out]   receiveFilter_p: pointer to receive filter entry.
 *                                Used in PSFP.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_ReadStaticTableEntry(sesID_t sesId,
                                    int index,
                                    uint8_t *macAddr_p,
                                    uint8_t *macMask_p,
                                    uint16_t *vlanID_p,
                                    uint16_t *vlanMask_p,
                                    int *sourceEntry_p,
                                    int *override_p,
                                    int *sourceOverride_p,
                                    int *hsrOrPrpSupervisory_p,
                                    SES_dynTblLookup_t *lookupType_p,
                                    uint8_t *portMap_p,
                                    int *sendToAE_p,
                                    int *danp_p,
                                    int *cutThrough_p,
                                    int *syntTimestamp_p,
                                    int *localTimestamp_p,
                                    SES_dynTblSeqMgmt_t *sequenceMgmt_p,
                                    int32_t *rxSequenceSet_p,
                                    int32_t *transmitFilter_p,
                                    int32_t *receiveFilter_p);

/**
 * @brief       Add a static table entry with different control settings
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   lookupPriority: priority of static entry to be inserted.
 *              Setting to 0 (low priority) will place the entry toward the
 *              bottom of static table or set to 1 (high priority) to place
 *              towards top.
 *              Priority is not used in PRP/HSR mode and will be ignored.
 * @param[in]   macAddr_p: pointer to a 6-byte string representing MAC
 *                     address for the entry
 * @param[in]   macMask_p: pointer to a 6-byte string representing a mask
 *                     to be applied to MAC address match criteria:
 *                     0 in a bit position -> don't care, 1 -> match bit
 *                     if NULL, driver will use exact match (all bits)
 * @param[in]   vlanId: VLAN ID for entry -- use SES_DYNTBL_NO_VLAN to
 *                  match frames with no VLAN header
 * @param[in]   vlanMask: mask for the bits in the VLAN ID to match
 *                    0 in a bit position -> don't care, 1 -> match bit
 *                    use SES_DYNTBL_VLAN_EXACT_MATCH if exact match is
 *                    desired
 * @param [in]  sourceEntry: 0 -> match on destination address,
 *                           1 -> match on source address
 * @param[in]   override: override blocked/learning state on a port
 * @param[in]   sourceOverride: 0 -> use dest lookup result for port mapping
 *                              1 -> use source lookup result for port mapping
 * @param[in]   hsrOrPrpSupervisory: if set, treat frame as a supervisory frame
 *                               in PRP or HSR
 * @param[in]   lookupType: control source/extended lookups on per-entry basis
 * @param[in]   portMap: set of ports (7:0) to forward a matching frame to.
 *                       Bits 6 and 7 are reserved.
 * @param[in]   sendToAE: if set, forward the frame to the Assist Engine
 *                        (For ADI internal use)
 * @param[in]   danp: if set, the frame is from a DANP
 * @param[in]   cutThrough: if set, treat the frame as cutThrough on receiving
 *                          port (and transmit port if all other conditions are
 *                          met)
 * @param[in]   syntTimestamp: if set, capture a syntonized timestamp on
 *                             receipt (For ADI internal use)
 * @param[in]   localTimestamp: if set, capture a local (free-running)
 *                              timestamp (For ADI internal use)
 * @param[in]   sequenceMgmt: control sequence operation on receive port
 * @param[in]   rxSequenceSet: receive sequence ID to associate with matching
 *                             frames. Valid range is 0 to 255.
 * @param[in]   transmitFilter: transmit transform entry to associate with
 *                              matching frames. Use SES_DYNTBL_NO_ENTRY
 *                              if no association is desired.
 * @param[in]   receiveFilter: receive filter entry to associate with matching
 *                         frames. Use SES_DYNTBL_NO_ENTRY if no association is
 *                         desired. Used in PSFP.
 * @param[out]   index_p: pointer to location into which static entry index
 *                        will be copied In PRP/HSR mode, the static table
 *                        index will not be copied.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_AddStaticTableEntryEx(sesID_t sesId,
                                     uint8_t lookupPriority,
                                     uint8_t *macAddr_p,
                                     uint8_t *macMask_p,
                                     uint16_t vlanId,
                                     uint16_t vlanMask,
                                     uint8_t sourceEntry,
                                     uint8_t override,
                                     uint8_t sourceOverride,
                                     uint8_t hsrOrPrpSupervisory,
                                     SES_dynTblLookup_t lookupType,
                                     uint8_t portMap,
                                     uint8_t sendToAE,
                                     uint8_t danp,
                                     uint8_t cutThrough,
                                     uint8_t syntTimestamp,
                                     uint8_t localTimestamp,
                                     SES_dynTblSeqMgmt_t sequenceMgmt,
                                     int32_t rxSequenceSet,
                                     int32_t transmitFilter,
                                     int32_t receiveFilter,
                                     int32_t *index_p);

/**
 *
 * @brief       Remove the specified static table entry
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   macAddr_p: pointer to location containing 6 byte MAC address
 * @param[in]   vlanId: VLAN associated with MAC address
 * @param[in]   sourceEntry: entry to be removed is: 0 -- destination MAC entry
 *                                                   1 -- source MAC entry
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_RmStaticTableEntry(sesID_t sesId,
                                  uint8_t *macAddr_p,
                                  uint16_t vlanId,
                                  int32_t sourceEntry);

/**
 *
 * @brief       Remove the specified static table entry. This function is not
 *              available in PRP/HSR mode. Calls to this function when in
 *              PRP/HSR mode will return SES_ERROR.
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   index: static table index of entry
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_RmStaticTableEntryByIndex(sesID_t sesId, int32_t index);

/**
 *
 * @brief       Set the dynamic table age out period In PRP/HSR mode, this
 *              sets the lreDupListResideMaxTime.
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   ageOutMs: time to age out entries in the dynamic table
 *              minimum age out period - 2 seconds
 *              maximum age out period - 4 hours
 *              default age out period - 5 minutes
 *              In PRP/HSR mode, minimum age out period - 1 millisecond
 *                               maximum age out period - 400 milliseconds
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SetDynamicTblAgeOutPeriod(sesID_t sesId, uint32_t ageOutMs);

/**
 *
 * @brief       Get the dynamic table age out period
 *
 * @param[in]   sesId: ID of target SES device
 * @param[out]  ageOutMs_p: time to age out entries in the dynamic table
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetDynamicTblAgeOutPeriod(sesID_t sesId, uint32_t *ageOutMs_p);

/**
 *
 * @brief       Get the dynamic table entries count
 *
 * @param[in]   sesId: ID of target SES device
 * @param[out]  entryCount_p: pointer to entries count
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetDynTblEntryUsage(sesID_t sesId, uint16_t *entryCount_p);

/**
 * @brief       Get the learning mode of switch
 *
 * @param[in]   sesId: ID of target SES device
 * @param[out]  mode_p: pointer to learning mode
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetLearnMode(sesID_t sesId, SES_learningMode_t *mode_p);

/**
 * @brief  Read all the valid entries of the dynamic table This function is not
 *         available in PRP/HSR mode. Calls to this function when in
 *         PRP/HSR mode will return SES_ERROR.
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   startIndex: start index of the dynamic table read
 * @param[in]   lastIndex: last index of the dynamic table read
 * @param[out]  dynTblEntry_p: pointer to the array of dynamic table entries
 * @param[out]  validEntries_p: pointer to the value of valid dynamic table entries
 *
 *
 * @return #SES_OK            success
 * @return #SES_ERROR         failure
 * @return #SES_PL_PARAM_ERROR   failure
 *
 */
int32_t SES_MX_ReadDynamicTable(sesID_t sesId,
                                int startIndex,
                                int lastIndex,
                                SES_dynTblEntry_t *dynTblEntry_p,
                                uint16_t *validEntries_p);

/**
 *
 * @brief       Flush the dynamic table This function is not available in
 *              PRP/HSR mode. Calls to this function when in PRP/HSR mode will
 *              return SES_ERROR.
 *
 * @param[in]   sesId: ID of target SES device
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_FlushDynamicTable(sesID_t sesId);

/**
 *
 * @brief       Flush the dynamic table This function is not available in
 *              PRP/HSR mode. Calls to this function when in PRP/HSR mode
 *              return SES_ERROR.
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   all: flag to flush all dynamic entries
 * @param[in]   portMap: a bitmap of ports to flush
 * @param[in]   setAndOp: flag to do an AND/OR
 * @param[in]   vlanID: VLAN ID to match
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_FlushDynamicTableEx(sesID_t sesId,
                                   bool all,
                                   uint8_t portMap,
                                   bool setAndOp,
                                   uint16_t vlanID);

/**
 *
 * @brief Add a simple extended static route
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   ethertype: ethertype to match
 * @param[in]   data_p: pointer to data to match
 * @param[in]   mask_p: pointer to mask information
 * @param[in]   txFilter: tx filter 0-255 to apply
 *              if SES_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *              if SES_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *              if SES_IGNORE_FIELD, hardware will apply result from
 *              dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *              if SES_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                            0 -> sequence generation
 *                            1 -> individual recovery
 * @param[out]  routeNum_p: pointer to location in which route number
 *              will be copied
 *
 * @note Only the first 14 bytes pointed to by data_p and mask_p will be evaluated
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     NULL field data or mask pointer
 *   - #SES_ERROR           failure
 */
int32_t SES_MX_AddExtendedStaticRoute_Simple(sesID_t sesId,
                                             uint16_t ethertype,
                                             uint8_t *data_p,
                                             uint8_t *mask_p,
                                             int txFilter,
                                             int rxFilter,
                                             int portMap,
                                             int saveSyntonized,
                                             int saveFreerunning,
                                             int cutThrough,
                                             int override,
                                             int srcOverride,
                                             int supervisory,
                                             int seqRecovery,
                                             int sequenceRecoveryMode,
                                             int *routeNum_p);

/**
 *
 * @brief Add a TCP or UDP IPv4 extended static route
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   dscp: Differentiated Services Code Point field to match
 * @param[in]   nextProto: next protocol field to match (6 for TCP, 17 for UDP)
 * @param[in]   srcIpAddr: source IPv4 address field to match
 * @param[in]   dstIpAddr: destination IPv4 address field to match
 * @param[in]   srcPort: TCP/UDP source port field to match
 * @param[in]   dstPort: TCP/UDP source port field to match
 * @param[in]   txFilter: tx filter 0-255 to apply
 *              if SES_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *              if SES_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *              if SES_IGNORE_FIELD, hardware will apply result from
 *              dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *              if SES_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                            0 -> sequence generation
 *                            1 -> individual recovery
 * @param[out]  routeNum_p: pointer to location in which route number
 *              will be copied
 *
 * @note The supplied source/destination IP addresses and source/destination
 *       port numbers should be provided in host byte order. They will be
 *       converted to network byte order as appropriate.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_ERROR           failure
 */
int32_t SES_MX_AddExtendedStaticRoute_IPv4TcpUdp(sesID_t sesId,
                                                 uint8_t dscp,
                                                 uint8_t nextProto,
                                                 uint32_t srcIpAddr,
                                                 uint32_t dstIpAddr,
                                                 uint16_t srcPort,
                                                 uint16_t dstPort,
                                                 int txFilter,
                                                 int rxFilter,
                                                 int portMap,
                                                 int saveSyntonized,
                                                 int saveFreerunning,
                                                 int cutThrough,
                                                 int override,
                                                 int srcOverride,
                                                 int supervisory,
                                                 int seqRecovery,
                                                 int sequenceRecoveryMode,
                                                 int *routeNum_p);

/**
 *
 * @brief Add a TCP or UDP IPv6 extended static route
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   diffSer: Differentiated Services field to match
 * @param[in]   nextHeader: next header field to match (6 for TCP, 17 for UDP)
 * @param[in]   srcIpAddr_p: pointer to source IPv6 address field to match
 * @param[in]   dstIpAddr_p: pointer to destination IPv6 address field to match
 * @param[in]   srcPort: TCP/UDP source port field to match
 * @param[in]   dstPort: TCP/UDP source port field to match
 * @param[in]   txFilter: tx filter 0-255 to apply
 *              if SES_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *              if SES_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *              if SES_IGNORE_FIELD, hardware will apply result from
 *              dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *              if SES_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                            0 -> sequence generation
 *                            1 -> individual recovery
 * @param[out]  routeNum_p: pointer to location in which route number
 *              will be copied
 *
 * @note The supplied source/destination IP addresses and source/destination
 *       port numbers should be provided in host byte order. They will be
 *       converted to network byte order as appropriate.
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_ERROR           failure
 */
int32_t SES_MX_AddExtendedStaticRoute_IPv6TcpUdp(sesID_t sesId,
                                                 uint8_t diffSer,
                                                 uint8_t nextHeader,
                                                 uint8_t *srcIpAddr_p,
                                                 uint8_t *dstIpAddr_p,
                                                 uint16_t srcPort,
                                                 uint16_t dstPort,
                                                 int txFilter,
                                                 int rxFilter,
                                                 int portMap,
                                                 int saveSyntonized,
                                                 int saveFreerunning,
                                                 int cutThrough,
                                                 int override,
                                                 int srcOverride,
                                                 int supervisory,
                                                 int seqRecovery,
                                                 int sequenceRecoveryMode,
                                                 int *routeNum_p);

/**
 * Set the port map for a previously-installed extended lookup entry
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   routeNum: Number of route to be removed
 * @param[in]   portMap: new port map for the indicated route
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if route number is invalid or unrecognized
 */
int32_t SES_MX_SetExtendedLookupEntryPortMap(sesID_t sesId, int routeNum, uint8_t portMap, bool sendToAe);

/**
 * Get the port map for a previously-installed extended lookup entry
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   entryId: Number of extended lookup entry
 * @param[out]  portMap_p: Pointer to port map
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if entry ID is invalid or unrecognized
 */
int32_t SES_MX_GetExtendedLookupEntryPortMap(sesID_t sesId,
                                             uint32_t entryId,
                                             uint8_t *portMap_p,
                                             bool *sendToAe);

/**
 *
 * @brief  Set an extended lookup rule with the field definitions defined by
 *         field offsets and field sizes.
 *
 * @note   If a rule with the same Ethertype has already been set, and the
 *         field count, offsets and sizes match, the set request will be ignored.
 *         Otherwise a parameter error will be returned.
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   ethertype: ethertype to match
 * @param[in]   fieldOffsets_p: pointer to array of field offsets to be matched
 *                              relative to start of Ethernet payload section
 * @param[in]   fieldSizes_p: pointer to array of field sizes to be matched at
 *                            the indicated offsets
 * @param[in]   fieldCount: number of frame fields being defined
 *
 * @return
 *   - #SES_OK                          on success
 *   - #SES_ERROR                       on failure
 *   - #SES_PARAM_ERROR                 if rule parameter is invalid
 *   - #SES_NO_RESOURCES                if no more rule entries are available
 *   - #SES_EXT_RULE_ALREADY_INSTALLED  if rule has already been set and matches
 *                                      the set request
 *
 */
int32_t SES_MX_SetExtLookupRule(sesID_t sesId,
                                uint16_t ethertype,
                                uint16_t *fieldOffsets_p,
                                uint16_t *fieldSizes_p,
                                int fieldCount);

/**
 *
 * @brief  Install an extended table entry that conforms to an already-set
 *         extended lookup rule for the given ethertype. The data and mask
 *         arrays will be placed into the extended table as specified by
 *         the fieldOffsets and fieldSizes.
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   ethertype: ethertype to match for this extended lookup entry
 * @param[in]   fieldCount: number of frame fields being defined
 * @param[in]   fieldOffsets_p: pointer to array of field offsets to be matched
 *                              relative to start of Ethernet payload section
 * @param[in]   fieldSizes_p: pointer to array of field sizes to be matched at
 *                            the indicated offsets
 * @param[in]   fieldData_p: pointer to packed field data to be matched
 * @param[in]   fieldMask_p: pointer to packed field masks
 * @param[in]   txFilter: tx filter 0-255 to apply
 *                        if ETH_IGNORE_FIELD, don't apply a transmit filter
 * @param[in]   rxFilter: rx filter 0-31 to apply
 *                        if ETH_IGNORE_FIELD, don't apply a receive filter
 * @param[in]   portMap: ports to forward the frame to
 *                       if ETH_IGNORE_FIELD, hardware will apply result from
 *                       dynamic table lookup (e.g. learned value)
 * @param[in]   saveSyntonized:   0 -> no syntonized timestamp,
 *                                1 -> capture syntonized timestamp
 * @param[in]   saveFreerunning:  0 -> no local timestamp
 *                                1 -> capture local timestamp
 * @param[in]   cutThrough: 0 -> don't use cut-through forwarding
 *                          1 -> use cut-through
 * @param[in]   override    0 - Don't override blocked/learning state on a port
 *                          1 - Override blocked/learning state on a port
 * @param[in]   srcOverride:  0 -> use dest lookup result for port mapping
 *                            1 -> use source lookup result for port mapping
 * @param[in]   supervisory:  0 -> not a supervisory frame
 *                            1 -> is an HSR or PRP supervisory frame
 * @param[in]   seqRecovery: sequence recovery function 0-255 to apply
 *                           if ETH_IGNORE_FIELD, don't use Seq Recovery
 * @param[in]   sequenceRecoveryMode: if sequency recovery is valid:
 *                                    0 -> sequence generation
 *                                    1 -> individual recovery
 * @param[out]  extendedTableIndex_p: pointer to location in which the extended
 *                                    table entry number will be copied
 *
 * @return
 *   - #SES_OK on        success
 *   - #SES_ERROR        on failure
 *   - #SES_PARAM_ERROR  if arguments are invalid
 *
 */
int32_t SES_MX_InstallExtLookupEntry(sesID_t sesId,
                                     uint16_t ethertype,
                                     int fieldCount,
                                     uint16_t *fieldOffsets_p,
                                     uint16_t *fieldSizes_p,
                                     uint8_t *fieldData_p,
                                     uint8_t *fieldMask_p,
                                     int txFilter,
                                     int rxFilter,
                                     int portMap,
                                     int saveSyntonized,
                                     int saveFreerunning,
                                     int cutThrough,
                                     int override,
                                     int srcOverride,
                                     int supervisory,
                                     int seqRecovery,
                                     int sequenceRecoveryMode,
                                     int *extendedTableIndex_p);

 /**
 *
 * @brief  Uninstall a previously-installed extended table entry
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   extendedTableIndex: Index of table entry to be removed
 *
 * @return
 *   - #SES_OK           on success
 *   - #SES_ERROR        on failure
 *   - #SES_PARAM_ERROR  invalid argument
 *
 */
int32_t SES_MX_UninstallExtLookupEntry(sesID_t sesId, int extendedTableIndex);

 /**
 *
 * @brief  Remove a previously-installed extended lookup rule
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   ethertype: Ethertype of rule to be removed
 *
 * @return
 *   - #SES_OK           on success
 *   - #SES_ERROR        on failure
 *   - #SES_PARAM_ERROR  invalid argument
 *
 */
int32_t SES_MX_RemoveExtLookupRule(sesID_t sesId, uint16_t ethertype);

/**
 *
 * @brief       Retrieve the RX and TX delays from the phy
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: SES mac
 * @param[in]   rxDelay_p: pointer to be filled in
 * @param[in]   txDelay_p: pointer to be filled in
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetPhyDelays(sesID_t sesId,
                            SES_mac_t mac,
                            int16_t *rxDelay_p,
                            int16_t *txDelay_p);

/**
 *
 * @brief       Get the interface indexes from the SES ethernet-interface-manager-srv
 *
 * @param[in]   sesId: ID of target SES device
 *
 * @param[out]  interfaceArray: Interface array
 *
 * @param[in]   arrayLength: Length of the interface array
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetInterfaces(sesID_t sesId,
                             SES_interfaceDescriptor_t interfaceArray[],
                             int32_t arrayLength);

/**
 *
 * @brief       Software reset of the SES assist engine.
 *
 * @param[in]   sesId: ID of target SES device
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SystemReset(sesID_t sesId);

/**
 *
 * @brief       Get the MTU size
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: mac identifier
 * @param[out]  size_p: MTU size
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_GetMtuSize(sesID_t sesId, SES_mac_t mac, uint16_t *size_p);

/**
 *
 * @brief       Set the MTU size
 *
 * @param[in]   sesId: ID of target SES device
 * @param[in]   mac: mac identifier
 * @param[in]   size: MTU size
 *
 * @return                  Status
 *   - #SES_OK              success
 *   - #SES_PARAM_ERROR     invalid parameter passed in
 *   - #SES_ERROR           failure
 *
 */
int32_t SES_MX_SetMtuSize(sesID_t sesId, SES_mac_t mac, uint16_t size);

/**
 * @brief        Get the Store-and-Forward Mask for a port
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   mac: mac identifier
 * @param [out]  mask_p: pointer to the SES_queueFrameSwitching_t structure to
 *                       specify if Cut-Through is allowed for queues 0 through 7
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_GetStoreAndForwardMask(sesID_t sesId,
                                      SES_mac_t mac,
                                      SES_queueFrameSwitching_t *mask_p);

/**
 * @brief        Set the Store-and-Forward Mask for a port
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   mac: mac identifier
 * @param [in]   mask_p: pointer to the SES_queueFrameSwitching_t structure to
 *                       specify if Cut-Through is allowed for queues 0 through 7
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_SetStoreAndForwardMask(sesID_t sesId,
                                      SES_mac_t mac,
                                      SES_queueFrameSwitching_t *mask_p);

/**
 * @brief Get forwarding configuration for unicast miss on receive port.
 *
 * @param [in] sesId         -- ID of target SES device
 *
 * @param [in] mac           -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [out] portMap_p    -- pointer to grouping of physical switch ports,
 *                             bit 0 indicates port 0, bit 5 indicates port 5
 *
 * @param [out] sendToAe_p   -- location to store indicator forward to AE
 *
 * @param [out] cutThrough_p -- false - treat packet as store and forward
 *                              true  - treat packet as cut through
 *
 * @param [out] lookupDone_p -- 00 - lookup is not complete,
 *                                   proceed with a source and extended lookup
 *                              01 - lookup is not complete,
 *                                   proceed with a source lookup
 *                              10 - lookup is not complete,
 *                                   proceed with a extended lookup
 *                              11 - lookup is complete (DONE)
 *
 * @param [out] txFilter_p      -- Tx Filter index (0-255)
 *
 * @param [out] txFilterValid_p -- false - Tx filter is invalid
 *                                 true  - Tx filter is valid
 *
 * @param [out] rxFilter_p      -- rx Filter index (0-255)
 *
 * @param [out] rxFilterValid_p -- false - Rx filter is invalid
 *                                 true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_GetUnicastMissReturn(sesID_t sesId,
                                    SES_mac_t mac,
                                    uint8_t *portMap_p,
                                    bool *sendToAe_p,
                                    bool *cutThrough_p,
                                    uint8_t *lookupDone_p,
                                    uint8_t *txFilter_p,
                                    bool *txFilterValid_p,
                                    uint8_t *rxFilter_p,
                                    bool *rxFilterValid_p);

/**
 * @brief        Set forwarding configuration for unicast miss on receive port.
 *
 * @param [in] sesId      -- ID of target SES device
 *
 * @param [in] mac        -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [in] portMap    -- grouping of physical switch ports,
 *                           bit 0 indicates port 0, bit 5 indicates port 5
 *
 * @param [in] sendToAe   -- indicates misses should be forwarded to AE
 *
 * @param [in] cutThrough -- false - treat packet as store and forward
 *                           true  - treat packet as cut through
 *
 * @param [in] lookupDone -- 00 - lookup is not complete,
 *                                proceed with a source and extended lookup
 *                           01 - lookup is not complete,
 *                                proceed with a source lookup
 *                           10 - lookup is not complete,
 *                                proceed with a extended lookup
 *                           11 - lookup is complete (DONE)
 *
 * @param [in] txFilter      -- Tx Filter index (0-255)
 *
 * @param [in] txFilterValid -- false - Tx filter is invalid
 *                              true  - Tx filter is valid
 *
 * @param [in] rxFilter      -- rx Filter index (0-255)
 *
 * @param [in] rxFilterValid -- false - Rx filter is invalid
 *                              true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_SetUnicastMissReturn(sesID_t sesId,
                                    SES_mac_t mac,
                                    uint8_t portMap,
                                    bool sendToAe,
                                    bool cutThrough,
                                    uint8_t lookupDone,
                                    uint8_t txFilter,
                                    bool txFilterValid,
                                    uint8_t rxFilter,
                                    bool rxFilterValid);

/**
 * @brief Get forwarding configuration for multicast miss on receive port.
 *
 * @param [in]  sesId        -- ID of target SES device
 *
 * @param [in]  mac          -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [out] portMap_p    -- pointer to grouping of physical switch ports,
 *                              bit 0 indicates port 0, bit 5 indicates port 5
 *
 * @param [out] sendToAe_p   -- location to store indicator of forward to AE
 *
 * @param [out] cutThrough_p -- false - treat packet as store and forward
 *                              true  - treat packet as cut through
 *
 * @param [out] lookupDone_p -- 00 - lookup is not complete,
 *                                   proceed with a source and extended lookup
 *                              01 - lookup is not complete,
 *                                   proceed with a source lookup
 *                              10 - lookup is not complete,
 *                                   proceed with a extended lookup
 *                              11 - lookup is complete (DONE)
 *
 * @param [out] txFilter_p      -- Tx Filter index (0-255)
 *
 * @param [out] txFilterValid_p -- false - Tx filter is invalid
 *                                 true  - Tx filter is valid
 *
 * @param [out] rxFilter_p      -- rx Filter index (0-255)
 *
 * @param [out] rxFilterValid_p -- false - Rx filter is invalid
 *                                 true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_GetMulticastMissReturn(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint8_t *portMap_p,
                                      bool *sendToAe_p,
                                      bool *cutThrough_p,
                                      uint8_t *lookupDone_p,
                                      uint8_t *txFilter_p,
                                      bool *txFilterValid_p,
                                      uint8_t *rxFilter_p,
                                      bool *rxFilterValid_p);

/**
 * @brief        Set forwarding configuration for multicast miss on receive port.
 *
 * @param [in] sesId      -- ID of target SES device
 *
 * @param [in] mac        -- Receive port mac (SES_macPort0 - SES_macPort5)
 *
 * @param [in] portMap    -- grouping of physical switch ports,
 *                           bit 0 indicates port 0, bit 5 indicats port 5
 *
 * @param [in] sendToAe   -- indicates miss should be forwarded to the AE
 *
 * @param [in] cutThrough -- false - treat packet as store and forward
 *                           true  - treat packet as cut through
 *
 * @param [in] lookupDone -- 00 - lookup is not complete,
 *                                proceed with a source and extended lookup
 *                           01 - lookup is not complete,
 *                                proceed with a source lookup
 *                           10 - lookup is not complete,
 *                                proceed with a extended lookup
 *                           11 - lookup is complete (DONE)
 *
 * @param [in] txFilter      -- Tx Filter index (0-255)
 *
 * @param [in] txFilterValid -- false - Tx filter is invalid
 *                              true  - Tx filter is valid
 *
 * @param [in] rxFilter      -- rx Filter index (0-255)
 *
 * @param [in] rxFilterValid -- false - Rx filter is invalid
 *                              true  - Rx filter is valid
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
int32_t SES_MX_SetMulticastMissReturn(sesID_t sesId,
                                      SES_mac_t mac,
                                      uint8_t portMap,
                                      bool sendToAe,
                                      bool cutThrough,
                                      uint8_t lookupDone,
                                      uint8_t txFilter,
                                      bool txFilterValid,
                                      uint8_t rxFilter,
                                      bool rxFilterValid);

/**
 * @brief        Set the minimum frame length on a Rx port
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   port:  port identifier
 * @param [in]   byteLength:  frame length in bytes, range is 8 - 256 bytes
 *
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 *
 */
int32_t SES_MX_SetRxPortMinFrameLength(sesID_t sesId,
                                       SES_mac_t port,
                                       int32_t byteLength);

/**
 * @brief     Set which 1588 syntonized timer to use as a source for the port or
 *            Assist Engine (AE) syntonized timer. In addition, set the value
 *            of the port/AE syntonized timer.
 *
 * @param[in] sesId: ID of target SES device
 * @param[in] portTimer : port 0-5 or AE
 * @param[in] timer : syntonized timer A or B
 * @param[in] nsec : nanoseconds part of time
 * @param[in] sec : whole seconds part of time
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR
 *
 */
int32_t SES_MX_SetPortTimer(sesID_t sesId,
                            SES_portTimer_t portTimer,
                            SES_timer_t timer,
                            uint32_t nsec,
                            uint32_t sec);

/**
 * @brief     Set timer value for 1588 timer and value of every port timer
 *            configured to run off of this 1588 timer for synchronization
 *
 * @param[in] sesId: ID of target SES device
 * @param[in] timer : syntonized timer A or B
 * @param[in] nsec : nanoseconds part of time
 * @param[in] sec : whole seconds part of time
 * @param[in] updateOnlyPortTimers : ignores the timer value supplied, synchronize
 * the port timers with the current value of the source
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_MX_Set1588Timer(sesID_t sesId,
                            SES_timer_t timer,
                            uint32_t nsec,
                            uint32_t sec,
                            bool updateOnlyPortTimers);

/**
 * @brief  Get signal drive strength
 *
 * @param[in]  sesId       ID of target SES device
 * @param[in]  signalType  type of signal(GPIO, PORT, or MISC)
 * @param[in]  signal      signal for drive strength
 * @param[out] strength_p  drive strength of the given signal
 *
 * @retval int32_t          ETH_OK      Success
 *                          ETH_ERROR   Error
 */
int32_t SES_MX_GetGpioDriveStrength(sesID_t sesId,
                                    SES_typeDriveSignal_t signalType,
                                    SES_gpioSignal_t signal,
                                    SES_driveStrength_t *strength_p);

/**
 * @brief  Set signal drive strength
 *
 * @param [in] sesId        ID of target SES device
 * @param [in] signalType   type of signal (GPIO, PORT, or MISC)
 * @param [in] signal       signal for drive strength
 * @param [in] strength     drive strength for the given signal
 *
 * @retval int32_t          ETH_OK      Success
 *                          ETH_ERROR   Error
 */
int32_t SES_MX_SetGpioDriveStrength(sesID_t sesId,
                                    SES_typeDriveSignal_t signalType,
                                    SES_gpioSignal_t signal,
                                    SES_driveStrength_t strength);

/**
 * @brief      Set the Rx DLL delay on a port. Rx delay must have been
 *             enabled at start up, else an error is returned.
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac:  MAC identifier
 * @param [in]  rxDelayMode:  Rx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_MX_SetRxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t rxDelayMode);

/**
 * @brief      Set the Tx DLL delay on a port. Tx delay must have been
 *             enabled at start up, else an error is returned.
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac:  MAC identifier
 * @param [in]  txDelayMode:  Tx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_MX_SetTxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t txDelayMode);

/**
 * @brief      Get the Rx DLL delay mode on a port. Rx delay must have been
 *             enabled at start up, else an error is returned.
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   mac: MAC identifier
 * @param [out]  rxDelayMode_p:  Rx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_MX_GetRxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t *rxDelayMode_p);

/**
 * @brief      Get the Tx DLL delay mode on a port. Tx delay must have been
 *             enabled at start up, else an error is returned.
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   mac: MAC identifier
 * @param [out]  txDelayMode_p:  Tx DLL delay mode
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_MX_GetTxDelay(sesID_t sesId,
                          SES_mac_t mac,
                          SES_dllMode_t *txDelayMode_p);

/**
* @brief       Set lookup mode for a receive port
*
* @param [in]   sesId: ID of target SES device
* @param [in]   mac: MAC identifier of the Rx port where this has to be applied
* @param [in]   lookupMode: Lookup mode configuration
* This parameter is a bitmap. bit 0 -> source lookup, bit 1 -> extended lookup,
* bit 2 -> 802.1D mode. Other bits are don't care.
* Set the respective bit to 0 to Disable, 1 to Enable
* More than one bit can be set at a time
* Its recommended to call SES_MX_GetRxPortLookupMode API before calling this API
*
* @return
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*/
int32_t SES_MX_SetRxPortLookupMode(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t lookupMode);

/**
* @brief       Get lookup mode configuration for a receive port
*
* @param [in]   sesId: ID of target SES device
* @param [in]   mac: MAC identifier of Rx port whose configuration has to be read
* @param [out]  lookupMode_p: Pointer for the lookup mode settings
* This parameter is a bitmap. bit 0 -> source lookup, bit 1 -> extended lookup,
* bit 2 -> 802.1D mode. Other bits are don't care.
* 0 indicates disabled and 1 indicates enabled
*
* @return
*   - #SES_OK on success
*   - #SES_ERROR on failure
*   - #SES_PARAM_ERROR if arguments are invalid
*/
int32_t SES_MX_GetRxPortLookupMode(sesID_t sesId,
                                   SES_mac_t mac,
                                   uint8_t *lookupMode_p);

/**
 * @brief Set Cut Through Min Byte Count
 *
 * @param [in] sesId: ID of target SES device
 * @param[in]  port:  port identifier
 * @param[in]  minByteCount: min byte count value to configure
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
extern int32_t SES_MX_SetCutThroughMinByteCount(sesID_t sesId,
                                                SES_mac_t port,
                                                uint8_t minByteCount);

/**
 * @brief Get Cut Through Min Byte Count
 *
 * @param [in] sesId: ID of target SES device
 * @param[in]  port: port identifier
 * @param[in]  minByteCount_p: pointer to retrieve min byte count value
 *
 * @return
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 *   - #SES_PARAM_ERROR if arguments are invalid
 */
extern int32_t SES_MX_GetCutThroughMinByteCount(sesID_t sesId,
                                                SES_mac_t port,
                                                uint8_t *minByteCount_p);

/**
 * @brief  Compares the security version within programmed firmware to the
 *         rollback counter on the device
 *
 * @param [in]  sesId: ID of target SES device
 *
 * @return
 *   - #SES_OK                      match
 *   - #SES_ERROR                   error
 *   - #SES_MEMORY_ERROR            not enough memory for response datastore
 *   - #SES_TIMEOUT                 timeout response
 *   - #SES_RPC_NO_REQ_BUFFERS      not enough memory for request message
 *   - #SES_SECURITY_VER_MISMATCH   security version and rollback counter
 *                                  mismatch
 */
int32_t SES_MX_CheckSecurityVersion(sesID_t sesId);

/**
 * @brief  Sets the rollback counter to user flash security version value from
 *         the secure boot header. If the rollback counter and security version
 *         in user flash are the same, then an ERROR is returned. After rollback
 *         counter update, the device management flash info space is locked to
 *         prevent writes until reset.
 *
 * @param [in]  sesId: ID of target SES device
 *
 * @return
 *   - #SES_OK                       success
 *   - #SES_ERROR                    error or security version and rollback
 *                                   counter equal
 *   - #SES_PARAM_ERROR              invalid argument
 *   - #SES_MEMORY_ERROR             not enough memory for response datastore
 *   - #SES_TIMEOUT                  timeout response
 *   - #SES_RPC_NO_REQ_BUFFERS       not enough memory for request message
 *   - #SES_ROLLBACK_CTR_FULL        rollback counter reached maximum value
 *   - #SES_ROLLBACK_INCREMENT_FAIL  rollback counter did not increment
 *   - #SES_WRITE_MISMATCH           write line of flash failed
 *   - #SES_WRITE_PROTECT            flash user space blocked from write
 */
int32_t SES_MX_UpdateSecurityVersion(sesID_t sesId);

/**
 * @brief        Get the extended statistics for a port
 *
 * @param [in]   sesId:  ID of target SES device
 * @param [in]   mac:    Transmit port mac (1-6)
 * @param [in]   mask_p: Pointer to the SES_extendedStatistics_t structure to
 *                       store the extended statistics
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_MX_GetExtendedStatistics(sesID_t sesId,
                                     SES_mac_t mac,
                                     SES_extendedStatistics_t *stats_p);

/**
 * @brief        Clear the extended statistics for a port
 *
 * @param [in]   sesId:   ID of target SES device
 * @param [in]   mac:     Transmit port mac (1-6)
 * @param [in]   stats_p: Pointer to the SES_extendedStatistics_t structure to
 *                        specify for which member to clear the extended statistics.
 *                        For each member:
 *                        0 -> dont clear
 *                        1 -> clear
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_MX_ClearExtendedStatistics(sesID_t sesId,
                                       SES_mac_t mac,
                                       const SES_extendedStatistics_t* stat_p);

/**
 * @brief        Set the buffer usage notification limit for a port
 *
 * @param [in]   sesId:              ID of target SES device
 * @param [in]   mac:                Transmit port mac (1-6)
 * @param [in]   percentUtilization: Specifies the buffer usage in percent
 *                                   at which to post an event
 *
 * @return
 *   - #SES_OK            on success
 *   - #SES_ERROR         on failure
 *   - #SES_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_MX_SetBufferUsageNotificationLimit(sesID_t sesId,
                                               SES_mac_t mac,
                                               int32_t percentUtilization);

/**
 * @brief        Get interface software statistics
 *
 * @param [in]   sesId:      ID of target SES device
 * @param [in]   ethStats_p: Pointer to buffer to store collector & encoder interface statistics
 * @param [in]   spiStats_p: Pointer to buffer to store SPI interface statistics
 * @param [in]   clearLocal
 *
 * @return
 *   - #ETH_OK            on success
 *   - #ETH_ERROR         on failure
 *   - #ETH_PARAM_ERROR   if arguments are invalid
 *
 */
int32_t SES_MX_GetSoftwareInterfaceStatistics(sesID_t sesId,
                                              SES_ethStatistics_t *ethStats_p,
                                              SES_spiStatistics_t *spiStats_p,
                                              int32_t clearLocal);

// End Functions **************************************************************
#endif /* SES_SWITCH_H_ */
