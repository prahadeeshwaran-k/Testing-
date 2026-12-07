/*
 * Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

/* Exclusionary ifdef */
#ifndef TSN_IEEE802_DOT1CB_FRER_H
#define TSN_IEEE802_DOT1CB_FRER_H

// Includes *******************************************************************

#include <stdint.h>

#include "TSN_ieee802_dot1q_types.h"

// End Includes ***************************************************************
// Macros, typedefs, enums ****************************************************
/* Macros go here */
#define    TSN_FRER_MAX_SRF_INSTANCES  (256)  // Max number of SRF instances per port
#define    TSN_FRER_FULL_STATS_SRF     (8)    // Max number of SRF instances with 
                                              // full details per port
// ----------------------------------------------------------------------------
/* Typedefs go here */

/*
  From 802.1CBcv-2021.pdf:
    12.6.1.2 YANG data scheme definition for ieee802-dot1cb-frer YANG module:

  +--rw frer
     +--rw sequence-generation* [index]
     |  +--rw index                   uint32
     |  +--rw stream*                 -> /dot1cb-sid:stream-identity/handle
     |  +--rw direction-out-facing?   dot1cb-sid-types:direction
     |  +--rw reset?                  boolean
     +--rw sequence-recovery* [index]
     |  +--rw index                                uint32
     |  +--rw stream*                              -> /dot1cb-sid:stream-identity/handle
     |  +--rw port*                                if:interface-ref
     |  +--rw direction-out-facing?                dot1cb-sid-types:direction
     |  +--rw reset?                               boolean
     |  +--rw algorithm
     |  |  +--rw (algorithm)?
     |  |     +--:(vector)
     |  |     |  +--rw vector!
     |  |     |     +--ro type-number?   dot1cb-frer-types:seq-rcvy-algorithm
     |  |     |     +--ro oui-cid?       string
     |  |     +--:(match)
     |  |     |  +--rw match!
     |  |     |     +--ro type-number?   dot1cb-frer-types:seq-rcvy-algorithm
     |  |     |     +--ro oui-cid?       string
     |  |     +--:(organization-specific)
     |  |        +--rw organization-specific!
     |  |           +--rw type-number?   int32
     |  |           +--rw oui-cid?       string
     |  +--rw history-length?                      sequence-history-length
     |  +--rw reset-timeout?                       uint32
     |  +--ro invalid-sequence-value?              uint32
     |  +--rw take-no-sequence?                    boolean
     |  +--rw individual-recovery?                 boolean
     |  +--rw latent-error-detection?              boolean
     |  +--rw latent-error-detection-parameters
     |     +--rw difference?     int32
     |     +--rw period?         uint32
     |     +--rw paths?          uint16
     |     +--rw reset-period?   uint32
     +--rw sequence-identification* [port direction-out-facing]
     |  +--rw stream*                 -> /dot1cb-sid:stream-identity/handle
     |  +--rw port                    if:interface-ref
     |  +--rw direction-out-facing    dot1cb-sid-types:direction
     |  +--rw active?                 boolean
     |  +--rw encapsulation
     |  |  +--rw (encapsulation)?
     |  |     +--:(r-tag)
     |  |     |  +--rw r-tag!
     |  |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
     |  |     |     +--ro oui-cid?       string
     |  |     +--:(hsr-sequence-tag)
     |  |     |  +--rw hsr-sequence-tag!
     |  |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
     |  |     |     +--ro oui-cid?       string
     |  |     +--:(prp-sequence-tag)
     |  |     |  +--rw prp-sequence-tag!
     |  |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
     |  |     |     +--ro oui-cid?       string
     |  |     +--:(organization-specific)
     |  |        +--rw organization-specific!
     |  |           +--rw type-number?   int32
     |  |           +--rw oui-cid?       string
     |  +--rw path-id-lan-id?         lan-path-id
     +--rw stream-split* [port direction-out-facing]
     |  +--rw port                    if:interface-ref
     |  +--rw direction-out-facing    dot1cb-sid-types:direction
     |  +--rw input-id*               -> /dot1cb-sid:stream-identity/handle
     |  +--rw output-id*              -> /dot1cb-sid:stream-identity/handle
     +--rw autoconfiguration {auto-configuration}?
        +--rw sequence* [index]
        |  +--rw index                        uint32
        |  +--rw sequence-encapsulation
        |  |  +--rw (encapsulation)?
        |  |     +--:(r-tag)
        |  |     |  +--rw r-tag!
        |  |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
        |  |     |     +--ro oui-cid?       string
        |  |     +--:(hsr-sequence-tag)
        |  |     |  +--rw hsr-sequence-tag!
        |  |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
        |  |     |     +--ro oui-cid?       string
        |  |     +--:(prp-sequence-tag)
        |  |     |  +--rw prp-sequence-tag!
        |  |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
        |  |     |     +--ro oui-cid?       string
        |  |     +--:(organization-specific)
        |  |        +--rw organization-specific!
        |  |           +--rw type-number?   int32
        |  |           +--rw oui-cid?       string
        |  +--rw receive-port*                if:interface-ref
        |  +--rw tagged?                      enumeration
        |  +--rw vlan*                        dot1qtypes:vlanid
        |  +--rw recovery-port*               if:interface-ref
        |  +--rw destruction-interval?        uint64
        |  +--rw reset-interval?              uint64
        |  +--rw algorithm
        |  |  +--rw (algorithm)?
        |  |     +--:(vector)
        |  |     |  +--rw vector!
        |  |     |     +--ro type-number?   dot1cb-frer-types:seq-rcvy-algorithm
        |  |     |     +--ro oui-cid?       string
        |  |     +--:(match)
        |  |     |  +--rw match!
        |  |     |     +--ro type-number?   dot1cb-frer-types:seq-rcvy-algorithm
        |  |     |     +--ro oui-cid?       string
        |  |     +--:(organization-specific)
        |  |        +--rw organization-specific!
        |  |           +--rw type-number?   int32
        |  |           +--rw oui-cid?       string
        |  +--rw history-length?              sequence-history-length
        |  +--rw create-individual?           boolean
        |  +--rw create-recovery?             boolean
        |  +--rw latent-error-detection?      boolean
        |  +--rw latent-error-difference?     int32
        |  +--rw latent-error-period?         uint32
        |  +--rw latent-error-reset-period?   uint32
        +--rw output* [index]
           +--rw index            uint32
           +--rw port*            if:interface-ref
           +--rw encapsulation
           |  +--rw (encapsulation)?
           |     +--:(r-tag)
           |     |  +--rw r-tag!
           |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
           |     |     +--ro oui-cid?       string
           |     +--:(hsr-sequence-tag)
           |     |  +--rw hsr-sequence-tag!
           |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
           |     |     +--ro oui-cid?       string
           |     +--:(prp-sequence-tag)
           |     |  +--rw prp-sequence-tag!
           |     |     +--ro type-number?   dot1cb-frer-types:seq-encaps-method
           |     |     +--ro oui-cid?       string
           |     +--:(organization-specific)
           |        +--rw organization-specific!
           |           +--rw type-number?   int32
           |           +--rw oui-cid?       string
           +--rw lan-path-id?     lan-path-id

  augment /if:interfaces/if:interface/if:statistics:
    +--ro frer
       +--ro per-port-counters
       |  +--ro rx-passed-pkts?        uint64
       |  +--ro rx-discarded-pkts?     uint64
       |  +--ro encode-errored-pkts?   uint64
       +--ro per-port-per-stream-counters* [direction-out-facing handle]
          +--ro direction-out-facing      dot1cb-sid-types:direction
          +--ro handle                    -> /dot1cb-sid:stream-identity/handle
          +--ro generation-reset?         uint64
          +--ro rx-out-of-order-pkts?     uint64
          +--ro rx-rogue-pkts?            uint64
          +--ro rx-passed-pkts?           uint64
          +--ro rx-discarded-pkts?        uint64
          +--ro rx-lost-pkts?             uint64
          +--ro rx-tagless-pkts?          uint64
          +--ro rx-resets?                uint64
          +--ro rx-latent-error-resets?   uint64
          +--ro encode-errored-pkts?      uint64
*/

