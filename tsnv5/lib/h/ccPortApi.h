/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 */

#ifndef _CC_PORT_API
#define _CC_PORT_API

// Includes *******************************************************************

#include <stdint.h>

#include <hwif/util/vxbAccess.h>

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* standard port error codes*/
#define CC_PORT_OK                          (0)
#define CC_PORT_ERROR                       (-1)
#define CC_PORT_INVALID_PARAM               (-2)
#define CC_PORT_MEMORY_ERROR                (-3)
#define CC_PORT_VERSION_ERROR               (-4)
#define CC_PORT_TIMEOUT                     (-5)
#define CC_PORT_UNKNOWN                     (-6)
#define CC_PORT_DEVICE_NOT_RESPOND          (-7)
#define CC_PORT_ALREADY_INITIALIZED         (-8)
#define CC_PORT_NOT_INITIALIZED             (-9)

/* specialized error codes */
#define CC_PORT_INVALID_FIRMWARE            (-100)
#define CC_PORT_FIRMWARE_UPDATE_FAILURE     (-101)
#define CC_PORT_DYNAMIC_TABLE_FULL          (-102)
#define CC_PORT_NO_RESOURCES                (-103)
#define CC_PORT_DYNAMIC_TABLE_BUSY          (-104)
#define CC_PORT_EXT_RULE_ALREADY_INSTALLED  (-107)

#define CC_PORT_SECURITY_VER_MISMATCH       (-110)

#define CC_PORT_SEND_ERROR                  (-120)
#define CC_PORT_BUSY                        (-121)
#define CC_PORT_BUF_ERR                     (-122)
#define CC_PORT_TX_BUSY                     (-123)
#define CC_PORT_PCAP_ADAPTOR_OPEN_FAIL      (-124)
#define CC_PORT_PCAP_SEND_PACKET_FAIL       (-125)
#define CC_PORT_THREAD_FAIL                 (-126)
#define CC_PORT_MAC_NOT_FOUND               (-127)
#define CC_PORT_PCAP_FILTER_COMPILE_FAIL    (-128)
#define CC_PORT_PCAP_FILTER_SET_FAIL        (-129)

/* Semaphore timeout values */
#define CC_PORT_BLOCK_TIMEOUT               (1000)
#define CC_PORT_INFINITE_TIMEOUT            (-1)
#define CC_PORT_REBOOT_TIMEOUT              (350)

/* SMP specific ethertype */
#define CC_PORT_VLAN_TAG_ETYPE              (0x8100)
#define CC_PORT_ADI_ETH_TYPE                (0xAAC5)
#define CC_PORT_SMP_ETH_SUBTYPE             (0xF000)
#define CC_PORT_BOOT_ETH_TYPE               (0x88B5)

#define SMP_SIZE_OF_MAC_ADDR                 (6)

#define CC_PORT_MAX_ETH_LINKS               (10)
#define CC_PORT_MAX_SPI_LINKS               (10)

#define CC_PORT_SPI_LENGTH_MASK             (0x00000FFF)
#define CC_PORT_SPI_INVERTED_TYPE_SHIFT     (28)
#define CC_PORT_SPI_INVERTED_LENGTH_SHIFT   (16)
#define CC_PORT_SPI_TYPE_SHIFT              (12)

#define CC_PORT_SPI_HEADER_LENGTH           (4)
#define CC_PORT_SPI_RPOWER_DEFAULT          (0)
#define CC_PORT_SPI_BLOCK_LENGTH            ((1 << CC_PORT_SPI_RPOWER_DEFAULT) * 4)
#define CC_PORT_SPI_MAX_XFER_LENGTH         (0x1000-(CC_PORT_SPI_BLOCK_LENGTH))

/* SPI Transfer Type */
#define CC_PORT_SPI_TFER_TYPE               (0x5)


/* Little endian host means no swap required */
#if 0
#define _SWAP64(a)            (a)
#define _SWAP32(a)            (a)
#define _SWAP16(a)            (a)
#else
#define _SWAP64(a)            vxbSwap64(a)
#define _SWAP32(a)            vxbSwap32(a)
#define _SWAP16(a)            vxbSwap16(a)
#endif

typedef enum {
  CC_PORT_SPI_notUsed    = 0,
  CC_PORT_SPI_singleMode = 1,
  CC_PORT_SPI_dualMode   = 2,
  CC_PORT_SPI_quadMode   = 4
} CC_PORT_SPI_mode_t;

typedef enum {
  CC_PORT_ethInterface,
  CC_PORT_spiInterface,
} CC_PORT_intfType_t;

