
#ifndef CC_PTP_CONFIG_H
#define CC_PTP_CONFIG_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <inttypes.h>

#include "../h/ccPortInterface.h"
#include "../h/ccInterfaceManagement.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"
#include "../h/ccTimeSynchronization.h"
#include "../h/ccPortApi.h"



/**
 * PTP Clock Mode Comparison Table for ADIN6310
 * ------------------------------------------------------------------------------------------------
 * | Feature             | Ordinary Clock (OC) | Boundary Clock (BC)    | Transparent Clock (TC)  |
 * |---------------------|---------------------|------------------------|-------------------------|
 * | Number of Ports     | 1                   | Multiple (up to 6)     | Multiple (up to 6)      |
 * | PTP Role            | Master OR Slave     | Slave(1), Master(else) | Forwarding/Neutral      |
 * | Best Used As        | GM or End Node      | Intermediate Switch    | Simple low-jitter bridge|
 * | BMCA Participation  | Active              | Active                 | Inactive                |
 * ------------------------------------------------------------------------------------------------
 */

typedef struct
{
    uint8_t switchMac[6];
    uint8_t domainNumber;
    uint8_t priority1;
    uint8_t priority2;
    uint16_t numberPtpPorts;
    uint16_t linkPortNumber[6]; // Supports up to 6 ports for ADIN6310
    TSN_ptp_delay_mechanism_t delayMechanism;
} CC_ptpConfig_t;

/* Configure Transparent Clock using a Configuration Struct */
void CCTransparentClock1588E2E(CC_ptpConfig_t *config);
/* Configure Ordinary clock */
void CCOrdinaryClock1588GM(CC_ptpConfig_t *config);
/* Configure Boundary clock */
void CCBoundaryClock1588(CC_ptpConfig_t *config);
/* Configure IEEE 802.1AS (gPTP) Time-Aware System / PTP Relay */
void CCPtpInstance802_1AS(CC_ptpConfig_t *config);

#endif /* CC_PTP_CONFIG_H */