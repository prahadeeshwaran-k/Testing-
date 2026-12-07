/*
 * Copyright (c) 2020 - 2023 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_IEEE802_DOT1Q_PREEMPT_H
#define TSN_IEEE802_DOT1Q_PREEMPT_H

#include <stdbool.h>
#include <stdint.h>
#include "TSN_ieee802_dot1q_types.h"
/** Number of preemption traffic classes */
#define TSN_IEEE802_DOT1Q_PREEMPTION_TRAFFIC_CLASSES  8

/*
  From 802.1Qcw-d1-1.pdf:
    48.5.7 Data scheme definition for the ieee802-dot1q-preemption YANG module:
  also see:
    48.6.7 Definition for the ieee802-dot1q-preemption YANG module

  module: ieee802-dot1q-preemption
    augment /if:interfaces/if:interface/dot1q:bridge-port:
      +--rw frame-preemption-parameters {frame-preemption}?
         +--rw frame-preemption-status-table
         |  +--rw priority0?   frame-preemption-status-enum
         |  +--rw priority1?   frame-preemption-status-enum
         |  +--rw priority2?   frame-preemption-status-enum
         |  +--rw priority3?   frame-preemption-status-enum
         |  +--rw priority4?   frame-preemption-status-enum
         |  +--rw priority5?   frame-preemption-status-enum
         |  +--rw priority6?   frame-preemption-status-enum
         |  +--rw priority7?   frame-preemption-status-enum
         +--ro hold-advance?                    uint32
         +--ro release-advance?                 uint32
         +--ro preemption-active?               boolean
         +--ro hold-request?                    enumeration
         +--ro ses:peer-supported?              boolean
         +--ro ses:peer-enabled?                boolean
         +--ro ses:peer-active?                 boolean
         +--ro ses:verify-status?               uint8
         +--rw ses:preemption-enabled?          boolean
         +--rw ses:ignore-peer?                 boolean
         +--rw ses:verify-disable?              boolean
         +--rw ses:fragment-size?               uint8
         +--rw ses:verify-period?               uint8
   +--ro ses:hold-request-count?          yang:counter32
*/

/** @brief The following type is used to identify different preemption states */
typedef enum {
  TSN_ieee802_dot1q_frame_preemption_preemptible,
  /**< Frames queued for the priority are to be transmitted using the
   * preemptible service for the Port and preemption is enabled for the port
   */
  TSN_ieee802_dot1q_frame_preemption_express,
  /**< Frames queued for the priority are to be transmitted using the express
   * service for the port
   */
  TSN_ieee802_dot1q_frame_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} TSN_ieee802_dot1q_frame_preemption_queue_state_t;

/** @struct TSN_ieee802_dot1q_frame_preemption_status_table_entry_t
 *  @brief This structure is used to hold preemption status for a traffic class
 *  @var TSN_ieee802_dot1q_frame_preemption_status_table_entry_t::traffic_class
 *  Traffic class type
 *  @var TSN_ieee802_dot1q_frame_preemption_status_table_entry_t::pad
 *  Reserved (Padding bytes)
 *  @var TSN_ieee802_dot1q_frame_preemption_status_table_entry_t::queue_status
 *  Frame preemption queue state for the corresponding traffic class
 */
typedef struct {
  TSN_ieee802_dot1q_types_traffic_class_t traffic_class;
  uint8_t pad[3];
  TSN_ieee802_dot1q_frame_preemption_queue_state_t queue_status;
} TSN_ieee802_dot1q_frame_preemption_status_table_entry_t;

/** @struct TSN_ieee802_dot1q_frame_preemption_config_t
 *  @brief This structure is used to hold preemption configuration
 *  @note ignore_peer and verify_disable members are SES specific additions to
 *  the standard model
 *  @var TSN_ieee802_dot1q_frame_preemption_config_t::preempt_enabled
 *  Preemption enabled or disabled state
 *  @var TSN_ieee802_dot1q_frame_preemption_config_t::ignore_peer
 *  Activate preemption regardless of peer state
 *  @var TSN_ieee802_dot1q_frame_preemption_config_t::verify_disable
 *  Disable transmit of verify frames
 *  @var TSN_ieee802_dot1q_frame_preemption_config_t::fragment_size
 *  Minimum fragment size
 *  @note: The valid settings for the minFragmentSize are:
 *    - 0x00: minimum fragment size = 64 bytes
 *    - 0x01: minimum fragment size = 128 bytes
 *    - 0x02: minimum fragment size = 192 bytes
 *    - 0x03: minimum fragment size = 256 bytes
 *  @var TSN_ieee802_dot1q_frame_preemption_config_t::verify_period
 *  Verify retry time in milliseconds (min 1 ms, max 128 ms)
 *  @var TSN_ieee802_dot1q_frame_preemption_config_t::preemption_table
 *  Preemption state for all the traffic classes
 */
typedef struct {
  bool preempt_enabled;
  bool ignore_peer;
  bool verify_disable;
  uint8_t fragment_size;
  uint32_t verify_period;
  TSN_ieee802_dot1q_frame_preemption_status_table_entry_t
    preemption_table[TSN_IEEE802_DOT1Q_PREEMPTION_TRAFFIC_CLASSES];
} TSN_ieee802_dot1q_frame_preemption_config_t;

/** @struct TSN_ieee802_dot1q_frame_preemption_state_t
 *  @brief This structure is used to hold preemption status information
 *  @note peer_supported, peer_enabled, peer_active and verify_status members
 *  are SES specific additions to the standard model
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::preempt_active
 *  Active/inactive status of preemption
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::verify_status
 *  State of the preemption verify algorithm
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::peer_supported
 *  Supported/unsupported status of preemption for the peer
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::peer_enabled
 *  Disabled/enabled status of preemption for the peer
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::peer_active
 *  Active/inactive status of preemption for the peer
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::pad
 *  Reserved (Padding bytes)
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::hold_advance
 *  Hold advance duration in nanoseconds
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::release_advance
 *  Release advance duration in nanoseconds
 *  @var TSN_ieee802_dot1q_frame_preemption_state_t::hold_request
 *  The number of hold requests that have occured since the system bootup
 */
typedef struct {
  bool preempt_active;
  uint8_t verify_status;
  bool peer_supported;
  bool peer_enabled;
  bool peer_active;
  uint8_t pad[3];
  uint32_t hold_advance;
  uint32_t release_advance;
  uint32_t hold_request;
} TSN_ieee802_dot1q_frame_preemption_state_t;

#endif
