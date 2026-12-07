#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    const uint8_t ingress = 2;
    uint8_t index = 0;
    status = DP_TSN_PSFP_AllocateStreamFilter((uint8_t)(1U << ingress), &index);
    if (status == DP_TSN_OK) {
        S_DP_TSN_PSFP_StreamFilterConfig_t filter = {
            .m_ucPort = ingress, .m_ucStreamFilterIndex = index,
            .m_uiPriority = 4, .m_uiMaxSduSize = 850,
            .m_ucStreamGateRef = UINT8_MAX, .m_ucFlowMeterRef = UINT8_MAX
        };
        status = DP_TSN_PSFP_SetStreamFilter(&filter);
        if (status == DP_TSN_OK) {
            S_DP_TSN_StreamConfig_t stream = {
                .m_arrucMacAddress = {0x02, 0, 0, 0, 0x22, 0x22},
                .m_usVlanId = 100, .m_ucEgressPortMap = (1U << 3),
                .m_iReceiveFilterIndex = index
            };
            uint16_t lookup = 0;
            status = DP_TSN_AddStream(&stream, &lookup);
            if (status == DP_TSN_OK) {
                S_DP_TSN_StreamStatus_t entry = {0};
                status = DP_TSN_GetStreamStatus(lookup, &entry);
                if (status == DP_TSN_OK)
                    printf("Lookup %u, receive filter %d\n",
                           (unsigned)lookup, (int)entry.m_iReceiveFilterIndex);
            }
            S_DP_TSN_PSFP_StreamFilterStatus_t report = {0};
            if (status == DP_TSN_OK)
                status = DP_TSN_PSFP_GetStreamFilterStatus(ingress, index, &report);
            if (status == DP_TSN_OK) {
                printf("Filter %u valid %u. Press Enter to remove the filter.\n",
                       (unsigned)index, (unsigned)report.m_ucValid);
                (void)getchar();
            }
        }
        int32_t removed = DP_TSN_PSFP_DisableStreamFilter(ingress, index);
        if (status == DP_TSN_OK)
            status = removed;
        /* The lookup entry needs separate lab cleanup. DP exposes no delete API. */
    }
    return example_finish(&setup, status);
}
