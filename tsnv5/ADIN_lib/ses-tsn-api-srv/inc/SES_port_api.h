/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

#ifndef _SES_PORT_API_
#define _SES_PORT_API_

// Includes *******************************************************************

#include <stdint.h>

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* standard port error codes*/
#define SES_PORT_OK                          (0)
#define SES_PORT_ERROR                       (-1)
#define SES_PORT_INVALID_PARAM               (-2)
#define SES_PORT_MEMORY_ERROR                (-3)
#define SES_PORT_VERSION_ERROR               (-4)
#define SES_PORT_TIMEOUT                     (-5)
#define SES_PORT_UNKNOWN                     (-6)
#define SES_PORT_DEVICE_NOT_RESPOND          (-7)
#define SES_PORT_ALREADY_INITIALIZED         (-8)
#define SES_PORT_NOT_INITIALIZED             (-9)
#define SES_PORT_WPCAP_DLL_NOT_FOUND         (-10)

/* specialized error codes */
#define SES_PORT_INVALID_FIRMWARE            (-100)
#define SES_PORT_FIRMWARE_UPDATE_FAILURE     (-101)
#define SES_PORT_DYNAMIC_TABLE_FULL          (-102)
#define SES_PORT_NO_RESOURCES                (-103)
#define SES_PORT_DYNAMIC_TABLE_BUSY          (-104)
#define SES_PORT_EXT_RULE_ALREADY_INSTALLED  (-107)

#define SES_PORT_SECURITY_VER_MISMATCH       (-110)

#define SES_PORT_SEND_ERROR                  (-120)
#define SES_PORT_BUSY                        (-121)
#define SES_PORT_BUF_ERR                     (-122)
#define SES_PORT_TX_BUSY                     (-123)
#define SES_PORT_PCAP_ADAPTOR_OPEN_FAIL      (-124)
#define SES_PORT_PCAP_SEND_PACKET_FAIL       (-125)
#define SES_PORT_THREAD_FAIL                 (-126)
#define SES_PORT_MAC_NOT_FOUND               (-127)
#define SES_PORT_PCAP_FILTER_COMPILE_FAIL    (-128)
#define SES_PORT_PCAP_FILTER_SET_FAIL        (-129)

/* Semaphore timeout values */
#define SES_PORT_BLOCK_TIMEOUT               (1000)

#ifndef FAST_XMIT_TIMEOUT
#define SES_PORT_XMIT_BLOCK_TIMEOUT          (SES_PORT_BLOCK_TIMEOUT)
#else
#define SES_PORT_XMIT_BLOCK_TIMEOUT          (7)
#endif

#define SES_PORT_INFINITE_TIMEOUT            ((uint32_t) 0xFFFFFFFF)
#define SES_PORT_REBOOT_TIMEOUT              (370)

/* SMP specific ethertype */
#define SES_PORT_VLAN_TAG_ETYPE              (0x8100)
#define SES_PORT_ADI_ETH_TYPE                (0xAAC5)
#define SES_PORT_SMP_ETH_SUBTYPE             (0xF000)
#define SES_PORT_BOOT_ETH_TYPE               (0x88B5)

#define SES_PORT_MAX_ETH_LINKS               (10)
#define SES_PORT_MAX_SPI_LINKS               (10)

#define SES_PORT_SPI_CMD_SIZE                (1)
#define SES_PORT_SPI_READ_CMD                (0x80)
#define SES_PORT_SPI_WRITE_CMD               (0x40)

#define SES_PORT_SPI_TRANSFER_TYPE           (0x05)
#define SES_PORT_SPI_LENGTH_MASK             (0x00003FFF)
#define SES_PORT_SPI_LENGTH_MASK_SHORT       (0x00000FFF)
#define SES_PORT_SPI_RESET_READ_CHAN_SHIFT   (15)
#define SES_PORT_SPI_RESET_READ_CHAN         (1 << SES_PORT_SPI_RESET_READ_CHAN_SHIFT)
#define SES_PORT_SPI_RESET_WRITE_CHAN_SHIFT  (14)
#define SES_PORT_SPI_RESET_WRITE_CHAN        (1 << SES_PORT_SPI_RESET_WRITE_CHAN_SHIFT)

#define SES_PORT_SPI_RPOWER_DEFAULT          (0)
#define SES_PORT_SPI_BLOCK_LENGTH            ((1 << SES_PORT_SPI_RPOWER_DEFAULT) * 4)
#define SES_PORT_SPI_MAX_TRANSACTION_LENGTH  ((2 * 1024) + 512)

typedef enum {
  SES_PORT_SPI_notUsed    = 0,
  SES_PORT_SPI_singleMode = 1,
  SES_PORT_SPI_dualMode   = 2,
  SES_PORT_SPI_quadMode   = 4
} SES_PORT_SPI_mode_t;

