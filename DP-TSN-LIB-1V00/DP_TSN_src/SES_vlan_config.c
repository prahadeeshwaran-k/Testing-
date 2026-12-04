#include "SES_vlan_config.h"

/* Helper to convert 0-based port index (0..5) or SES_mac_t to SES_mac_t (SES_macPort0..SES_macPort5) */
inline SES_mac_t normalize_vlan_port_mac(SES_mac_t port) {
    if (port >= SES_macPort0 && port <= SES_macPort5) {
        return port; // Already valid SES_mac_t (1..6), do not add offset again
    }
    if ((int)port == 0) {
        return SES_macPort0;
    }
    return port;
}

// Configures the port map for a specific VLAN ID across all 6 ports
// map format (2 bits per port):
// bits 1-0: port 0, bits 3-2: port 1, bits 5-4: port 2,
// bits 7-6: port 3, bits 9-8: port 4, bits 11-10: port 5
// 00 = No Learn/No Forward, 01 = Forward, 10 = Learn, 11 = Learn & Forward
int32_t sesSetVlanModeMap(uint16_t VID, uint16_t map) {
    // Hardware Limits
    const uint16_t MIN_VID = 1;
    const uint16_t MAX_VID = 4094;
    const uint16_t MAX_MAP = 0x0FFF; // 6 ports * 2 bits = 12 bits max

    if (VID < MIN_VID || VID > MAX_VID) {
        return SES_PARAM_ERROR;
    }

    if (map > MAX_MAP) {
        return SES_PARAM_ERROR;
    }

    // Apply configuration to hardware (htole16 handled inside driver for PPC)
    return SES_SetVlanMode(VID, map);
}

void ses_GetVlanStatus(SES_mac_t target_port, uint16_t target_vlan_id, SES_vlanStatus_t *status) {
    if (status == NULL) {
        return; 
    }

    SES_mac_t mac = normalize_vlan_port_mac(target_port);

    // 1. Get Learning/Forwarding Mode for this specific VLAN
    status->mode_rv = SES_GetVlanPortMode(mac, target_vlan_id, &status->mode);

    // 2. Get Port Type (Trunk vs Access)
    status->type_rv = SES_GetVlanPortType(mac, &status->type);
}

void ses_GeVlanStatus(SES_mac_t target_port, uint16_t target_vlan_id, SES_vlanStatus_t *status) {
    ses_GetVlanStatus(target_port, target_vlan_id, status);
}

int32_t sesSetVlanPortMode(SES_mac_t target_port, uint16_t VID, SES_vlanMode_t mode) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_SetVlanPortMode(mac, VID, mode);
}

int32_t sesSetVlanPortModeAll(SES_mac_t target_port, SES_vlanMode_t mode) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_SetVlanPortModeAll(mac, mode);
}

int32_t sesSetVlanPortType(SES_mac_t target_port, uint16_t vid_start, uint16_t vid_end, uint8_t vlanHeaderPcp, SES_vlanPortType_t type) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_SetVlanPortType(mac, vid_start, vid_end, vlanHeaderPcp, type);
}

int32_t sesConfigureAccessPort(SES_mac_t target_port, uint16_t vid, uint8_t pcp) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_SetVlanPortType(mac, vid, vid, pcp, SES_vlanAccess);
}

int32_t sesConfigureTrunkPort(SES_mac_t target_port, uint16_t vid_start, uint16_t vid_end, uint8_t pcp) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_SetVlanPortType(mac, vid_start, vid_end, pcp, SES_vlanTrunk);
}

int32_t sesResetVlanPort(SES_mac_t target_port) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_ResetVlanPort(mac);
}

int32_t sesGetVlanForwardingList(SES_mac_t target_port, uint16_t *vidList, uint16_t *vidCount) {
    SES_mac_t mac = normalize_vlan_port_mac(target_port);
    return SES_GetVlanForwardingList(mac, vidList, vidCount);
}
