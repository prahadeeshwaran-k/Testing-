/*
 * Copyright (c) 2020 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_TIMESYNC_H_
#define SES_TIMESYNC_H_

#include "SES_interface_management.h"

#include "TSN_ptp.h"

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
*  - #SES_OK               success
*  - #SES_ERROR            failure
*/
int32_t SES_PtpStart(void);

/**
* @brief Set PTP transmit priority for a specific port
*
* @param   [in]   port port number to set the priority for
* @param   [in]   xmitPriority The priority to assign to the port
*
* @return
*   - #SES_OK                output is valid
*   - #SES_PARAM_ERROR       invalid object pointer argument
*   - #SES_UNKNOWN           unknown information set
*   - #SES_ERROR             error occurred getting information set
*/
int32_t SES_PtpSetXmitPriority(uint32_t port, uint8_t xmitPriority);

/**
* @brief Get PTP transmit priority for a specific port
*
* @param   [in]   port port number to get the priority of
*
* @return
*   - #SES_OK                Success
*/
int32_t SES_PtpGetXmitPriority(uint32_t port);

/**
* @brief Initialize the Common Mean Link Delay Service using the vendor-specific
*        initializer data set.
*
* NOTE: this will return PTP_ERROR if any PTP Instances exist
*
* @param[in]   initDs_p   Pointer to initializer data set
*
* @return
*   - #SES_OK                      operation succeeded
*   - #SES_PARAM_ERROR             invalid argument for parameter provided
*   - #SES_ERROR                   unable to initialize the CMLDS
*/
int32_t SES_PtpInitCmlds(const TSN_ptp_init_cmlds_ds_t *initDs_p);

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
 *   - #SES_OK                      operation succeeded
 *   - #SES_PARAM_ERROR             invalid argument for parameter provided
 *   - #SES_ERROR                   unable to create PTP Instance
 *   - #SES_UNINITIALIZED           a Common Service is not initialized
 */
