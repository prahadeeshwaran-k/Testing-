/*
 * Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_PTP_H
#define TSN_PTP_H

#include <stdint.h>
#include <stdbool.h>

#include "TSN_ietf_yang_types.h"

/* Define the max length of path trace*/
#define TSN_PTP_MAX_PATH_TRACE_LEN 63

/* The maximum number of PTP instances supported */
#define TSN_PTP_MAX_NUM_PTP_INSTANCES 4

/* The maximum number of PTP ports supported per instance */
#define TSN_PTP_MAX_NUM_PTP_PORTS 6

typedef uint8_t TSN_ptp_clock_identity_t[8];

typedef uint8_t TSN_ptp_address_field_t[6];

typedef int64_t TSN_ptp_time_interval_t;

typedef int8_t TSN_ptp_scaled_ns_t[12];
typedef uint8_t TSN_ptp_uscaled_ns_t[12];
typedef double TSN_ptp_float64_t;

typedef enum {
  TSN_ptp_instance_type_oc, //Ordinary Clock
  TSN_ptp_instance_type_bc, //Boundary Clock
  TSN_ptp_instance_type_p2p_tc, //Peer-to-peer Transparent Clock
  TSN_ptp_instance_type_e2e_tc, //End-to-end Transparent clock
  TSN_ptp_instance_type_ptp_relay, //PTP Relay Instance (End Instance if only 1 PTP Port)

  TSN_ptp_instance_type_last = 0x7FFFFFFF
} TSN_ptp_instance_type_t;

typedef enum {
  TSN_ptp_cc_primary_sync = 6,
  TSN_ptp_cc_primary_sync_lost = 7,
  TSN_ptp_cc_application_specific_sync = 13,
  TSN_ptp_cc_application_specific_sync_lost = 14,
  TSN_ptp_cc_primary_sync_alternative_a = 52,
  TSN_ptp_cc_application_specific_alternative_a = 58,
  TSN_ptp_cc_primary_sync_alternative_b = 187,
  TSN_ptp_cc_application_specific_alternative_b = 193,
  TSN_ptp_cc_default = 248,
  TSN_ptp_cc_slave_only = 255,

  TSN_ptp_cc_last = 0x7FFFFFFF
} TSN_ptp_clock_class_t;

typedef enum {
  TSN_ptp_ca_time_accurate_to_1000_fs = 0x17,
  TSN_ptp_ca_time_accurate_to_2500_fs = 0x18,
  TSN_ptp_ca_time_accurate_to_10_ps = 0x19,
  TSN_ptp_ca_time_accurate_to_25_ps = 0x1A,
  TSN_ptp_ca_time_accurate_to_100_ps = 0x1B,
  TSN_ptp_ca_time_accurate_to_250_ps = 0x1C,
  TSN_ptp_ca_time_accurate_to_1000_ps = 0X1D,
  TSN_ptp_ca_time_accurate_to_2500_ps = 0x1E,
  TSN_ptp_ca_time_accurate_to_10_ns = 0x1F,
  TSN_ptp_ca_time_accurate_to_25_ns = 0x20,
  TSN_ptp_ca_time_accurate_to_100_ns = 0x21,
  TSN_ptp_ca_time_accurate_to_250_ns = 0x22,
  TSN_ptp_ca_time_accurate_to_1000_ns = 0x23,
  TSN_ptp_ca_time_accurate_to_2500_ns = 0x24,
  TSN_ptp_ca_time_accurate_to_10_us = 0x25,
  TSN_ptp_ca_time_accurate_to_25_us = 0x26,
  TSN_ptp_ca_time_accurate_to_100_us = 0x27,
  TSN_ptp_ca_time_accurate_to_250_us = 0x28,
  TSN_ptp_ca_time_accurate_to_1000_us = 0x29,
  TSN_ptp_ca_time_accurate_to_2500_us = 0x2A,
  TSN_ptp_ca_time_accurate_to_10_ms = 0x2B,
  TSN_ptp_ca_time_accurate_to_25_ms = 0x2C,
  TSN_ptp_ca_time_accurate_to_100_ms = 0x2D,
  TSN_ptp_ca_time_accurate_to_250_ms = 0x2E,
  TSN_ptp_ca_time_accurate_to_1_s = 0x2F,
  TSN_ptp_ca_time_accurate_to_10_s = 0x30,
  TSN_ptp_ca_time_accurate_to_gt_10_s = 0x31,

  TSN_ptp_ca_last = 0x7FFFFFFF
} TSN_ptp_clock_accuracy_t;

