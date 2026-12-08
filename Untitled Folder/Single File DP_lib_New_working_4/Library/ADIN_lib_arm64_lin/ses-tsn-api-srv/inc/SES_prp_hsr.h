/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_PRP_HSR_H_
#define SES_PRP_HSR_H_

// Includes *******************************************************************
#include <stdbool.h>
#include "TSN_prp_hsr_model.h"
#include "SES_switch.h"
#include "SES_frame_api.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here*/
/** Max LRE frame length
  * This is used as a check in the API only as a means to check the transmit
  * size prior to sending to SES.  Adjust to desired value.
  */
#define SES_L2_MAX_LRE_FRAME_LENGTH  (1522)

// ----------------------------------------------------------------------------

/* Typedefs go here*/

// ----------------------------------------------------------------------------
// End Macros, typedefs, enums ************************************************

/**
* @brief Start PRP in default mode with the provided parameters.
*        Default mode is the following:
*          lrePortAdminStateA - active
*          lrePortAdminStateB - active
*          lreDuplicateDiscard - duplicate discard
*          lreTransparentReception - remove rct
*          lreEvaluateSupervision - true
*          lreSupervisionVid - No VLAN tag
*
* @param [in] danpDevice: PRP device is either DANP or RedBox. True is DANP,
*                         false is RedBox
*
* @param [in] lrePorts_p: Pointer to group of ports for an LRE, Port-A, Port-B
*             and Port-C
*
* @param [in] rbInterlinkPorts_p: Pointer to redbox interlink ports
*
* @param [in] lreMacAddress_p: Address of LRE MAC address
*
* @param [in] lreDupListResideMaxTime: The maximum time an entry can reside in
*               in the LRE duplicate list, expressed as the number of seconds
*               divided by 65536. Too low a value can cause broadcast storms.
*               Range is 1 to 26214 (15 us to 400 ms)
*               Note: Minimum = 2ms(100 secondsfraction);
*                     Set 200ms (13125 secondsfraction) for 10M,
*                     Set 100ms (6525 secondsfraction) for 100M,
*                     Set 10ms  (625 secondsfraction) for 1000M
*                     Default is 10ms (625 secondsfraction)
*
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_ALREADY_INITIALIZED already initialized
*/
int32_t SES_PrpStart(bool danpDevice,
                     MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                     MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                     uint8_t *lreMacAddress_p,
                     uint32_t lreDupListResideMaxTime,
                     MIB_PRP_HSR_statisticOptions_t statisticOptions);

/**
* @brief Start HSR in default mode with the provided parameters.
*        Default mode is the following:
*          lrePortAdminStateA - active
*          lrePortAdminStateB - active
*          lreSupervisionVid - No VLAN tag
*
* @param [in] lreSwitchingEndNode: Specifies the operation mode of the LRE
*                                  MIB_PRP_HSR_prpNode - DANP and PRP RedBox
*                                  MIB_PRP_HSR_hsrRedboxSan - HSRRedBoxSan
*                                  MIB_PRP_HSR_hsrNode - DANH
*
* @param [in] lrePorts_p: Pointer to group of ports for an LRE, Port-A, Port-B
*             and Port-C
*
* @param [in] rbInterlinkPorts_p: Pointer to redbox interlink ports
*
* @param [in] lreMacAddress_p: Address of LRE MAC address
*
* @param [in] lreDupListResideMaxTime: The maximum time an entry can reside in
*               in the LRE duplicate list, expressed as the number of seconds
*               divided by 65536. Too low a value can cause broadcast storms.
*               Range is 1 to 26214 (15 us to 400 ms)
*               Note: Minimum = 2ms(100 secondsfraction);
*                     Set 200ms (13125 secondsfraction) for 10M,
*                     Set 100ms (6525 secondsfraction) for 100M,
*                     Set 10ms  (625 secondsfraction) for 1000M
*                     Default is 10ms (625 secondsfraction)
*
* @param [in] statisticOptions: Select either partial or complete statistics
*                               (Only for HSR mode).
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_ALREADY_INITIALIZED already initialized
*/
int32_t SES_HsrStart(MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
                     MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                     MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                     uint8_t *lreMacAddress_p,
                     uint32_t lreDupListResideMaxTime,
                     MIB_PRP_HSR_statisticOptions_t statisticOptions);