typedef enum {
  CC_PORT_filterOperationAddSrcMac,
  CC_PORT_filterOperationRemoveSrcMac,
  CC_PORT_filterOperationAddDstMac,
  CC_PORT_filterOperationRemoveDstMac,
  CC_PORT_filterOperationAddEtype,
  CC_PORT_filterOperationRemoveEtype,
  CC_PORT_filterOperationRemoveAll
} CC_PORT_filterOperation_t;

/** @struct CC_timeSpec_t
*   @brief Data type that represents time with nanosecond resolution
*   @var CC_timeSpec_t::tv_sec
*   The number of whole seconds
*   @var CC_timeSpec_t::tv_nsec
*   The number of nanoseconds
*/
typedef struct {
  uint32_t tv_sec;  // Seconds- >= 0
  uint32_t tv_nsec; // Nanoseconds= -[0, 999999999]
}CC_timeSpec_t;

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
 * @brief Get a buffer of at least the requested size
 *
 * @note Use of dynamic memory allocation is not required. This function can be used
 *       to provide the address to of a pre-allocated buffer from memory pool.
 *
 * @param[in]   buf_pp:  address of pointer that receives the address of the buffer
 * @param[in]   size:    minimum size in bytes of the requested buffer
 *
 * @return
 *   - #CC_PORT_OK                 On success
 *   - #CC_PORT_BUF_ERR            Input pointer is null
 */
int32_t CCPortMalloc(void **buf_pp, int size);

/**
 * @brief Put a buffer back in the pool
 *
 * @note Use of dynamic memory allocation is not required. This function can be used
 *       to release an in use buffer back into the memory pool.
 *
 * @param[in]  buf_p   address of the buffer to return
 *
 * @return
 *   - #CC_PORT_OK                 On success
 *   - #CC_PORT_BUF_ERR            Input pointer is null
 */
int32_t CCPortFree(void *buf_p);

/**
* @brief        Create a semaphore
*
* @note         This function will create a semaphore with given parameters
*
* @param[in]    maxCount   Max possible semaphore count
* @param[in]    initCount  Semaphore initial count
*
* @return       Semaphore handle_p
*               - valid pointer semaphore create success
*               - NULL semaphore create failed
*/
void* CCPortCreateSemaphore(int initCount, int maxCount);

/**
* @brief        Wait for semaphore
*
* @note         This function should be implemented so it can be called from ISR
*
* @note         This function will wait/take semaphore which is referenced
*
* @param[in]    semaphore_p     Handle of semaphore to be taken
* @param[in]    timeout         Timeout value
*
* @return       Success or timeout
*               - CC_PORT_OK semaphore wait success
*               - CC_PORT_TIMEOUT semaphore operation failed at some point
*               - CC_PORT_INVALID_PARAM when semaphore handle
*                 is invalid
*
*/
int32_t CCPortWaitSemaphore(int* semaphore_p, int timeout);

/**
* @brief        Signal semaphore
*
* @note         This function will signal/ post the semaphore which is
*               referenced by handle_p.
*
* @param[in]    semaphore_p     Handle of semaphore to be given
*
* @return       Success/fail
*               - nonzero semaphore wait success
*               - zero semaphore operation failed
*               - CC_PORT_INVALID_PARAM when semaphore handle
*                 is invalid
*/
int32_t CCPortSignalSemaphore(int* semaphore_p);

/**
* @brief        Delete semaphore
*
* @note         This function will delete semaphore which is
*               referenced by handle_p
*
* @param[in]    semaphore_p   Handle of semaphore which is to be deleted
*
* @return       Success/fail
*               - nonzero semaphore delete success
*               - zero semaphore delete failed
*               - CC_PORT_INVALID_PARAM when semaphore handle
*                 is invalid
*/
int32_t CCPortDeleteSemaphore(int* semaphore_p);

/// Interface specific functions

/**
 * @brief Initialize an interface
 *
 * @param[in]  param_p:    Interface specific initialization data.
 *                         What param_p points at is dictated by the contract
 *                         between the caller of this function and the porting
                           layer. In this example code, for Ethernet,
 *                         it is the pointer to the source MAC
                           address of the interface.
 *                         For SPI, it is the pointer to 
 *                         CC_PORT_ft4222InitParams_t structure.
 * @param[out] intfType_p: CC_PORT_ethInterface or CC_PORT_spiInterface
 * @param[out] srcMac_p:   Pointer to the source MAC address of the interface
 *
 * @return
 *   - #CC_PORT_OK                 On success
 *   - #CC_PORT_ERROR              On failure
 */
