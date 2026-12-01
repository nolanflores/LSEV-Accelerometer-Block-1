// tilt.h - pitch and roll from filtered acceleration (inclination sensing, AN-1057)
#ifndef TILT_H
#define TILT_H

/**
 * @brief Computes pitch and roll angles from three-axis accelerometer data.
 *
 * Uses the accelerometer axes to calculate pitch and roll with `atan2f`.
 * Input components must use consistent units. Output angles are in degrees.
 *
 * @param ax Acceleration along the x-axis.
 * @param ay Acceleration along the y-axis.
 * @param az Acceleration along the z-axis.
 * @param pitchDeg Output pitch angle, in the range [-90, 90] degrees.
 * @param rollDeg Output roll angle, in the range [-180, 180] degrees.
 */
void tiltCompute(float ax, float ay, float az, float& pitchDeg, float& rollDeg);

#endif