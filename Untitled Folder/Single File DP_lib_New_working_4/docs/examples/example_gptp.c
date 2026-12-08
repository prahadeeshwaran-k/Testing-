#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* SES model values 4 = PTP relay and 2 = instance-specific P2P. */
    S_DP_TSN_PtpConfig config = {
        .m_ucDomainNumber = 0, .m_ucPriority1 = 200, .m_ucPriority2 = 200,
        .m_usNumberPtpPorts = 2, .m_arrusLinkPortNumber = {2, 6},
        .m_iInstanceType = 4, .m_iDelayMechanism = 2
    };
    memcpy(config.m_arrucSwitchMac, setup.arrUcPrimaryMac, DP_TSN_MAC_LEN);
    uint32_t instance = 0;
    status = DP_TSN_PTP_Init(&config, &instance);
    if (status == DP_TSN_OK) {
        S_DP_TSN_PtpStatusReport report = {0};
        S_DP_TSN_SwitchTime_t time = {0};
        status = DP_TSN_PTP_Status(instance, &report);
        if (status == DP_TSN_OK)
            status = DP_TSN_PTP_GetSwitchTime(instance, &time);
        if (status == DP_TSN_OK)
            printf("Instance %" PRIu32 ", %d ports, time %" PRIu64 ".%09" PRIu32 "\n",
                   instance, report.m_iNumPorts, time.m_ullSeconds, time.m_uiNanoseconds);
        int32_t deleted = DP_TSN_PTP_DeInit(instance);
        if (status == DP_TSN_OK)
            status = deleted;
    }
    return example_finish(&setup, status);
}
