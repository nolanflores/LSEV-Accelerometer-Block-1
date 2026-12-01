// config.h - range, rates, filter constant, timing limits
#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#ifndef PUBLISHER_BINARY_MODE
#define PUBLISHER_BINARY_MODE 1
#endif

#if PUBLISHER_BINARY_MODE != 0 && PUBLISHER_BINARY_MODE != 1
#error "PUBLISHER_BINARY_MODE must be 0 (text) or 1 (binary)"
#endif

static const uint8_t  ADXL_ADDR      = 0x53;       // Sensor: ADXL345 I2C address
static const uint8_t  DEVID_EXPECTED = 0xE5;       // Sensor: Expected device ID for the ADXL345
static const uint32_t I2C_CLOCK_HZ   = 400000UL;   // Sensor: I2C bus clock rate (400 kHz)

static const uint8_t BW_RATE_100HZ       = 0x0A;   // ADXL345 setting: bandwidth and output data rate (100 Hz)
static const uint8_t DATA_FORMAT_4G_FULL = 0x09;   // ADXL345 setting: full-resolution mode, +/-4 g range
static const uint8_t POWER_CTL_MEASURE   = 0x08;   // ADXL345 setting: enable measurement mode

static const uint32_t SAMPLE_PERIOD_US = 10000UL;  // Rates: Time between sensor samples, in microseconds (100 Hz)
static const uint8_t  OUT_DIV          = 5;        // Rates: Send one packet every 5 samples (20 Hz output)

static const float   LSB_G   = 0.0039f;            // Acceleration represented by one raw count, in g/LSB
static const int16_t SAT_POS = 1023;               // Maximum valid positive raw acceleration count
static const int16_t SAT_NEG = -1024;              // Minimum valid negative raw acceleration count

/* First-order low-pass filter. ALPHA is the fraction of each new sample used
 * in the filtered value; the remaining 1 - ALPHA retains the previous value.
 *
 * 24% new sample, 76% previous filtered value
*/
static const float ALPHA = 0.24f;

static const uint8_t MISS_LIMIT = 5;               // Validity: Number of consecutive missed samples before data is invalid

static const uint32_t SERIAL_BAUD      = 115200UL; // Serial: Communication speed, in bits per second
static const uint32_t SAMPLE_REPORT_MS = 10000UL;  // Serial: Duration of the text-mode sample-count window, in milliseconds
static const uint8_t  PACKET_SYNC      = 0xAA;     // Serial: Byte marking the beginning of each binary packet
static const uint8_t  PACKET_LEN       = 12;       // Serial: Total binary packet size, in bytes

#endif