typedef enum {
  TSN_ptp_time_source_atomic_clock = 0x10,
  TSN_ptp_time_source_gnss = 0x20,
  TSN_ptp_time_source_terrestrial_radio = 0x30,
  TSN_ptp_time_source_serial_time_code = 0x39,
  TSN_ptp_time_source_ptp = 0x40,
  TSN_ptp_time_source_ntp = 0x50,
  TSN_ptp_time_source_hand_set = 0x60,
  TSN_ptp_time_source_other = 0x90,
  TSN_ptp_time_source_internal_oscillator = 0xA0,

  TSN_ptp_time_source_last = 0x7FFFFFFF
} TSN_ptp_time_source_t;

typedef enum {
  TSN_ptp_network_protocol_udp_ipv4 = 0x0001,
  TSN_ptp_network_protocol_udp_ipv6 = 0x0002,
  TSN_ptp_network_protocol_ieee802_3 = 0x0003,
  TSN_ptp_network_protocol_devicenet = 0x0004,
  TSN_ptp_network_protocol_controlnet = 0x0005,
  TSN_ptp_network_protocol_profinet = 0x0006,
  TSN_ptp_network_protocol_otn = 0x0007,
  TSN_ptp_network_protocol_unknown = 0xFFFE,

  TSN_ptp_network_protocol_last = 0x7FFFFFFF
} TSN_ptp_network_protocol_t;

typedef enum {
  TSN_ptp_port_state_initializing = 1,
  TSN_ptp_port_state_faulty = 2,
  TSN_ptp_port_state_disabled = 3,
  TSN_ptp_port_state_listening = 4,
  TSN_ptp_port_state_pre_master = 5,
  TSN_ptp_port_state_master = 6,
  TSN_ptp_port_state_passive = 7,
  TSN_ptp_port_state_uncalibrated = 8,
  TSN_ptp_port_state_slave = 9,

  TSN_ptp_port_state_last = 0x7FFFFFFF
} TSN_ptp_port_state_t;

typedef enum {
  TSN_ptp_delay_mechanism_e2e = 1,
  TSN_ptp_delay_mechanism_p2p = 2,
  TSN_ptp_delay_mechanism_common_p2p = 3,
  TSN_ptp_delay_mechanism_special = 4,
  TSN_ptp_delay_mechanism_no_mechanism = 254,

  TSN_ptp_delay_mechanism_last = 0x7FFFFFFF
} TSN_ptp_delay_mechanism_t;

typedef enum{
    ptp_ethernet = 0,
    ptp_udp_ipv4,
    ptp_udp_ipv6,

    ptp_transport_type_last = 0x7FFFFFFF
  }TSN_ptp_transport_type_t;

typedef struct {
  uint64_t seconds;
  uint32_t nanoseconds;
  uint8_t pad[4];
} TSN_ptp_timestamp_t;

typedef struct {
  TSN_ptp_network_protocol_t network_protocol;
  uint16_t address_length;
  TSN_ptp_address_field_t address_field;
} TSN_ptp_port_address_t;

typedef struct {
  TSN_ptp_clock_identity_t clock_identity;
  uint16_t port_number;
  uint8_t pad[2];
} TSN_ptp_port_identity_t;

/**
 * Some of the data set members specified by e.g. IEEE Std 1588-2019 and
 * IEEE Std 802.1AS-2020 should be user-configurable, at least on PTP Instance
 * creation, but since they're static members (1588) or read-only (AS) no
 * standard mechanism allows management to configure their values. It's left to
 * the vendor implementing the standard to provide a mechanism to do so.
 *
 * These vendor-specific data sets allows the user to configure necessary
 * static/read-only members of other standard data sets when creating a
 * PTP Instance or initializing a Common Service.
 */