typedef enum {
  SES_PORT_ethInterface,
  SES_PORT_spiInterface,
} SES_PORT_intfType_t;

typedef enum {
  SES_PORT_filterOperationAddSrcMac,
  SES_PORT_filterOperationRemoveSrcMac,
  SES_PORT_filterOperationAddDstMac,
  SES_PORT_filterOperationRemoveDstMac,
  SES_PORT_filterOperationAddEtype,
  SES_PORT_filterOperationRemoveEtype,
  SES_PORT_filterOperationRemoveAll
} SES_PORT_filterOperation_t;

typedef enum {
  SES_PORT_errorNone,
  SES_PORT_errorReadLength,
  SES_PORT_errorWriteLength,
  SES_PORT_errorInvalidCommand,
  SES_PORT_errorInvalidHeader,
  SES_PORT_errorReadQUnderflow,
  SES_PORT_errorWriteQOverflow,
  SES_PORT_errorBusError,
  SES_PORT_errorBufferBeginWrite,
  SES_PORT_errorBufferEndWrite,
  SES_PORT_errorReadQueueDma,
  SES_PORT_errorWriteQueueDma,
  SES_PORT_errorMaxLength,
  SES_PORT_errorNotReady,
  SES_PORT_errorDmaBlocked,

  SES_PORT_errorLast = 0x7FFFFFFF     // To force enumeration width
} SES_PORT_interfaceError_t;

/** @struct SES_timeSpec_t
*   @brief Data type that represents time with nanosecond resolution
*   @var SES_timeSpec_t::tv_sec
*   The number of whole seconds
*   @var SES_timeSpec_t::tv_nsec
*   The number of nanoseconds
*/
typedef struct {
  uint32_t tv_sec;  // Seconds- >= 0
  uint32_t tv_nsec; // Nanoseconds= -[0, 999999999]
} SES_timeSpec_t;

typedef struct {
  uint16_t lengthResetReadWrite;
  uint16_t lengthResetReadWriteInv;
} SES_PORT_spiHeader_t;

/** @struct SES_bufStatistics_t
*   @brief  This structure holds statistics 
*   on the internal buffer utilization 
*   for RPC creation.
*/
typedef struct {
uint8_t usedRpcRequestBufs;/**< The number of buffers currently in use */
uint8_t maxUsedRpcRequestBufs; /**< The peak number of RPC buffer used */
uint8_t rpcRequestBufCount;/**< Total number of RPC buffers allocated */
uint32_t rpcRequestBufOverflowCount;/**< Number of times a buffer request could not be satisfied */

uint8_t usedRpcResponseDescriptors;/**< The number of RPC response descriptors currently in use */
uint8_t maxUsedRpcResponseDescriptors;/**< The peak number of RPC response descriptors used */
uint8_t rpcResponseDescriptorsCount;/**< Total number of RPC response descriptors allocated */
uint32_t rpcResponseDescriptorsOverflowCount;/**< Number of times a RPC response descriptors request could not be satisfied */
uint32_t rpcResponseDescriptorsTimoutCollected;/**Number of times a RPC response descriptors was recovered via timeout */
} SES_bufStatistics_t;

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
 * @note For buffer pool implementations, recommended minimum pool size is sum of 
 *       RPC_MAX_RESPONSES + RPC_NUM_REQ_BUFFERS.
 *
 * @param[in]   buf_pp:  address of pointer that receives the address of the buffer
 * @param[in]   size:    minimum size in bytes of the requested buffer
 *
 * @return
 *   - #SES_PORT_OK                 On success
 *   - #SES_PORT_BUF_ERR            Input pointer is null
 */
int32_t SES_PORT_Malloc(void **buf_pp, int size);

/**
 * @brief Put a buffer back in the pool
 *
 * @note Use of dynamic memory allocation is not required. This function can be used
 *       to release an in use buffer back into the memory pool.
 *
 * @param[in]  buf_p   address of the buffer to return
 *
 * @return
 *   - #SES_PORT_OK                 On success
 *   - #SES_PORT_BUF_ERR            Input pointer is null
 */
int32_t SES_PORT_Free(void *buf_p);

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
int32_t* SES_PORT_CreateSemaphore(int initCount, int maxCount);

/**
* @brief        Wait for semaphore
*
* @note         This function should be implemented so it can be called from ISR
*
* @note         This function will wait/take semaphore which is referenced
*
* @param[in]    semaphore_p     Handle of semaphore to be taken
* @param[in]    timeout         Timeout value in milliseconds, -1 means wait forever
*
* @return       Success or timeout
*               - SES_PORT_OK semaphore wait success
*               - SES_PORT_TIMEOUT semaphore operation failed at some point
*               - SES_PORT_INVALID_PARAM when semaphore handle
*                 is invalid
*
*/
int32_t SES_PORT_WaitSemaphore(int* semaphore_p, uint32_t timeout);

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
*               - SES_PORT_INVALID_PARAM when semaphore handle
*                 is invalid
*/
int32_t SES_PORT_SignalSemaphore(int* semaphore_p);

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
*               - SES_PORT_INVALID_PARAM when semaphore handle
*                 is invalid
*/
int32_t SES_PORT_DeleteSemaphore(int* semaphore_p);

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
 *                         SES_PORT_ft4222InitParams_t structure.
 * @param[out] intfType_p: SES_PORT_ethInterface or SES_PORT_spiInterface
 * @param[out] srcMac_p:   Pointer to the source MAC address of the interface
 *
 * @return
 *   - #SES_PORT_OK                 On success
 *   - #SES_PORT_ERROR              On failure
 */
