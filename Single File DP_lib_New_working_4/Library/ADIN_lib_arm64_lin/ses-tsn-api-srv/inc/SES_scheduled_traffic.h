/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_SCHED_TRAFFIC_H_
#define SES_SCHED_TRAFFIC_H_

#include "SES_interface_management.h"

#include "TSN_ieee802_dot1q_bridge.h"
#include "TSN_ieee802_dot1q_sched.h"
#include "TSN_ieee802_dot1q_types.h"

typedef struct {
  uint32_t configChangeError;
  uint32_t transmissionOverrun[TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES];
} SES_qbvStats_t;

// Functions ******************************************************************

/**
 * @brief Get port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get port gate parameters
 */
int32_t SES_QbvGetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p);

/**
 * @brief Set port traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [in]   trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set port traffic class map
 */
int32_t SES_QbvSetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p);

/**
 * @brief Set port queue maximum SDU table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [in]   queueMaxSduTable_p: pointer to queue max. SDU table
 *
 * The queue max SDU value should exclude size of Source Address (6),
 * Destination Address (6) and Frame Check Sequence (4).
 * The value provided should be total frame size - 16
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set queue max. SDU table
 */
int32_t SES_QbvSetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p);

/**
 * @brief Set port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [in]   gateParam_p: pointer to gate parameters
 *
 * @return
 *   - #SES_OK                                  operation succeeded
 *   - #SES_ERROR                               unable to set gate parameters
 *   - #SES_SCHEDULE_TOO_SHORT                  schedule is too short
 *   - #SES_SCHEDULE_TOO_LONG                   schedule is too long
 *   - #SES_CYCLE_EXTENSION_TOO_LONG            cycle time extension is too long
 *   - #SES_CYCLE_TIME_NOT_PRODUCIBLE           cycle time is not an integer
 *                                              multiple of 1 ns
 *   - #SES_GUARD_BAND_INSERTION_UNSUCCESSFUL   guard band insertion has failed.
 *                                              This error is also returned when
 *                                              guard band insertion is tried 
 *                                              on a port without link up.
 *   - #SES_INVALID_BASETIME                    base time is not valid
 *   - #SES_INVALID_CYCLETIME                   cycle time is not valid
 */
int32_t SES_QbvSetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p);

/**
 * @brief Get traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [out]  trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get traffic class map
 */
int32_t SES_QbvGetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p);

/**
 * @brief Get queue max sdu table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [out]  queueMaxSduTable_p: pointer to traffic class map
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get queue max sdu table
 */
int32_t SES_QbvGetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p);

/**
 * @brief Get scheduled traffic statistics for the requested port
 *
 * @param [in]   portNumber: IEEE 802.1Q port number
 * @param [out]  qbvStats_p: pointer to hold scheduled traffic statistics
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get scheduled traffic statistics
 */
int32_t SES_QbvGetStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    SES_qbvStats_t* qbvStats_p);

/**
* @brief Get port gate operational defined in the 'ieee802-dot1q-sched' YANG model
*
* @param [in]   portNumber:  IEEE 802.1Q port number
* @param [out]  gateParam_p: pointer to gate parameters to fill in
*
* @return
*   - #SES_OK      operation succeeded
*   - #SES_ERROR   unable to get port gate parameters
*/
int32_t SES_QbvGetGateOperational(
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p);
  
/**
 * @brief Clear scheduled traffic statistics for the requested port
 *
 * @param [in]   portNumber: IEEE 802.1Q port number
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to clear scheduled traffic statistics
 */
int32_t SES_QbvClearStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber);

/**
 * @brief Get port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   sesId:       ID of target SES device
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get port gate parameters
 */
int32_t SES_MX_QbvGetGateParameters(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p);

/**
 * @brief Set port traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   sesId:             ID of target SES device
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [in]   trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set port traffic class map
 */
int32_t SES_MX_QbvSetTrafficClassMap(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p);

/**
 * @brief Set port queue maximum SDU table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   sesId:              ID of target SES device
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [in]   queueMaxSduTable_p: pointer to queue max. SDU table
 *
 * The queue max SDU value should exclude size of Source Address (6),
 * Destination Address (6) and Frame Check Sequence (4).
 * The value provided should be total frame size - 16
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set queue max. SDU table
 */
int32_t SES_MX_QbvSetQueueMaxSduTable(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p);

/**
 * @brief Set port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   sesId:       ID of target SES device
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [in]   gateParam_p: pointer to gate parameters
 *
 * @return
 *   - #SES_OK                                  operation succeeded
 *   - #SES_ERROR                               unable to set gate parameters
 *   - #SES_SCHEDULE_TOO_SHORT                  schedule is too short
 *   - #SES_SCHEDULE_TOO_LONG                   schedule is too long
 *   - #SES_CYCLE_EXTENSION_TOO_LONG            cycle time extension is too long
 *   - #SES_CYCLE_TIME_NOT_PRODUCIBLE           cycle time is not an integer
 *                                              multiple of 1 ns
 *   - #SES_GUARD_BAND_INSERTION_UNSUCCESSFUL   guard band insertion has failed.
                                                This error is also returned when
                                                guard band insertion is tried 
                                                on a port without link up.
 */
int32_t SES_MX_QbvSetGateParameters(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p);

/**
 * @brief Get traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   sesId:             ID of target SES device
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [out]  trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get traffic class map
 */
int32_t SES_MX_QbvGetTrafficClassMap(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p);

/**
 * @brief Get queue max sdu table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   sesId:              ID of target SES device
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [out]  queueMaxSduTable_p: pointer to traffic class map
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get queue max sdu table
 */
int32_t SES_MX_QbvGetQueueMaxSduTable(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p);

/**
 * @brief Get scheduled traffic statistics for the requested port
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   portNumber: IEEE 802.1Q port number
 * @param [out]  qbvStats_p: pointer to hold scheduled traffic statistics
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get scheduled traffic statistics
 */
int32_t SES_MX_QbvGetStats(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    SES_qbvStats_t *qbvStats_p);

/**
* @brief Get port gate operational defined in the 'ieee802-dot1q-sched' YANG model
*
* @param [in]   sesId: ID of target SES device
* @param [in]   portNumber:  IEEE 802.1Q port number
* @param [out]  gateParam_p: pointer to gate parameters to fill in
*
* @return
*   - #SES_OK      operation succeeded
*   - #SES_ERROR   unable to get port gate parameters
*/
int32_t SES_MX_QbvGetGateOperational(
  sesID_t sesId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p);

/**
 * @brief Clear scheduled traffic statistics for the requested port
 *
 * @param [in]   sesId: ID of target SES device
 * @param [in]   portNumber: IEEE 802.1Q port number
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to clear scheduled traffic statistics
 */
int32_t SES_MX_QbvClearStats(
    sesID_t sesId,
    TSN_ieee802_dot1q_types_port_number_t portNumber);

// End Functions **************************************************************

#endif /* SES_SCHED_TRAFFIC_H_ */
