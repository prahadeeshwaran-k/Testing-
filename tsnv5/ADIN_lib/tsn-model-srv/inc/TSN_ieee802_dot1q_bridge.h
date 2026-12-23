/*
 * Copyright (c) 2020 - 2022 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

#ifndef TSN_IEEE802_DOT1Q_BRIDGE_H
#define TSN_IEEE802_DOT1Q_BRIDGE_H

#include "TSN_ieee802_dot1q_types.h"

/** This defines the maximum number of traffic classes allowed */
#define TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES  8

/** @struct TSN_ieee802_dot1q_bridge_traffic_class_map_t
 *  @brief This structure is used to hold traffic class map
 *  @var TSN_ieee802_dot1q_bridge_traffic_class_map_t::traffic_class 
 *  Traffic classes with priorities mapped to the index of the array
 *  Ex:- traffic_class[5] = 2 Traffic Class for Priority 5 is set to 2
 */
typedef struct {
  TSN_ieee802_dot1q_types_traffic_class_t
    traffic_class[TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES];
} TSN_ieee802_dot1q_bridge_traffic_class_map_t;

#endif