int32_t SES_PtpCreatePtpInstance(TSN_ptp_instance_type_t instanceType,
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
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to delete PTP Instance
 */
int32_t SES_PtpDeletePtpInstance(uint32_t instanceIndex);

/**
 * @brief Get number of PTP Instances.
 *
 * @param[out]   numOfInstances_p  Pointer to number of PTP Instances
 *
 * @return
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to get number of PTP Instances
 */
int32_t SES_PtpGetNumberPtpInstances(uint32_t *numOfInstances_p);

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
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to get PTP Instance indexes
 */
int32_t SES_PtpGetPtpInstanceIndexes(uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p);

/**
 * @brief Get number of Link Ports, i.e. number of physical ports.
 *
 *  @param[out] numberLinkPorts_p Pointer to number of link ports
 * 
 * @return  
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to get number of link ports
 */
int32_t SES_PtpGetNumberLinkPorts(uint16_t *numberLinkPorts_p);

/**
 * @brief Set default data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_PtpSetDefaultDs(uint32_t instanceIndex, const TSN_ptp_default_ds_t *ds_p);

/**
 * @brief Get default data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetDefaultDs(uint32_t instanceIndex, TSN_ptp_default_ds_t *ds_p);

/**
 * @brief Get current data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetCurrentDs(uint32_t instanceIndex, TSN_ptp_current_ds_t *ds_p);

/**
 * @brief Get parent data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetParentDs(uint32_t instanceIndex, TSN_ptp_parent_ds_t *ds_p);

/**
 * @brief Get time properties data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetTimePropertiesDs(uint32_t instanceIndex, TSN_ptp_time_properties_ds_t *ds_p);

/**
 * @brief Set path trace data set
 *
 * @note This method is only applicable for 1588
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpSetPathTraceDs(uint32_t instanceIndex, const TSN_ptp_path_trace_ds_t *ds_p);

/**
 * @brief Get path trace data set
 *
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[out]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetPathTraceDs(uint32_t instanceIndex, TSN_ptp_path_trace_ds_t *ds_p);

/**
 * @brief Set port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP Port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_PtpSetPortDs(uint32_t instanceIndex, uint16_t portIndex, const TSN_ptp_port_ds_t *ds_p);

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
int32_t SES_PtpGetPortDs(uint32_t instanceIndex, uint16_t portIndex, TSN_ptp_port_ds_t *ds_p);

/**
 * @brief Set timestamp correction port data set
 *
 * @param[in]  instanceIndex   index of PTP Instance
 * @param[in]  portIndex       index of PTP port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpSetTimestampCorrectionPortDs(uint32_t instanceIndex,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetTimestampCorrectionPortDs(uint32_t instanceIndex,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetDescriptionPortDs(uint32_t instanceIndex,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetPortStatisticsDs(uint32_t instanceIndex,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_PtpSetExternalPortConfigPortDs(uint32_t instanceIndex,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetExternalPortConfigPortDs(uint32_t instanceIndex,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetCommonServicesPortDs(uint32_t instanceIndex,
                                       uint16_t portIndex,
                                       TSN_ptp_common_services_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service default data set
 *
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetCmldsDefaultDs(TSN_ptp_cmlds_default_ds_t *ds_p);

/**
 * @brief Set common mean link delay service link port data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_PtpSetCmldsLinkPortDs(uint16_t portIndex,
                                  const TSN_ptp_cmlds_link_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service link port data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetCmldsLinkPortDs(uint16_t portIndex,
                                  TSN_ptp_cmlds_link_port_ds_t *ds_p);

/**
 * @brief Get common mean link delay service link port statistics data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetCmldsLinkPortStatisticsDs(uint16_t portIndex,
                                            TSN_ptp_cmlds_link_port_statistics_ds_t *ds_p);

/**
 * @brief Set common mean link delay service asymmetry measurement mode data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_PtpSetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
                                                  const TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p);

/**
 * @brief Get common mean link delay service asymmetry measurement mode data set
 *
 * @param[in]  portIndex       index of Link port
 * @param[out]  ds_p           pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_PtpGetCmldsAsymmetryMeasurementModeDs(uint16_t portIndex,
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
*  - #SES_OK               success
*  - #SES_ERROR            failure
*/
int32_t SES_MX_PtpStart(ccID_t ccId);

/**
* @brief Set PTP transmit priority for a specific port
*
* @param[in]   ccId: ID of target SES device
* @param[in]   port: port number to set the priority for
* @param[in]   xmitPriority: The priority to assign to the port
*
* @return
*   -#SES_OK                Success
*/
int32_t SES_MX_PtpSetXmitPriority(ccID_t ccId, uint32_t port,
  uint8_t xmitPriority);

/**
* @brief Get PTP transmit priority for a specific port
*
* @param   [in]   ccId: ID of target SES device
* @param   [in]   port: port number to get the priority of
*
* @return
*   - #SES_OK                Success
*/
int32_t SES_MX_PtpGetXmitPriority(ccID_t ccId, uint32_t port);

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
*   - #SES_OK                      operation succeeded
*   - #SES_PARAM_ERROR             invalid argument for parameter provided
*   - #SES_ERROR                   unable to initialize the CMLDS
*/
int32_t SES_MX_InitCmlds(ccID_t ccId, const TSN_ptp_init_cmlds_ds_t *initDs_p);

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
 *   - #SES_OK                      operation succeeded
 *   - #SES_PARAM_ERROR             invalid argument for parameter provided
 *   - #SES_ERROR                   unable to create PTP Instance
 *   - #SES_UNINITIALIZED           a Common Service is not initialized
 */
int32_t SES_MX_CreatePtpInstance(ccID_t ccId,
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
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to delete PTP Instance
 */
int32_t SES_MX_DeletePtpInstance(ccID_t ccId, uint32_t instanceIndex);

/**
 * @brief Get number of PTP Instances.
 *
 * @param[in]   ccId           ID of target SES device
 *
 * @param[out]   numOfInstances_p  Pointer to number of PTP Instances
 *
 * @return
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to get PTP Instance indexes
 */
int32_t SES_MX_GetNumberPtpInstances(ccID_t ccId,
                                     uint32_t *numOfInstances_p);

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
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to get PTP Instance indexes
 */
int32_t SES_MX_GetPtpInstanceIndexes(ccID_t ccId,
                                     uint32_t *instanceIndexes_p,
                                     uint32_t *numberPtpInstances_p);

/**
 * @brief Get number of Link Ports, i.e. number of physical ports.
 *
 * @param[in]    ccId           ID of target SES device
 * 
 * @param[out]   numberLinkPorts_p  number of Link Ports  
 *
 * @return 
 *   - #SES_OK              operation succeeded
 *   - #SES_PARAM_ERROR     invalid argument for parameter provided
 *   - #SES_ERROR           unable to get number of Link Ports
 */
int32_t SES_MX_GetNumberLinkPorts(ccID_t ccId,
                                  uint16_t *numberLinkPorts_p);

/**
 * @brief Set default data set
 *
 * @param[in]   ccId           ID of target SES device
 * @param[in]   instanceIndex   index of PTP Instance
 * @param[in]   ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_MX_SetDefaultDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetDefaultDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetCurrentDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetParentDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetTimePropertiesDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_SetPathTraceDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetPathTraceDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_MX_SetPortDs(ccID_t ccId,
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
int32_t SES_MX_GetPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_SetTimestampCorrectionPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetTimestampCorrectionPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetDescriptionPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetPortStatisticsDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_MX_SetExternalPortConfigPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetExternalPortConfigPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetCommonServicesPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetCmldsDefaultDs(ccID_t ccId, TSN_ptp_cmlds_default_ds_t *ds_p);

/**
 * @brief Set common mean link delay service link port data set
 *
 * @param[in]  ccId           ID of target SES device
 * @param[in]  portIndex       index of Link port
 * @param[in]  ds_p            pointer to data set structure
 *
 * @return
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_MX_SetCmldsLinkPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetCmldsLinkPortDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetCmldsLinkPortStatisticsDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to set data
 */
int32_t SES_MX_SetCmldsAsymmetryMeasurementModeDs(ccID_t ccId,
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
 *    - #SES_OK              operation succeeded
 *    - #SES_PARAM_ERROR     invalid argument for parameter provided
 *    - #SES_ERROR           unable to get data
 */
int32_t SES_MX_GetCmldsAsymmetryMeasurementModeDs(ccID_t ccId,
                                                  uint16_t portIndex,
                                                  TSN_ptp_cmlds_asymmetry_measurement_mode_ds_t *ds_p);
// End Functions **************************************************************

#endif /* SES_TIMESYNC_H_ */
