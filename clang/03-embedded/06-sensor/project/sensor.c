#include "sensor.h"

// ============================================================
// CRC-8 implementation (Dallas/Maxim variant)
// Polynomial: x^8 + x^5 + x^4 + 1 (0x8C)
// ============================================================

static uint8_t crc8(const uint8_t *data, size_t len)
{
    // TODO: Implement CRC-8
    // Initialize crc = 0
    // For each byte:
    //   crc ^= byte
    //   for bit in 0..7:
    //     if crc & 0x80: crc = (crc << 1) ^ 0x8C
    //     else:          crc <<= 1
    //   crc &= 0xFF
    // Return crc
    (void)data; (void)len;
    return 0;
}

// ============================================================
// Simulated I2C bus
// ============================================================

static int i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val)
{
    // TODO: Simulate writing val to register reg at device addr
    // Return 0 on success, -1 on error (NACK, timeout)
    (void)addr; (void)reg; (void)val;
    return -1;
}

static int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, size_t len)
{
    // TODO: Simulate reading len bytes from register reg at device addr
    // Fill buf with simulated sensor data
    // Return 0 on success, -1 on error
    (void)addr; (void)reg; (void)buf; (void)len;
    return -1;
}

// ============================================================
// Sensor driver
// ============================================================

int sensor_init(sensor_ctx_t *ctx)
{
    // TODO: Check ctx is not NULL (but don't use assert in embedded)

    // TODO: Verify WHO_AM_I register matches expected value

    // TODO: Reset sensor (set CONFIG_RESET)

    // TODO: Configure for continuous 12-bit conversion

    // TODO: Wait for first conversion (simulate with delay)

    // TODO: Initialize ring buffer

    // TODO: Set ctx->initialized = 1

    (void)ctx;
    return -1;
}

int sensor_read_temp(sensor_ctx_t *ctx)
{
    // TODO: If not initialized, return -1

    // TODO: Read 2 bytes from TEMP_REG

    // TODO: Combine into int16_t (big-endian: MSB first)

    // TODO: Push to ring buffer

    // TODO: Return 0 on success, -1 on error

    (void)ctx;
    return -1;
}

int sensor_build_frame(sensor_ctx_t *ctx, uint8_t *frame, size_t frame_size)
{
    // TODO: If not initialized, return -1

    // TODO: If frame_size < FRAME_SIZE, return -1

    // TODO: Pop oldest sample from ring buffer
    // If buffer empty, return -1

    // TODO: Assemble frame:
    //   frame[0] = FRAME_SYNC1
    //   frame[1] = FRAME_SYNC2
    //   frame[2] = FRAME_PAYLOAD_SIZE
    //   frame[3] = temp_msb
    //   frame[4] = temp_lsb
    //   frame[5] = crc8(frame + 2, FRAME_PAYLOAD_SIZE + 1)

    // TODO: Return number of bytes written (FRAME_SIZE)

    (void)ctx; (void)frame; (void)frame_size;
    return -1;
}