/**
* @brief Set the LRE MAC address.
*        Return an error if PRP was not started beforehand.
*
* @param [in] lreMacAddress_p: Address of LRE MAC address
*
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreMacAddress(uint8_t *lreMacAddress_p);

/**
* @brief Set the Supervision MAC address.
*        Return an error if PRP or HSR was not started beforehand.
*
* @param [in] supMacAddress_p: Address of Supervision MAC address
*
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetSupMacAddress(uint8_t *supMacAddress_p);

/**
* @brief Get the Supervision MAC address.
*        Return an error if PRP or HSR was not started beforehand.
*
* @param [in] supMacAddress_p: Address of Supervision MAC address
*
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_GetSupMacAddress(uint8_t *supMacAddress_p);

/**
* @brief Set the LRE Port A state of ON or OFF. Return an error if PRP was
*        not started beforehand.
*
* @param [in] lrePortAdminStateA: State of active or not active for Port A
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLrePortAdminStateA(MIB_PRP_HSR_portAdminState_t lrePortAdminStateA);


/**
* @brief Set the LRE Port B state of ON or OFF. Return an error if PRP was
*        not started beforehand.
*
* @param [in] lrePortAdminStateB: State of active or not active for Port B
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLrePortAdminStateB(MIB_PRP_HSR_portAdminState_t lrePortAdminStateB);

/**
* @brief Set the LRE duplicate discard mode of do not discard or discard.
*        Return an error if PRP was not started beforehand.
*        If LRE is set as RedBox, then configuring to do not discard is not
*        allowed and an error is returned.
*
* @param [in] lreDuplicateDiscard: State of discard or do not discard
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreDuplicateDiscard(MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard);

/**
* @brief Set the LRE transparent reception mode of remove RCT or pass RCT.
*        Return an error if PRP was not started beforehand.
*
* @param [in] lreTransparentReception: State of remove RCT or pass RCT
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreTransparentReception(MIB_PRP_HSR_transRecep_t lreTransparentReception);

/**
* @brief Set the LRE to evaluate received supervision frames or not.
*        Return an error if PRP was not started beforehand.
*
* @param [in] lreEvaluateSupervision: State of true or false
*
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreEvaluateSupervision(bool lreEvaluateSupervision);

/**
* @brief Set the LRE to clear the nodes table or not.
*        Return an error if PRP was not started beforehand.
*
* @param [in]  lreNodesTableClear: State of no operation or clear nodes table
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreNodesTableClear(MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear);

/**
* @brief Set the LRE to clear the proxy node table or not.
*        Return an error if PRP was not started beforehand.
*
* @param [in]  lreProxyNodeTblClr: State of no operation or clear proxy node table
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreProxyNodeTableClear(MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr);

/**
* @brief Use to set the longest time an entry may reside in the duplicate list.
*        Return an error if PRP was not started beforehand.
*
* @param [in] lreDupListResideMaxTime: The maximum time an entry can reside in
*               in the LRE duplicate list, expressed as the number of seconds
*               divided by 65536. Too low a value can cause broadcast storms.
*               Range is 1 to 26214 (15 us to 400 ms)
*               Note: Minimum = 2ms(100 secondsfraction);
*                     Set 200ms (13125 secondsfraction) for 10M,
*                     Set 100ms (6525 secondsfraction) for 100M,
*                     Set 10ms  (625 secondsfraction) for 1000M
*                     Default is 10ms (625 secondsfraction)
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_SetLreDupListResideMaxTime(uint32_t lreDupListResideMaxTime);

/**
* @brief Use to add or not add a VLAN tag to supervision frames that egress the
*        LRE. Specifies the VLAN ID (1 - 4094) to use. Use VLAN ID 4095 to
*        egress supervision frames without VLAN.
*        Can be used in scenarios where LAN A and LAN B are on different VLANs.
*        Return an error if PRP was not started beforehand.
*
* @param [in] portAVlanId:   The VLAN ID for port A.
* @param [in] portAVlanPcp:  The VLAN Priority Code Point (PCP) for por
* @param [in] portBVlanId:   The VLAN ID for port B.
* @param [in] portBVlanPcp:  The VLAN Priority Code Point (PCP) for port B.
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_AddVlanSupervisionFrame(uint16_t portAVlanId,
                                    uint8_t portAVlanPcp,
                                    uint16_t portBVlanId,
                                    uint8_t portBVlanPcp);

/**s
* @brief  Provide the status of LRE configuration and link of port A and
*         port B.
*         Return an error if PRP was not started beforehand.
*
* @param [out] lreStatus_p: Address of the lRE status table
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_GetLreStatus(MIB_PRP_HSR_lreStatus_t *lreStatus_p);

/**
* @brief  Provide the LRE statistics.
*         Return an error if PRP was not started beforehand.
*         As port C statistics are dependent on the ethernet statistics,
*         ETH_GetStatistics need to be called to get the counts retrieved 
*         correctly
*
* @param [out] lreStatistics_p: Address of the LRE statistics
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_GetLreStatistics(MIB_PRP_HSR_lreStatistics_t *lreStatistics_p);

/**
* @brief  Provide the LRE nodes entry.
*         Return an error if PRP was not started beforehand.
*
* @param [in] entryIndex: nodes entry index
* @param [out] lreNodesEntry_p: Address of the LRE nodes entry
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_GetLreNodesEntry(uint32_t entryIndex,
                             MIB_PRP_HSR_lreNodesEntry_t *lreNodesEntry_p);

/**
* @brief  Provides occupied LRE proxy node entry within proxy node table
*         indexed from 0 - 7. If entry is empty then an error is returned.
*         Proxy node table entries/indices do not map directly to MIB
*         lreCntProxyNode statistics.
*         Returns an error if PRP was not started beforehand or if an entry is
*         empty or if entryIndex is greater than 7.
*
* @param [in] entryIndex: proxy node table entry index from 0 - 7
* @param [out] lreProxyNodeEntry_p: Address of the LRE proxy node table entry
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_GetLreProxyNodeEntry(uint32_t entryIndex,
                                 MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p);

/**
* @brief  Transmit a layer 2 frame to LRE interface
*
* @param [in] frameLength: Length of the frame
* @param [out] frame_p: Pointer to the frame buffer
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INITIALIZED not initialized
*/
int32_t SES_LreXmitFrame(int32_t frameLength, void *frame_p);

