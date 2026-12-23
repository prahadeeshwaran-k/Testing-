/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_PSFP_H
#define CC_PSFP_H

// Includes *******************************************************************
#include "tsnIEEE802Dot1qBridge.h"
#include "tsnIEEE802Dot1qPsfp.h"
#include "tsnIEEE802Dot1qTypes.h"

#include "ccInterfaceManagement.h"
#include "ccSwitch.h"
// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here*/
#define CC_PSFP_STREAM_NUM_MAX 32
#define CC_PSFP_GATE_NUM_MAX   16
#define CC_PSFP_METER_NUM_MAX   8
// ----------------------------------------------------------------------------

/* Typedefs go here*/
/** @brief This type is used for stream filter SDU statistics per stream */
typedef struct {
  uint32_t filterSduPassCount[CC_PSFP_STREAM_NUM_MAX];     /**< Count for frames passing stream filter */
  uint32_t filterSduNotPassCount[CC_PSFP_STREAM_NUM_MAX];  /**< Count for frames not passing stream filter */
} CC_psfpStatsFilterSdu_t;

/** @brief This type is used for stream gate statistics */
typedef struct {
  uint32_t gatePassCount[CC_PSFP_GATE_NUM_MAX];     /**< Count for frames passing stream gate */
  uint32_t gateNotPassCount[CC_PSFP_GATE_NUM_MAX];  /**< Count for frames not passing stream gate */
} CC_psfpStatsGate_t;

/** @brief This type is used for the filter match and flow meter discard statistics */
typedef struct {
  uint32_t filterMatchCount[CC_PSFP_STREAM_NUM_MAX];  /**< Count for frames matching stream filter */
  uint32_t meterDiscardCount[CC_PSFP_METER_NUM_MAX];  /**< Count for frames not passing flow meter */
} CC_psfpStatsFilterMatchMeter_t;

/** @brief This type is used for the status of the stream filter */
typedef struct {
  bool valid;
  bool blocked;
} CC_streamFilterStatus_t;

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
} CC_streamGateStatus_t;

/** @brief This type is used for the status of the flow meter */
typedef struct {
  uint32_t enabled;         /**< Meter enabled status */
  uint32_t bucketCommitted; /**< Commit bucket token count */
  uint32_t bucketExtended;  /**< Excess bucket token count */
} CC_flowMeterStatus_t;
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
*   - #CCOK      operation succeeded
*   - #CCERROR   unable to set gate parameters
*/
int32_t CCPSFPGetStats(
    CC_mac_t mac,
    CC_psfpStatsFilterSdu_t* destFilterSdu_p,
    CC_psfpStatsGate_t* destGate_p,
    CC_psfpStatsFilterMatchMeter_t* destFilterMatchMeter_p);

/**
* @brief Get port stream filter index
*
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #stream filter index (0-31) for the requested port(s)
*   - #CCERROR   unable to get stream filter index
*/
int32_t CCPSFPGetStreamFilterIndex(uint8_t portMap);

