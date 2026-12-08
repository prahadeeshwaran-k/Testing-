#include "example_board.h"

static int32_t capture(int8_t device, int32_t event, void *param)
{
    DP_TSN_PPS_inputCaptureEventParam_t data = {0};
    if (param == NULL)
        return DP_TSN_PARAM_ERROR;
    memcpy(&data, param, sizeof(data));
    printf("Device %d event %" PRId32 ", timer 0 %" PRIu64 " ns\n",
           (int)device, event, data.m_ullSynt0Timestamp);
    return DP_TSN_OK;
}

int main(int argc, char **argv)
{
    S_DP_TSN_Init_t setup;
    int32_t status = example_attach(argc, argv, &setup);
    if (status != DP_TSN_OK) {
        fprintf(stderr, "Attach failed (%" PRId32 ")\n", status);
        return EXIT_FAILURE;
    }


    status = DP_TSN_PPS_InputCapture_Init(DP_gpio7);
    if (status == DP_TSN_OK) {
        int32_t handle = DP_TSN_PPS_Timer_Event_Register(capture);
        status = handle < 0 ? handle : DP_TSN_OK;
    }
    if (status == DP_TSN_OK) {
        puts("Drive GPIO 7 with a compatible PPS source. Press Enter to detach.");
        (void)getchar();
    }
    return example_finish(&setup, status);
}
