#ifndef __SES_FRER_CONFIG__
#define __SES_FRER_CONFIG__

#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <inttypes.h>
#include <stdbool.h>
#include <endian.h>

#include "SES_frer.h"
#include "SES_vlan.h"
#include "SES_PORT_interface.h"
#include "SES_interface_management.h"
#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_port_api.h"
#include "SES_debug.h"

#define SES_PORT_0 0
#define SES_PORT_1 1
#define SES_PORT_2 2
#define SES_PORT_3 3
#define SES_PORT_4 4
#define SES_PORT_5 5

#define SES_PORTMAP_PORT_0 1
#define SES_PORTMAP_PORT_1 2
#define SES_PORTMAP_PORT_2 4
#define SES_PORTMAP_PORT_3 8
#define SES_PORTMAP_PORT_4 16
#define SES_PORTMAP_PORT_5 32

typedef enum {
    FRER_NODE_TALKER = 0,
    FRER_NODE_LISTENER = 1,
    FRER_NODE_RELAY = 2
} FrerNodeType_t;

typedef struct {
    FrerNodeType_t nodeType;                      // Talker, Listener, or Relay
    TSN_streamIdFunction_t streamIdType;          // TSN_nullStream, TSN_smacVlan, etc.

    /* Common L2 / L3 Parameters */
    uint8_t sourceMac[6];
    uint8_t destMac[6];
    uint16_t vlan;

    /* DMAC VLAN Specific (Active Dest MAC) */
    uint8_t activeDestMacDown[6];
    uint8_t activeDestMacUp[6];
    uint16_t vlanUp;

    /* IP Stream Specific */
    uint8_t sourceIp[4];
    uint8_t destIp[4];
    uint16_t sourcePort;
    uint16_t destPort;
    TSN_nextProtocol_t nextProtocol; // e.g., TSN_udp

    /* Mask and Match Specific */
    uint8_t sourceMacMask[6];
    uint8_t destMacMask[6];
    uint8_t msduMask[4];
    uint8_t msduMatch[4];
    uint16_t msduMaskLength;

    /* Hardware & Port Configuration */
    uint32_t egressPortMap;     // E.g., SES_PORTMAP_PORT_4 | SES_PORTMAP_PORT_5
    uint8_t ingressSplitPort;   // E.g., SES_PORT_1 (Used by Talker only)
    uint16_t historyLength;     // E.g., 5 (Used by Listener only)
    uint32_t resetTimeout;      // In ms, e.g. 0xFFFF
    bool takeNoSequence;        // IEEE 802.1CB: accept unsequenced/tagless frames instead of discarding
    uint32_t tagged;            // Tag identification type (TSN_tagged, TSN_priority, TSN_all)
    
} FrerConfig_t;

typedef struct {
    uint8_t sourcePort;        // The port receiving the traffic (e.g., SES_macPort4 or 0..5)
    uint8_t blockedPortMask;   // Bitmask of ports to isolate (e.g., (1 << 5) | (1 << 3))
} LoopProtectionRule_t;

/* Node Configuration API */
int32_t configure_adin6310_1_talker(int32_t *frerTableIndex);
int32_t configure_adin6310_2_listener(int32_t *listenerFrerTableIndex);
int32_t configure_adin6310_frer_node(FrerConfig_t *config, int32_t *frerTableIndex);



/* Loop Prevention API */
int32_t EX_ConfigureDynamicLoopPrevention(LoopProtectionRule_t *rules, uint8_t ruleCount);

#endif //__SES_FRER_CONFIG__