/**
* @brief  Get the HW duplicate mode of a port. Used for HW test purposes.
*
* @param [in] port: Port on an LRE
*
* @param [out] duplMode_p: Pointer to duplicate mode that can be discard or
*               do not discard
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_TIMEOUT Timed out of the operation
*
*/
int32_t SES_GetHwDuplicateMode(SES_mac_t port, MIB_PRP_HSR_dupDiscard_t *duplMode_p);

/**
* @brief  Check if PRP or HSR is currently executing
*
* @param [out] executing_p: state of PRP or HSR on LRE,
*                           true -> executing, false -> off
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*/
int32_t SES_VerifyReduExecuting(bool *executing_p);

/**
* @brief  Enable cut through forwarding type
*
* @param [in] cutThrough: Enumeration of MIB_PRP_HSR_cutThrough_t
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*/
int32_t SES_SetCutThroughForward(MIB_PRP_HSR_cutThrough_t cutThrough);

/**
* @brief  Get the forwarding type being used in SES
*
* @param [out] cutThrough_p: Pointer to enumeration MIB_PRP_HSR_cutThrough_t
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*/
int32_t SES_GetCutThroughForward(MIB_PRP_HSR_cutThrough_t *cutThrough_p);

/**
* @brief Change HSR mode.
*        Mode H (mandatory, default mode): HSR-tagged forwarding – in this mode,
*          the DANH shall insert the HSR tag on behalf of its host and shall
*          forward the ring traffic, except for frames sent by the node itself,
*          duplicate frames and frames for which the node is the unique
*          destination.
*        Mode N (optional): No forwarding – in this mode, the node shall behave
*          like mode H with the exception that it shall not forward ring traffic
*          from port to port.
*        Mode T (optional): Transparent forwarding – in this mode the DANH
*          shall remove the HSR tag before forwarding the frame to the other port
*          and shall send a frame from the host to both ports, untagged and
*          without discarding duplicates.
*        Mode M (optional): Mixed forwarding HSR-tagged and non HSR-tagged –
*          in this mode, the DANH shall insert the HSR tag depending on local
*          criteria when injecting frames into the ring. HSR tagged frames from
*          ring ports are handled according to Mode H. Non-HSR tagged frames from
*          ring ports are handled according to IEEE 802.1D forwarding rules.
*        Mode U (optional): Unicast forwarding – in this mode, the node shall
*          behave as in Mode H, except that it shall also forward traffic for
*          which it is the unique destination.
*        Mode X (optional): No sending on counter-duplicate – in this mode, the
*          node shall behave as in Mode H, except that a port shall not send a
*          frame that is a duplicate of a frame that it received completely and
*          correctly from the opposite direction.
*
* @param [in] hsrMode: HSR Mode to be transitioned
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*/
int32_t SES_SetLreHsrMode(MIB_PRP_HSR_operatingMode_t hsrMode);

