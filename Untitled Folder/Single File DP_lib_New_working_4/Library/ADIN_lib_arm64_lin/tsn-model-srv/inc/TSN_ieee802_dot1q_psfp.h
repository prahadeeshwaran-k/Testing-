/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_IEEE802_DOT1Q_PSFP_H
#define TSN_IEEE802_DOT1Q_PSFP_H

#include <stdbool.h>
#include <stdint.h>

#include "TSN_ieee802_dot1q_bridge.h"

#define TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES 32
#define TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_INSTANCES 16
#define TSN_IEEE802_DOT1Q_PSFP_MAX_FLOW_METER_INSTANCES 8
#define TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_STATES 4

/*
  From 802.1Qcw-d0-3.pdf:
    48.6.2.6 YANG data scheme definition for the ieee802-dot1q-psfp YANG module

  module: ieee802-dot1q-psfp
         augment /dot1q:bridges/dot1q:bridge/dot1q:component/sfsg:stream-filters/
      sfsg:stream-filter-instance-table/sfsg:filter-specification-list/sfsg:filterspecification:
         +--:(flow-meter-ref)
            +--rw flow-meter-ref? psfp:flow-meter-ref-type
            augment /dot1q:bridges/dot1q:bridge/dot1q:component/sfsg:stream-filters/
      sfsg:stream-filter-instance-table:
         +--ro matching-frames-count?         yang:counter64
         +--ro passing-frames-count?          yang:counter64
         +--ro not-passing-frames-count?      yang:counter64
         +--ro red-frames-count?              yang:counter64
         +--ro passing-sdu-count?             yang:counter64
         +--ro not-passing-sdu-count?         yang:counter64
       augment /dot1q:bridges/dot1q:bridge/dot1q:component/sfsg:stream-gates:
         +--ro supported-list-max? uint32
          augment /dot1q:bridges/dot1q:bridge/dot1q:component/sfsg:stream-gates/
      sfsg:stream-gate-instance-table:
         +--ro oper-gate-states?              sfsg:gate-state-value-type
         +--rw oper-ipv?                      sfsg:ipv-type
         +--rw admin-control-list-length?     uint32
         +--ro oper-control-list-length?      uint32
         +--rw admin-control-list* [index]
         | +--rw index                        uint32
         | +--rw operation-name               identityref
         | +--rw sgi-parameters
         |   +--rw gate-state-value             sfsg:gate-state-value-type
         |   +--rw ipv-value                    sfsg:ipv-type
         |   +--rw time-interval-value          uint32
         |   +--rw interval-octet-max?          uint32
         +--ro oper-control-list* [index]
         | +--ro index                        uint32
         | +--ro operation-name               identityref
         | +--ro sgi-parameters
         |   +--ro gate-state-value             sfsg:gate-state-value-type
         |   +--ro ipv-value                    sfsg:ipv-type
         |   +--ro time-interval-value          uint32
         |   +--ro interval-octet-max?          uint32
         +--rw admin-cycle-time
         | +--rw numerator?                   uint32
         | +--rw denominator?                 uint32
         +--ro oper-cycle-time
         | +--ro numerator?                   uint32
         | +--ro denominator?                 uint32
         +--rw admin-cycle-time-extension?    uint32
         +--ro oper-cycle-time-extension?     uint32
         +--rw admin-base-time
         | +--rw seconds?                     uint64
         | +--rw nanoseconds?                 uint32
         +--ro oper-base-time
         | +--ro seconds?                     uint64
         | +--ro nanoseconds?                 uint32
         +--rw config-change?                 boolean
         +--ro config-change-time
         | +--ro seconds?                     uint64
         | +--ro nanoseconds?                 uint32
         +--ro tick-granularity?              uint32
         +--ro current-time
         | +--ro seconds?                     uint64
         | +--ro nanoseconds?                 uint32
         +--ro config-pending?                         boolean
         +--ro config-change-error?                    yang:counter64
         +--rw gate-closed-due-to-invalid-rx-enable?   boolean
         +--rw gate-closed-due-to-invalid-rx?          boolean
         +--rw gate-closed-due-octets-exceeded-enable? boolean
         +--rw gate-closed-due-octets-exceeded?        boolean
       augment /dot1q:bridges/dot1q:bridge/dot1q:component:
         +--rw flow-meters
           +--rw flow-meter-instance-table* [flow-meter-instance-id]
           | +--rw flow-meter-instance-id        uint32
           | +--rw committed-information-rate    uint64
           | +--rw committed-burst-size          uint32
           | +--rw excess-information-rate       uint64
           | +--rw excess-burst-size             uint32
           | +--rw coupling-flag                 enumeration
           | +--rw color-mode                    enumeration
           | +--rw drop-on-yellow                boolean
           | +--rw mark-all-frames-red-enable?   boolean
           | +--ro mark-all-frames-red?          boolean
           +--ro max-flow-meter-instances?       uint32
*/


typedef uint8_t stream_gate_ref_t;
typedef uint8_t flow_meter_ref_t;

