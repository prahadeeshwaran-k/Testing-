/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_CODES_H
#define CC_CODES_H

// Includes *******************************************************************
// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

/* Common error codes */
#define CC_OK                                  ((int32_t)  0)
#define CC_ERROR                               ((int32_t) -1)
#define CC_PARAM_ERROR                         ((int32_t) -2)
#define CC_MEMORY_ERROR                        ((int32_t) -3)
#define CC_VERSION_ERROR                       ((int32_t) -4)
#define CC_TIMEOUT                             ((int32_t) -5)
#define CC_UNKNOWN                             ((int32_t) -6)
#define CC_DEVICE_NOT_RESPOND                  ((int32_t) -7)
#define CC_ALREADY_INITIALIZED                 ((int32_t) -8)
#define CC_NOT_INTIALIZED                      ((int32_t) -9)

/* Asset specific error codes */
#define CC_INVALID_FIRMWARE                    ((int32_t) -100)
#define CC_FIRMWARE_UPDATE_FAILURE             ((int32_t) -101)
#define CC_DYNAMIC_TABLE_FULL                  ((int32_t) -102)
#define CC_NO_RESOURCES                        ((int32_t) -103)
#define CC_DYNAMIC_TABLE_BUSY                  ((int32_t) -104)
#define CC_EXT_RULE_ALREADY_INSTALLED          ((int32_t) -107)
#define CC_FIRMWARE_UPDATE_DISABLED            ((int32_t) -108)
#define CC_SECURITY_VER_MISMATCH               ((int32_t) -110)
#define CC_ROLLBACK_CTR_FULL                   ((int32_t) -111)
#define CC_ROLLBACK_INCREMENT_FAIL             ((int32_t) -112)
#define CC_WRITE_MISMATCH                      ((int32_t) -113)
#define CC_WRITE_PROTECT                       ((int32_t) -114)

#define CC_SEND_ERROR                          ((int32_t) -120)
#define CC_BUSY                                ((int32_t) -121)
#define CC_BUF_ERR                             ((int32_t) -122)
#define CC_TX_BUSY                             ((int32_t) -123)
#define CC_PCAP_ADAPTOR_OPEN_FAIL              ((int32_t) -124)
#define CC_PCAP_SEND_PACKET_FAIL               ((int32_t) -125)
#define CC_THREAD_FAIL                         ((int32_t) -126)
#define CC_MAC_NOT_FOUND                       ((int32_t) -127)
#define CC_PCAP_FILTER_COMPILE_FAIL            ((int32_t) -128)
#define CC_PCAP_FILTER_SET_FAIL                ((int32_t) -129)

#define CC_RPC_BAD_REQ_BUF                     ((int32_t) -200)
#define CC_RPC_ALREADY_RETURNED                ((int32_t) -201)
#define CC_RPC_NO_REQ_BUFFERS                  ((int32_t) -202)
#define CC_RPC_API_NOT_FOUND                   ((int32_t) -203)

#define CC_SCHEDULE_TOO_SHORT                  ((int32_t) -300)
#define CC_SCHEDULE_TOO_LONG                   ((int32_t) -301)
#define CC_CYCLE_EXTENSION_TOO_LONG            ((int32_t) -302)
#define CC_CYCLE_TIME_NOT_PRODUCIBLE           ((int32_t) -303)
#define CC_GUARD_BAND_INSERTION_UNSUCCESSFUL   ((int32_t) -304)
#define CC_INVALID_BASETIME                    ((int32_t) -305)
#define CC_INVALID_CYCLETIME                   ((int32_t) -306)

/* LLDP specific error codes */
#define CC_LLDP_INVALID_RX_FRAME               ((int32_t) -400)
#define CC_LLDP_INVALID_TLV                    ((int32_t) -401)
#define CC_LLDP_TLV_NOT_FOUND                  ((int32_t) -402)

#define CC_INVALID_DEVICE                      ((int32_t) -500)
#define CC_INVALID_INTERFACE                   ((int32_t) -501)

#define CC_NO_INTERFACE_ENTRIES_AVAILABLE      ((int32_t) -600)
#define CC_CANNOT_REMOVE_ASSIGNED_INTERFACE    ((int32_t) -601)
#define CC_INTERFACE_INITIALIZATION_FAILED     ((int32_t) -602)
#define CC_NO_DEVICE_ENTRY_AVAILABLE           ((int32_t) -603)
#define CC_DEVICE_NOT_INITIALIZED              ((int32_t) -604)

/* MSTP specific error codes */
#define CC_MSTP_PARSE_ERROR                    ((int32_t)-700)
#define CC_MSTP_INTERVALS_UNSORTED             ((int32_t)-701)
#define CC_MSTP_INTERVALS_OVERLAP              ((int32_t)-702)
#define CC_MSTP_INSTANCES_EXCEEDED             ((int32_t)-703)
#define CC_MSTP_MSTI_NOT_CREATED               ((int32_t)-704)
#define CC_MSTP_PORT_NOT_ENABLED               ((int32_t)-705)
#define CC_MSTP_VLAN_ALREADY_ADDED             ((int32_t)-706)

#define CC_OTHER_REDUNDANCY_PROTO_ACTIVE       ((int32_t)-800)


#define CC_VLAN_CONFIG_NOT_ALLOWED             (int32_t)(-900)

/* Sendlist specific error codes */
#define CC_SENDLIST_NOT_CREATED                ((int32_t)-1000)
#define CC_SUBLIST_NOT_CREATED                 ((int32_t)-1001) /**< Error creating sub list */
#define CC_SUBLIST_ALREADY_CREATED             ((int32_t)-1002) /**< sublist already created */
#define CC_ERROR_MSTP_ENABLED                  ((int32_t)-1003) /**< MSTP is enabled on loopbackport, disable MSTP on port before calling create sendlist */

/* PHY specific error codes */
#define CC_PHY_BUSY                            ((int32_t)-2000)
#define CC_PHY_NOT_FOUND                       ((int32_t)-2001)

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// End Global Variables *******************************************************

// Functions ******************************************************************

// End Functions **************************************************************

#endif /* CC_CODES_H_ */
