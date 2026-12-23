/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_TIMESYNC_H_
#define CC_TIMESYNC_H_

#include "ccInterfaceManagement.h"
#include "tsnPtp.h"

// Functions ******************************************************************

/**
* @brief Start time synchronization operations on the switch
*
* @note Once time synchronization operations are started on the switch,
* they cannot be stopped without resetting the switch.
*
* @note Use this function to start PTP. Then, use the other functions
* in this API to query/configure PTP settings.
*
*
* @return                  Status
*  - #CC_OK               success
*  - #CC_ERROR            failure
*/
int32_t CCPtpStart(void);

/**
* @brief Set PTP transmit priority for a specific port
*
* @param   [in]   port port number to set the priority for
* @param   [in]   xmitPriority The priority to assign to the port
*
* @return
*   - #CC_OK                output is valid
*   - #CC_PARAM_ERROR       invalid object pointer argument
*   - #CC_UNKNOWN           unknown information set
*   - #CC_ERROR             error occurred getting information set
*/
int32_t CCPtpSetXmitPriority(uint32_t port, uint8_t xmitPriority);

/**
* @brief Get PTP transmit priority for a specific port
*
* @param   [in]   port port number to get the priority of
*
* @return
*   - #CC_OK                Success
*/
int32_t CCPtpGetXmitPriority(uint32_t port);

/**
* @brief Initialize the Common Mean Link Delay Service using the vendor-specific
*        initializer data set.
*
* NOTE: this will return PTP_ERROR if any PTP Instances exist
*
* @param[in]   initDs_p   Pointer to initializer data set
*
* @return
*   - #CC_OK                      operation succeeded
*   - #CC_PARAM_ERROR             invalid argument for parameter provided
*   - #CC_ERROR                   unable to initialize the CMLDS
*/
int32_t CCPtpInitCmlds(const TSN_ptp_init_cmlds_ds_t *initDs_p);

/**
 * @brief Create a PTP Instance and initialize it using the vendor-specific
 *        initializer data set.
 *
 * NOTE: prior to creating any PTP Instances, the Common Services must be
 *       initialized.
 *
 * @param[in]   instanceType    PTP Instance type
 * @param[in]   numberPtpPorts
 *                Number of PTP Ports to create instance with. The PTP Ports
 *                will have port numbers 1, 2, ...
 *
 *  @param[in]  linkPortNumber
 *                A list of port numbers that associates a PTP Port with a
 *                Link Port, i.e. which physical port will each PTP Port make
 *                use of. Number of entries must equal numberPtpPorts.
 *
 *                linkPortNumber[0] is the port number of the Link Port the
 *                                  PTP Port with port number 1 will use.
 *
 *                linkPortNumber[1] is the port number of the Link Port the
 *                                  PTP Port with port number 2 will use.
 *
 *                and so on...
 *
 *                Link Ports will have port numbers 1, 2, ..., corresponding to
 *                some number of physical ports.
 *
 * @param[in]   initDs_p          Pointer to initializer data set
 * @param[out]  instanceIndex_p   Pointer to PTP Instance index
 *
 * @return
 *   - #CC_OK                      operation succeeded
 *   - #CC_PARAM_ERROR             invalid argument for parameter provided
 *   - #CC_ERROR                   unable to create PTP Instance
 *   - #CC_UNINITIALIZED           a Common Service is not initialized
 */
int32_t CCPtpCreatePtpInstance(TSN_ptp_instance_type_t instanceType,
                                 uint16_t numberPtpPorts,
                                 uint16_t linkPortNumber[],
                                 const TSN_ptp_init_instance_ds_t *initDs_p,
                                 uint32_t *instanceIndex_p);

/**
 * @brief Delete a PTP Instance.
 *
 * @param[in]   instanceIndex    index of PTP Instance
 *
 * @return
 *   - #CC_OK              operation succeeded
 *   - #CC_PARAM_ERROR     invalid argument for parameter provided
 *   - #CC_ERROR           unable to delete PTP Instance
 */
int32_t CCPtpDeletePtpInstance(uint32_t instanceIndex);

/**
 * @brief Get number of PTP Instances.
 *
 * @return  number of PTP Instances
 */
uint32_t CCPtpGetNumberPtpInstances(void);

