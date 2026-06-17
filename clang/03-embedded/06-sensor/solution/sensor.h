#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>
#include <stddef.h>

#define SENSOR_I2C_ADDR  0x48

#define REG_TEMP     0x00
#define REG_CONFIG   0x01
#define REG_WHO_AM_I 0x0F

#define WHO_AM_I_VAL 0xBC

#define CONFIG_RESET      (1 << 7)
#define CONFIG_CONTINUOUS (1 << 6)
#define CONFIG_CR_12BIT   (0x60)

#define FRAME_SYNC1 0xAA
#define FRAME_SYNC2 0x55
#define FRAME_PAYLOAD_SIZE 2
#define FRAME_SIZE (4 + FRAME_PAYLOAD_SIZE)

#define SAMPLE_BUF_SIZE 16

typedef struct {
    int16_t samples[SAMPLE_BUF_SIZE];
    size_t head;
    size_t tail;
    int initialized;
} sensor_ctx_t;

int sensor_init(sensor_ctx_t *ctx);
int sensor_read_temp(sensor_ctx_t *ctx);
int sensor_build_frame(sensor_ctx_t *ctx, uint8_t *frame, size_t frame_size);

#endif
