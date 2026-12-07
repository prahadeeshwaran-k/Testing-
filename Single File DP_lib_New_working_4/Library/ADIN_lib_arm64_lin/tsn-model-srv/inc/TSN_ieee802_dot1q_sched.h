/*
 * Copyright (c) 2020 - 2023 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_IEEE802_DOT1Q_SCHED_H
#define TSN_IEEE802_DOT1Q_SCHED_H

#include <stdbool.h>
#include <stdint.h>

#include "TSN_ieee802_dot1q_bridge.h"

/** This defines the maximum number of gate control entries allowed */
#define TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES  32

/*
  From 802.1Qcw-d1-1.pdf:
    48.5.6 Data scheme definition for the ieee802-dot1q-sched YANG module:
  also see:
    48.6.6 Definition for the ieee802-dot1q-sched YANG module

  module: ieee802-dot1q-sched
    augment /if:interfaces/if:interface/dot1q:bridge-port:
      +--rw gate-parameter-table
         +--rw queue-max-sdu-table* [traffic-class]
         |  +--rw traffic-class           dot1q-types:traffic-class-type
         |  +--rw queue-max-sdu?          uint32
         |  +--ro transmission-overrun?   yang:counter64
         +--rw gate-enabled?                 boolean
         +--rw admin-gate-states?            uint8
         +--ro oper-gate-states?             uint8
         +--rw admin-control-list
         |  +--rw gate-control-entry* [index]
         |     +--rw index                  uint32
         |     +--rw operation-name         identityref
         |     +--rw time-interval-value?   uint32
         |     +--rw gate-states-value      uint8
         +--ro oper-control-list
         |  +--ro gate-control-entry* [index]
         |     +--ro index                  uint32
         |     +--ro operation-name         identityref
         |     +--ro time-interval-value?   uint32
         |     +--ro gate-states-value      uint8
         +--rw admin-cycle-time
         |  +--rw numerator?     uint32
         |  +--rw denominator?   uint32
         +--ro oper-cycle-time
         |  +--ro numerator?     uint32
         |  +--ro denominator?   uint32
         +--rw admin-cycle-time-extension?   uint32
         +--ro oper-cycle-time-extension?    uint32
         +--rw admin-base-time
         |  +--rw seconds?       uint64
         |  +--rw nanoseconds?   uint32
         +--ro oper-base-time
         |  +--ro seconds?       uint64
         |  +--ro nanoseconds?   uint32
         +--rw config-change?                boolean
         +--ro config-change-time
         |  +--ro seconds?       uint64
         |  +--ro nanoseconds?   uint32
         +--ro tick-granularity?             uint32
         +--ro current-time
         |  +--ro seconds?       uint64
         |  +--ro nanoseconds?   uint32
         +--ro config-pending?               boolean
         +--ro config-change-error?          yang:counter64
         +--rw supported-list-max?           uint32
         +--rw supported-cycle-max
         |  +--rw numerator?     uint32
         |  +--rw denominator?   uint32
         +--rw supported-interval-max?       uint32
         +--rw ses-guard-band-gate-event?    boolean
         +--rw ses-guard-band-hold-event?    boolean
*/

/** @brief This type is used to identify different scheduling operations */
typedef enum {
  TSN_ieee802_dot1q_sched_set_and_release_mac,
    /**< Operation is Set-And-Release-MAC. Operates the same as Set-Gate-States
     * but also enables transmission of preemptible traffic if preemption is
     * enabled, i.e. both preemptible and express traffic is allowed.
     */
  TSN_ieee802_dot1q_sched_set_and_hold_mac,
    /**< Operation is Set-And-Hold-MAC. Operates the same as Set-Gate-States but
     * also disables transmission of preemptible traffic if preemption is
     * enabled, i.e. only express traffic is allowed.
     */
  TSN_ieee802_dot1q_sched_set_gate_states
    /**< Operation is Set-Gate-States. Gate states are set as per
     * TSN_ieee802_dot1q_sched_gate_control_entry_t::gate_state_value
     */
} TSN_ieee802_dot1q_sched_operation_name_t;

/** @struct TSN_ieee802_dot1q_sched_gate_control_entry_t
 *  @brief This structure is used to hold a gate control entry
 *  @var TSN_ieee802_dot1q_sched_gate_control_entry_t::operation_name
 *  Scheduling operation
 *  @var TSN_ieee802_dot1q_sched_gate_control_entry_t::time_interval_value
 *  Time interval in nano seconds
 *  @var TSN_ieee802_dot1q_sched_gate_control_entry_t::time_offset_value
 *  Time offset in nano seconds
 *  @note time_offset_value is SES specific addition to the standard model
 *  @var TSN_ieee802_dot1q_sched_gate_control_entry_t::gate_state_value
 *  The bits of this octet represent the gate states for the corresponding
 *  traffic classes. The most-significant bit corresponds to traffic class 7,
 *  the least-significant bit to traffic class 0. Value 0 indicates closed and 1
 *  indicates open.
 *  @var TSN_ieee802_dot1q_sched_gate_control_entry_t::tcu_state_value
 *  TCU state
 *  @note tcu_state_value is REMS specific addition to the standard model.
 *  This allows to schedule the state of the TIMER3:0 signals in REMS.
 */