/**
* @brief  Reserve a VLAN ID for HSR
*
* @param [in] hsrVlanId:  Reserve a VLAN ID for HSR protocol to route HSR
*                         tagged frames. User can not use this VLAN for general
*                         traffic switching. Default value: VLAN ID 0xFFE, when
*                         user config different VLAN for HSR traffic old VLAN
*                         i.e 0xFFE will be released.
*
* @return
*  - #SES_OK operation succeeded
*  - #SES_ERROR failed to start
*  - #SES_PARAM_ERROR invalid arguments are provided
*  - #SES_TIMEOUT operation has timed out 
*/
int32_t SES_SetHsrVlanId(uint16_t hsrVlanId);

/**
* @brief  Get the reserved HSR VLAN ID
*
* @param [out] hsrVlanId_p: Pointer to the reserved VLAN ID for HSR protocol
*
* @return
*  - #SES_OK operation succeeded
*  - #SES_ERROR failed to start
*  - #SES_PARAM_ERROR invalid arguments are provided
*  - #SES_TIMEOUT operation has timed out 
*/
int32_t SES_GetHsrVlanId(uint16_t* hsrVlanId_p);

/**
* @brief  Clears LRE statistics
*         As port C statistics are dependent on the ethernet statistics
*         and if not cleared, those will have statistics values already 
*         accumulated and will not properly clear the LRE statistics for Port C
*
*
* @return
*   - #SES_OK operation succeeded
*   - #SES_ERROR failed to start
*   - #SES_PARAM_ERROR invalid arguments are provided
*   - #SES_TIMEOUT operation has timed out 
*   - #SES_NOT_INTIALIZED not initialized
*/
int32_t SES_ClearLreStatistics(void);

