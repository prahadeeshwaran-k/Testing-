/*
 * Copyright (c) 2022 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_PSFP_H_
#define SES_PSFP_H_

// Includes *******************************************************************
#include <TSN_ieee802_dot1q_bridge.h>
#include <TSN_ieee802_dot1q_psfp.h>
#include <TSN_ieee802_dot1q_types.h>

#include "SES_interface_management.h"
#include "SES_switch.h"
// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here*/
#define SES_PSFP_STREAM_NUM_MAX 32
#define SES_PSFP_GATE_NUM_MAX   16
#define SES_PSFP_METER_NUM_MAX   8
// ----------------------------------------------------------------------------

/* Typedefs go here*/
/** @brief This type is used for stream filter SDU statistics per stream */
typedef struct {
  uint32_t filterSduPassCount[SES_PSFP_STREAM_NUM_MAX];     /**< Count for frames passing stream filter */
  uint32_t filterSduNotPassCount[SES_PSFP_STREAM_NUM_MAX];  /**< Count for frames not passing stream filter */
} SES_psfpStatsFilterSdu_t;

/** @brief This type is used for stream gate statistics */
typedef struct {
  uint32_t gatePassCount[SES_PSFP_GATE_NUM_MAX];     /**< Count for frames passing stream gate */
  uint32_t gateNotPassCount[SES_PSFP_GATE_NUM_MAX];  /**< Count for frames not passing stream gate */
} SES_psfpStatsGate_t;

/** @brief This type is used for the filter match and flow meter discard statistics */
typedef struct {
  uint32_t filterMatchCount[SES_PSFP_STREAM_NUM_MAX];  /**< Count for frames matching stream filter */
  uint32_t meterDiscardCount[SES_PSFP_METER_NUM_MAX];  /**< Count for frames not passing flow meter */
} SES_psfpStatsFilterMatchMeter_t;

/** @brief This type is used for the status of the stream filter */
typedef struct {
  bool valid;
  bool blocked;
} SES_streamFilterStatus_t;

/** @brief This type is used for the status of the stream gate */
typedef struct {
  uint32_t gateClosedOctetsExceeded; /**< Gate closed due to IOL value exceeded by frame */
  uint32_t gateClosedInvalidRx;      /**< Gate closed due to Rx port state */
  uint32_t gateOpen0;                /**< Gate state 0 open status */
  uint32_t interval0OctetLeft;       /**< Gate state 0 IOL */
  uint32_t gateOpen1;                /**< Gate state 1 open status */
  uint32_t interval1OctetLeft;       /**< Gate state 1 IOL */
  uint32_t gateOpen2;                /**< Gate state 2 open status */
  uint32_t interval2OctetLeft;       /**< Gate state 2 IOL */
  uint32_t gateOpen3;                /**< Gate state 3 open status */
  uint32_t interval3OctetLeft;       /**< Gate state 3 IOL */
} SES_streamGateStatus_t;

/** @brief This type is used for the status of the flow meter */
typedef struct {
  uint32_t enabled;         /**< Meter enabled status */
  uint32_t bucketCommitted; /**< Commit bucket token count */
  uint32_t bucketExtended;  /**< Excess bucket token count */
} SES_flowMeterStatus_t;
// ----------------------------------------------------------------------------
// End Macros, typedefs, enums ************************************************

// Functions ******************************************************************

/**
* @brief Get statistics for stream filter, stream gate, and flow meter
*
* @param [in]   portNumber: SES port (0 - 5)
* @param [out]  destFilterSdu_p: location to store statistics for stream filter
*               SDU pass and drop counts per stream
* @param [out]  destGate_p: location to store statistics for stream gate pass and drop count per gate
* @param [out]  destFilterMatchMeter_p: location to store statistics for stream filter
*               match count per stream and flow meter discard count per meter
*
*
* @return
*   - #SES_OK      operation succeeded
*   - #SES_ERROR   unable to set gate parameters
*/
int32_t SES_PSFP_GetStats(
    SES_mac_t mac,
    SES_psfpStatsFilterSdu_t* destFilterSdu_p,
    SES_psfpStatsGate_t* destGate_p,
    SES_psfpStatsFilterMatchMeter_t* destFilterMatchMeter_p);

/**
* @brief Get port stream filter index
*
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #stream filter index (0-31) for the requested port(s)
*   - #SES_ERROR   unable to get stream filter index
*/
int32_t SES_PSFP_GetStreamFilterIndex(uint8_t portMap);