typedef int32_t CCPortInit_t(void *param_p,
                                CC_PORT_intfType_t *intfType_p,
                                uint8_t *srcMac_p);

/**
 * @brief Release an initialized interface
 *
 * @param[in]  intfHandle   Handle to the HW interface
 *
 *  @return
 *    - #CC_PORT_OK                On success
 *    - #CC_PORT_ERROR             On error
 *    - #CC_PORT_NOT_INITIALIZED   Called before initialization
 */
typedef int32_t CCPortRelease_t(int intfHandle);

/**
 * @brief Send a message over an interface
 *
 * @param[in]  intfHandle   Handle to the HW interface
 * @param[in]  size         Size in bytes of the entire message or set of messages
 * @param[in]  data_p       Address of pointer to message contents buffer.
 *
 *  @return
 *    - #CC_PORT_OK                On success
 *    - #CC_PORT_INVALID_PARAM     On invalid parameter
 *    - #CC_PORT_SEND_ERROR        On failure to send
 *    - #CC_PORT_NOT_INITIALIZED   Called before initialization
 */
typedef int32_t CCPortSendMessage_t(int intfHandle,
                                       int size,
                                       void *data_p);

/**
* @brief        Update frame filter with the desired MAC or desired Ethertype
*
* @note         Driver is requesting frames with the specified destination MAC
*               or Ethertype be sent to CCReceiveMessage
*
* @param[in]  intfHandle                Handle to the HW interface
* @param[in]  mac_p                     Desired MAC address
* @param[in]  ethertype                 Desired Ethertype
* @param[in]  filterOperation           If the MAC that mac_p points to or ethertype
*                                       should be added to the filter or
*                                       removed from the filter
*
* @return
*   - #CC_PORT_OK                  On success
*   - #CC_PORT_ERROR               On failure
*   - #CC_PORT_INVALID_PARAM       If parameter is incorrect
*/
typedef int32_t CCPortUpdateFilter_t(
  int intfHandle,
  uint8_t *mac_p,
  uint16_t ethertype,
  CC_PORT_filterOperation_t filterOperation);

/**
* @brief        Get comma separated string of interface information
*
*               Information on interface separated by comma, interfaces separated by semicolon
*
* @param[out] interfaceInfo_p       Buffer where info is saved to
* @param[in]  bufferSize            Size of interfaceInfo_p buffer
*
* @return
*   - #CC_PORT_OK                  On success
*   - #CC_PORT_ERROR               Could not get Adapter Info
*   - #CC_PORT_BUF_ERR             output buffer too small
*   - #CC_PORT_MEMORY_ERROR        If memory allocation failed
*/
typedef int32_t CCPortGetInterfaceInfo_t(
  char *interfaceInfo_p,
  uint16_t bufferSize
);
/////////////////////// Message Receive Interface /////////////////////////////

/**
 * @brief Receives incoming messages from an interface
 *
 * @note Defined by ROUTE service and called when a message is ready to be processed
 *
 *
 * @param[in]  intfHandle    Handle to the HW interface
 * @param[in]  intfType      Type of interface the message was received on
 * @param[in]  size          Size in bytes of the entire message or set of
 *                           messages
 * @param[in]  data_p        Pointer to message contents
 * @param[in]  rxPort        The SES port the frame is received on
 * @param[in]  frameType     Specialized information on frame indicating
 *                           standard vs. preemption verify/response verify
 * @param[in]  timestamp_p   Ingress timestamp of the received frame
 *
 * @return
 *   - #CC_OK on success
 *   - #CC_ERROR on failure
 */
int32_t CCReceiveMessage(int intfHandle,
                           CC_PORT_intfType_t intfType,
                           int32_t size,
                           void* data_p,
                           int32_t rxPort,
                           int32_t frameType,
                           CC_timeSpec_t *timestamp_p);

//////////////////////// Timeout Interface ////////////////////////////////////

/**
* @brief       Handler function to check for RPC timeout and cleanup pending
*              RPC responses
*
* @details     Function cleans up expired RPC response buffers from data store
*              This function need to be called periodically at once every
*              'timerTicks' ms
*
* @param[in]    timerTicks          single tick time(ms) for the RPC handler
*
* @return
*   - #CC_PORT_OK on success
*/
int CCPortHandleTimeout(uint32_t timerTicks);

// End Functions **************************************************************

#endif /* _CC_PORT_API_ */