/** @struct TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t
 *  @brief This structure is for configuring stream filters
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::stream_filter_instance_id
 *  Stream Filter to configure, 0 - TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_FILTER_INSTANCES-1
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::stream_handle_spec
 *  Stream ID that will be filtered
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::priority_spec_type
 *  Priority value that is filtered
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::max_sdu_size
 *  Maximum SDU accepted by the filter
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::stream_blocked_due_to_oversize_frame_enabled
 *  Enable the stream to be blocked if the size of a frame exceeds max SDU
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::stream_blocked_due_to_oversize_frame
 *  Stream filter blocked status due to frame exceeding max SDU
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::stream_gate_ref
 *  Stream Gate to apply 
 *  @var TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t::flow_meter_ref
 *  Flow Meter to apply
 */
typedef struct{
  uint32_t stream_filter_instance_id;
  struct {
    uint32_t stream_handle;
  } stream_handle_spec;
  struct{
    uint32_t priority_spec;
  }priority_spec_type;
  uint32_t max_sdu_size;
  bool stream_blocked_due_to_oversize_frame_enabled;
  bool  stream_blocked_due_to_oversize_frame;
  stream_gate_ref_t stream_gate_ref;
  flow_meter_ref_t flow_meter_ref;
}TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t;

typedef uint8_t (TSN_ieee802_dot1q_psfp_gate_state_value_t);
typedef uint8_t (TSN_ieee802_dot1q_psfp_ipv_spec_t);

/** @struct TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t
 *  @brief This substructure is for configuring the timing control of stream gates
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t::operation_name
 *  Scheduling operation
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t::time_interval_value
 *  Time interval in nanoseconds
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t::interval_octet_max
 *  Maximum value for frame size per stream gate
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t::gate_state_value
 *  The bits of this octet represent the gate states for the corresponding
 *  traffic classes. The most-significant bit corresponds to traffic class 7,
 *  the least-significant bit to traffic class 0. Value 0 indicates closed and 1
 *  indicates open.
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t::ipv_spec
 *  Value for internal priority vector change for the stream gate
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t::octet_interval_enable
 *  Enable use of interval octet maximum (IOM) and interval octet left (IOL)
 */
typedef struct {
  uint32_t time_interval_value;
  uint32_t interval_octet_max;
  TSN_ieee802_dot1q_psfp_gate_state_value_t gate_state_value;
  TSN_ieee802_dot1q_psfp_ipv_spec_t ipv_spec;
  bool octet_interval_enable;
  uint8_t pad;
} TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t;

/** @struct TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t
 *  @brief This structure is for configuring all stream gates in the system
 *  @note Cycle times that do not share a least common denominator with 
 *  scheduled traffic will be rejected
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::stream_gate_instance_id
 *  Stream Gate to configure, 0 - TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_INSTANCES-1
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::gate_enabled
 *  Enabled/Disabled state of stream gates
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::config_change
 *  Signals the start of a configuration change when it is set to true
 *  indicating that the administrative parameters are ready to be synced to
 *  operational parameters.
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::gate_closed_due_to_invalid_rx_enable
 *  Close gate based on Rx port state enable
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::gate_closed_due_to_invalid_rx
 *  Close gate based on Rx poort state status
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::gate_closed_due_to_octets_exceeded_enable
 *  Close gate based on interval octet left value exceeded enable
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::gate_closed_due_to_octets_exceeded
 *  Close gate based on interval octet left value exceeded status
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_gate_states
 *  The bits of this octet represent the administrative gate states for the
 *  corresponding traffic classes. The most-significant bit corresponds to
 *  traffic class 7, the least-significant bit to traffic class 0. Value 0
 *  indicates closed and 1 indicates open. These are effectively the gate states
 *  when the stream gates are disabled.
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_ipv
 *  Administrative internal priority vector
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_control_list_length
 *  Length of administrative gate control list for the port
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_control_list
 *  Administrative gate control list for the port
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_cycle_time
 *  Administrative cycle time in seconds. The ratio between numerator and
 *  denominator gives the administrative cycle time in seconds.
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_cycle_time_extension
 *  The maximum amount of time in nanoseconds by which the gating cycle is
 *  permitted to be extended when a new cycle configuration is being installed.
 *  This is the administrative value.
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::admin_base_time
 *  The administrative value of the base time at which gating cycles begin,
 *  expressed as an IEEE 1588 precision time protocol (PTP) timescale.
 */
typedef struct {
  uint32_t stream_gate_instance_id;
  bool gate_enable;
  bool config_change;
  bool gate_closed_due_to_invalid_rx_enable;
  bool gate_closed_due_to_invalid_rx;
  bool gate_closed_due_to_octets_exceeded_enable;
  bool gate_closed_due_to_octets_exceeded;
  TSN_ieee802_dot1q_psfp_gate_state_value_t admin_gate_states;
  TSN_ieee802_dot1q_psfp_ipv_spec_t admin_ipv;
  uint32_t admin_control_list_length;
  TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t
    admin_control_list[TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_STATES];
  TSN_ieee802_dot1q_types_rational_grouping_t admin_cycle_time;
  uint32_t admin_cycle_time_extension;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t admin_base_time;

} TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t;

