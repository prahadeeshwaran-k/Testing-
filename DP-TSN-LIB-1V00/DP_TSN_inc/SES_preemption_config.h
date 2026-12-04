#ifndef __SES_PREEMPTION_CONFIG__
#define __SES_PREEMPTION_CONFIG

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <inttypes.h>

#include "SES_PORT_interface.h"
#include "SES_interface_management.h"
#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_port_api.h"
#include "SES_preemption.h"

typedef struct {
    uint8_t support;
    uint8_t ignorepeer;
    uint8_t verifyperiod;
    uint8_t verifydisable;
    uint8_t expressqueuemask;
    int32_t portmac;
    int32_t minfragmentsize;
} PreemptionConfig;

int32_t sesSetPreemptionConfiguration(PreemptionConfig* configs);
int32_t sesDisablePreemption(SES_mac_t port);

#endif //__SES_PREEMPTION_CONFIG__