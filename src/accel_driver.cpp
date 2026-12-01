#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "accel_driver.h"

static const uint8_t REG_DEVID = 0x00;       // DEVID: device identification register
static const uint8_t REG_BW_RATE = 0x2C;     // BW_RATE: bandwidth and output data rate
static const uint8_t REG_POWER_CTL = 0x2D;   // POWER_CTL: measurement and power modes
static const uint8_t REG_DATA_FORMAT = 0x31; // DATA_FORMAT: range and data format
static const uint8_t REG_DATAX0 = 0x32;      // DATAX0: start of six-byte X/Y/Z data

/**
 * @brief Writes one byte to an accelerometer register.
 *
 * Begins an I2C transmission to the configured accelerometer address, writes the
 * register address and value, and ends the transmission.
 *
 * @param reg The address of the register to write.
 * @param val The value to write to the register.
 * @return true if the register write was acknowledged successfully; false otherwise.
 */
static bool writeReg(uint8_t reg, uint8_t val){
    Wire.beginTransmission(ADXL_ADDR);
    Wire.write(reg);
    Wire.write(val);
    return Wire.endTransmission() == 0;
}

/**
 * @brief Reads consecutive registers from the accelerometer.
 *
 * The I2C bus timeout is active when WIRE_HAS_TIMEOUT is defined; if a bus
 * timeout occurs, the bus is reset and the read fails.
 *
 * @param reg The address of the first register to read.
 * @param buf The buffer in which to store the register values.
 * @param n The number of registers to read.
 * @return true if all requested registers were read successfully; false otherwise.
 */
static bool readRegs(uint8_t reg, uint8_t *buf, uint8_t n){
    Wire.beginTransmission(ADXL_ADDR);
    Wire.write(reg);
    if(Wire.endTransmission(false) != 0)
        return false;
    if(Wire.requestFrom((uint8_t)ADXL_ADDR, n) != n)
        return false;
    for(uint8_t i = 0; i < n; i++)
        buf[i] = Wire.read();
#ifdef WIRE_HAS_TIMEOUT
    if(Wire.getWireTimeoutFlag()){ // bus hung and was reset
        Wire.clearWireTimeoutFlag();
        return false;
    }
#endif
    return true;
}


/* ================================================================================================
 * Public Functions
 * ================================================================================================
*/


void accelBegin(void){
    Wire.begin();
    Wire.setClock(I2C_CLOCK_HZ);
#ifdef WIRE_HAS_TIMEOUT
    Wire.setWireTimeout(3000, true); // 3 ms, reset the bus instead of hanging
#endif
}


bool accelProbe(uint8_t& devId){
    return readRegs(REG_DEVID, &devId, 1);
}


bool accelConfigure(void){
    return writeReg(REG_BW_RATE, BW_RATE_100HZ) &&
           writeReg(REG_DATA_FORMAT, DATA_FORMAT_4G_FULL) &&
           writeReg(REG_POWER_CTL, POWER_CTL_MEASURE);
}


bool accelReadRaw(int16_t& x, int16_t& y, int16_t& z){
    uint8_t b[6];
    if(!readRegs(REG_DATAX0, b, 6))
        return false;
    x = (int16_t)(b[0] | (b[1] << 8));
    y = (int16_t)(b[2] | (b[3] << 8));
    z = (int16_t)(b[4] | (b[5] << 8));
    return true;
}


void accelCountsToG(int16_t rx, int16_t ry, int16_t rz, float& ax, float& ay, float& az){
    ax = rx * LSB_G;
    ay = ry * LSB_G;
    az = rz * LSB_G;
}


bool accelSaturated(int16_t rx, int16_t ry, int16_t rz){
    return rx >= SAT_POS || rx <= SAT_NEG ||
           ry >= SAT_POS || ry <= SAT_NEG ||
           rz >= SAT_POS || rz <= SAT_NEG;
}