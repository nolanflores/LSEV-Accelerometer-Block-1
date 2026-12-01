// config.h - range, rates, filter constant, timing limits
#pragma once
#include <stdint.h>

// ---- sensor ----
static const uint8_t  ADXL_ADDR      = 0x53;    // SDO low (default address)
static const uint8_t  DEVID_EXPECTED = 0xE5;
static const uint32_t I2C_CLOCK_HZ   = 400000UL;

// ADXL345 register values
static const uint8_t BW_RATE_100HZ       = 0x0A;
static const uint8_t DATA_FORMAT_4G_FULL = 0x09;  // FULL_RES bit + +/-4 g range
static const uint8_t POWER_CTL_MEASURE   = 0x08;

// ---- rates ----
static const uint32_t SAMPLE_PERIOD_US = 10000UL; // 100 Hz sensor sampling
static const uint8_t  OUT_DIV          = 5;       // 100 Hz / 5 = 20 Hz packets

// ---- unit conversion ----
static const float   LSB_G   = 0.0039f;           // full-resolution scale, g per LSB
static const int16_t SAT_POS = 1023;              // 11-bit full scale at +/-4 g
static const int16_t SAT_NEG = -1024;

// ---- filter ----
// RC = 1 / (2*pi*5 Hz) = 0.032 s, ALPHA = dt / (RC + dt) = 0.01 / 0.042 = 0.24
static const float ALPHA = 0.24f;

// ---- validity ----
static const uint8_t MISS_LIMIT = 5;              // 5 missed samples = 50 ms

// ---- serial ----
static const uint32_t SERIAL_BAUD      = 115200UL;
static const uint32_t SAMPLE_REPORT_MS = 10000UL; // text-mode sample-count window
static const uint8_t  PACKET_SYNC      = 0xAA;
static const uint8_t  PACKET_LEN       = 12;
