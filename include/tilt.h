// tilt.h - pitch and roll from filtered acceleration (inclination sensing, AN-1057)
#pragma once

// roll  = atan2(ay, az)                    range +/-180 deg
// pitch = atan2(-ax, sqrt(ay^2 + az^2))    range +/-90 deg
void tiltCompute(float ax, float ay, float az, float &pitchDeg, float &rollDeg);