typedef struct {
  /**
   * User should provide a Clock Identity for the PTP Instance conforming to
   * 7.5.2.2 in IEEE Std 1588-2019.
   *
   * A common scheme is to let:
   * clock_identity = {mac0, mac1, mac2, mac3, mac4, mac5, x0, x1}
   *
   * Where mac0-5 is a NUI-48 associated with the time-aware system (not a
   * Link Port), with mac0 being the most significant byte and mac0-5, x0, x1
   * chosen to satisfy the uniqueness property of 7.5.2.2.1 in
   * IEEE Std 1588-2019.
   */
  TSN_ptp_clock_identity_t clock_identity;
  TSN_ptp_transport_type_t transport_type;
  uint32_t clock_number;
  uint8_t domain_number;
  uint8_t ptp_ipv4_src_address[4]; //Note: This is implementation specific and not part of the standard
  uint8_t pad[3];
} TSN_ptp_init_instance_ds_t;

typedef struct {
  /**
  * User should provide a Clock Identity for the Common Mean Link Delay Service
  * (CMLDS) conforming to 7.5.2.2 in IEEE Std 1588-2019.
  *
  * A common scheme is to let:
  * clock_identity = {mac0, mac1, mac2, mac3, mac4, mac5, x0, x1}
  *
  * Where mac0-5 is a NUI-48 associated with the time-aware system (not a
  * Link Port), with mac0 being the most significant byte and mac0-5, x0, x1
  * chosen to satisfy the uniqueness property of 7.5.2.2.1 in
  * IEEE Std 1588-2019.
  */
  TSN_ptp_clock_identity_t clock_identity;
} TSN_ptp_init_cmlds_ds_t;

typedef struct {
  TSN_ptp_clock_identity_t clock_identity; //config false
  TSN_ptp_timestamp_t current_time;
  struct {
    TSN_ptp_clock_class_t clock_class;
    TSN_ptp_clock_accuracy_t clock_accuracy;
    uint16_t offset_scaled_log_variance;
    uint8_t pad[2];
  } clock_quality;
  TSN_ptp_instance_type_t instance_type;
  TSN_ptp_time_source_t time_source; //config false
  uint8_t priority1;
  uint8_t priority2;
  uint8_t domain_number;
  uint8_t max_steps_removed;
  uint16_t sdo_id;
  uint16_t number_ports; //config false
  int16_t current_utc_offset; //config false
  bool two_step_flag; //config false
  bool slave_only;
  bool instance_enable;
  bool external_port_config_enable;
  bool gm_capable; //config false
  bool current_utc_offset_valid; //config false
  bool leap59; //config false
  bool leap61; //config false
  bool time_traceable; //config false
  bool frequency_traceable; //config false
  bool ptp_timescale; //config false
  uint8_t pad1[3];
} TSN_ptp_default_ds_t;

typedef struct {
  uint16_t steps_removed; //config false
  uint16_t gm_timebase_indicator; //config false
  TSN_ptp_time_interval_t offset_from_master; //config false
  TSN_ptp_time_interval_t mean_delay; //config false
  TSN_ptp_time_interval_t mean_path_delay; //config false
  TSN_ptp_scaled_ns_t last_gm_phase_change; //config false
  TSN_ietf_counter32_t gm_change_count; //config false
  TSN_ietf_timestamp_t time_of_last_gm_change; //config false
  TSN_ietf_timestamp_t time_of_last_phase_change; //config false
  TSN_ietf_timestamp_t time_of_last_freq_change; //config false
  TSN_ptp_float64_t last_gm_freq_change; //config false
  bool synchronization_uncertain; //config false
} TSN_ptp_current_ds_t;

typedef struct {
  bool parent_stats; //config false
  bool synchronization_uncertain; //config false
  uint8_t grandmaster_priority1; //config false
  uint8_t grandmaster_priority2; //config false
  uint16_t observed_parent_offset_scaled_log_variance; //config false
  int32_t observed_parent_clock_phase_change_rate; //config false
  int32_t cumulative_rate_ratio; //config false
  TSN_ptp_port_identity_t parent_port_identity; //config false
  TSN_ptp_clock_identity_t grandmaster_identity; //config false
  struct {
    TSN_ptp_clock_class_t clock_class;
    TSN_ptp_clock_accuracy_t clock_accuracy;
    uint16_t offset_scaled_log_variance;
  } grandmaster_clock_quality; //config false
  TSN_ptp_port_address_t protocol_address;
} TSN_ptp_parent_ds_t;