/** @struct TSN_ieee802_dot1q_stream_gate_oper_parameters_t
 *  @brief This structure is used to hold gate operational
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::config_pending
 *  Signals the a configuration pending when it is set to true
 *  indicating that the config parameters are waiting to be synced to
 *  operational parameters.
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::oper_gate_states
 *  The bits of this octet represent the operational gate states for the
 *  corresponding traffic classes. The most-significant bit corresponds to
 *  traffic class 7, the least-significant bit to traffic class 0. Value 0
 *  indicates closed and 1 indicates open. These are effectively the gate states
 *  when Scheduled Traffic is disabled.
 *  @var TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t::oper_ipv
 *  Operation internal priority vector
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::pad
 *  Reserved (Padding bytes)
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::oper_control_list
 *  Operational gate control list for the port
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::oper_cycle_time
 *  Operational cycle time in seconds. The ratio between numerator and
 *  denominator gives the operational cycle time in seconds.
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::oper_cycle_time_extension
 *  The maximum amount of time in nanoseconds by which the gating cycle is
 *  permitted to be extended when a new cycle configuration is being installed.
 *  This is the operational value.
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::oper_base_time
 *  The operational value of the base time at which gating cycles begin,
 *  expressed as an IEEE 1588 precision time protocol (PTP) timescale.
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::config_change_time
 *  The time at which the next configuration change is scheduled to occur
 *  @var TSN_ieee802_dot1q_stream_gate_oper_parameters_t::current_time
 *  Current time
 */
typedef struct {
  bool config_pending;
  uint8_t oper_gate_states;
  TSN_ieee802_dot1q_psfp_ipv_spec_t oper_ipv;
  uint8_t pad;
  uint32_t tick_granularity;
  uint32_t max_stream_gateinstance;
  uint32_t oper_control_list_length;
  TSN_ieee802_dot1q_psfp_stream_gate_control_entry_t
    oper_control_list[TSN_IEEE802_DOT1Q_PSFP_MAX_STREAM_GATE_STATES];
  TSN_ieee802_dot1q_types_rational_grouping_t oper_cycle_time;
  uint32_t oper_cycle_time_extension;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t oper_base_time;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t config_change_time;
  TSN_ieee802_dot1q_types_ptp_time_grouping_t current_time;
  uint64_t config_change_error;
} TSN_ieee802_dot1q_stream_gate_oper_parameters_t;

/** @struct TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t
 *  @brief This substructure is for configuring individual flow meter control
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::flow_meter_instance_id
 *  Flow Meter to configure, 0 - TSN_IEEE802_DOT1Q_PSFP_MAX_FLOW_METER_INSTANCES-1
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::committed_information_rate
 *  Rate at which tokens are added to commit bucket
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::comitted_burst_size
 *  Maximum capacity of commit bucket
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::excess_information_rate
 *  Rate of token addition to excess bucket
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::excess_burst_size
 *  Maximum capacity of excess bucket
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::commit_bucket_tokens
 *  Number of tokens in commit bucket
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::excess_bucket_tokens
 *  Number of tokens in excess bucket
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::coupling_flag
 *  Indicates whether excess bucket tokens can be used when frame size exceeds
 *  commit bucket 
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::color_mode
 *  Indicates if meter should be color aware or color blind
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::drop_on_yellow
 *  Indicates if flow meter should forward or discard yellow frames
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::mark_all_frames_red_enable
 *  Enable mark all incoming frames red
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::mark_all_frames_red
 *  Mark all incoming frames red
 *  @var TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t::service_frame_color
 *  Indicate whether to ignore incoming frame color or not
 */
typedef struct {
  uint32_t flow_meter_instance_id;
  uint16_t committed_information_rate;
  uint16_t comitted_burst_size;
  uint16_t excess_information_rate;
  uint16_t excess_burst_size;
  uint16_t commit_bucket_tokens;
  uint16_t excess_bucket_tokens;
  uint16_t coupling_flag; 
  uint16_t color_mode;
  uint16_t service_frame_color;
  bool drop_on_yellow;
  bool mark_all_frames_red_enable;
  bool mark_all_frames_red;
} TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t;

/** @struct TSN_ieee802_dot1q_psfp_flow_meter_t
*  @brief This structure is for configuring all flow meters in the system
*  @var TSN_ieee802_dot1q_psfp_flow_meter_t::max_flow_meter_instances
*  Maximum number of flow meters
*  @var TSN_ieee802_dot1q_psfp_flow_meter_t::flow_meter
*  List of configurations per flow meter
*/
typedef struct {
  uint32_t max_flow_meter_instances;
  TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t
    flow_meter[TSN_IEEE802_DOT1Q_PSFP_MAX_FLOW_METER_INSTANCES];
} TSN_ieee802_dot1q_psfp_flow_meter_t;


#endif
