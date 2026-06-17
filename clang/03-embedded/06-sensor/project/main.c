#include <stdio.h>
#include <stdint.h>
#include "sensor.h"

int main(void)
{
    sensor_ctx_t ctx;

    // TODO: Initialize sensor
    // if (sensor_init(&ctx) != 0) {
    //     printf("Sensor init failed\n");
    //     return 1;
    // }

    // TODO: Read several samples
    // for (int i = 0; i < 5; i++) {
    //     if (sensor_read_temp(&ctx) == 0) {
    //         uint8_t frame[FRAME_SIZE];
    //         int len = sensor_build_frame(&ctx, frame, sizeof(frame));
    //         if (len > 0) {
    //             printf("Frame: ");
    //             for (int j = 0; j < len; j++)
    //                 printf("%02X ", frame[j]);
    //             printf("\n");
    //         }
    //     }
    // }

    return 0;
}