typedef struct {
  int16_t current_utc_offset;
  TSN_ptp_time_source_t time_source;
  bool current_utc_offset_valid;
  bool leap59;
  bool leap61;
  bool time_traceable;
  bool frequency_traceable;
  bool ptp_timescale;
} TSN_ptp_time_properties_ds_t;

typedef struct {
  TSN_ptp_clock_identity_t path_trace[TSN_PTP_MAX_PATH_TRACE_LEN]; //config false
  bool enable;
  uint16_t path_trace_length; //config false
} TSN_ptp_path_trace_ds_t;

typedef struct {
  TSN_ptp_port_identity_t port_identity; //config false
  TSN_ptp_port_state_t port_state; //config false
  TSN_ptp_delay_mechanism_t delay_mechanism;
  int32_t neighbor_rate_ratio; //config false
  TSN_ptp_time_interval_t mean_link_delay; //config false
  TSN_ptp_time_interval_t delay_asymmetry;
  TSN_ptp_time_interval_t mean_link_delay_thresh;
  TSN_ptp_float64_t nup;
  TSN_ptp_float64_t ndown;
  uint64_t pdelay_truncated_timestamps[4]; //config false
  TSN_ptp_uscaled_ns_t sync_receipt_timeout_interval; //config false
  uint8_t announce_receipt_timeout;
  uint8_t version_number;
  uint8_t minor_version_number;
  uint8_t sync_receipt_timeout;
  uint8_t allowed_lost_responses;
  uint8_t allowed_faults;
  uint8_t gptp_cap_receipt_timeout;
  int8_t log_min_delay_req_interval;
  int8_t log_announce_interval;
  int8_t log_sync_interval;
  int8_t log_min_pdelay_req_interval;
  int8_t initial_log_announce_interval;
  int8_t current_log_annouce_interval; //config false
  int8_t initial_log_sync_interval;
  int8_t current_log_sync_interval; //config false
  int8_t initial_log_pdelay_req_interval;
  int8_t current_log_pdelay_req_interval; //config false
  int8_t mgt_log_pdelay_req_interval;
  int8_t initial_log_gptp_cap_interval;
  int8_t current_log_gptp_cap_interval; //config false
  int8_t mgt_log_gptp_cap_interval;
  int8_t initial_compute_rate_ratio;
  int8_t current_compute_rate_ratio; //config false
  int8_t mgt_compute_rate_ratio;
  int8_t initial_compute_mean_link_delay;
  int8_t current_compute_mean_link_delay; //config false
  int8_t mgt_compute_mean_link_delay;
  int8_t initial_one_step_tx_oper;
  int8_t current_one_step_tx_oper; //config false
  int8_t mgt_one_step_tx_oper;
  bool port_enable;
  bool master_only;
  bool is_measuring_delay; //config false
  bool as_capable; //config false
  bool use_mgt_log_announce_interval;
  bool use_mgt_log_sync_interval;
  bool use_mgt_log_pdelay_req_interval;
  bool use_mgt_log_gptp_cap_interval;
  bool use_mgt_compute_rate_ratio;
  bool use_mgt_compute_mean_link_delay;
  bool one_step_tx_oper; //config false
  bool one_step_receive; //config false
  bool one_step_transmit; //config false
  bool use_mgt_one_step_tx_oper;
  bool sync_locked; //config false
  uint8_t pad[3];
} TSN_ptp_port_ds_t;

typedef struct {
  TSN_ptp_time_interval_t egress_latency;
  TSN_ptp_time_interval_t ingress_latency;
} TSN_ptp_timestamp_correction_port_ds_t;

typedef struct {
  uint8_t profile_identifier[6]; //config false
  TSN_ptp_port_address_t protocol_address; //config false
} TSN_ptp_description_port_ds_t;