typedef int32_t SES_PORT_init_t(void *param_p,
                                SES_PORT_intfType_t *intfType_p,
                                uint8_t *srcMac_p);

/**
 * @brief Release an initialized interface
 *
 * @param[in]  intfHandle   Handle to the HW interface
 *
 *  @return
 *    - #SES_PORT_OK                On success
 *    - #SES_PORT_ERROR             On error
 *    - #SES_PORT_NOT_INITIALIZED   Called before initialization
 */
typedef int32_t SES_PORT_release_t(int intfHandle);

/**
 * @brief Send a message over an interface
 *
 * @param[in]  intfHandle   Handle to the HW interface
 * @param[in]  size         Size in bytes of the entire message or set of messages
 * @param[in]  data_p       Pointer to message data buffer
 * @note  The buffer pointed to by data_p MUST be unconditionally freed
 *        (using SES_PORT_Free()) by the porting layer upon completion of
 *        transmission operation(s) to the SES regardless of the success or
 *        failure of the operation(s)
 *
 *  @return
 *    - #SES_PORT_OK                On success
 *    - #SES_PORT_INVALID_PARAM     On invalid parameter
 *    - #SES_PORT_SEND_ERROR        On failure to send
 *    - #SES_PORT_NOT_INITIALIZED   Called before initialization
 */
typedef int32_t SES_PORT_sendMessage_t(int intfHandle,
                                       int size,
                                       void *data_p);

/**
* @brief        Update frame filter with the desired MAC or desired Ethertype
*
* @note         Driver is requesting frames with the specified destination MAC
*               or Ethertype be sent to SES_ReceiveMessage
*
* @param[in]  intfHandle                Handle to the HW interface
* @param[in]  mac_p                     Desired MAC address
* @param[in]  ethertype                 Desired Ethertype
* @param[in]  filterOperation           If the MAC that mac_p points to or ethertype
*                                       should be added to the filter or
*                                       removed from the filter
*
* @return
*   - #SES_PORT_OK                  On success
*   - #SES_PORT_ERROR               On failure
*   - #SES_PORT_INVALID_PARAM       If parameter is incorrect
*/
typedef int32_t SES_PORT_updateFilter_t(
  int intfHandle,
  uint8_t *mac_p,
  uint16_t ethertype,
  SES_PORT_filterOperation_t filterOperation);

/**
* @brief      Process reported SPI error
*
* @param[in]  intfHandle    Handle to the HW interface
* @param[in]  error         Interface error type
*
* @return
*/
typedef int32_t SES_PORT_handleError_t(int intfHandle,
                                       SES_PORT_interfaceError_t error);

/**
* @brief        Get comma separated string of interface information
*
*               Information on interface separated by comma, interfaces separated by semicolon
*
* @param[out] interfaceInfo_p       Buffer where info is saved to
* @param[in]  bufferSize            Size of interfaceInfo_p buffer
*
* @return
*   - #SES_PORT_OK                  On success
*   - #SES_PORT_ERROR               Could not get Adapter Info
*   - #SES_PORT_BUF_ERR             output buffer too small
*   - #SES_PORT_MEMORY_ERROR        If memory allocation failed
*/
typedef int32_t SES_PORT_getInterfaceInfo_t(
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
 *   - #SES_OK on success
 *   - #SES_ERROR on failure
 */
int32_t SES_ReceiveMessage(int intfHandle,
                           SES_PORT_intfType_t intfType,
                           int32_t size,
                           void* data_p,
                           int32_t rxPort,
                           int32_t frameType,
                           SES_timeSpec_t *timestamp_p);

/**
 * @brief Feteches current RPC buffer statistics
 * @param[out] RPC_buff_stat_p pointer to buffer where the current RPC buffer 
 *                             stat info is copied onto
 * @return 
 *     - #SES_OK on success
 *     - #SES_PARAM_ERROR on paassing NULL pointer
 */
int32_t SES_PORT_GetBufferStatistics(SES_bufStatistics_t* RPC_buff_stat_p);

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
*   - #SES_PORT_OK on success
*/
int SES_PORT_HandleTimeout(uint32_t timerTicks);

// End Functions **************************************************************

#endif /* _SES_PORT_API_ */
