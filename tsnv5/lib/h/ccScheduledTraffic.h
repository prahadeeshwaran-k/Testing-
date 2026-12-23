/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_SCHEDULED_TRAFFIC_H
#define CC_SCHEDULED_TRAFFIC_H

#include "ccInterfaceManagement.h"

#include "tsnIEEE802Dot1qBridge.h"
#include "tsnIEEE802Dot1qSched.h"
#include "tsnIEEE802Dot1qTypes.h"

typedef struct {
  uint32_t configChangeError;
  uint32_t transmissionOverrun[TSN_IEEE802_DOT1Q_BRIDGE_MAX_NUM_TRAFFIC_CLASSES];
} CC_qbvStats_t;

// Functions ******************************************************************

/**
 * @brief Get port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get port gate parameters
 */
int32_t CCQbvGetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p);

/**
 * @brief Set port traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [in]   trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set port traffic class map
 */
int32_t CCQbvSetTrafficClassMap(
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
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set queue max. SDU table
 */
int32_t CCQbvSetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p);

/**
 * @brief Set port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [in]   gateParam_p: pointer to gate parameters
 *
 * @return
 *   - #CCOK                                  operation succeeded
 *   - #CCERROR                               unable to set gate parameters
 *   - #CCSCHEDULETOOSHORT                  schedule is too short
 *   - #CCSCHEDULETOOLONG                   schedule is too long
 *   - #CCCYCLEEXTENSIONTOOLONG            cycle time extension is too long
 *   - #CCCYCLETIMENOTPRODUCIBLE           cycle time is not an integer
 *                                              multiple of 1 ns
 *   - #CCGUARDBANDINSERTIONUNSUCCESSFUL   guard band insertion has failed.
 *                                              This error is also returned when
 *                                              guard band insertion is tried 
 *                                              on a port without link up.
 *   - #CCINVALIDBASETIME                    base time is not valid
 *   - #CCINVALIDCYCLETIME                   cycle time is not valid
 */
int32_t CCQbvSetGateParameters(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t* gateParam_p);

/**
 * @brief Get traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [out]  trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get traffic class map
 */
int32_t CCQbvGetTrafficClassMap(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t* trafficClassMap_p);

/**
 * @brief Get queue max sdu table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [out]  queueMaxSduTable_p: pointer to traffic class map
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get queue max sdu table
 */
int32_t CCQbvGetQueueMaxSduTable(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t* queueMaxSduTable_p);

/**
 * @brief Get scheduled traffic statistics for the requested port
 *
 * @param [in]   portNumber: IEEE 802.1Q port number
 * @param [out]  qbvStats_p: pointer to hold scheduled traffic statistics
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get scheduled traffic statistics
 */
int32_t CCQbvGetStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    CC_qbvStats_t* qbvStats_p);

/**
* @brief Get port gate operational defined in the 'ieee802-dot1q-sched' YANG model
*
* @param [in]   portNumber:  IEEE 802.1Q port number
* @param [out]  gateParam_p: pointer to gate parameters to fill in
*
* @return
*   - #CCOK      operation succeeded
*   - #CCERROR   unable to get port gate parameters
*/
int32_t CCQbvGetGateOperational(
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p);
  
/**
 * @brief Clear scheduled traffic statistics for the requested port
 *
 * @param [in]   portNumber: IEEE 802.1Q port number
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to clear scheduled traffic statistics
 */
int32_t CCQbvClearStats(
    TSN_ieee802_dot1q_types_port_number_t portNumber);

/**
 * @brief Get port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   ccId:       ID of target SES device
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get port gate parameters
 */
int32_t CCMxQbvGetGateParameters(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p);

/**
 * @brief Set port traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   ccId:             ID of target SES device
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [in]   trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set port traffic class map
 */
int32_t CCMxQbvSetTrafficClassMap(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p);

/**
 * @brief Set port queue maximum SDU table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   ccId:              ID of target SES device
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [in]   queueMaxSduTable_p: pointer to queue max. SDU table
 *
 * The queue max SDU value should exclude size of Source Address (6),
 * Destination Address (6) and Frame Check Sequence (4).
 * The value provided should be total frame size - 16
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set queue max. SDU table
 */
int32_t CCMxQbvSetQueueMaxSduTable(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p);

/**
 * @brief Set port gate parameters defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   ccId:       ID of target SES device
 * @param [in]   portNumber:  IEEE 802.1Q port number
 * @param [in]   gateParam_p: pointer to gate parameters
 *
 * @return
 *   - #CCOK                                  operation succeeded
 *   - #CCERROR                               unable to set gate parameters
 *   - #CCSCHEDULETOOSHORT                  schedule is too short
 *   - #CCSCHEDULETOOLONG                   schedule is too long
 *   - #CCCYCLEEXTENSIONTOOLONG            cycle time extension is too long
 *   - #CCCYCLETIMENOTPRODUCIBLE           cycle time is not an integer
 *                                              multiple of 1 ns
 *   - #CCGUARDBANDINSERTIONUNSUCCESSFUL   guard band insertion has failed.
                                                This error is also returned when
                                                guard band insertion is tried 
                                                on a port without link up.
 */
int32_t CCMxQbvSetGateParameters(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_gate_parameters_t *gateParam_p);

/**
 * @brief Get traffic class map defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   ccId:             ID of target SES device
 * @param [in]   portNumber:        IEEE 802.1Q port number
 * @param [out]  trafficClassMap_p: pointer to traffic class map
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get traffic class map
 */
int32_t CCMxQbvGetTrafficClassMap(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_bridge_traffic_class_map_t *trafficClassMap_p);

/**
 * @brief Get queue max sdu table defined in the 'ieee802-dot1q-sched' YANG model
 *
 * @param [in]   ccId:              ID of target SES device
 * @param [in]   portNumber:         IEEE 802.1Q port number
 * @param [out]  queueMaxSduTable_p: pointer to traffic class map
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get queue max sdu table
 */
int32_t CCMxQbvGetQueueMaxSduTable(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    TSN_ieee802_dot1q_sched_queue_max_sdu_table_t *queueMaxSduTable_p);

/**
 * @brief Get scheduled traffic statistics for the requested port
 *
 * @param [in]   ccId: ID of target SES device
 * @param [in]   portNumber: IEEE 802.1Q port number
 * @param [out]  qbvStats_p: pointer to hold scheduled traffic statistics
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get scheduled traffic statistics
 */
int32_t CCMxQbvGetStats(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    CC_qbvStats_t *qbvStats_p);

/**
* @brief Get port gate operational defined in the 'ieee802-dot1q-sched' YANG model
*
* @param [in]   ccId: ID of target SES device
* @param [in]   portNumber:  IEEE 802.1Q port number
* @param [out]  gateParam_p: pointer to gate parameters to fill in
*
* @return
*   - #CCOK      operation succeeded
*   - #CCERROR   unable to get port gate parameters
*/
int32_t CCMxQbvGetGateOperational(
  ccID_t ccId,
  TSN_ieee802_dot1q_types_port_number_t portNumber,
  TSN_ieee802_dot1q_sched_gate_oper_parameters_t* gateParam_p);

/**
 * @brief Clear scheduled traffic statistics for the requested port
 *
 * @param [in]   ccId: ID of target SES device
 * @param [in]   portNumber: IEEE 802.1Q port number
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to clear scheduled traffic statistics
 */
int32_t CCMxQbvClearStats(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber);

// End Functions **************************************************************

#endif /* CC_SCHEDULED_TRAFFIC_H */