typedef struct {
  TSN_ietf_counter32_t rx_sync_count; //all are config false
  TSN_ietf_counter32_t rx_one_step_sync_count;
  TSN_ietf_counter32_t rx_follow_up_count;
  TSN_ietf_counter32_t rx_pdelay_req_count;
  TSN_ietf_counter32_t rx_pdelay_resp_count;
  TSN_ietf_counter32_t rx_pdelay_resp_follow_up_count;
  TSN_ietf_counter32_t rx_announce_count;
  TSN_ietf_counter32_t rx_packet_discard_count;
  TSN_ietf_counter32_t sync_receipt_timeout_count;
  TSN_ietf_counter32_t announce_receipt_timeout_count;
  TSN_ietf_counter32_t pdelay_allowed_lost_exceeded_count;
  TSN_ietf_counter32_t tx_sync_count;
  TSN_ietf_counter32_t tx_one_step_sync_count;
  TSN_ietf_counter32_t tx_follow_up_count;
  TSN_ietf_counter32_t tx_pdelay_req_count;
  TSN_ietf_counter32_t tx_pdelay_resp_count;
  TSN_ietf_counter32_t tx_pdelay_resp_follow_up_count;
  TSN_ietf_counter32_t tx_announce_count;
} TSN_ptp_port_statistics_ds_t;

typedef struct {
  TSN_ptp_port_state_t desired_state;
} TSN_ptp_external_port_config_port_ds_t;

typedef struct {
  uint16_t cmlds_link_port_port_number; //config false
} TSN_ptp_common_services_port_ds_t;

typedef struct {
  TSN_ptp_clock_identity_t clock_identity; //config false
  uint16_t number_link_ports; // config false
} TSN_ptp_cmlds_default_ds_t;

typedef struct {
  TSN_ptp_port_identity_t port_identity; //config false
  uint8_t pad[4];
  TSN_ptp_time_interval_t mean_link_delay; //config false
  TSN_ptp_time_interval_t delay_asymmetry;
  TSN_ptp_time_interval_t mean_link_delay_thresh;
  uint64_t pdelay_truncated_timestamps[4]; //config false
  uint8_t domain_number; //config false
  uint8_t version_number;
  uint8_t minor_version_number;
  uint8_t allowed_lost_responses;
  uint8_t allowed_faults;
  int8_t log_min_pdelay_req_interval;
  int8_t initial_log_pdelay_req_interval;
  int8_t current_log_pdelay_req_interval; //config false
  int8_t mgt_log_pdelay_req_interval;
  int8_t initial_compute_rate_ratio;
  int8_t current_compute_rate_ratio; //config false
  int8_t mgt_compute_rate_ratio;
  int8_t initial_compute_mean_link_delay;
  int8_t current_compute_mean_link_delay; //config false
  int8_t mgt_compute_mean_link_delay;
  uint8_t pad1[1];
  int32_t scaled_neighbor_rate_ratio; //config false
  bool service_measurement_valid; //config false
  bool cmlds_link_port_enabled; //config false
  bool is_measuring_delay; //config false
  bool as_capable_across_domains; //config false
  bool use_mgt_log_pdelay_req_interval;
  bool use_mgt_compute_rate_ratio;
  bool use_mgt_compute_mean_link_delay;
  uint8_t pad2[1];
  uint32_t egress_latency;
  uint32_t ingress_latency;
  TSN_ptp_transport_type_t transport_type; // Transport mechanism: ethernet, udpIpv4, udpIpv6
  uint8_t ptp_ipv4_src_address[4]; // IPv4 source address for UDP transport
} TSN_ptp_cmlds_link_port_ds_t;

typedef struct {
  TSN_ietf_counter32_t rx_pdelay_req_count; //all config false
  TSN_ietf_counter32_t rx_pdelay_resp_count;
  TSN_ietf_counter32_t rx_pdelay_resp_follow_up_count;
  TSN_ietf_counter32_t rx_packet_discard_count;
  TSN_ietf_counter32_t pdelay_allowed_lost_exceeded_count;
  TSN_ietf_counter32_t tx_pdelay_req_count;
  TSN_ietf_counter32_t tx_pdelay_resp_count;
  TSN_ietf_counter32_t tx_pdelay_resp_follow_up_count;
} TSN_ptp_cmlds_link_port_statistics_ds_t;

typedef struct {
  bool enabled;
} TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t;

#endif
