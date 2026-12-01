// filter.h - first-order low-pass filter on three axes
#pragma once

struct LowPass3 {
  float x, y, z;
  bool  seeded;
};

void filterReset(LowPass3 &f);
// y[n] = y[n-1] + ALPHA * (x[n] - y[n-1]); the first sample seeds the state.
void filterUpdate(LowPass3 &f, float ax, float ay, float az);