/**
* @brief Start PRP in default mode with the provided parameters.
*        Default mode is the following:
*          lrePortAdminStateA - active
*          lrePortAdminStateB - active
*          lreDuplicateDiscard - duplicate discard
*          lreTransparentReception - remove rct
*          lreEvaluateSupervision - true
*          lreSupervisionVid - No VLAN tag
*
* @param [in] sesId: ID of target SES device
*
* @param [in] danpDevice: PRP device is either DANP or RedBox. True is DANP,
*                         false is RedBox
*
* @param [in] lrePorts_p: Pointer to group of ports for an LRE, Port-A, Port-B
*             and Port-C
*
* @param [in] rbInterlinkPorts_p: Pointer to RedBox interlink ports
*
* @param [in] lreMacAddress_p: Address of LRE MAC address
*
* @param [in] lreDupListResideMaxTime: The maximum time an entry can reside in
*               in the LRE duplicate list, expressed as the number of seconds
*               divided by 65536. Too low a value can cause broadcast storms.
*               Range is 1 to 26214 (15 us to 400 ms)
*               Note: Minimum = 2ms(100 secondsfraction);
*                     Set 200ms (13125 secondsfraction) for 10M,
*                     Set 100ms (6525 secondsfraction) for 100M,
*                     Set 10ms  (625 secondsfraction) for 1000M
*                     Default is 10ms (625 secondsfraction)
*
* @param [in] statisticOptions: Select either partial or complete statistics
*                               (Only for HSR mode).
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_PrpStart(sesID_t sesId,
                        bool danpDevice,
                        MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                        MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                        uint8_t *lreMacAddress_p,
                        uint32_t lreDupListResideMaxTime,
                        MIB_PRP_HSR_statisticOptions_t statisticOptions);

/**
* @brief Start HSR in default mode with the provided parameters.
*        Default mode is the following:
*          lrePortAdminStateA - active
*          lrePortAdminStateB - active
*          lreSupervisionVid - No VLAN tag
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreSwitchingEndNode: Specifies the operation mode of the LRE
*                                  MIB_PRP_HSR_prpNode - DANP and PRP RedBox
*                                  MIB_PRP_HSR_hsrRedboxSan - HSRRedBoxSan
*                                  MIB_PRP_HSR_hsrNode - DANH
*
* @param [in] lrePorts_p: Pointer to group of ports for an LRE, Port-A, Port-B
*             and Port-C
*
* @param [in] rbInterlinkPorts_p: Pointer to RedBox interlink ports
*
* @param [in] lreMacAddress_p: Address of LRE MAC address
*
* @param [in] lreDupListResideMaxTime: The maximum time an entry can reside in
*               in the LRE duplicate list, expressed as the number of seconds
*               divided by 65536. Too low a value can cause broadcast storms.
*               Range is 1 to 26214 (15 us to 400 ms)
*               Note: Minimum = 2ms(100 secondsfraction);
*                     Set 200ms (13125 secondsfraction) for 10M,
*                     Set 100ms (6525 secondsfraction) for 100M,
*                     Set 10ms  (625 secondsfraction) for 1000M
*                     Default is 10ms (625 secondsfraction)
*
* @param [in] statisticOptions: Select either partial or complete statistics
*                               (Only for HSR mode).
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_HsrStart(sesID_t sesId,
                        MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode,
                        MIB_PRP_HSR_lrePorts_t *lrePorts_p,
                        MIB_PRP_HSR_rbInterlinkPorts_t *rbInterlinkPorts_p,
                        uint8_t *lreMacAddress_p,
                        uint32_t lreDupListResideMaxTime,
                        MIB_PRP_HSR_statisticOptions_t statisticOptions);

/**
* @brief Set the LRE MAC address.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreMacAddress_p: Address of LRE MAC address
*
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreMacAddress(sesID_t sesId, uint8_t *lreMacAddress_p);

/**
* @brief Set the Supervision MAC address.
*        Return an error if PRP or HSR was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] supMacAddress_p: Address of Supervision MAC address
*
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetSupMacAddress(sesID_t sesId, uint8_t *supMacAddress_p);

/**
* @brief Get the Supervision MAC address.
*        Return an error if PRP or HSR was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [out] supMacAddress_p: Address of Supervision MAC address
*
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_GetSupMacAddress(sesID_t sesId, uint8_t *supMacAddress_p);

/**
* @brief Set the LRE Port A state of ON or OFF. Return an error if PRP was
*        not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lrePortAdminStateA: State of active or not active for Port A
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLrePortAdminStateA(
    sesID_t sesId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateA);


/**
* @brief Set the LRE Port B state of ON or OFF. Return an error if PRP was
*        not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lrePortAdminStateB: State of active or not active for Port B
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLrePortAdminStateB(
    sesID_t sesId,
    MIB_PRP_HSR_portAdminState_t lrePortAdminStateB);

/**
* @brief Set the LRE duplicate discard mode of do not discard or discard.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreDuplicateDiscard: State of discard or do not discard
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreDuplicateDiscard(
    sesID_t sesId,
    MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard);

/**
* @brief Set the LRE transparent reception mode of remove RCT or pass RCT.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreTransparentReception: State of remove RCT or pass RCT
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreTransparentReception(
    sesID_t sesId,
    MIB_PRP_HSR_transRecep_t lreTransparentReception);

/**
* @brief Set the LRE to evaluate received supervision frames or not.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreEvaluateSupervision: State of true or false
*
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreEvaluateSupervision(sesID_t sesId,
                                         bool lreEvaluateSupervision);

/**
* @brief Set the LRE to clear the nodes table or not.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreNodesTableClear: State of no operation or clear nodes table
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreNodesTableClear(
    sesID_t sesId,
    MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear);

/**
* @brief Set the LRE to clear the proxy node table or not.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreProxyNodeTblClr: State of no operation or clear proxy node table
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreProxyNodeTableClear(
  sesID_t sesId,
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTblClr);

/**
* @brief Use to set the longest time an entry may reside in the duplicate list.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] lreDupListResideMaxTime: The maximum time an entry can reside in
*               in the LRE duplicate list, expressed as the number of seconds
*               divided by 65536. Too low a value can cause broadcast storms.
*               Range is 1 to 26214 (15 us to 400 ms)
*               Note: Minimum = 2ms(100 secondsfraction);
*                     Set 200ms (13125 secondsfraction) for 10M,
*                     Set 100ms (6525 secondsfraction) for 100M,
*                     Set 10ms  (625 secondsfraction) for 1000M
*                     Default is 10ms (625 secondsfraction)
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetLreDupListResideMaxTime(sesID_t sesId,
                                          uint32_t lreDupListResideMaxTime);

/**
* @brief Use to add or not add a VLAN tag to supervision frames that egress the
*        LRE. Specifies the VLAN ID (1 - 4094) to use. Use VLAN ID 4095 to
*        egress supervision frames without VLAN.
*        Can be used in scenarios where LAN A and LAN B are on different VLANs.
*        Return an error if PRP was not started beforehand.
*
* @param [in] sesId:          ID of target SES device
* @param [in] portAVlanId:    The VLAN ID for port A.
* @param [in] portAVlanPcp:   The VLAN Priority Code Point (PCP) for por
* @param [in] portBVlanId:    The VLAN ID for port B.
* @param [in] portBVlanPcp:   The VLAN Priority Code Point (PCP) for port B.
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_AddVlanSupervisionFrame(sesID_t sesId,
                                       uint16_t portAVlanId,
                                       uint8_t portAVlanPcp,
                                       uint16_t portBVlanId,
                                       uint8_t portBVlanPcp);

/**
* @brief  Provide the status of LRE configuration and link of port A and
*         port B.
*         Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
*
* @param [out] lreStatus_p: Address of the lRE status table
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_GetLreStatus(sesID_t sesId,
                            MIB_PRP_HSR_lreStatus_t *lreStatus_p);

/**
* @brief  Provide the LRE statistics.
*         Return an error if PRP was not started beforehand.
*         As port C statistics are dependent on the ethernet statistics,
*         ETH_GetStatistics need to be called to get the counts retrieved
*         correctly
*
* @param [in] sesId: ID of target SES device
*
* @param [out] lreStatistics_p: Address of the LRE statistics
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_GetLreStatistics(sesID_t sesId,
                                MIB_PRP_HSR_lreStatistics_t *lreStatistics_p);

/**
* @brief  Provide the LRE nodes entry.
*         Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
* @param [in] entryIndex: nodes entry index
* @param [out] lreNodesEntry_p: Address of the LRE nodes entry
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_GetLreNodesEntry(sesID_t sesId,
                                uint32_t entryIndex,
                                MIB_PRP_HSR_lreNodesEntry_t *lreNodesEntry_p);

/**
* @brief  Provide LRE proxy node entry.
*         Return an error if PRP was not started beforehand.
*
* @param [in] sesId: ID of target SES device
* @param [in] entryIndex: proxy node table entry index
* @param [out] lreProxyNodeEntry_p: Address of the LRE proxy node table entry
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_GetLreProxyNodeEntry(
    sesID_t sesId,
    uint32_t entryIndex,
    MIB_PRP_HSR_lreProxyNodeEntry_t *lreProxyNodeEntry_p);

/**
* @brief  Transmit a layer 2 frame to LRE interface
*
* @param [in] sesId: ID of target SES device
* @param [in] frameLength: Length of the frame
* @param [out] frame_p: Pointer to the frame buffer
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_LreXmitFrame(sesID_t sesId, int32_t frameLength, void *frame_p);

/**
 * @brief  Get the HW duplicate mode of a port. Used for HW test purposes.
 *
 * @param [in] sesId: ID of target SES device
 *
 * @param [in] port: Port on an LRE
 *
 * @param [out] duplMode_p: Pointer to duplicate mode that can be discard or
 *               do not discard
 *
 * @return
 *   - #SES_OK
 *   - #SES_ERROR
 *
 */
