/*
 *  Copyright (c)  2019 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc.
 *  and its licensors.
 *
 */
#ifndef _SMP_ETH_FORK_H
#define _SMP_ETH_FORK_H

#include <stdint.h>
#include <stddef.h>

#include "SES_frame_api.h"
#include "SES_port_api.h"

#define SMP_FORK_OK                    (0)
#define SMP_FORK_NO_CHANGE             (1)

#define SMP_FORK_ERROR                 (-1)
#define SMP_FORK_ALREADY_INITIALIZED   (-2)
#define SMP_FORK_NO_RESOURCES          (-3)
#define SMP_FORK_NOT_INITIALIZED       (-4)

/*************************************
-- design notes:
Receive --
a) first order sort by frame type
-- if on the list, call the callback for the request frame type,
only one callback per type
-- if not on the list go to second order sort
a) second order sort by destination address
-- if on the list, call the callback for the address
register addresses that are exclusive to the host,
callback forwards the message (e.g. over SPI)
-- if not on the list go to third order sort
b) second order sort by Ethertype
-- callback for each supported Ethertype
-- discard anything that isn't registered.

Transmit --
accept N simultaneous entries
-- first pass N = 1
supports messaging/Boot ROM case
-- second pass N > 1
all same priority (one queue with N entries)
-- third pass
multiple priorities (multiple queues)

For receive, if there is a destination address that is
handled in part locally and in part on host (over SPI),
e.g. handle LLDP locally, PTP at host,
don't register the MAC address,
register handlers for LLDP (handle frames)
and PTP (forward frames)


************************************/

/* Format for function called when a frame is received
 *
 *  length            -- size in bytes of the frame received
 *  data_p            -- pointer to the beginning of the Ethernet frame (dest)
 *  rxPort            -- port the frame was received on
 *  frameType         -- enum to indicate which frame type
 *  timestamp_p       -- pointer to a timestamp
 *
 */
typedef int32_t(*SMP_forkRecvCallback_t)(int32_t length,
                                         void *data_p,
                                         int32_t rxPort,
                                         int32_t frameType,
                                         SES_timeSpec_t *timestamp_p);

/* Initialize the Ethernet fork unit
 *
 * return SMP_FORK_OK                     on success
 *        SMP_FORK_ALREADY_INITIALIZED    on repeated calls
 */
int32_t SMP_ForkInit(void);

/* Install callback to call for a given Ethertype and any additional data at a
 * specific location after the ethertype
 *   -- these will be called on frames that don't match a
 *      registered MAC address
 *
 * NOTE : Maximum of 3 distinct matches can be performed apart from the ethertype
 *        using the SES_matchData_t
 *
 *   sesId                -- device handle for the callback to be applied to
 *   ethertype            -- given a frame with this Ethertype,
 *                           call the registered function
 *   ethertypeMask        -- used to identify which bits of the two byte ethertype to use for compare
 *   matchCount           -- number of matches to be done after ethertype
 *   matchData_p          -- pointer to the data list to be compared against after matching the
 *                           ethertype
 *
 * Example 1:  Check for IGMP protocol encapsulated by IPv4 packet. Set ethertype
 *             to 0x0800, ethertype mask to 0xffff to match all bits of ethertype,
 *             the match count is set to 1 as we're only interested in IPv4 protocol
 *             Set matchData_p, data to 0x02 (IGMP protocol), mask to 0xff to match
 *             all bits and offset to 9. If the upper nibble is only desired, then
 *             0xf0 would be used for mask.
 *
 *   attributeRequestMask -- bit mask value that determines what frame attributes
 *                           a returned to the callback
 *   rxCallback_p         -- function to call on receipt of frame
 *   cbParam_p            -- parameter to pass to callback on receipt of frame
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ALREADY_INITIALIZED   on repeated calls for an Ethertype
 *        SMP_FORK_NO_RESOURCES          if no room available in unit
 *        SMP_FORK_ERROR                 on invalid parameter
 */
