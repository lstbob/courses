#include "sensor.h"

static uint8_t simulated_temp_msb = 0x1A;
static uint8_t simulated_temp_lsb = 0xB0;

static uint8_t crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x80)
                crc = (uint8_t)((crc << 1) ^ 0x8C);
            else
                crc <<= 1;
        }
    }
    return crc;
}

static int i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val)
{
    (void)addr;
    (void)reg;
    (void)val;
    return 0;
}

static int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, size_t len)
{
    if (reg == REG_WHO_AM_I && len == 1) {
        buf[0] = WHO_AM_I_VAL;
        return 0;
    }

    if (reg == REG_TEMP && len == 2) {
        buf[0] = simulated_temp_msb;
        buf[1] = simulated_temp_lsb;

        simulated_temp_lsb += 8;
        if (simulated_temp_lsb < 8)
            simulated_temp_msb++;

        return 0;
    }

    (void)addr;
    return 0;
}

int sensor_init(sensor_ctx_t *ctx)
{
    if (!ctx)
        return -1;

    uint8_t whoami = 0;
    if (i2c_read_regs(SENSOR_I2C_ADDR, REG_WHO_AM_I, &whoami, 1) != 0)
        return -1;

    if (whoami != WHO_AM_I_VAL)
        return -1;

    if (i2c_write_reg(SENSOR_I2C_ADDR, REG_CONFIG, CONFIG_RESET) != 0)
        return -1;

    for (volatile int d = 0; d < 1000; d++) { }

    if (i2c_write_reg(SENSOR_I2C_ADDR, REG_CONFIG,
                      CONFIG_CONTINUOUS | CONFIG_CR_12BIT) != 0)
        return -1;

    for (volatile int d = 0; d < 1000; d++) { }

    ctx->head = 0;
    ctx->tail = 0;
    ctx->initialized = 1;

    return 0;
}

int sensor_read_temp(sensor_ctx_t *ctx)
{
    if (!ctx || !ctx->initialized)
        return -1;

    uint8_t buf[2];
    if (i2c_read_regs(SENSOR_I2C_ADDR, REG_TEMP, buf, 2) != 0)
        return -1;

    int16_t temp = (int16_t)(((uint16_t)buf[0] << 8) | buf[1]);

    size_t next = (ctx->tail + 1) % SAMPLE_BUF_SIZE;
    if (next == ctx->head)
        return -1;

    ctx->samples[ctx->tail] = temp;
    ctx->tail = next;

    return 0;
}

int sensor_build_frame(sensor_ctx_t *ctx, uint8_t *frame, size_t frame_size)
{
    if (!ctx || !ctx->initialized || !frame)
        return -1;

    if (frame_size < FRAME_SIZE)
        return -1;

    if (ctx->head == ctx->tail)
        return -1;

    int16_t temp = ctx->samples[ctx->head];
    ctx->head = (ctx->head + 1) % SAMPLE_BUF_SIZE;

    uint8_t temp_msb = (uint8_t)((uint16_t)temp >> 8);
    uint8_t temp_lsb = (uint8_t)(temp & 0xFF);

    frame[0] = FRAME_SYNC1;
    frame[1] = FRAME_SYNC2;
    frame[2] = FRAME_PAYLOAD_SIZE;
    frame[3] = temp_msb;
    frame[4] = temp_lsb;
    frame[5] = crc8(frame + 2, FRAME_PAYLOAD_SIZE + 1);

    return FRAME_SIZE;
}