typedef int8_t TSN_lanPathId_t;
typedef uint32_t TSN_sequenceHistoryLength_t;

// Recovery Algorithms supported by FRER.
typedef enum {
  TSN_match,  // Match sequency recovery algorithm for FRER.
  TSN_vector, // Vector sequency recovery algorithm for FRER.
  TSN_seqRcvyAlgorithmLastEntry = 0xFFFFFFFF  /**< Entry is only used to ensure uint32_t */
} TSN_seqRcvyAlgorithm_t;

// Tag sequence indentification in FRER. currently not implemented.
typedef enum {
  TSN_rsrvd,         // Reserved tag
  TSN_rTag,          // R-Tag
  TSN_hsrSeqTag,     // HSR tag
  TSN_prpSeqTrailer, // PRP tag
  TSN_seqEncapsMethodLastEntry = 0xFFFFFFFF  /**< Entry is only used to ensure uint32_t */
} TSN_seqEncapsMethod_t;

typedef enum {
  TSN_relayInsertTag,
  TSN_relayRemoveTag,
  TSN_relayTagNoOperation,
  TSN_relayOperationLastEntry = 0xFFFFFFFF  /**< Entry is only used to ensure uint32_t */
} TSN_relayOperation_t;

/** @struct TSN_ieee802Dot1cbFrer_t
 *  @brief This structure is used to hold the FRER configuration and status
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_sequenceGeneration
 *  The streams and direction for which a single instance of the sequence
 *  generation function is to be placed
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_sequenceRecovery
 *  The streams, ports, and direction for which instances of a sequence
 *  recovery function or Individual recovery function are to be instantiated
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_sequenceIdentification
 *  Specifies a port and direction on which an instance of the sequence
 *  encode/decode function is to be instantiated for a list of Streams
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_streamSplit
 *  Specifies a port and direction on which an instance of the Stream
 *  splitting function is to be instantiated, and the list of
 *  stream_handles specifying its operation
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_autoconfiguration
 *  Specifies if autoconfiguration is implemented
 *  @var TSN_ieee802Dot1cbFrer_t::autoConfigured
 *  Specifies whether this entry was created explicitly (False)
 *  or via theSequence autoconfiguration table
 *  @var TSN_ieee802Dot1cbFrer_t::lanPathId
 *  Specifies a path or LAN
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_perPortCounters
 *  Contains the per_port_counters counters for FRER
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_perPortPerStreamCounters
 *  Contains the per-port-per-stream counters for FRER
 *  @var TSN_ieee802Dot1cbFrer_t::TSN_HardwareTableIndices
 *  Used internally to report the assigned SES hardware table indices back to the host
 */
