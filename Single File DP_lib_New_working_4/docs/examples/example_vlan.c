#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Use a lab VID. The global map 0x0FFF enables learning/forwarding on six ports. */
    const uint16_t vid = 100;
    S_DP_TSN_Vlan_Status_t report = {0};
    status = DP_TSN_SetVlanMode(vid, 0x0FFF);
    bool accessChanged = false;
    bool trunkChanged = false;
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureAccessPort(DP_TSN_macPort0, vid, 3);
        accessChanged = status == DP_TSN_OK;
    }
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureTrunkPort(DP_TSN_macPort1, vid, vid, 3);
        trunkChanged = status == DP_TSN_OK;
    }
    if (status == DP_TSN_OK)
        status = DP_TSN_GetVlanStatus(DP_TSN_macPort1, vid, &report);
    if (status == DP_TSN_OK)
        printf("VLAN %u mode %" PRId32 ", port type %" PRId32 "\n",
               (unsigned)vid, report.mode, report.type);

    /* Lab teardown clears the affected ports' VLAN configuration. */
    int32_t access = accessChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort0) : DP_TSN_OK;
    int32_t trunk = trunkChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort1) : DP_TSN_OK;
    if (status == DP_TSN_OK)
        status = access != DP_TSN_OK ? access : trunk;
    return example_finish(&setup, status);
}
