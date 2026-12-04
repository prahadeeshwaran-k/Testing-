
#ifndef __SES_PTP_CONFIG__
#define __SES_PTP_CONFIG__

#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <inttypes.h>

#include "SES_PORT_interface.h"
#include "SES_interface_management.h"
#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_time_synchronization.h"
#include "SES_port_api.h"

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
    TSN_ptp_instance_type_t instanceType;
    TSN_ptp_delay_mechanism_t delayMechanism;
} PtpConfig_t;

const char* getPtpInstanceTypeName(TSN_ptp_instance_type_t type);
int32_t sesConfigurePtpClock(PtpConfig_t *config);
void sesGetPtpParameters(int input);

#endif //__SES_PTP_CONFIG__