typedef struct {
  struct {
    uint32_t index;
    uint32_t stream;
    TSN_direction_t directionOutFacing;
    bool reset;
  } TSN_sequenceGeneration;
  struct {
    uint32_t index;
    uint32_t stream;
    uint8_t port; // type if:interface-ref in spec
    TSN_direction_t directionOutFacing;
    bool reset;
    TSN_seqRcvyAlgorithm_t algorithm;
    TSN_sequenceHistoryLength_t historyLength;
    uint32_t resetTimeout;
    uint32_t invalidSequenceValue;
    bool takeNoSequence;
    bool individualRecovery;
    bool latentErrorDetection;
    struct {
      int32_t difference;
      uint32_t period;
      uint16_t paths;
      uint32_t resetPeriod;
    } TSN_latentErrorDetectionParameters;
  } TSN_sequenceRecovery;
  struct {
    uint32_t stream;
    uint8_t port; // type if:interface-ref in spec
    TSN_direction_t directionOutFacing;
    bool active;
    struct {
      struct {
        TSN_seqEncapsMethod_t typeNumber;
        char ouiCid;
      } TSN_rTag;
      struct {
        TSN_seqEncapsMethod_t typeNumber;
        char ouiCid;
      } TSN_hsrSequenceTag;
      struct {
        TSN_seqEncapsMethod_t typeNumber;
        char ouiCid;
      } TSN_prpSequenceTag;
      struct {
        int32_t typeNumber;
        char ouiCid;
      } TSN_organizationSpecific;
    } TSN_encapsulation;
    TSN_lanPathId_t pathIdLanId;
  } TSN_sequenceIdentification;
  struct {
    uint8_t port; // type if:interface-ref in spec
    TSN_direction_t directionOutFacing;
    uint32_t inputId;
    uint32_t outputId;
  } TSN_streamSplit;
  TSN_relayOperation_t TagOperation;
  struct {
    uint32_t dummy;
  } TSN_autoconfiguration;
  bool autoConfigured;
  TSN_lanPathId_t lanPathId;
  struct {
    uint64_t rxPassedPkts;
    uint64_t rxDiscardedPkts;
    uint64_t encodeErroredPkts;
  } TSN_perPortCounters;
  struct {
    TSN_direction_t directionOutFacing;
    uint32_t handle;
    uint64_t generationReset;
    uint64_t rxOutOfOrderPkts;
    uint64_t rxRoguePkts;
    uint64_t rxPassedPkts;
    uint64_t rxDiscardedPkts;
    uint64_t rxLostPkts;
    uint64_t rxTaglessPkts;
    uint64_t rxResets;
    uint64_t rxLatentErrorResets;
    uint64_t encodeErroredPkts;
  } TSN_perPortPerStreamCounters;
  struct {
    uint8_t individualRecoveryTblIdx;
    uint8_t sequenceGenerationTblIdx;
    uint8_t sequenceRecoveryTblIdx;
    uint8_t txTransformTblIdx;
  } TSN_HardwareTableIndices;
} TSN_ieee802Dot1cbFrer_t;

