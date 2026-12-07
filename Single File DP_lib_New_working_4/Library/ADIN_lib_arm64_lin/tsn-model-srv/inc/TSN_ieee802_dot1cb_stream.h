/*
 * Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

/* Exclusionary ifdef */
#ifndef TSN_IEEE802_DOT1CB_STREAM_H
#define TSN_IEEE802_DOT1CB_STREAM_H

// Includes *******************************************************************

#include <stdbool.h>
#include <stdint.h>

#include "TSN_ieee802_dot1q_types.h"

// End Includes ***************************************************************
// Macros, typedefs, enums ****************************************************
/* Macros go here */

#define TSN_IEEE802_DOT1CB_IPV4_ADDR_BYTES        4
#define TSN_IEEE802_DOT1CB_IPV6_ADDR_BYTES        16
#define TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES         6
#define TSN_IEEE802_DOT1CB_PORT_COUNT             7 //Include 6 ports + AE port
#define TSN_IEEE802_DOT1CB_MSDU_MASK_MAX_LEN      256

// ----------------------------------------------------------------------------
/* Typedefs go here */
/*
  From 802.1CBcv-2021.pdf:
    12.6.1.1 YANG data scheme definition for ieee802-dot1cb-stream-identification YANG
    module

  +--rw stream-identity* [index]
     +--rw index uint32
     +--rw handle uint32
     +--rw in-facing
     | +--rw input-port* if:interface-ref
     | +--rw output-port* if:interface-ref
     +--rw out-facing
     | +--rw input-port* if:interface-ref
     | +--rw output-port* if:interface-ref
     +--rw (parameters)
        +--:(null-stream-identification)
        | +--rw null-stream-identification
        | +--ro identification-type
        | | +--ro type-number? dot1cb-sid-types:stream-id-function
        | | +--ro oui-cid? string
        | +--rw destination-mac? ieee:mac-address
        | +--rw tagged? vlan-tag-identification-type
        | +--rw vlan? vlan-identifier-type
        +--:(smac-vlan-stream-identification)
        | +--rw smac-vlan-stream-identification
        | +--ro identification-type
        | | +--ro type-number? dot1cb-sid-types:stream-id-function
        | | +--ro oui-cid? string
        | +--rw source-mac? ieee:mac-address
        | +--rw tagged? vlan-tag-identification-type
        | +--rw vlan? vlan-identifier-type
        +--:(dmac-vlan-stream-identification)
        | +--rw dmac-vlan-stream-identification
        | +--ro identification-type
        | | +--ro type-number? dot1cb-sid-types:stream-id-function
        | | +--ro oui-cid? string
        | +--rw down
        | | +--rw destination-mac? ieee:mac-address
        | | +--rw tagged? vlan-tag-identification-type
        | | +--rw vlan? vlan-identifier-type
        | | +--rw priority? dot1qtypes:priority-type
        | +--rw up
        | +--rw destination-mac? ieee:mac-address
        | +--rw tagged? vlan-tag-identification-type
        | +--rw vlan? vlan-identifier-type
        | +--rw priority? dot1qtypes:priority-type
        +--:(ip-stream-identification)
        | +--rw ip-stream-identification
        | +--ro identification-type
        | | +--ro type-number? dot1cb-sid-types:stream-id-function
        | | +--ro oui-cid? string
        | +--rw destination-mac? ieee:mac-address
        | +--rw tagged? vlan-tag-identification-type
        | +--rw vlan? vlan-identifier-type
        | +--rw ip-source? inet:ip-address
        | +--rw ip-destination? inet:ip-address
        | +--rw dscp? inet:dscp
        | +--rw next-protocol? enumeration
        | +--rw source-port? inet:port-number
        | +--rw destination-port? inet:port-number
        +--:(organization-specific)
           +--rw organization-specific
              +--rw identification-type
                 +--rw type-number? int32
                 +--rw oui-cid? string
  augment /if:interfaces/if:interface/if:statistics:
    +--ro stream-id
       +--ro per-port-counters
       | +--ro input-pkts? uint64
       | +--ro output-pkts? uint64
       +--ro per-port-per-stream-counters* [direction-out-facing handle]
          +--ro direction-out-facing dot1cb-sid-types:direction
          +--ro handle -> /stream-identity/handle
          +--ro input-pkts? uint64
          +--ro output-pkts? uint64
*/

/* 802.1Qcp-2018 48.6.3.1 module ieee802-types */
typedef uint8_t TSN_macAddress_t;

/* 802.1Qcp-2018 48.6.3.2 module ieee802-dot1q-types */
typedef uint8_t TSN_priority_t;

