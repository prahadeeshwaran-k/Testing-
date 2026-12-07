#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    for (unsigned port = 0; port < DP_TSN_MAX_PORTS; ++port) {
        S_DP_TSN_PortStatistic_t counters = {0};
        DP_TSN_mac_t mac = (DP_TSN_mac_t)(DP_TSN_macPort0 + port);
        status = DP_TSN_GetPortStatus(mac, &counters);
        if (status != DP_TSN_OK)
            break;
        printf("Port %u RX bytes %" PRIu32 ", TX bytes %" PRIu32 "\n",
               port, counters.uiRxByte, counters.uiTxByte);
    }
    return example_finish(&setup, status);
}