/**
* @brief Return port stream filter entry
*
* @param [in]  idx: stream filter index
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #CCOK      Stream filter entry returned successfully
*/
int32_t CCPSFPReturnStreamFilterIndex(
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream filter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPSetStreamFilterActive(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p);

/**
 * @brief Remove stream filter entry
 *
 * @param [in]  mac: SES mac
 * @param [in]  filterNum: stream filter number (0-32)
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set parameters
 */
int32_t CCPSFPRemoveStreamFilter(CC_mac_t mac, uint32_t filterNum);

/**
 * @brief Get port stream filter status parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 * @param [out] dest_p: location to store stream filter status data
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPGetStreamFilterStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t* streamFilterInstanceTable_p,
    CC_streamFilterStatus_t* dest_p);

/**
* @brief Get port stream gate index
*
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #stream gate index(0-15) for the requested port(s)
*   - #CCERROR   unable to get stream gate index
*/
int32_t CCPSFPGetStreamGateIndex(uint8_t portMap);

/**
* @brief Return port stream gate entry
*
* @param [in]  idx: stream gate index
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #CCOK      Stream gate entry returned successfully
*/
int32_t CCPSFPReturnStreamGateIndex(
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream gate parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate configuration data
 *
 *
 * @return
 *   - #CCOK                  operation succeeded
 *   - #CCERROR               unable to set gate parameters
 *   - #CCINVALIDBASETIME    base time is not valid
 *   - #CCINVALIDCYCLETIME   cycle time is not valid
 */
int32_t CCPSFPSetStreamGateActive(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p);

/**
 * @brief Remove stream gate entry
 *
 * @param [in]  mac: SES mac
 * @param [in]  gateNum: stream gate number (0-16)
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set parameters
 */
int32_t CCPSFPRemoveStreamGate(CC_mac_t mac, uint32_t gateNum);

/**
 * @brief Get port stream gate status
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate parameters
 * @param [out] dest_p: location to store output stream gate status data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPGetStreamGateStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t* streamGateInstanceTable_p,
    CC_streamGateStatus_t* dest_p);

/**
 * @brief Get port stream gate operational defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]   mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get port gate parameters
 */
int32_t CCPSFPGetStreamGateOperational(
    TSN_ieee802_dot1q_types_port_number_t portNumber,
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
 *   - #CCERROR   unable to get flow meter index
 */
int32_t CCPSFPGetFlowMeterIndex(uint8_t portMap);

/**
 * @brief Return port flow meter entry
 *
 * @param [in]  idx: flow meter index
 * @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #CCOK      Flow meter entry returned successfully
 */
int32_t CCPSFPReturnFlowMeterIndex(
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPSetFlowMeterActive(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p);

/**
 * @brief Remove flow meter entry
 *
 * @param [in]  mac: SES mac
 * @param [in]  meterNum: flow meter number (0-8)
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set parameters
 */
int32_t CCPSFPRemoveFlowMeter(CC_mac_t mac, uint32_t meterNum);

/**
 * @brief Get port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 * @param [out] dest_p: location to store output flow meter status data
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPGetFlowMeterStatus(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p,
    CC_flowMeterStatus_t* dest_p);

/**
 * @brief Set port flow meter wait time parameter for general use
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  waitTime: wait time to be multiplied by 8ns
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPSetFlowMeterWaitTime(CC_mac_t mac,
                                      uint32_t waitTime);

/**
 * @brief Set port flow meter disable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPDisableFlowMeter(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p);

/**
 * @brief Set port flow meter enable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCPSFPEnableFlowMeter(
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t* flowMeterInstanceTable_p);

/**
* @brief Get statistics for stream filter, stream gate, and flow meter
*
* @param [in]   ccId: ID of target SES device
* @param [in]   mac: SES mac (CCMacPort0 - CCMacPort5)
* @param [out]  destFilterSdu_p: location to store statistics for stream filter
*               SDU pass and drop counts per stream
* @param [out]  destGate_p: location to store statistics for stream gate pass and drop count per gate
* @param [out]  destFilterMatchMeter_p: location to store statistics for stream filter
*               match count per stream and flow meter discard count per meter
*
*
* @return
*   - #CCOK      operation succeeded
*   - #CCERROR   unable to set gate parameters
*/
int32_t CCMxPSFPGetStats(
    ccID_t ccId,
    CC_mac_t mac,
    CC_psfpStatsFilterSdu_t *destFilterSdu_p,
    CC_psfpStatsGate_t *destGate_p,
    CC_psfpStatsFilterMatchMeter_t *destFilterMatchMeter_p);

/**
* @brief Get port stream filter index
*
* @param [in]  ccId   : ID of target SES device
* @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
*
* @return
*   - #stream filter index (0-31)for the requested port(s)
*   - #CCERROR   unable to get stream filter index
*/
int32_t CCMxPSFPGetStreamFilterIndex(ccID_t ccId, uint8_t portMap);

/**
* @brief Return port stream filter entry
*
* @param [in]  ccId   : ID of target SES device
* @param [in]  idx     : stream filter index
* @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
*
* @return
*   - #CCOK      stream filter index returned successfully
*/
int32_t CCMxPSFPReturnStreamFilterIndex(
    ccID_t ccId, 
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream filter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPSetStreamFilterActive(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p);

/**
 * @brief Remove stream filter entry
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac
 * @param [in]  filterNum: stream filter number (0-32)
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPRemoveStreamFilter(ccID_t ccId, CC_mac_t mac, uint32_t filterNum);

/**
 * @brief Get port stream filter status parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamFilterInstanceTable_p: location to store stream filter configuration data
 * @param [out] dest_p: location to store stream filter status data
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPGetStreamFilterStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_filter_instance_table_config_t *streamFilterInstanceTable_p,
    CC_streamFilterStatus_t *dest_p);

/**
* @brief Get port stream gate index
*
* @param [in]  ccId   : ID of target SES device
* @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #stream gate index (0-15) for the requested port(s)
*   - #CCERROR   unable to get stream gate index
*/
int32_t CCMxPSFPGetStreamGateIndex(ccID_t ccId, uint8_t portMap);

/**
* @brief Return port stream gate entry
*
* @param [in]  ccId   : ID of target SES device
* @param [in]  idx     : stream gate index
* @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
*
*
* @return
*   - #CCOK      stream gate index returned successfully
*/
int32_t CCMxPSFPReturnStreamGateIndex(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port stream gate parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPSetStreamGateActive(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p);

/**
 * @brief Remove stream gate entry
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac
 * @param [in]  gateNum: stream gate number (0-16)
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set parameters
 */
int32_t CCMxPSFPRemoveStreamGate(ccID_t ccId, CC_mac_t mac, uint32_t gateNum);

/**
 * @brief Get port stream gate status
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  streamGateInstanceTable_p: location to store stream gate parameters
 * @param [out] dest_p: location to store output stream gate status data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPGetStreamGateStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_stream_gate_instance_table_config_t *streamGateInstanceTable_p,
    CC_streamGateStatus_t *dest_p);

/**
 * @brief Get port stream gate operational defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]   mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [out]  gateParam_p: pointer to gate parameters to fill in
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to get port gate parameters
 */
int32_t CCMxPSFPGetStreamGateOperational(
    ccID_t ccId,
    TSN_ieee802_dot1q_types_port_number_t portNumber,
    uint32_t gateNum,
    TSN_ieee802_dot1q_stream_gate_oper_parameters_t* gateParam_p);

/**
 * @brief Get port flow meter index
 *
 * @param [in]  ccId   : ID of target SES device
 * @param [in]  portMap : portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #flow meter index (0-7) for the requested port(s)
 *   - #CCERROR   unable to get flow meter index
 */
int32_t CCMxPSFPGetFlowMeterIndex(ccID_t ccId, uint8_t portMap);

/**
 * @brief Return port flow meter entry
 *
 * @param [in]  ccId   : ID of target SES device
 * @param [in]  idx     : flow meter index
 * @param [in]  portMap :portMap for intended ports(bit 0 --> port 0)
 *
 *
 * @return
 *   - #CCOK      flow meter index returned successfully
 */
int32_t CCMxPSFPReturnFlowMeterIndex(
    ccID_t ccId,
    uint8_t idx,
    uint8_t portMap);

/**
 * @brief Set port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPSetFlowMeterActive(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p);

/**
 * @brief Remove flow meter entry
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac
 * @param [in]  meterNum: flow meter number (0-8)
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set parameters
 */
int32_t CCMxPSFPRemoveFlowMeter(ccID_t ccId, CC_mac_t mac, uint32_t meterNum);

/**
 * @brief Get port flow meter parameters defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 * @param [out] dest_p: location to store output flow meter status data
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPGetFlowMeterStatus(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p,
    CC_flowMeterStatus_t *dest_p);

/**
 * @brief Set port flow meter wait time parameter for general use
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  waitTime: wait time to be multiplied by 8ns
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPSetFlowMeterWaitTime(ccID_t ccId,
                                         CC_mac_t mac,
                                         uint32_t waitTime);

/**
 * @brief Set port flow meter disable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPDisableFlowMeter(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p);

/**
 * @brief Set port flow meter enable parameter defined in the 'ieee802-dot1q-psfp' YANG model
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  mac: SES mac (CCMacPort0 - CCMacPort5)
 * @param [in]  flowMeterInstanceTable_p: location to store flow meter configuration data
 *
 *
 * @return
 *   - #CCOK      operation succeeded
 *   - #CCERROR   unable to set gate parameters
 */
int32_t CCMxPSFPEnableFlowMeter(
    ccID_t ccId,
    CC_mac_t mac,
    TSN_ieee802_dot1q_psfp_flow_meter_instance_table_config_t *flowMeterInstanceTable_p);

// End Functions **************************************************************

#endif /* CC_PSFP_H */