/**
 * @brief Get PTP Instance indexes.
 *
 * @param[out]   instanceIndexes_p
 *                 Pointer to an array of PTP Instance indexes. Array must have
 *                 enough entries for all PTP Instances.
 *
 * @param[out]   numberPtpInstances_p  Pointer to number of PTP Instances
 *
 * @return
 *   - #CC_OK              operation succeeded
 *   - #CC_PARAM_ERROR     invalid argument for parameter provided
 *   - #CC_ERROR           unable to get PTP Instance indexes
 */
int32_t CCPtpGetPtpInstanceIndexes(uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p);

/**
 * @brief Get number of Link Ports, i.e. number of physical ports.
 *
 * @return  number of Link Ports
 */
uint16_t CCPtpGetNumberLinkPorts(void);

/**
 * @brief Set default data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCPtpSetDefaultDs(uint32_t instanceIndex, const TSN_ptp_default_ds_t *ds_p);

/**
 * @brief Get default data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetDefaultDs(uint32_t instanceIndex, TSN_ptp_default_ds_t *ds_p);

/**
 * @brief Get current data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetCurrentDs(uint32_t instanceIndex, TSN_ptp_current_ds_t *ds_p);

/**
 * @brief Get parent data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetParentDs(uint32_t instanceIndex, TSN_ptp_parent_ds_t *ds_p);

/**
 * @brief Get time properties data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetTimePropertiesDs(uint32_t instanceIndex, TSN_ptp_time_properties_ds_t *ds_p);

/**
 * @brief Set path trace data set
 *
 * @note This method is only applicable for 1588
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpSetPathTraceDs(uint32_t instanceIndex, const TSN_ptp_path_trace_ds_t *ds_p);

/**
 * @brief Get path trace data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetPathTraceDs(uint32_t instanceIndex, TSN_ptp_path_trace_ds_t *ds_p);

/**
 * @brief Set port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP Port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCPtpSetPortDs(uint32_t instanceIndex, uint16_t portIndex, const TSN_ptp_port_ds_t *ds_p);

/**
 * @brief Get port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP Port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return  PTP_OK              operation succeeded
 *          PTP_INVALID_PARAM   invalid argument for parameter provided
 *          PTP_ERROR           unable to get data
 */
int32_t CCPtpGetPortDs(uint32_t instanceIndex, uint16_t portIndex, TSN_ptp_port_ds_t *ds_p);

/**
 * @brief Set timestamp correction port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpSetTimestampCorrectionPortDs(uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            const TSN_ptp_timestamp_correction_port_ds_t *ds_p);

/**
 * @brief Get timestamp correction port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetTimestampCorrectionPortDs(uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            TSN_ptp_timestamp_correction_port_ds_t *ds_p);

/**
 * @brief Get description port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetDescriptionPortDs(uint32_t instanceIndex,
                                    uint16_t portIndex,
                                    TSN_ptp_description_port_ds_t *ds_p);

/**
 * @brief Get  port statistics data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetPortStatisticsDs(uint32_t instanceIndex,
                                   uint16_t portIndex,
                                   TSN_ptp_port_statistics_ds_t *ds_p);

/**
 * @brief Set external port configuration data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCPtpSetExternalPortConfigPortDs(uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           const TSN_ptp_external_port_config_port_ds_t *ds_p);

/**
 * @brief Get external port configuration data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetExternalPortConfigPortDs(uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           TSN_ptp_external_port_config_port_ds_t *ds_p);

/**
 * @brief Get common services port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetCommonServicesPortDs(uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service default data set
 *
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetCmldsDefaultDs(TSN_ptp_cmlds_default_ds_t *ds_p);

/**
 * @brief Set common mean link delay service link port data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCPtpSetCmldsLinkPortDs(uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service link port data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetCmldsLinkPortDs(uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service link port statistics data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetCmldsLinkPortStatisticsDs(uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p);

/**
 * @brief Set common mean link delay service asymmetry measurement mode data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCPtpSetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p);

/**
 * @brief Get common mean link delay service asymmetry measurement mode data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCPtpGetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p);

/**
* @brief Start time synchronization operations on the switch
*
* @note Once time synchronization operations are started on the switch,
* they cannot be stopped without resetting the switch.
*
* @note Use this function to start PTP. Then, use the other functions
* in this API to query/configure PTP settings.
*
* @param   [in]    ccId: ID of target SES device
*
* @return                  Status
*  - #CC_OK               success
*  - #CC_ERROR            failure
*/
int32_t CCMxPtpStart(ccID_t ccId);

/**
* @brief Set PTP transmit priority for a specific port
*
* @param[in]   ccId: ID of target SES device
* @param[in]   port: port number to set the priority for
* @param[in]   xmitPriority: The priority to assign to the port
*
* @return
*   -#CC_OK                Success
*/
int32_t CCMxPtpSetXmitPriority(ccID_t ccId, uint32_t port,
  uint8_t xmitPriority);