int32_t SES_MX_GetHwDuplicateMode(sesID_t sesId,
                                  SES_mac_t port,
                                  MIB_PRP_HSR_dupDiscard_t *duplMode_p);

/**
 * @brief  Check if PRP or HSR is currently executing
 *
 * @param [in] sesId: ID of target SES device
 *
 * @param [out] executing_p: state of PRP or HSR on LRE,
 *                           true -> executing, false -> off
 *
 * @return
 *   - #SES_OK
 *   - #SES_ERROR
 */
int32_t SES_MX_VerifyReduExecuting(sesID_t sesId, bool *executing_p);

/**
* @brief Use to set the cut through forwarding type.
*
* @param [in] sesId: ID of target SES device
*
* @param [in] cutThrough: Enumeration to MIB_PRP_HSR_cutThrough_t
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_SetCutThroughForward(sesID_t sesId,
                                    MIB_PRP_HSR_cutThrough_t cutThrough);

/**
* @brief Use to get the forwarding type.
*
* @param [in] sesId: ID of target SES device
*
* @param [out] cutThrough_p: Pointer to enumeration MIB_PRP_HSR_cutThrough_t
*
* @return
*   - #SES_OK
*   - #SES_ERROR
*/
int32_t SES_MX_GetCutThroughForward(sesID_t sesId,
                                    MIB_PRP_HSR_cutThrough_t *cutThrough_p);