/**
* @brief Return port stream filter entry
*
* @param [in]  idx: stream filter index
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #SES_OK      Stream filter entry returned successfully
*/
int32_t SES_PSFP_ReturnStreamFilterIndex(
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream filter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_SetStreamFilterActive(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p);

/**
 * @brief Remove stream filter entry
 *
 * @param [in]  mac: SES mac
 * @param [in]  filterNum: stream filter number (0-32)
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set parameters
 */
int32_t SES_PSFP_RemoveStreamFilter(SES_mac_t mac, uint32_t filterNum);

/**
 * @brief Get port stream filter status parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 * @param [out] dest_p: location to store stream filter status data
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_GetStreamFilterStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p,
    SES_streamFilterStatus_t* dest_p);

/**
* @brief Get port stream gate index
*
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #stream gate index(0-15) for the requested port(s)
*   - #SES_ERROR   unable to get stream gate index
*/
int32_t SES_PSFP_GetStreamGateIndex(uint8_t portMap);

/**
* @brief Return port stream gate entry
*
* @param [in]  idx: stream gate index
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #SES_OK      Stream gate entry returned successfully
*/
int32_t SES_PSFP_ReturnStreamGateIndex(
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream gate parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate configuration data
 *
 *
 * @return
 *   - #SES_OK                  operation succeeded
 *   - #SES_ERROR               unable to set gate parameters
 *   - #SES_INVALID_BASETIME    base time is not valid
 *   - #SES_INVALID_CYCLETIME   cycle time is not valid
 */
int32_t SES_PSFP_SetStreamGateActive(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p);

/**
 * @brief Remove stream gate entry
 *
 * @param [in]  mac: SES mac
 * @param [in]  gateNum: stream gate number (0-16)
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set parameters
 */
int32_t SES_PSFP_RemoveStreamGate(SES_mac_t mac, uint32_t gateNum);

/**
 * @brief Get port stream gate status
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate parameters
 * @param [out] dest_p: location to store output stream gate status data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_GetStreamGateStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p,
    SES_streamGateStatus_t* dest_p);

/**
 * @brief Get port stream gate operational defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]   mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get port gate parameters
 */
int32_t SES_PSFP_GetStreamGateOperational(
    SES_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p);

/**
 * @brief Get port flow meter index
 *
 * @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #flow meter index (0-7) for the requested port(s)
 *   - #SES_ERROR   unable to get flow meter index
 */
int32_t SES_PSFP_GetFlowMeterIndex(uint8_t portMap);

/**
 * @brief Return port flow meter entry
 *
 * @param [in]  idx: flow meter index
 * @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #SES_OK      Flow meter entry returned successfully
 */
int32_t SES_PSFP_ReturnFlowMeterIndex(
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_SetFlowMeterActive(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p);

/**
 * @brief Remove flow meter entry
 *
 * @param [in]  mac: SES mac
 * @param [in]  meterNum: flow meter number (0-8)
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set parameters
 */
int32_t SES_PSFP_RemoveFlowMeter(SES_mac_t mac, uint32_t meterNum);

/**
 * @brief Get port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 * @param [out] dest_p: location to store output flow meter status data
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_GetFlowMeterStatus(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p,
    SES_flowMeterStatus_t* dest_p);

/**
 * @brief Set port flow meter wait time parameter for general use
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  waitTime: wait time to be multiplied by 8ns
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_SetFlowMeterWaitTime(SES_mac_t mac,
                                      uint32_t waitTime);

/**
 * @brief Set port flow meter disable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_DisableFlowMeter(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p);

/**
 * @brief Set port flow meter enable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_PSFP_EnableFlowMeter(
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p);

/**
* @brief Get statistics for stream filter, stream gate, and flow meter
*
* @param [in]   sesId: ID of target SES device
* @param [in]   mac: SES mac (SES_macPort0 - SES_macPort5)
* @param [out]  destFilterSdu_p: location to store statistics for stream filter
*               SDU pass and drop counts per stream
* @param [out]  destGate_p: location to store statistics for stream gate pass and drop count per gate
* @param [out]  destFilterMatchMeter_p: location to store statistics for stream filter
*               match count per stream and flow meter discard count per meter
*
*
* @return
*   - #SES_OK      operation succeeded
*   - #SES_ERROR   unable to set gate parameters
*/
int32_t SES_MX_PSFP_GetStats(
    sesID_t sesId,
    SES_mac_t mac,
    SES_psfpStatsFilterSdu_t *destFilterSdu_p,
    SES_psfpStatsGate_t *destGate_p,
    SES_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p);

/**
* @brief Get port stream filter index
*
* @param [in]  sesId   : ID of target SES device
* @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
*
* @return
*   - #stream filter index (0-31)for the requested port(s)
*   - #SES_ERROR   unable to get stream filter index
*/
int32_t SES_MX_PSFP_GetStreamFilterIndex(sesID_t sesId, uint8_t portMap);

/**
* @brief Return port stream filter entry
*
* @param [in]  sesId   : ID of target SES device
* @param [in]  idx     : stream filter index
* @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
*
* @return
*   - #SES_OK      stream filter index returned successfully
*/
int32_t SES_MX_PSFP_ReturnStreamFilterIndex(
    sesID_t sesId, 
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream filter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_SetStreamFilterActive(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p);

/**
 * @brief Remove stream filter entry
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac
 * @param [in]  filterNum: stream filter number (0-32)
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_RemoveStreamFilter(sesID_t sesId, SES_mac_t mac, uint32_t filterNum);

/**
 * @brief Get port stream filter status parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 * @param [out] dest_p: location to store stream filter status data
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_GetStreamFilterStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    SES_streamFilterStatus_t *dest_p);

/**
* @brief Get port stream gate index
*
* @param [in]  sesId   : ID of target SES device
* @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #stream gate index (0-15) for the requested port(s)
*   - #SES_ERROR   unable to get stream gate index
*/
int32_t SES_MX_PSFP_GetStreamGateIndex(sesID_t sesId, uint8_t portMap);

/**
* @brief Return port stream gate entry
*
* @param [in]  sesId   : ID of target SES device
* @param [in]  idx     : stream gate index
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #SES_OK      stream gate index returned successfully
*/
int32_t SES_MX_PSFP_ReturnStreamGateIndex(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream gate parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_SetStreamGateActive(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p);

/**
 * @brief Remove stream gate entry
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac
 * @param [in]  gateNum: stream gate number (0-16)
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set parameters
 */
int32_t SES_MX_PSFP_RemoveStreamGate(sesID_t sesId, SES_mac_t mac, uint32_t gateNum);

/**
 * @brief Get port stream gate status
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate parameters
 * @param [out] dest_p: location to store output stream gate status data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_GetStreamGateStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    SES_streamGateStatus_t *dest_p);

/**
 * @brief Get port stream gate operational defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]   mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to get port gate parameters
 */
int32_t SES_MX_PSFP_GetStreamGateOperational(
    sesID_t sesId,
    SES_mac_t mac,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p);

/**
 * @brief Get port flow meter index
 *
 * @param [in]  sesId   : ID of target SES device
 * @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #flow meter index (0-7) for the requested port(s)
 *   - #SES_ERROR   unable to get flow meter index
 */
int32_t SES_MX_PSFP_GetFlowMeterIndex(sesID_t sesId, uint8_t portMap);

/**
 * @brief Return port flow meter entry
 *
 * @param [in]  sesId   : ID of target SES device
 * @param [in]  idx     : flow meter index
 * @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #SES_OK      flow meter index returned successfully
 */
int32_t SES_MX_PSFP_ReturnFlowMeterIndex(
    sesID_t sesId,
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_SetFlowMeterActive(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p);

/**
 * @brief Remove flow meter entry
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac
 * @param [in]  meterNum: flow meter number (0-8)
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set parameters
 */
int32_t SES_MX_PSFP_RemoveFlowMeter(sesID_t sesId, SES_mac_t mac, uint32_t meterNum);

/**
 * @brief Get port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 * @param [out] dest_p: location to store output flow meter status data
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_GetFlowMeterStatus(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    SES_flowMeterStatus_t *dest_p);

/**
 * @brief Set port flow meter wait time parameter for general use
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  waitTime: wait time to be multiplied by 8ns
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_SetFlowMeterWaitTime(sesID_t sesId,
                                         SES_mac_t mac,
                                         uint32_t waitTime);

/**
 * @brief Set port flow meter disable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_DisableFlowMeter(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p);

/**
 * @brief Set port flow meter enable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  mac: SES mac (SES_macPort0 - SES_macPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #SES_OK      operation succeeded
 *   - #SES_ERROR   unable to set gate parameters
 */
int32_t SES_MX_PSFP_EnableFlowMeter(
    sesID_t sesId,
    SES_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p);

// End Functions **************************************************************

#endif /* SES_PSFP_H_ */