/**
* @brief Get PTP transmit priority for a specific port
*
* @param   [in]   ccId: ID of target SES device
* @param   [in]   port: port number to get the priority of
*
* @return
*   - #CC_OK                Success
*/
int32_t CCMxPtpGetXmitPriority(ccID_t ccId, uint32_t port);

/**
* @brief Initialize the Common Mean Link Delay Service using the vendor-specific
*        initializer data set.
*
* NOTE: this will return PTP_ERROR if any PTP Instances exist
*
* @param[in]   ccId      ID of target SES device
* @param[in]   initDs_p   Pointer to initializer data set
*
* @return
*   - #CC_OK                      operation succeeded
*   - #CC_PARAM_ERROR             invalid argument for parameter provided
*   - #CC_ERROR                   unable to initialize the CMLDS
*/
int32_t CCMxInitCmlds(ccID_t ccId, const TSN_ptp_init_cmlds_ds_t *initDs_p);

/**
 * @brief Create a PTP Instance and initialize it using the vendor-specific
 *        initializer data set.
 *
 * NOTE: prior to creating any PTP Instances, the Common Services must be
 *       initialized.
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceType    PTP Instance type
 * @param[in]   numberPtpPorts
 *                Number of PTP Ports to create instance with. The PTP Ports
 *                will have port numbers 1, 2, ...
 *
 *  @param[in]  linkPortNumber
 *                A list of port numbers that associates a PTP Port with a
 *                Link Port, i.e. which physical port will each PTP Port make
 *                use of. Number of entries must equal numberPtpPorts.
 *
 *                linkPortNumber[0] is the port number of the Link Port the
 *                                  PTP Port with port number 1 will use.
 *
 *                linkPortNumber[1] is the port number of the Link Port the
 *                                  PTP Port with port number 2 will use.
 *
 *                and so on...
 *
 *                Link Ports will have port numbers 1, 2, ..., corresponding to
 *                some number of physical ports.
 *
 * @param[in]   initDs_p          Pointer to initializer data set
 * @param[out]  instanceIndex_p   Pointer to PTP Instance index
 *
 * @return
 *   - #CC_OK                      operation succeeded
 *   - #CC_PARAM_ERROR             invalid argument for parameter provided
 *   - #CC_ERROR                   unable to create PTP Instance
 *   - #CC_UNINITIALIZED           a Common Service is not initialized
 */
int32_t CCMxCreatePtpInstance(ccID_t ccId,
                                 TSN_ptp_instance_type_t instanceType,
                                 uint16_t numberPtpPorts,
                                 uint16_t linkPortNumber[],
                                 const TSN_ptp_init_instance_ds_t *initDs_p,
                                 uint32_t *instanceIndex_p);

/**
 * @brief Delete a PTP Instance.
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 *
 * @return
 *   - #CC_OK              operation succeeded
 *   - #CC_PARAM_ERROR     invalid argument for parameter provided
 *   - #CC_ERROR           unable to delete PTP Instance
 */
int32_t CCMxDeletePtpInstance(ccID_t ccId, uint32_t instanceIndex);

/**
 * @brief Get number of PTP Instances.
 *
 * @param[in]   ccId           ID of target SES device
 *
 * @return  number of PTP Instances
 */
uint32_t CCMxGetNumberPtpInstances(ccID_t ccId);

/**
 * @brief Get PTP Instance indexes.
 *
 * @param[in]    ccId           ID of target SES device
 *
 * @param[out]   instanceIndexes_p
 *                 Pointer to an array of PTP Instance indexes. Array must have
 *                 enough entries for all PTP Instances.
 *
 * @param[out]   numberPtpInstances_p  Pointer to number of PTP Instances
 *
 * @return
 *   - #CC_OK              operation succeeded
 *   - #CC_PARAM_ERROR     invalid argument for parameter provided
 *   - #CC_ERROR           unable to get PTP Instance indexes
 */
int32_t CCMxGetPtpInstanceIndexes(ccID_t ccId,
                                     uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p);

/**
 * @brief Get number of Link Ports, i.e. number of physical ports.
 *
 * @param[in]    ccId           ID of target SES device
 *
 * @return  number of Link Ports
 */
uint16_t CCMxGetNumberLinkPorts(ccID_t ccId);

