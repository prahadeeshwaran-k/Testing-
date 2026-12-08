#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Two lab streams use source MAC + VID (SES stream identification type 2). */
    S_DP_TSN_FrerConfig config[] = {
        {.m_uiNodeType = DP_TSN_FRER_NODE_TALKER, .m_uiStreamIdType = 2,
         .m_arrucSourceMac = {0x02, 0, 0, 0, 0, 0x0B}, .m_usVlan = 100,
         .m_uiEgressPortMap = 0x03, .m_ucIngressSplitPort = 5, .m_uiTagged = 1},
        {.m_uiNodeType = DP_TSN_FRER_NODE_LISTENER, .m_uiStreamIdType = 2,
         .m_arrucSourceMac = {0x02, 0, 0, 0, 0, 0x0C}, .m_usVlan = 100,
         .m_uiEgressPortMap = 0x20, .m_usHistoryLength = 5,
         .m_uiResetTimeout = 10000, .m_uiTagged = 1}
    };
    S_DP_TSN_FrerStreamData stream[2] = {{.StreamIndex = -1}, {.StreamIndex = -1}};
    status = DP_TSN_FRER_Init(config, 2, stream);
    if (status == DP_TSN_OK) {
        printf("Generation %" PRId32 ", recovery %" PRId32 "\n",
               stream[0].StreamIndex, stream[1].StreamIndex);
        puts("Send test traffic and press Enter to read listener counters.");
        (void)getchar();
        S_DP_TSN_FRER_Status report = {0};
        status = DP_TSN_FRER_Status((uint32_t)stream[1].StreamIndex, &report);
        for (size_t port = 0; port < report.ucNumPortsPopulated; ++port) {
            const DP_TSN_FRER_Port_Stats_t *row = &report.arrPortStats[port];
            if (row->iReadStatus == DP_TSN_OK)
                printf("Port %u passed %" PRIu64 "\n", (unsigned)row->ucPort, row->ullPassedPkts);
            else
                fprintf(stderr, "Port %u status %" PRId32 "\n", (unsigned)row->ucPort, row->iReadStatus);
        }
    }
    /* Preserve and attempt cleanup for successful elements after partial setup. */
    for (size_t i = 2; i-- > 0;) {
        if (stream[i].StreamIndex < 0)
            continue;
        int32_t removed = DP_TSN_FRER_Remove(&stream[i]);
        if (removed != DP_TSN_OK)
            fprintf(stderr, "FRER removal failed (%" PRId32 ")\n", removed);
        if (status == DP_TSN_OK)
            status = removed;
    }
    return example_finish(&setup, status);
}
