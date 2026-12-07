#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Init uses the board-specific RGMII/PHY profile in example_board.h. */
    S_DP_TSN_AppInfo_t firmware = {0};
    status = DP_TSN_GetFirmwareVersion(&firmware);
    if (status == DP_TSN_OK) {
        printf("Switch %.*s, firmware %.*s\n", (int)sizeof(firmware.szName),
               firmware.szName, (int)sizeof(firmware.szVersion), firmware.szVersion);
        int32_t link = DP_TSN_GetLinkState(0);
        if (link < 0)
            status = link;
        else
            printf("Port 0 link %s\n", link == DP_TSN_LINK_UP ? "up" : "down");
    }
    return example_finish(&setup, status);
}
