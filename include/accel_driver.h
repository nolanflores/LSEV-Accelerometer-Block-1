// accel_driver.h - I2C register access, raw read, counts-to-g conversion
#ifndef ACCEL_DRIVER_H
#define ACCEL_DRIVER_H

#include <stdint.h>

void accelBegin();                                   // start I2C at 400 kHz with bus timeout

bool accelProbe(uint8_t &devId);                     // read the DEVID register

bool accelConfigure();                               // 100 Hz, +/-4 g full resolution, measure mode

bool accelReadRaw(int16_t &x, int16_t &y, int16_t &z);// false on any bus error

void accelCountsToG(int16_t rx, int16_t ry, int16_t rz, float& ax, float& ay, float& az);

bool accelSaturated(int16_t rx, int16_t ry, int16_t rz);

#endif