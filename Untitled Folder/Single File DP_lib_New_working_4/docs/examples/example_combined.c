#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    S_DP_TSN_PtpConfig ptp = {
        .m_ucPriority1 = 200, .m_ucPriority2 = 200, .m_usNumberPtpPorts = 2,
        .m_arrusLinkPortNumber = {2, 6}, .m_iInstanceType = 4, .m_iDelayMechanism = 2
    };
    memcpy(ptp.m_arrucSwitchMac, setup.arrUcPrimaryMac, DP_TSN_MAC_LEN);
    uint32_t instance = 0;
    status = DP_TSN_PTP_Init(&ptp, &instance);
    bool ptpActive = status == DP_TSN_OK;
    if (status == DP_TSN_OK)
        status = DP_TSN_SetVlanMode(100, 0x0FFF);
    bool accessChanged = false;
    bool trunkChanged = false;
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureAccessPort(DP_TSN_macPort0, 100, 3);
        accessChanged = status == DP_TSN_OK;
    }
    if (status == DP_TSN_OK) {
        status = DP_TSN_ConfigureTrunkPort(DP_TSN_macPort1, 100, 100, 3);
        trunkChanged = status == DP_TSN_OK;
    }

    S_DP_TSN_PtpStatusReport report = {0};
    if (status == DP_TSN_OK)
        status = DP_TSN_PTP_Status(instance, &report);
    if (status == DP_TSN_OK)
        printf("VLAN 100 configured, PTP instance %" PRIu32 ", %d ports\n",
               instance, report.m_iNumPorts);

    int32_t access = accessChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort0) : DP_TSN_OK;
    int32_t trunk = trunkChanged ? DP_TSN_ResetVlanPort(DP_TSN_macPort1) : DP_TSN_OK;
    if (status == DP_TSN_OK)
        status = access != DP_TSN_OK ? access : trunk;
    if (ptpActive) {
        int32_t deleted = DP_TSN_PTP_DeInit(instance);
        if (status == DP_TSN_OK)
            status = deleted;
    }
    return example_finish(&setup, status);
}
