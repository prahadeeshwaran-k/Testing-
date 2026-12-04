/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_IEEE802_DOT1Q_TYPES_H
#define TSN_IEEE802_DOT1Q_TYPES_H

#include <stdbool.h>
#include <stdint.h>

/** Port number */
typedef uint32_t TSN_ieee802_dot1q_types_port_number_t;

 /** Traffic class type */
typedef uint8_t TSN_ieee802_dot1q_types_traffic_class_t;

/* Specifies the out facing (True) or in facing (False) side of a port */
typedef bool TSN_direction_t;

typedef struct {
  uint32_t numerator;
  uint32_t denominator;
  uint32_t nanoseconds;  // used internally
} TSN_ieee802_dot1q_types_rational_grouping_t;

typedef struct {
  uint64_t seconds;
  uint32_t nanoseconds;
  uint32_t pad;
} TSN_ieee802_dot1q_types_ptp_time_grouping_t;

#endif
