#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    printf("Interface %" PRId32 ", device %" PRId32 "\n",
           setup.iInterfaceId, setup.iDeviceId);
    return example_finish(&setup, status);
}
