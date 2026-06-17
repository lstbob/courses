# Module 3.06: Final — Sensor Driver

## C# Bridge

In C#, you'd write:

```csharp
using var sensor = new TemperatureSensor();
sensor.Connect();
var data = sensor.Read();
```

The `using` statement ensures disposal. In embedded C, there is **no** deterministic resource management except manual cleanup. No destructors, no `IDisposable`, no RAII.

Safety-critical embedded code **never** uses `malloc`. Every allocation is static or pool-based.

## Theory

### I2C Protocol Basics

I2C is a 2-wire bus (SCL = clock, SDA = data):
- **Start condition**: SDA falls while SCL is high
- **Stop condition**: SDA rises while SCL is high
- **Address**: 7-bit slave address + R/W bit
- **ACK/NACK**: Slave pulls SDA low to ACK
- **Data**: 8-bit bytes, MSB first

### Sensor Initialization Sequence

1. Reset sensor (write config register)
2. Wait for power-up
3. Configure sampling rate and resolution
4. Start continuous conversion

### Temperature Sensor Register Map

| Register | Address | Purpose |
|----------|---------|---------|
| TEMP_REG | 0x00 | Temperature data (2 bytes) |
| CONFIG   | 0x01 | Configuration register |
| WHO_AM_I | 0x0F | Device identification (should read 0xBC) |

### Binary Frame Format

```
[0xAA] [0x55] [payload_size] [temperature_MSB] [temperature_LSB] [CRC-8]
```

- Sync bytes: 0xAA 0x55
- Payload size: 1 byte
- Temperature: 2 bytes (big-endian)
- CRC-8: over payload_size + temperature

## Exercises

1. **Implement sensor initialization** — Write `sensor_init()` that configures the sensor via I2C.
2. **Implement sensor read** — Write `sensor_read_temp()` that reads 2 bytes from the temperature register.
3. **Use ring buffer** — Store readings in a ring buffer for averaging.
4. **Compute CRC** — Compute CRC-8 over the payload portion of the output frame.
5. **Build output frame** — Assemble the binary frame with sync bytes, payload, and CRC.
6. **Handle errors** — Detect NACK, timeout, and stuck bus conditions.
