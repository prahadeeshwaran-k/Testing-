#include "example_board.h"

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    char input[32];
    for (;;) {
        printf("[1] Port 0 link   [0] Exit\nSelect: ");
        fflush(stdout);
        if (fgets(input, sizeof(input), stdin) == NULL || strcmp(input, "0\n") == 0)
            break;
        if (strcmp(input, "1\n") != 0) {
            puts("Enter 1 or 0.");
            continue;
        }
        int32_t link = DP_TSN_GetLinkState(0);
        if (link < 0)
            fprintf(stderr, "Link read failed (%" PRId32 ")\n", link);
        else
            printf("Port 0 link %s\n", link == DP_TSN_LINK_UP ? "up" : "down");
    }
    status = ferror(stdin) ? DP_TSN_ERROR : DP_TSN_OK;
    return example_finish(&setup, status);
}
