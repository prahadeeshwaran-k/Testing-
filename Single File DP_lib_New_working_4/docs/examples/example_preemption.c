#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    S_DP_TSN_PreemptionConfig_t config[DP_TSN_MAX_PORTS] = {0};
    for (size_t port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        config[port].m_iPortMac = DP_TSN_macPort0 + (int)port;
        config[port].m_ucVerifyPeriod = 10;
        config[port].m_ucExpressQueueMask = 0xFF;
    }
    config[0].m_ucSupport = 1;
    config[0].m_ucExpressQueueMask = 0x08;
    status = DP_TSN_Set_Preemption(config);
    if (status == DP_TSN_OK) {
        S_DP_TSN_PreemptionStatus_t report = {0};
        status = DP_TSN_Get_PreemptionStatus(DP_TSN_macPort0, &report);
        if (status == DP_TSN_OK)
            printf("Verify state %" PRId32 ", Tx active %" PRIu32 "\n",
                   report.m_eVerifyStatus, report.m_uiStatusTx);
        int32_t disabled = DP_TSN_Disable_Preemption(DP_TSN_macPort0);
        if (status == DP_TSN_OK)
            status = disabled;
    }
    return example_finish(&setup, status);
}