/** @brief   This structure stores the user defined latent error configuration parameters*/
typedef struct {
  uint32_t difference; /**<Difference in passed/discarded packets.*/
  uint16_t period; /**<Interval to call SES_PL_FrerLatentErrorTest. Stored in seconds, could be uint8_t*/
  uint8_t paths;  /**<SES can have 2/5 max paths for an SRF*/
  uint16_t resetPeriod; /**<Interval to call SES_PL_FrerLatentErrorReset*/
} TSN_frerLeConfigurationParameters_t;

/** @brief   This data structure stores latent error fucntion related state counters for each instance of an SRF for a port for a stream. */
typedef struct {
  int64_t curBaseDifference; /**<offset between the expected and actual number of discarded packets, captured every time LatentErrorReset is called*/
  uint64_t frerCpsSeqRcvyLatentErrorResets; /**<count indicating the number of times LatentErrorReset was called*/
  TSN_frerLeConfigurationParameters_t latentErrorDetectionParameters; /**< LE parameters for this SRF*/
  uint16_t resetTicks; /* Current ticks until SES_PL_FrerLatentErrorReset is called. Has to be same type as the period */
  uint16_t testTicks; /* Current ticks until SES_PL_FrerLatentErrorTest is called. Has to be same type as the period */
} TSN_frerLeInstanceState_t;

/**
 * @brief   This structure stores full statistics for a stream for a particular port
 *          Can only be returned for the first 8 stream indexes.
 */
typedef struct {
  uint64_t rxOutOfOrderPkts; /**< out of order packets */
  uint64_t rxRoguePkts; /**< rogue packets */
  uint64_t rxTaglessPkts; /**< tagless packets */
  uint64_t rxLostPkts; /**<  lost packets */
  uint64_t rxResets; /**< resets */
  uint64_t encodeErroredPkts; /**< error packets */
} TSN_frerPerPortPerStreamFullStatistics_t;

/** @brief   This structure is used to store and accumulate the passed/discarded packets for an SRF instance
*            for stream for a port.*/
typedef struct {
  uint64_t rxPassedPkts; /**< passed packets */
  uint64_t rxDiscardedPkts; /**< discarded packets */
} TSN_frerPerPortPerStreamLessStatistics_t;

/** @brief This structure stores statistics per port.*/
typedef struct {
  int32_t streamHandles [TSN_FRER_MAX_SRF_INSTANCES];
  TSN_frerPerPortPerStreamFullStatistics_t fullStats[TSN_FRER_FULL_STATS_SRF]; /**< Other statistics */
  TSN_frerPerPortPerStreamLessStatistics_t lessStats[TSN_FRER_MAX_SRF_INSTANCES]; /**< passed/discarded packets */
} TSN_frerPerPortStatistics_t;
#endif /* TSN_IEEE802_DOT1CB_FRER_H */
