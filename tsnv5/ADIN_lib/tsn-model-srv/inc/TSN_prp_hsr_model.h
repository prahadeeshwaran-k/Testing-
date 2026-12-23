/*
 * Copyright (c) 2023 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 *
 */

#ifndef TSN_PRP_HSR_MODEL_H
#define TSN_PRP_HSR_MODEL_H

#include <stdint.h>
#include <stdbool.h>

#define LRE_MAC_ADDR_LEN    6

/** @brief The following enumeration specifies the operation mode of the LRE
  * MIB_PRP_HSR_prpMode1::PRP mode
  * MIB_PRP_HSR_hsr::HSR mode
 */
typedef enum {
  MIB_PRP_HSR_prpMode1 = 1,
  MIB_PRP_HSR_hsr,
  MIB_PRP_HSR_redundancyType_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_redundancyType_t;

/** @brief The following enumeration specifies the HSR modes
  * MIB_PRP_HSR_modeH: Default mode - the DANH shall insert the HSR tag on behalf
  *                    of its host and shall forward the ring traffic, except for
  *                    for frames sent by the node itself, duplicate frames and
  *                    frames for which the node is the unique destination
  * MIB_PRP_HSR_modeN: No forwarding - Node shall behave like Mode H with the
  *                    exception that it shall not forward ring traffic from port to port
  * MIB_PRP_HSR_modeT: Transparent forwarding - shall remove the HSR tag before
  *                    forwarding the frame to the other port and shall send a frame
  *                    from the host to both ports, untagged and without
  *                    discarding duplicates
  * MIB_PRP_HSR_modeU: Unicast forwarding - the node shall behave as in Mode H, 
  *                    except that it shall also forward traffic for which it is
  *                    the unique destination
  * MIB_PRP_HSR_modeM: Mixed forwarding - the DANH shall insert the HSR tag 
  *                    depending on local criteria when injecting frames into the ring
  * MIB_PRP_HSR_modeX: No sending on counter-duplicate - Node shall behave as in Mode H, 
  *                    except that a port shall not send a frame that is a duplicate of a
  *                    frame that it received completely and correctly from the 
  *                    opposite direction
  */
typedef enum {
  MIB_PRP_HSR_modeH = 1,
  MIB_PRP_HSR_modeN,
  MIB_PRP_HSR_modeT,
  MIB_PRP_HSR_modeU,
  MIB_PRP_HSR_modeM,
  MIB_PRP_HSR_modeX,
  MIB_PRP_HSR_mode_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_operatingMode_t;

/** @brief The following enumeration specifies the port link status
  * up::link is up
  * down::link is down
 */
typedef enum {
  MIB_PRP_HSR_up = 1,
  MIB_PRP_HSR_down,
  MIB_PRP_HSR_linkStatus_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_linkStatus_t;

/** @brief The following enumeration shows which feature is enabled in a LRE
  * MIB_PRP_HSR_nonBridgingNode::an unspecified non-bridging node (not available)
  * MIB_PRP_HSR_bridgingUnspecified::an unspecified bridging node (not available)
  * MIB_PRP_HSR_prpNode::a PRP node/RedBox
  * MIB_PRP_HSR_hsrRedboxSan::an HSR RedBox with regular Ethernet traffic on its interlink (not available)
  * MIB_PRP_HSR_hsrNode::an HSR switching node
  * MIB_PRP_HSR_hsrRedboxHsr::an HSR RedBox with HSR tagged traffic on its interlink (not available)
  * MIB_PRP_HSR_hsrRedboxPrpA::an HSR RedBox with PRP traffic for LAN_A on its interlink (not available)
  * MIB_PRP_HSR_hsrRedboxPrpB::an HSR RedBox with PRP traffic for LAN_B on its interlink (not available)
 */
typedef enum {
  MIB_PRP_HSR_nonBridgingNode = 1,
  MIB_PRP_HSR_bridgingUnspecified,
  MIB_PRP_HSR_prpNode,
  MIB_PRP_HSR_hsrRedboxSan,
  MIB_PRP_HSR_hsrNode,
  MIB_PRP_HSR_hsrRedboxHsr,
  MIB_PRP_HSR_hsrRedboxPrpA,
  MIB_PRP_HSR_hsrRedboxPrpB,
  MIB_PRP_HSR_switchEndNode_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_switchEndNode_t;

/** @brief The following enumeration specifies whether the RCT is removed,
  * applicable to only PRP
  * removeRCT::the RCT is removed when forwarding to the upper layers
  * passRct::the RCT is passed when forwarding to the upper layers
 */
typedef enum {
  MIB_PRP_HSR_removeRct = 1,
  MIB_PRP_HSR_passRct,
  MIB_PRP_HSR_transRecep_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_transRecep_t;

/** @brief The following enumeration specifies whether the port shall be
  * active or not through administrative action
  * MIB_PRP_HSR_notActive::port is not active
  * MIB_PRP_HSR_active::port is active
 */
typedef enum {
  MIB_PRP_HSR_notActive = 1,
  MIB_PRP_HSR_active,
  MIB_PRP_HSR_portAdminState_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_portAdminState_t;

/** @brief The following enumeration specifies whether a
  * duplicate discard algorithm is used at reception (not available for HSR)
  * MIB_PRP_HSR_doNotDiscard::duplicate discard algorithm is not used
  * MIB_PRP_HSR_discard::duplicate discard algorithm is used
 */
typedef enum {
  MIB_PRP_HSR_doNotDiscard = 1,
  MIB_PRP_HSR_discard,
  MIB_PRP_HSR_dupDiscard_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_dupDiscard_t;

/** @brief The following enumeration specifies that the Node Table is to be cleared
  * MIB_PRP_HSR_noOp::no operation on the node table
  * MIB_PRP_HSR_clearNodesTable::clear the node table
 */
typedef enum {
  MIB_PRP_HSR_noOp,
  MIB_PRP_HSR_clearNodesTable,
  MIB_PRP_HSR_nodesTblClr_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_nodesTblClr_t;

/** @brief The following enumeration specifies the Proxy Node Table is to be cleared
  * MIB_PRP_HSR_noOpProxyNodeTable::no operation on the node table
  * MIB_PRP_HSR_clearProxyNodeTable::clear the node table
 */
typedef enum {
  MIB_PRP_HSR_noOpProxyNodeTable,
  MIB_PRP_HSR_clearProxyNodeTable,
  MIB_PRP_HSR_proxyNodeTblClr_t_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_proxyNodeTblClr_t;

/** @brief The following enumeration specifies DAN type,
  * as indicated in the received supervision frame
  * MIB_PRP_HSR_danp::Doubly Attached Node implementing PRP
  * MIB_PRP_HSR_redboxp::Red Box implementing PRP
  * MIB_PRP_HSR_vdanp::Virtual Doubly Attached Node implementing PRP
  * MIB_PRP_HSR_danh::Doubly Attached Node implementing implementing HSR
  * MIB_PRP_HSR_redboxh::Red Box implementing HSR
  * MIB_PRP_HSR_vdanh::Virtual Doubly Attached Node implementing implementing HSR
  * MIB_PRP_HSR_san::Singly Attached Node
  */
typedef enum {
  MIB_PRP_HSR_danp,
  MIB_PRP_HSR_redboxp,
  MIB_PRP_HSR_vdanp,
  MIB_PRP_HSR_danh,
  MIB_PRP_HSR_redboxh,
  MIB_PRP_HSR_vdanh,
  MIB_PRP_HSR_san,
  MIB_PRP_HSR_lreRemNodeType_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
   */
} MIB_PRP_HSR_lreRemNodeType_t;

/** @brief The following enumeration specifies whether a
  * Cut-through mechanism is used at reception
  * MIB_HSR_cutThrough::cut-through mechanism is used
  * MIB_HSR_storeForward::store and forward mechanism is used 
 */
typedef enum {
  MIB_HSR_storeForward,
  MIB_HSR_cutThrough,
  MIB_PRP_HSR_cutThrough_last_entry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
 ​   */
} MIB_PRP_HSR_cutThrough_t;

/** @struct MIB_PRP_HSR_lrePorts_t
 *  @brief This structure is for specifying configured ports for PRP/HSR
 *  @var MIB_PRP_HSR_lrePorts_t::portA
 *  Identifies which switch port is Port A 
 *  @var MIB_PRP_HSR_lrePorts_t::portB
 *  Identifies which switch port is Port B
 *  @var MIB_PRP_HSR_lrePorts_t::danPortC
 *  Host Port C of DANP/RedBox, Set to -1 when using SPI host.
 */
typedef struct {
  int32_t portA;
  int32_t portB;
  int32_t danPortC;
} MIB_PRP_HSR_lrePorts_t;

/** @struct MIB_PRP_HSR_rbInterlinkPorts_t
 *  @brief for configuration of Interlink ports of PRP/HSR Redbox 
 *  This allows SAN devices be connected to the PRP/HSR Redbox and participate in the Redundant network. 
 *  Set interlink port to -1 when not being used.
 *  @var MIB_PRP_HSR_rbInterlinkPorts_t::interlinkPortC1
 *  Identifies which switch port is Port C1 
 *  @var MIB_PRP_HSR_rbInterlinkPorts_t::interlinkPortC2
 *  Identifies which switch port is Port C2
 *  @var MIB_PRP_HSR_rbInterlinkPorts_t::interlinkPortC3
 *  Identifies which switch port is Port C3
 *  @var MIB_PRP_HSR_rbInterlinkPorts_t::interlinkPortC4
 *  Identifies which switch port is Port C4
 */
typedef struct {
  int32_t interlinkPortC1;
  int32_t interlinkPortC2;
  int32_t interlinkPortC3;
  int32_t interlinkPortC4;
} MIB_PRP_HSR_rbInterlinkPorts_t;

/** @struct MIB_PRP_HSR_lreStatus_t
 *  @brief This structure is used to hold PRP/HSR status information
 *  @var MIB_PRP_HSR_lreStatus_t::lreRedundancyType
 *  Specifies the operation mode of the LRE
 *  @var MIB_PRP_HSR_lreStatus_t::lreSwitchingEndNode
 *  Specifies which feature is enabled in a particular LRE
 *  @var MIB_PRP_HSR_lreStatus_t::danpDevice
 *  Specifies if the LRE is a DANP or RedBox
 *  @var MIB_PRP_HSR_lreStatus_t::lrePorts
 *  Specifies configured ports for PRP/HSR
 *  @var MIB_PRP_HSR_lreStatus_t::rbInterlinkPorts
 *  Specifies the RedBox interlink ports.
 *  @var MIB_PRP_HSR_lreStatus_t::lrePortAdminStateA
 *  Specifies If the port A shall be active or not through administrative action
 *  @var MIB_PRP_HSR_lreStatus_t::lrePortAdminStateB
 *  Specifies If the port B shall be active or not through administrative action
 *  @var MIB_PRP_HSR_lreStatus_t::lreDuplicateDiscard
 *  Specifies whether a duplicate discard algorithm is used at reception
 *  @var MIB_PRP_HSR_lreStatus_t::lreTransparentReception
 *  Specifies whether the RCT is removed, applicable to only PRP
 *  @var MIB_PRP_HSR_operatingMode_t::lreHsrMode
 *  Specifies current HSR mode
 *  @var MIB_PRP_HSR_lreStatus_t::lreEvaluateSupervision
 *  Specifies whether to evaluate the supervision or drops without evaluation
 *  @var MIB_PRP_HSR_lreStatus_t::lreNodesTableClear
 *  Specifies that the Node Table is to be cleared
 *  @var MIB_PRP_HSR_lreStatus_t::lreProxyNodeTableClear
 *  Specifies that the proxy node table is to be cleared
 *  @var MIB_PRP_HSR_lreStatus_t::lreDupListResideMaxTime
 *  Specifies the longest time an entry may reside in the duplicates list
 *  @var MIB_PRP_HSR_lreStatus_t::lreSupervisionVidPortA
 *  Specifies the VLAN ID for the supervision frames on port A
 *  @var MIB_PRP_HSR_lreStatus_t::lreSupervisionVlanPcpPortA
 *  Specifies the VLAN PCP for the supervision frames on port A
 *  @var MIB_PRP_HSR_lreStatus_t::lreSupervisionVidPortB
 *  Specifies the VLAN ID for the supervision frames on port B
 *  @var MIB_PRP_HSR_lreStatus_t::lreSupervisionVlanPcpPortB
 *  Specifies the VLAN PCP for the supervision frames on port B
 *  @var MIB_PRP_HSR_lreStatus_t::lreLinkStatusA
 *  Specifies the actual link status of the LRE's port A
 *  @var MIB_PRP_HSR_lreStatus_t::lreLinkStatusB
 *  Specifies the actual link status of the LRE's port B
 */
typedef struct {
  MIB_PRP_HSR_redundancyType_t lreRedundancyType;
  MIB_PRP_HSR_switchEndNode_t lreSwitchingEndNode;
  bool danpDevice;
  MIB_PRP_HSR_lrePorts_t lrePorts;
  MIB_PRP_HSR_rbInterlinkPorts_t rbInterlinkPorts;
  uint8_t lreMacAddress[LRE_MAC_ADDR_LEN];
  MIB_PRP_HSR_portAdminState_t lrePortAdminStateA;
  MIB_PRP_HSR_portAdminState_t lrePortAdminStateB;
  MIB_PRP_HSR_dupDiscard_t lreDuplicateDiscard;
  MIB_PRP_HSR_transRecep_t lreTransparentReception;
  MIB_PRP_HSR_operatingMode_t lreHsrMode;
  bool lreEvaluateSupervision;
  MIB_PRP_HSR_nodesTblClr_t lreNodesTableClear;
  MIB_PRP_HSR_proxyNodeTblClr_t lreProxyNodeTableClear;
  uint32_t lreDupListResideMaxTime;
  uint16_t lreSupervisionVidPortA;
  uint8_t lreSupervisionVlanPcpPortA;
  uint16_t lreSupervisionVidPortB;
  uint8_t lreSupervisionVlanPcpPortB;
  MIB_PRP_HSR_linkStatus_t lreLinkStatusA;
  MIB_PRP_HSR_linkStatus_t lreLinkStatusB;
} MIB_PRP_HSR_lreStatus_t;

/** @struct MIB_PRP_HSR_lreStatistics_t
 *  @brief This structure is for providing the lre statistics
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntTxA
 *  Specifies number of frames sent over port A that are HSR tagged or with a PRP RCT
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntTxB
 *  Specifies number of frames sent over port B that are HSR tagged or with a PRP RCT
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntTxC
 *  Specifies number of frames sent from the application interface of a DANP/DANH or
 *  on the interlink of a RedBox that are HSR tagged or with a PRP RCT
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntErrWrongLanA
 *  Specifies number of frames with the wrong LAN identifier received on LRE port A.
 *  Only applicable to PRP
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntErrWrongLanB
 *  Specifies number of frames with the wrong LAN identifier received on LRE port B.
 *  Only applicable to PRP
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntRxA
 *  Specifies number of frames received over port A that are HSR tagged or with a PRP RCT
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntRxB
 *  Specifies number of frames received over port B that are HSR tagged or with a PRP RCT
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntRxC
 *  Specifies number of frames received from the application interface of a DANP/DANH or
 *  on the interlink of a RedBox that are HSR tagged or with a PRP RCT
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntErrorsA
 *  Specifies number of frames with errors received on the LRE port A
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntErrorsB
 *  Specifies number of frames with errors received on the LRE port B
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntErrorsC
 *  Specifies number of frames with errors received on the application interface of a
 *  DANP/DANH or on the interlink of a RedBox
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntNodes
 *  Specifies number of singly and doubly attached nodes in the NodesTable
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntProxyNodes
 *  Specifies number of nodes in the proxy node table. Only applicable to RedBox.
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntUniqueA
 *  Specifies number of entries in the duplicate detection mechanism on port A for which
 *  no duplicate was received
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntUniqueB
 *  Specifies number of entries in the duplicate detection mechanism on port B for which
 *  no duplicate was received
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntDuplicateA
 *  Specifies number of entries in the duplicate detection mechanism on port A for which
 *  one single duplicate was received
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntDuplicateB
 *  Specifies number of entries in the duplicate detection mechanism on port B for which
 *  one single duplicate was received
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntMultiA
 *  Specifies number of entries in the duplicate detection mechanism on port A for which
 *  more than one duplicate was received
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntMultiB
 *  Specifies number of entries in the duplicate detection mechanism on port B for which
 *  more than one duplicate was received
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntOwnRxA
 *  Specifies number of HSR tagged frames received on port A that are originated from
 *  this device
 *  @var MIB_PRP_HSR_lreStatistics_t::lreCntOwnRxB
 *  Specifies number of HSR tagged frames received on port B that are originated from
 *  this device
 */
typedef struct {
  uint32_t lreCntTxA;
  uint32_t lreCntTxB;
  uint32_t lreCntTxC;
  uint32_t lreCntErrWrongLanA;
  uint32_t lreCntErrWrongLanB;
  uint32_t lreCntRxA;
  uint32_t lreCntRxB;
  uint32_t lreCntRxC;
  uint32_t lreCntErrorsA;
  uint32_t lreCntErrorsB;
  uint32_t lreCntErrorsC;
  uint32_t lreCntNodes;
  uint32_t lreCntProxyNodes;
  uint32_t lreCntUniqueA;
  uint32_t lreCntUniqueB;
  uint32_t lreCntDuplicateA;
  uint32_t lreCntDuplicateB;
  uint32_t lreCntMultiA;
  uint32_t lreCntMultiB;
  uint32_t lreCntOwnRxA;
  uint32_t lreCntOwnRxB;
} MIB_PRP_HSR_lreStatistics_t;

/** @struct MIB_PRP_HSR_lreNodesEntry_t
 *  @brief This structure contains node table information about all remote LRE,
 *  which advertised themselves through supervision frames
 *  @var MIB_PRP_HSR_lreNodesEntry_t::lreNodesIndex
 *  Specifies information about a particular remote LRE registered in the node table
 *  @var MIB_PRP_HSR_lreNodesEntry_t::lreTimeLastSeenA
 *  Specifies Time in TimeTicks (1/100s) since the last frame from this remote
 *  LRE was received over LAN_A
 *  @var MIB_PRP_HSR_lreNodesEntry_t::lreTimeLastSeenB
 *  Specifies Time in TimeTicks (1/100s) since the last frame from this remote
 *  LRE was received over LAN_B
 *  @var MIB_PRP_HSR_lreNodesEntry_t::lreNodesMacAddress
 *  Specifies MAC address corresponds to a single Doubly Attached Node
 *  @var MIB_PRP_HSR_lreNodesEntry_t::lreRemNodeType
 *  Specifies DAN type, as indicated in the received supervision frame
 *  @var MIB_PRP_HSR_lreNodesEntry_t::lreNodeReadTimeStamp
 *  Specifies API call time stamp in ticks.
 */
typedef struct {
  uint32_t lreNodesIndex;
  uint32_t lreTimeLastSeenA;
  uint32_t lreTimeLastSeenB;
  uint8_t  lreNodesMacAddress[LRE_MAC_ADDR_LEN];
  MIB_PRP_HSR_lreRemNodeType_t lreRemNodeType;
  uint32_t lreNodeReadTimeStamp;
} MIB_PRP_HSR_lreNodesEntry_t;

/** @struct MIB_PRP_HSR_lreProxyNodeEntry_t
 *  @brief This structure contains information about a particular node
 *  for which the LRE acts as a proxy for the HSR/PRP network"
 *  @MIB_PRP_HSR_lreProxyNodeEntry_t::lreProxyNodeIndex
 *  Specifies information about a particular remote LRE registered in the
 *  proxy node table
 *  @MIB_PRP_HSR_lreProxyNodeEntry_t::lreProxyNodeMacAddress
 *  Specifies MAC address corresponding to a particular node for which
 *  the LRE acts as a proxy for the HSR/PRP network
 */
typedef struct {
  uint32_t lreProxyNodeIndex;
  uint8_t lreProxyNodeMacAddress[LRE_MAC_ADDR_LEN];
} MIB_PRP_HSR_lreProxyNodeEntry_t;


/** @brief The following enumeration specifies the statistic options in PRP/HSR Mode
* MIB_PRP_HSR_partialStatistics:: Except multicast statistics all other statistics will be available for the user
* MIB_PRP_HSR_fullStatistics:: All statistics will be availabe for the user
*/
typedef enum {
  MIB_PRP_HSR_partialStatistics,
  MIB_PRP_HSR_fullStatistics,
  MIB_PRP_HSR_lastEntry = 0x7FFFFFFF
  /**< Entry is only used to ensure 4Byte size
  */
} MIB_PRP_HSR_statisticOptions_t;

#endif /* TSN_PRP_HSR_MODEL_H */