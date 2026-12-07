#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    const uint8_t port = 0;
    uint64_t seconds = 0;
    uint32_t nanoseconds = 0;
    status = DP_TSN_GetGateTime(port, &seconds, &nanoseconds);
    if (status == DP_TSN_OK && seconds > UINT64_MAX - 2)
        status = DP_TSN_PARAM_ERROR;
    if (status == DP_TSN_OK) {
        S_DP_TSN_Sched_Gate_Params_t schedule = {
            .m_ucPort = port, .m_ucGateEnabled = 1, .m_ucConfigChange = 1,
            .m_ucAdminGateStates = 0xFF, .m_ucControlListLength = 2,
            .m_arrControlList = {
                {DP_TSN_SCHED_SET_GATE_STATES, 250000, 0x81},
                {DP_TSN_SCHED_SET_GATE_STATES, 250000, 0x82}
            },
            .m_uiAdminCycleTimeNumerator = 1, .m_uiAdminCycleTimeDenominator = 2000,
            .m_ullAdminBaseTimeSeconds = seconds + 2,
            .m_uiAdminBaseTimeNanoseconds = nanoseconds
        };
        status = DP_TSN_Set_ScheduledTrafficGateParams(port, &schedule);
        if (status == DP_TSN_OK) {
            puts("Schedule accepted. Wait past the base time, then press Enter.");
            (void)getchar();
            S_DP_TSN_Sched_Gate_Operational_t operational = {0};
            status = DP_TSN_Get_ScheduledTrafficGateOperational(port, &operational);
            if (status == DP_TSN_OK)
                printf("Pending %u, operational gates 0x%02X\n",
                       (unsigned)operational.m_ucConfigPending,
                       (unsigned)operational.m_ucOperGateStates);
            int32_t disabled = DP_TSN_Disable_ScheduledTraffic(port);
            if (status == DP_TSN_OK)
                status = disabled;
        }
    }
    return example_finish(&setup, status);
}