typedef struct {
  TSN_ieee802_dot1q_sched_operation_name_t operation_name;
  union {
    uint32_t time_interval_value;
    uint32_t time_offset_value;
  };
  uint8_t gate_state_value;

  // For REMS:
  // [TIMER7:TIMER4] = tcu_state_value[3:0]
  uint8_t tcu_state_value;
  uint16_t pad;
} TSN_ieee802_dot1q_sched_gate_control_entry_t;

/** @struct TSN_ieee802_dot1q_sched_queue_max_sdu_table_t
 *  @brief This structure is used to hold maximum SDU table configuration
 *  @var TSN_ieee802_dot1q_sched_queue_max_sdu_table_t::queue_max_sdu
 *  maximum SDU size with traffic classes mapped to the index of the array
 *  Ex:- queue_max_sdu[5] = 1024 Traffic Class 5 max.SDU size is 1024 bytes
 *  @note A value of 0 is interpreted as the max SDU size supported by
 *  the underlying MAC. The webserver startup default setting is 1536 bytes,
 *  while the hardware defaults to 10,000 bytes.
 *  @note Max SDU is applicable only in store and forward mode.
 */
typedef struct {
  uint32_t queue_max_sdu[TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES];
} TSN_ieee802_dot1q_sched_queue_max_sdu_table_t;

/** @struct TSN_ieee802_dot1q_sched_gate_parameters_t
 *  @brief This structure is used to hold gate parameter configuration
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::gate_enabled
 *  Enabled/Disabled state of traffic scheduling
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::config_change
 *  Signals the start of a configuration change when it is set to true
 *  indicating that the administrative parameters are ready to be synced to
 *  operational parameters.
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_config_t::guard_band_gate_event
 *  Enabled/Disabled state of guard band insertion for gate close events
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_config_t::guard_band_hold_event
 *  Enabled/Disabled state of guard band insertion for hold enable events
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::admin_gate_states
 *  The bits of this octet represent the administrative gate states for the
 *  corresponding traffic classes. The most-significant bit corresponds to
 *  traffic class 7, the least-significant bit to traffic class 0. Value 0
 *  indicates closed and 1 indicates open. These are effectively the gate states
 *  when Scheduled Traffic is disabled.
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::pad
 *  Reserved (Padding bytes)
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::admin_control_list
 *  Administrative gate control list for the port
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::admin_cycle_time
 *  Administrative cycle time in seconds. The ratio between numerator and
 *  denominator gives the administrative cycle time in seconds.
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::admin_cycle_time_extension
 *  The maximum amount of time in nanoseconds by which the gating cycle is
 *  permitted to be extended when a new cycle configuration is being installed.
 *  This is the administrative value.
 *  @var TSN_ieee802_dot1q_sched_gate_parameters_t::admin_base_time
 *  The administrative value of the base time at which gating cycles begin,
 *  expressed as an IEEE 1588 precision time protocol (PTP) timescale.
 */
typedef struct {
  bool gate_enabled;
  bool config_change;
  bool guard_band_gate_event;
  bool guard_band_hold_event;
  uint8_t admin_gate_states;
  uint8_t pad[3];
  TSN_ieee802_dot1q_sched_gate_control_entry_t
    admin_control_list[TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES];
  TSN_ieee802_dot1q_types_rational_grouping_t admin_cycle_time;
  uint32_t admin_cycle_time_extension;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t admin_base_time;
} TSN_ieee802_dot1q_sched_gate_parameters_t;


/** @struct TSN_ieee802_dot1q_sched_gate_oper_parameters_t
*  @brief This structure is used to hold gate operational
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::config_pending
*  Signals the a configuration pending when it is set to true
*  indicating that the config parameters are waiting to be synced to
*  operational parameters.
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::oper_gate_states
*  The bits of this octet represent the operational gate states for the
*  corresponding traffic classes. The most-significant bit corresponds to
*  traffic class 7, the least-significant bit to traffic class 0. Value 0
*  indicates closed and 1 indicates open. These are effectively the gate states
*  when Scheduled Traffic is disabled.
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::pad
*  Reserved (Padding bytes)
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::oper_control_list
*  Operational gate control list for the port
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::oper_cycle_time
*  Operational cycle time in seconds. The ratio between numerator and
*  denominator gives the operational cycle time in seconds.
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::oper_cycle_time_extension
*  The maximum amount of time in nanoseconds by which the gating cycle is
*  permitted to be extended when a new cycle configuration is being installed.
*  This is the operational value.
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::oper_base_time
*  The operational value of the base time at which gating cycles begin,
*  expressed as an IEEE 1588 precision time protocol (PTP) timescale.
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::config_change_time
*  The time at which the next configuration change is scheduled to occur
*  @var TSN_ieee802_dot1q_sched_gate_parameters_t::current_time
*  Current time
*/
typedef struct {
  bool config_pending;
  uint8_t oper_gate_states;
  uint8_t pad[2];
  TSN_ieee802_dot1q_sched_gate_control_entry_t
    oper_control_list[TSN_IEEE802_DOT1Q_SCHED_MAX_NUM_GATE_CONTROL_ENTRIES];
  TSN_ieee802_dot1q_types_rational_grouping_t oper_cycle_time;
  uint32_t oper_cycle_time_extension;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t oper_base_time;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t config_change_time;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t current_time;
} TSN_ieee802_dot1q_sched_gate_oper_parameters_t;
#endif
