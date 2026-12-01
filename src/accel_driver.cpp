#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "accel_driver.h"

static const uint8_t REG_DEVID       = 0x00;
static const uint8_t REG_BW_RATE     = 0x2C;
static const uint8_t REG_POWER_CTL   = 0x2D;
static const uint8_t REG_DATA_FORMAT = 0x31;
static const uint8_t REG_DATAX0      = 0x32;

static bool writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(ADXL_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

static bool readRegs(uint8_t reg, uint8_t *buf, uint8_t n) {
  Wire.beginTransmission(ADXL_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)ADXL_ADDR, n) != n) return false;
  for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
#ifdef WIRE_HAS_TIMEOUT
  if (Wire.getWireTimeoutFlag()) {       // bus hung and was reset
    Wire.clearWireTimeoutFlag();
    return false;
  }
#endif
  return true;
}

void accelBegin() {
  Wire.begin();
  Wire.setClock(I2C_CLOCK_HZ);
#ifdef WIRE_HAS_TIMEOUT
  Wire.setWireTimeout(3000, true);       // 3 ms, reset the bus instead of hanging
#endif
}

bool accelProbe(uint8_t &devId) {
  return readRegs(REG_DEVID, &devId, 1);
}

bool accelConfigure() {
  return writeReg(REG_BW_RATE, BW_RATE_100HZ) &&
         writeReg(REG_DATA_FORMAT, DATA_FORMAT_4G_FULL) &&
         writeReg(REG_POWER_CTL, POWER_CTL_MEASURE);
}

bool accelReadRaw(int16_t &x, int16_t &y, int16_t &z) {
  uint8_t b[6];
  if (!readRegs(REG_DATAX0, b, 6)) return false;
  x = (int16_t)(b[0] | (b[1] << 8));
  y = (int16_t)(b[2] | (b[3] << 8));
  z = (int16_t)(b[4] | (b[5] << 8));
  return true;
}

void accelCountsToG(int16_t rx, int16_t ry, int16_t rz,
                    float &ax, float &ay, float &az) {
  ax = rx * LSB_G;
  ay = ry * LSB_G;
  az = rz * LSB_G;
}

bool accelSaturated(int16_t rx, int16_t ry, int16_t rz) {
  return rx >= SAT_POS || rx <= SAT_NEG ||
         ry >= SAT_POS || ry <= SAT_NEG ||
         rz >= SAT_POS || rz <= SAT_NEG;
}
