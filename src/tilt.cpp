#include <math.h>
#include "tilt.h"

void tiltCompute(float ax, float ay, float az, float& pitchDeg, float& rollDeg){
    const float RAD2DEG = 57.29578f;
    rollDeg = atan2f(ay, az) * RAD2DEG;
    pitchDeg = atan2f(-ax, sqrtf(ay * ay + az * az)) * RAD2DEG;
}