extern int32_t SMP_ForkRegisterEthertypeForDevice(sesID_t sesId,
                                                  uint16_t ethertype,
                                                  uint16_t ethertypeMask,
                                                  uint8_t matchCount,
                                                  const SES_matchData_t *matchData_p,
                                                  uint32_t attributeRequestMask,
                                                  SES_rxCallback_tp rxCallback_p,
                                                  void *cbParam_p);

static inline int32_t SMP_ForkRegisterEthertype(uint16_t ethertype,
                                                uint16_t ethertypeMask,
                                                uint8_t matchCount,
                                                const SES_matchData_t *matchData_p,
                                                uint32_t attributeRequestMask,
                                                SES_rxCallback_tp rxCallback_p,
                                                void *cbParam_p)
{
  return (SMP_ForkRegisterEthertypeForDevice(DEFAULT_SES_DEVICE_ID,
                                             ethertype,
                                             ethertypeMask,
                                             matchCount,
                                             matchData_p,
                                             attributeRequestMask,
                                             rxCallback_p,
                                             cbParam_p));
}

/* Install callback to call for a given Ethertype
 *   -- these will be called on frames that don't match a
 *      registered MAC address
 *
 *   ethertype            -- given a frame with this Ethertype,
 *                           call the registered function
 *   attributeRequestMask -- bit mask value that determines what frame attributes
 *                           a returned to the callback
 *   rxCallback_p         -- function to call on receipt of frame
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ALREADY_INITIALIZED   on repeated calls for an Ethertype
 *        SMP_FORK_NO_RESOURCES          if no room available in unit
 *        SMP_FORK_ERROR                 on invalid parameter
 */
static inline int32_t SMP_ForkRegisterEthertypeOnly(uint16_t ethertype,
                                                    uint32_t attributeRequestMask,
                                                    SES_rxCallback_tp rxCallback_p)
{
  return (SMP_ForkRegisterEthertypeForDevice(DEFAULT_SES_DEVICE_ID,
                                             ethertype,
                                             0xFFFF,
                                             0,
                                             NULL,
                                             attributeRequestMask,
                                             rxCallback_p,
                                             NULL));
}

/* Install callback to call for a given MAC Address
 *   -- if a frame destination address matches a registered MAC, the
 *      associated handler will be called, NOT a registered Ethertype handler
 *
 *   sesId                -- device handle for the callback to be applied to
 *   mac_p                -- pointer to a 6 byte MAC address
 *   attributeRequestMask -- bit mask value that determines what frame attributes
 *                           a returned to the callback
 *   rxCallback_p         -- function to call on receipt of frame
 *   cbParam_p            -- parameter to pass to callback on receipt of frame
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ALREADY_INITIALIZED   on repeated calls for a given address
 *        SMP_FORK_NO_RESOURCES          if no room available in unit
 *        SMP_FORK_ERROR                 on invalid parameter
 */
extern int32_t SMP_ForkRegisterMacForDevice(sesID_t sesId,
                                            uint8_t *mac_p,
                                            uint32_t attributeRequestMask,
                                            SES_rxCallback_tp rxCallback_p,
                                            void *cbParam_p);

static inline int32_t SMP_ForkRegisterMAC(uint8_t *mac_p,
                                          uint32_t attributeRequestMask,
                                          SES_rxCallback_tp rxCallback_p,
                                          void *cbParam_p)
{
  return (SMP_ForkRegisterMacForDevice(DEFAULT_SES_DEVICE_ID,
                                       mac_p,
                                       attributeRequestMask,
                                       rxCallback_p,
                                       cbParam_p));
}

/* Install callback to call for a given switch port
 *   -- if a frame received matches a registered port, the
 *      associated handler will be called
 *
 *   rxPort               -- given ethernet switch port, call the registered function
 *   attributeRequestMask -- bit mask value that determines what frame attributes
 *                           a returned to the callback
 *   rxCallback_p         -- function to call on receipt of frame
 *   cbParam_p            -- parameter to pass to callback on receipt of frame
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ALREADY_INITIALIZED   on repeated calls for a given address
 *        SMP_FORK_NO_RESOURCES          if no room available in unit
 *        SMP_FORK_ERROR                 on invalid parameter
 */
