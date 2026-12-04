#ifndef ___TSN__
#define ___TSN__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <inttypes.h>
#include <errno.h>

#include "SES_PORT_interface.h"
#include "SES_interface_management.h"
#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_port_api.h"
#include "SES_firmware_update.h"
#include "SES_firmware_update_examples.h"
#include "SES_event.h"
#include "SES_frer.h"
#include "SES_igmp.h"
#include "SES_lldp.h"
#include "SES_mrp.h"
#include "SES_mstp.h"
#include "SES_preemption.h"
#include "SES_prp_hsr.h"
#include "SES_psfp.h"
#include "SES_scheduled_traffic.h"
#include "SES_sendlist.h"
#include "SES_stream.h"
#include "SES_switch_time.h"
#include "SES_time_synchronization.h"
#include "SES_vlan.h"


#include "SES_ptp_config.h"
#include "SES_vlan_config.h"
#include "SES_frer_config.h"
#include "SES_preemption_config.h"
#include "SES_firmware_update_config.h"

#include "cJSON.h"

typedef struct S_TSN_Init {
    int32_t                     interfaceId;
    sesID_t                     deviceId;
    uint8_t                     portCount;
    uint8_t                     primaryMac[6];
    SES_portInit_t              initializePorts_p[6];
    SES_PORT_SpidevInitParams_t spiInitParams;
    uint8_t                     arrUcHostMac[6];
    SES_driverFunctions_t       driverFunctions;
} TSN_Init;

#endif //___TSN__