/* RFC 6021 module ietf-inet-types*/
typedef uint8_t TSN_ipv4Address_t[TSN_IEEE802_DOT1CB_IPV4_ADDR_BYTES];
typedef uint8_t TSN_ipv6Address_t[TSN_IEEE802_DOT1CB_IPV6_ADDR_BYTES];
typedef uint8_t TSN_dscp_t;
typedef uint16_t TSN_portNumber_t;
typedef uint16_t TSN_vlanIdentifierType_t;

// IP stream identification types IPV4 and IPV 6
typedef union ip_address {
  TSN_ipv4Address_t TSN_ipv4Address;
  TSN_ipv6Address_t TSN_ipv6Address;
} TSN_ipAddress_t;

// Stream identification functions supported by FRER.
typedef enum {
  TSN_reserved,    // reserved
  TSN_nullStream,  // Null stream identification (dmac and vlan based)
  TSN_smacVlan,    // Source MAC stream identification (SMAC and VLAN based)
  TSN_dmacVlan,    // Active Destination MAC stream identification (DMAC and VLAN based)
  TSN_ip,          // IP source stream identification
  TSN_maskAndMatch, //Mask and match stream identification
  TSN_streamIdFunctionLastEntry = 0xFFFFFFFF  /**< Entry is only used to ensure uint32_t */
} TSN_streamIdFunction_t;

// Vlan TAG identification types
typedef enum {
  TSN_tagged = 1,
  TSN_priority = 2,
  TSN_all = 3,
  TSN_vlanTagIdentificationTypeLastEntry = 0xFFFFFFFF  /**< Entry is only used to ensure uint32_t */
} TSN_vlanTagIdentificationType_t;

// Next protocol for extended table entry
typedef enum {
  TSN_none,
  TSN_udp,  // UDP
  TSN_tcp,  // TCP
  TSN_sctp, // SCTP
  TSN_nextProtocolLastEntry = 0xFFFFFFFF  /**< Entry is only used to ensure uint32_t */
} TSN_nextProtocol_t;

/** @struct TSN_ieee802Dot1cbStream_t
 *  @brief This structure is used to hold stream identification config, per port counters and per stream counters
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity
 *  The stream identity table consists of a set of tsnStreamIdEntry objects, each relating to a single stream
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::index
 *  If a single Stream has multiple identification methods, perhaps (but not necessarily) on different ports,
 *  then there can be multiple tsnStreamIdEntry objects with the same value for the tsnStreamIdHandle
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::handle
 *  Refers to a specific stream in the stream identity table
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_inFacing
 *  The list of ports on which an in-facing Stream identification function using this identification
 *  method is to be placed for this Stream in the input (coming from the system forwarding function) direction.
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_inFacing::inputPort
 *  Note: Any number of tsnStreamIdEntry objects can list the same port for the same tsnStreamIdHandle in its
 *        tsnStreamIdInFacInputPortList.
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_inFacing::outputPort
 *  Note: At most one tsnStreamIdEntry can list a given port for a given tsnStreamIdHandle in its
 *        tsnStreamIdInFacOutputPortList.
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_outFacing
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_outFacing::inputPort
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_outFacing::outputPort
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_identificationTtype
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification::TSN_identificationTtype
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification::TSN_identificationTtype::typeNumber
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification::TSN_identificationTtype::ouiCid
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification::destinationMac
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification::tagged
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_nullStreamIdentification::vlan
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification::TSN_identificationTtype
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification::TSN_identificationTtype::typeNumber
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification::TSN_identificationTtype::ouiCid
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification::sourceMac
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification::tagged
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_smacVlanStreamIdentification::vlan
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_identificationTtype
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_identificationTtype::typeNumber
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_identificationTtype::ouiCid
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_down
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_down::destinationMac
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_down::tagged
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_down::vlan
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_down::priority
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_up
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_up::destinationMac
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_up::tagged
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_up::vlan
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_dmacVlanStreamIdentification::TSN_up::priority
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::TSN_identificationTtype
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::TSN_identificationTtype::typeNumber
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::TSN_identificationTtype::ouiCid
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::destinationMac
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::tagged
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::vlan
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::ipSource
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::ipDestination
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::dscp
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::nextProtocol
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::sourcePort
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::destinationPort
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_ipStreamIdentification::ipv4
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_parameters
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_parameters::TSN_organizationSpecific
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_parameters::TSN_organizationSpecific::TSN_identificationTtype
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_parameters::TSN_organizationSpecific::typeNumber
 *  @var TSN_ieee802Dot1cbStream_t::TSN_streamIdentity::TSN_parameters::TSN_organizationSpecific::ouiCid
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortCounters[]
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortCounters[]::inputPkts
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortCounters[]::outputPkts
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortPerStreamCounters[]
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortPerStreamCounters[]::directionOutFacing
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortPerStreamCounters[]::handle
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortPerStreamCounters[]::inputPkts
 *  @var TSN_ieee802Dot1cbStream_t::TSN_perPortPerStreamCounters[]::outputPkts
 */

