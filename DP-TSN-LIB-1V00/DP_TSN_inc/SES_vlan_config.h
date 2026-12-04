#ifndef __SES_VLAN_CONFIG__
#define __SES_VLAN_CONFIG__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <inttypes.h>
#include <stdbool.h>
#include <endian.h>

#include "SES_PORT_interface.h"
#include "SES_interface_management.h"
#include "SES_codes.h"
#include "SES_switch.h"
#include "SES_port_api.h"
#include "SES_vlan.h"

typedef struct {
    SES_vlanMode_t mode;
    SES_vlanPortType_t type;
    int32_t mode_rv;      // Stores the return value of SES_GetVlanPortMode
    int32_t type_rv;      // Stores the return value of SES_GetVlanPortType
} SES_vlanStatus_t;

/* Status and Query */

void ses_GetVlanStatus(SES_mac_t target_port, uint16_t target_vlan_id, SES_vlanStatus_t *status);
void ses_GeVlanStatus(SES_mac_t target_port, uint16_t target_vlan_id, SES_vlanStatus_t *status); // Compatibility alias

/* Port mode configuration */
int32_t sesSetVlanModeMap(uint16_t VID, uint16_t map);
int32_t sesSetVlanPortMode(SES_mac_t target_port, uint16_t VID, SES_vlanMode_t mode);
int32_t sesSetVlanPortModeAll(SES_mac_t target_port, SES_vlanMode_t mode);

/* Port type (Access / Trunk) configuration */
int32_t sesSetVlanPortType(SES_mac_t target_port, uint16_t vid_start, uint16_t vid_end, uint8_t vlanHeaderPcp, SES_vlanPortType_t type);
int32_t sesConfigureAccessPort(SES_mac_t target_port, uint16_t vid, uint8_t pcp);
int32_t sesConfigureTrunkPort(SES_mac_t target_port, uint16_t vid_start, uint16_t vid_end, uint8_t pcp);
int32_t sesResetVlanPort(SES_mac_t target_port);

/* VLAN forwarding query */
int32_t sesGetVlanForwardingList(SES_mac_t target_port, uint16_t *vidList, uint16_t *vidCount);

/* Port index normalization */
SES_mac_t normalize_vlan_port_mac(SES_mac_t port);

#endif //__SES_VLAN_CONFIG__