/**
 * @brief Set default data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCMxSetDefaultDs(ccID_t ccId,
                            uint32_t instanceIndex,
                            const TSN_ptp_default_ds_t *ds_p);

/**
 * @brief Get default data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetDefaultDs(ccID_t ccId,
                            uint32_t instanceIndex,
                            TSN_ptp_default_ds_t *ds_p);

/**
 * @brief Get current data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetCurrentDs(ccID_t ccId,
                            uint32_t instanceIndex,
                            TSN_ptp_current_ds_t *ds_p);

/**
 * @brief Get parent data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetParentDs(ccID_t ccId,
                           uint32_t instanceIndex,
                           TSN_ptp_parent_ds_t *ds_p);

/**
 * @brief Get time properties data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetTimePropertiesDs(ccID_t ccId,
                                   uint32_t instanceIndex,
                                   TSN_ptp_time_properties_ds_t *ds_p);

/**
 * @brief Set path trace data set
 *
 * @note This method is only applicable for 1588
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxSetPathTraceDs(ccID_t ccId,
                              uint32_t instanceIndex,
                              const TSN_ptp_path_trace_ds_t *ds_p);

/**
 * @brief Get path trace data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetPathTraceDs(ccID_t ccId,
                              uint32_t instanceIndex,
                              TSN_ptp_path_trace_ds_t *ds_p);

/**
 * @brief Set port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCMxSetPortDs(ccID_t ccId,
                         uint32_t instanceIndex,
                         uint16_t portIndex,
                         const TSN_ptp_port_ds_t *ds_p);

/**
 * @brief Get port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return  PTP_OK              operation succeeded
 *          PTP_INVALID_PARAM   invalid argument for parameter provided
 *          PTP_ERROR           unable to get data
 */
int32_t CCMxGetPortDs(ccID_t ccId,
                         uint32_t instanceIndex,
                         uint16_t portIndex,
                         TSN_ptp_port_ds_t *ds_p);

/**
 * @brief Set timestamp correction port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxSetTimestampCorrectionPortDs(ccID_t ccId,
                                            uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            const TSN_ptp_timestamp_correction_port_ds_t *ds_p);

/**
 * @brief Get timestamp correction port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetTimestampCorrectionPortDs(ccID_t ccId,
                                            uint32_t instanceIndex,
                                            uint16_t portIndex,
                                            TSN_ptp_timestamp_correction_port_ds_t *ds_p);

/**
 * @brief Get description port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetDescriptionPortDs(ccID_t ccId,
                                    uint32_t instanceIndex,
                                    uint16_t portIndex,
                                    TSN_ptp_description_port_ds_t *ds_p);

/**
 * @brief Get  port statistics data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetPortStatisticsDs(ccID_t ccId,
                                   uint32_t instanceIndex,
                                   uint16_t portIndex,
                                   TSN_ptp_port_statistics_ds_t *ds_p);

/**
 * @brief Set external port configuration data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCMxSetExternalPortConfigPortDs(ccID_t ccId,
                                           uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           const TSN_ptp_external_port_config_port_ds_t *ds_p);

/**
 * @brief Get external port configuration data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetExternalPortConfigPortDs(ccID_t ccId,
                                           uint32_t instanceIndex,
                                           uint16_t portIndex,
                                           TSN_ptp_external_port_config_port_ds_t *ds_p);

/**
 * @brief Get common services port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetCommonServicesPortDs(ccID_t ccId,
                                       uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service default data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetCmldsDefaultDs(ccID_t ccId, TSN_ptp_cmlds_default_ds_t *ds_p);

/**
 * @brief Set common mean link delay service link port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCMxSetCmldsLinkPortDs(ccID_t ccId,
                                  uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service link port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetCmldsLinkPortDs(ccID_t ccId,
                                  uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service link port statistics data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetCmldsLinkPortStatisticsDs(ccID_t ccId,
                                            uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p);

/**
 * @brief Set common mean link delay service asymmetry measurement mode data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to set data
 */
int32_t CCMxSetCmldsAsymmetryMeasurementModeDs(ccID_t ccId,
                                                  uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p);

/**
 * @brief Get common mean link delay service asymmetry measurement mode data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #CC_OK              operation succeeded
 *    - #CC_PARAM_ERROR     invalid argument for parameter provided
 *    - #CC_ERROR           unable to get data
 */
int32_t CCMxGetCmldsAsymmetryMeasurementModeDs(ccID_t ccId,
                                                  uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p);
// End Functions **************************************************************

#endif /* CC_TIMESYNC_H_ */
