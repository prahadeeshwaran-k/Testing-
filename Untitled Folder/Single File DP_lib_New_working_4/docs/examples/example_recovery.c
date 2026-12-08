#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    /* Deliberately exercise validation before issuing a valid status read. */
    status = DP_TSN_GetLinkState(DP_TSN_MAX_PORTS);
    if (status == DP_TSN_PARAM_ERROR) {
        puts("Out-of-range port rejected. Retrying physical port 0.");
        int32_t link = DP_TSN_GetLinkState(0);
        status = link < 0 ? link : DP_TSN_OK;
    } else {
        fprintf(stderr, "Unexpected validation result (%" PRId32 ")\n", status);
        status = DP_TSN_UNEXPECTED_STATUS;
    }
    return example_finish(&setup, status);
}
