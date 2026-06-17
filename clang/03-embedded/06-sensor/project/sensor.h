#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>
#include <stddef.h>

// TODO: Define I2C slave address for the sensor
#define SENSOR_I2C_ADDR  0x48

// TODO: Define register addresses
#define REG_TEMP    0x00
#define REG_CONFIG  0x01
#define REG_WHO_AM_I 0x0F

// TODO: Define WHO_AM_I expected value
#define WHO_AM_I_VAL 0xBC

// TODO: Define config register bit masks
#define CONFIG_RESET      (1 << 7)
#define CONFIG_CONTINUOUS (1 << 6)
#define CONFIG_CR_12BIT   (0x60)

// Output frame format:
// [SYNC1] [SYNC2] [LEN] [TEMP_MSB] [TEMP_LSB] [CRC8]
#define FRAME_SYNC1 0xAA
#define FRAME_SYNC2 0x55
#define FRAME_PAYLOAD_SIZE 2
#define FRAME_SIZE (4 + FRAME_PAYLOAD_SIZE)

// Ring buffer for temperature samples
#define SAMPLE_BUF_SIZE 16

typedef struct {
    int16_t samples[SAMPLE_BUF_SIZE];
    size_t head;
    size_t tail;
    int initialized;
} sensor_ctx_t;

// Sensor API
int sensor_init(sensor_ctx_t *ctx);
int sensor_read_temp(sensor_ctx_t *ctx);
int sensor_build_frame(sensor_ctx_t *ctx, uint8_t *frame, size_t frame_size);

// TODO: Implement helper functions
// static uint8_t crc8(const uint8_t *data, size_t len)
// static int i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val)
// static int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, size_t len)

#endif // SENSOR_H
