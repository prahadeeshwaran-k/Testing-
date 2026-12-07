#include "example_board.h"

static void progress(uint8_t status)
{
    printf("Firmware status %u\n", (unsigned)status);
}

int main(int argc, char **argv)
{
    /* Require an explicit file argument before issuing an update. */
    if (argc != 4) {
        fprintf(stderr, "Usage: %s HOST_MAC SWITCH_MAC IMAGE.bin\n", argv[0]);
        return EXIT_FAILURE;
    }

    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    status = DP_TSN_UploadFirmwareFromBin(setup.iInterfaceId, argv[3], progress);
    if (status == DP_TSN_OK)
        puts("Firmware transfer completed and switch responded after reboot.");
    return example_finish(&setup, status);
}