extern int32_t SMP_ForkRegisterPort(uint32_t rxPort,
                                    uint32_t attributeRequestMask,
                                    SES_rxCallback_tp rxCallback_p,
                                    void *cbParam_p);

/* Install callback to call for a frame type
 *   -- if a frame destination address matches a frame type, the
 *      associated handler will be called, NOT a registered MAC or Ethertype
 *      handler
 *   -- frameType here is of type SES_DRV_ethFrameType_t
 *   -- this function should only be used in the assist engine firmware
 *
 *   frameType      -- SES_DRV_ethFrameType_t frame description
 *   rxCallback_p   -- function to call on receipt of frame
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ALREADY_INITIALIZED   on repeated calls for a given address
 *        SMP_FORK_NO_RESOURCES          if no room available in unit
 *        SMP_FORK_ERROR                 on invalid parameter
 */
extern int32_t SMP_ForkRegisterFrameType(int32_t frameType,
                                         SMP_forkRecvCallback_t rxCallback_p);

/* Remove callback registered for a given MAC Address
 *   -- This function will remove the associated handler
 *       if the provided mac address has a callback already registered
 *
 *   sesId                -- device handle for the callback to be remvoed from
 *   mac_p                -- pointer to a 6 byte MAC address
 *
 * return SMP_FORK_OK                    on success
 *
 */
extern int32_t SMP_ForkRemoveMacForDevice(sesID_t sesId, uint8_t *mac_p);

static inline int32_t SMP_ForkRemoveMAC(uint8_t *mac_p)
{
  return (SMP_ForkRemoveMacForDevice(DEFAULT_SES_DEVICE_ID, mac_p));
}

/* Remove callback registered for a given ethertype
 *   -- This function will remove the associated handler
 *       if the provided ethertype has a callback already registered
 *
 *   sesId                -- device handle for the callback to be removed from
 *   ethertype            -- frame ethertype of interest
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ERROR                 on failure
 *
 */
extern int32_t SMP_ForkRemoveEtypeForDevice(sesID_t sesId, uint16_t ethertype);

static inline int32_t SMP_ForkRemoveEtype(uint16_t ethertype)
{
  return (SMP_ForkRemoveEtypeForDevice(DEFAULT_SES_DEVICE_ID, ethertype));
}

/* Remove callback registered for a given switch port
 *   -- This function will remove the associated handler
 *       if the provided switch port has a callback already registered
 *
 *   port            -- switch port of interest
 *
 * return SMP_FORK_OK                    on success
 *        SMP_FORK_ERROR                 on failure
 *
 */
extern int32_t SMP_ForkRemovePort(uint32_t rxPort);

/**
 * @brief Provide received data to the fork for processing
 *
 *
 * @param [in]  sesId         ID of target SES device
 *
 * @param [in]  intfType      Interface type, SES_PORT_ethInterface
 *                            or SES_PORT_spiInterface
 *
 * @param [in]  size          Size in bytes of the entire message or set of
 *                            messages
 *
 * @param [in]  data_p        Pointer to message contents
 *
 * @param [in]  rxPort        SES port the frame is received on
 *
 * @param [in]  frameType     Specialized information on frame indicating
 *                            standard vs. preemption verify/response verify
 *
 * @param [in]  timestamp_p   Ingress timestamp of the received frame
 *
 * @return
 *   - #SMP_OK on success
 *   - #SMP_ERROR on failure
 */
int32_t SMP_ForkReceiveMessage(sesID_t sesId,
                               SES_PORT_intfType_t intfType,
                               int32_t size,
                               void *data_p,
                               int32_t rxPort,
                               int32_t frameType,
                               SES_timeSpec_t* timestamp_p);

#endif  /* _SMP_ETH_FORK_H */