/**
 * @brief  Change HSR mode
 *
 * @param [in] sesId: ID of target SES device
 *
 * @param [in] hsrMode:  HSR Mode to be transitioned
 *
 * @return
 *   - #SES_OK
 *   - #SES_ERROR
 */
int32_t SES_MX_SetLreHsrMode(sesID_t sesId,
                             MIB_PRP_HSR_operatingMode_t hsrMode);

/**
 * @brief  Reserve a VLAN ID for HSR protocol
 *
 * @param [in] sesId: ID of target SES device
 *
 * @param [in] hsrVlanId:  Reserve a VLAN ID for HSR protocol to route HSR
 *                         tagged frames. User can not use this VLAN for general
 *                         traffic switching. Default value: VLAN ID 0xFFE, when
 *                         user config different VLAN for HSR traffic old VLAN
 *                         i.e 0xFFE will be released.
 * @return
 *   - #SES_OK
 *   - #SES_ERROR
 */
int32_t SES_MX_SetHsrVlanId(sesID_t sesId,
                            uint16_t hsrVlanId);

/**
 * @brief  Get the reserved VLAN ID for HSR
 *
 * @param [in] sesId: ID of target SES device
 *
 * @param [out] hsrVlanId_p:  Pointer to the reserved VLAN ID
 *
 * @return
 *   - #SES_OK
 *   - #SES_ERROR
 */
int32_t SES_MX_GetHsrVlanId(sesID_t sesId,
                            uint16_t* hsrVlanId_p);

/**
 * @brief  Clears LRE statistics
 *         As port C statistics are dependent on the ethernet statistics
 *         and if not cleared, those will have statistics values already
 *         accumulated and will not properly clear the LRE statistics for Port C
 *
 * @param [in] sesId: ID of target SES device
 *
 * @return
 *   - #SES_OK
 *   - #SES_ERROR
 */
int32_t SES_MX_ClearLreStatistics(sesID_t sesId);
#endif /* SES_PRP_HSR_H_ */