typedef struct {
  struct {
    uint32_t index;
    uint32_t handle;
    struct {
      uint8_t inputPort; // type if:interface-ref in spec
      uint8_t outputPort; // type if:interface-ref in spec
    } TSN_inFacing;
    struct {
      uint8_t inputPort; // type if:interface-ref in spec
      uint8_t outputPort; // type if:interface-ref in spec
    } TSN_outFacing;
    TSN_streamIdFunction_t identificationType;
    struct {
      struct {
        struct {
          TSN_streamIdFunction_t typeNumber;
          char ouiCid;
        } TSN_identificationTtype;
        TSN_macAddress_t destinationMac[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        TSN_vlanTagIdentificationType_t tagged;
        TSN_vlanIdentifierType_t vlan;
      } TSN_nullStreamIdentification;
      struct {
        struct {
          TSN_streamIdFunction_t typeNumber;
          char ouiCid;
        } TSN_identificationTtype;
        TSN_macAddress_t sourceMac[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        TSN_vlanTagIdentificationType_t tagged;
        TSN_vlanIdentifierType_t vlan;
      } TSN_smacVlanStreamIdentification;
      struct {
        struct {
          TSN_streamIdFunction_t typeNumber;
          char ouiCid;
        } TSN_identificationTtype;
        struct {
          TSN_macAddress_t destinationMac[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
          TSN_vlanTagIdentificationType_t tagged; // Not used FRER C-Component 9.1.4.2 802.1CB-2017
          TSN_vlanIdentifierType_t vlan;
          TSN_priority_t priority;
        } TSN_down;
        struct {
          TSN_macAddress_t destinationMac[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
          TSN_vlanTagIdentificationType_t tagged;
          TSN_vlanIdentifierType_t vlan;
          TSN_priority_t priority;
        } TSN_up;
      } TSN_dmacVlanStreamIdentification;
      struct {
        struct {
          TSN_streamIdFunction_t typeNumber;
          char ouiCid;
        } TSN_identificationTtype;
        TSN_macAddress_t destinationMac[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        TSN_vlanTagIdentificationType_t tagged;
        TSN_vlanIdentifierType_t vlan;
        TSN_ipAddress_t ipSource;
        TSN_ipAddress_t ipDestination;
        TSN_dscp_t dscp;
        TSN_nextProtocol_t nextProtocol;
        TSN_portNumber_t sourcePort;
        TSN_portNumber_t destinationPort;
        bool ipv4; // Not in CB YANG, true is IPv4 and false is IPv6
      } TSN_ipStreamIdentification;
      struct {
        struct {
          TSN_streamIdFunction_t typeNumber;
          char ouiCid;
        } TSN_identificationTtype;
        TSN_macAddress_t destinationMacMask[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        TSN_macAddress_t destinationMacMatch[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        TSN_macAddress_t sourceMacMask[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        TSN_macAddress_t sourceMacMatch[TSN_IEEE802_DOT1CB_MAC_ADDR_BYTES];
        uint16_t msduMaskLength;
      } TSN_maskAndMatchIdentification;
      struct {
        struct {
          int32_t typeNumber;
          char ouiCid;
        } TSN_identificationTtype;
      } TSN_organizationSpecific;
    } TSN_parameters;
  } TSN_streamIdentity;
  struct {
    uint64_t inputPkts;
    uint64_t outputPkts;
  } TSN_perPortCounters[TSN_IEEE802_DOT1CB_PORT_COUNT];
  struct {
    TSN_direction_t directionOutFacing;
    uint32_t handle;
    uint64_t inputPkts;
    uint64_t outputPkts;
  } TSN_perPortPerStreamCounters[TSN_IEEE802_DOT1CB_PORT_COUNT];
  uint8_t portMap; // Not in CB YANG, bit field mapped to physical egress ports for stream
  struct {
    int16_t dynTblIdx[2];
    int16_t exTblruleId;
  } TSN_HardwareTableIndices;
  bool useStreamtable; //Use HW stream table to identify address ranges as particular stream
  uint8_t usedCnt; //Inc when adding a user of stream ident function, dec on removal of user and if zero can be removed
} TSN_ieee802Dot1cbStream_t;

typedef struct {
  uint8_t msduMask[TSN_IEEE802_DOT1CB_MSDU_MASK_MAX_LEN];
  uint8_t msduMatch[TSN_IEEE802_DOT1CB_MSDU_MASK_MAX_LEN];
} TSN_ieee802Dot1cbMaskAndMatch_t;

#endif /* TSN_IEEE802_DOT1CB_STREAM_H */
