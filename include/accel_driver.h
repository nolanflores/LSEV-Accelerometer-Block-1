// accel_driver.h - I2C register access, raw read, counts-to-g conversion
#ifndef ACCEL_DRIVER_H
#define ACCEL_DRIVER_H

#include <stdint.h>

/**
 * @brief Initializes the I2C bus for the accelerometer.
 *
 * Starts the I2C interface, configures it to the requested clock speed, and
 * enables the configured bus timeout behavior when supported by the platform.
 */
void accelBegin(void);

/**
 * @brief Reads the accelerometer device identification register.
 *
 * @param devId Reference that receives the device ID when the probe succeeds.
 * @return true if the device ID was read successfully; false otherwise.
 */
bool accelProbe(uint8_t& devId);

/**
 * @brief Configures the accelerometer for 100 Hz, ±4 g full-resolution mode.
 *
 * Writes the bandwidth/rate, data format, and measurement-mode registers in
 * sequence. Configuration stops if any register write fails.
 *
 * @return true if all register writes succeed; false otherwise.
 */
bool accelConfigure(void);

/**
 * @brief Reads the raw X, Y, and Z acceleration values.
 *
 * Reads six consecutive data registers from the accelerometer and combines
 * each pair of bytes into three signed 16-bit axis values.
 *
 * @param x Reference where the raw X-axis value will be stored.
 * @param y Reference where the raw Y-axis value will be stored.
 * @param z Reference where the raw Z-axis value will be stored.
 * @return true if the values were read successfully; false otherwise.
 */
bool accelReadRaw(int16_t& x, int16_t& y, int16_t& z);// false on any bus error

/**
 * @brief Converts raw accelerometer counts to acceleration values in g.
 *
 * @param rx Raw X-axis accelerometer counts.
 * @param ry Raw Y-axis accelerometer counts.
 * @param rz Raw Z-axis accelerometer counts.
 * @param ax Reference where the acceleration for the X axis will be stored.
 * @param ay Reference where the acceleration for the Y axis will be stored.
 * @param az Reference where the acceleration for the Z axis will be stored.
 */
void accelCountsToG(int16_t rx, int16_t ry, int16_t rz, float& ax, float& ay, float& az);

/**
 * @brief Checks whether any accelerometer axis is saturated.
 *
 * @param rx Raw X-axis acceleration count.
 * @param ry Raw Y-axis acceleration count.
 * @param rz Raw Z-axis acceleration count.
 * @return true if any axis is at or beyond its configured saturation limit;
 *         false otherwise.
 */
bool accelSaturated(int16_t rx, int16_t ry, int16_t rz);

#endif