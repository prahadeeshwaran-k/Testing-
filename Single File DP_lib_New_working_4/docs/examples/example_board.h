#ifndef DP_TSN_EXAMPLE_BOARD_H
#define DP_TSN_EXAMPLE_BOARD_H

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DP_TSN_lib.h"

/* Example fixture from the repository config. Adapt the port profile to the board. */
static inline int32_t example_attach(int argc, char **argv, S_DP_TSN_Init_t *setup)
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s HOST_MAC SWITCH_MAC [feature arguments]\n", argv[0]);
        return DP_TSN_PARAM_ERROR;
    }

    *setup = (S_DP_TSN_Init_t){
        .iInterfaceId = DP_TSN_UNASSIGNED_ID,
        .iDeviceId = DP_TSN_UNASSIGNED_ID,
        .ucPortCount = DP_TSN_MAX_PORTS,
        .ucInterfaceFlag = DP_TSN_INTF_ETH
    };
    if (strlen(argv[1]) != 17 || strlen(argv[2]) != 17 ||
        strspn(argv[2], "0123456789abcdefABCDEF:") != 17)
        return DP_TSN_PARAM_ERROR;

    unsigned mac[DP_TSN_MAC_LEN];
    int consumed = 0;
    if (sscanf(argv[2], "%2x:%2x:%2x:%2x:%2x:%2x%n",
               &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5],
               &consumed) != DP_TSN_MAC_LEN || consumed != 17)
        return DP_TSN_PARAM_ERROR;

    memcpy(setup->stEthInitParams.szHostMac, argv[1], 18);
    for (size_t octet = 0; octet < DP_TSN_MAC_LEN; ++octet)
        setup->arrUcPrimaryMac[octet] = (uint8_t)mac[octet];

    static const uint16_t phyAddress[DP_TSN_MAX_PORTS] = {0, 1, 2, 4, 8, 9};
    for (size_t port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        setup->arrStInitializePorts[port] = (DP_TSN_PortInit_t){
            .uiEnablePort = 1,
            .eMii = DP_TSN_RGMII_MODE,
            .stMiiClkDelays = {.ucEnableTxDelay = port >= 1 && port <= 3},
            .ucLinkStatusPolarity = port == 0,
            .ePhyType = DP_TSN_PHY_ADIN1300,
            .stPhyConfig = {
                .bAutoNegEnable = true,
                .usPhyAddr = phyAddress[port],
                .eSpeed = port == 1 ? DP_TSN_PHY_SPEED_100 : DP_TSN_PHY_SPEED_1000,
                .eDuplexMode = DP_TSN_PHY_DUPLEX_MODE_FULL,
                .eCrossover = DP_TSN_AUTO_MDI
            }
        };
    }
    return DP_TSN_Init(setup);
}

static inline int example_finish(S_DP_TSN_Init_t *setup, int32_t status)
{
    int32_t detach = DP_TSN_DeInit(setup);
    if (status != DP_TSN_OK)
        fprintf(stderr, "Operation failed (%" PRId32 ")\n", status);
    if (detach != DP_TSN_OK)
        fprintf(stderr, "Detach failed (%" PRId32 ")\n", detach);
    return status == DP_TSN_OK && detach == DP_TSN_OK ? EXIT_SUCCESS : EXIT_FAILURE;
}
#endif
