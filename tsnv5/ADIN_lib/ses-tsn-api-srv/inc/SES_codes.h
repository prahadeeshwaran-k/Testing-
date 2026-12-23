/*
 * Copyright (c) 2022 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_CODES_H_
#define SES_CODES_H_

// Includes *******************************************************************
// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* Common error codes */
#define SES_OK                                  ((int32_t)  0)
#define SES_ERROR                               ((int32_t) -1)
#define SES_PARAM_ERROR                         ((int32_t) -2)
#define SES_MEMORY_ERROR                        ((int32_t) -3)
#define SES_VERSION_ERROR                       ((int32_t) -4)
#define SES_TIMEOUT                             ((int32_t) -5)
#define SES_UNKNOWN                             ((int32_t) -6)
#define SES_DEVICE_NOT_RESPOND                  ((int32_t) -7)
#define SES_ALREADY_INITIALIZED                 ((int32_t) -8)
#define SES_NOT_INTIALIZED                      ((int32_t) -9)
#define SES_WPCAP_DLL_NOT_FOUND                 ((int32_t) -10)

/* Asset specific error codes */
#define SES_INVALID_FIRMWARE                    ((int32_t) -100)
#define SES_FIRMWARE_UPDATE_FAILURE             ((int32_t) -101)
#define SES_DYNAMIC_TABLE_FULL                  ((int32_t) -102)
#define SES_NO_RESOURCES                        ((int32_t) -103)
#define SES_DYNAMIC_TABLE_BUSY                  ((int32_t) -104)
#define SES_EXT_RULE_ALREADY_INSTALLED          ((int32_t) -107)
#define SES_FIRMWARE_UPDATE_DISABLED            ((int32_t) -108)
#define SES_SECURITY_VER_MISMATCH               ((int32_t) -110)
#define SES_ROLLBACK_CTR_FULL                   ((int32_t) -111)
#define SES_ROLLBACK_INCREMENT_FAIL             ((int32_t) -112)
#define SES_WRITE_MISMATCH                      ((int32_t) -113)
#define SES_WRITE_PROTECT                       ((int32_t) -114)

#define SES_SEND_ERROR                          ((int32_t) -120)
#define SES_BUSY                                ((int32_t) -121)
#define SES_BUF_ERR                             ((int32_t) -122)
#define SES_TX_BUSY                             ((int32_t) -123)
#define SES_PCAP_ADAPTOR_OPEN_FAIL              ((int32_t) -124)
#define SES_PCAP_SEND_PACKET_FAIL               ((int32_t) -125)
#define SES_THREAD_FAIL                         ((int32_t) -126)
#define SES_MAC_NOT_FOUND                       ((int32_t) -127)
#define SES_PCAP_FILTER_COMPILE_FAIL            ((int32_t) -128)
#define SES_PCAP_FILTER_SET_FAIL                ((int32_t) -129)

#define SES_RPC_BAD_REQ_BUF                     ((int32_t) -200)
#define SES_RPC_ALREADY_RETURNED                ((int32_t) -201)
#define SES_RPC_NO_REQ_BUFFERS                  ((int32_t) -202)
#define SES_RPC_API_NOT_FOUND                   ((int32_t) -203)
#define SES_RPC_API_FAILURE                     ((int32_t) -204)
#define SES_RPC_API_SUCCESS                     ((int32_t) -205)
#define SES_RPC_SEM_ALREADY_RETURNED            ((int32_t) -206)
#define SES_RPC_NO_RES_DATASTORES               ((int32_t) -207)

#define SES_SCHEDULE_TOO_SHORT                  ((int32_t) -300)
#define SES_SCHEDULE_TOO_LONG                   ((int32_t) -301)
#define SES_CYCLE_EXTENSION_TOO_LONG            ((int32_t) -302)
#define SES_CYCLE_TIME_NOT_PRODUCIBLE           ((int32_t) -303)
#define SES_GUARD_BAND_INSERTION_UNSUCCESSFUL   ((int32_t) -304)
#define SES_INVALID_BASETIME                    ((int32_t) -305)
#define SES_INVALID_CYCLETIME                   ((int32_t) -306)

/* LLDP specific error codes */
#define SES_LLDP_INVALID_RX_FRAME               ((int32_t) -400)
#define SES_LLDP_INVALID_TLV                    ((int32_t) -401)
#define SES_LLDP_TLV_NOT_FOUND                  ((int32_t) -402)

#define SES_INVALID_DEVICE                      ((int32_t) -500)
#define SES_INVALID_INTERFACE                   ((int32_t) -501)
/* Note: Reserved range of values is from (-502) to (-565) for all port combinations */
#define SES_PHY_COMMS_ERROR_BITMASK             ((int32_t) -502)

#define SES_NO_INTERFACE_ENTRIES_AVAILABLE      ((int32_t) -600)
#define SES_CANNOT_REMOVE_ASSIGNED_INTERFACE    ((int32_t) -601)
#define SES_INTERFACE_INITIALIZATION_FAILED     ((int32_t) -602)
#define SES_NO_DEVICE_ENTRY_AVAILABLE           ((int32_t) -603)
#define SES_DEVICE_NOT_INITIALIZED              ((int32_t) -604)
#define SES_DEVICE_MAC_MISMATCH                 ((int32_t) -605)

/* MSTP specific error codes */
#define SES_MSTP_PARSE_ERROR                    ((int32_t)-700)
#define SES_MSTP_INTERVALS_UNSORTED             ((int32_t)-701)
#define SES_MSTP_INTERVALS_OVERLAP              ((int32_t)-702)
#define SES_MSTP_INSTANCES_EXCEEDED             ((int32_t)-703)
#define SES_MSTP_MSTI_NOT_CREATED               ((int32_t)-704)
#define SES_MSTP_PORT_NOT_ENABLED               ((int32_t)-705)
#define SES_MSTP_VLAN_ALREADY_ADDED             ((int32_t)-706)

#define SES_OTHER_REDUNDANCY_PROTO_ACTIVE       ((int32_t)-800)


#define SES_VLAN_CONFIG_NOT_ALLOWED             (int32_t)(-900)

/* Sendlist specific error codes */
#define SES_SENDLIST_NOT_CREATED                ((int32_t)-1000) 
#define SES_SUBLIST_NOT_CREATED                 ((int32_t)-1001) /**< Error creating sub list */
#define SES_SUBLIST_ALREADY_CREATED             ((int32_t)-1002) /**< sublist already created */
#define SES_ERROR_MSTP_ENABLED                  ((int32_t)-1003) /**< MSTP is enabled on loopbackport, disable MSTP on port before calling create sendlist */

/* PHY specific error codes */
#define SES_PHY_BUSY                            ((int32_t)-2000)
#define SES_PHY_NOT_FOUND                       ((int32_t)-2001)

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// End Global Variables *******************************************************

// Functions ******************************************************************

// End Functions **************************************************************

#endif /* SES_CODES_H_ */
