// filter.h - first-order low-pass filter on three axes
#ifndef FILTER_H
#define FILTER_H

/**
 * @brief State for a first-order low-pass filter applied to three axes.
 *
 * @param x Filtered X-axis value.
 * @param y Filtered Y-axis value.
 * @param z Filtered Z-axis value.
 * @param seeded True after the first sample initializes the filter values;
 *               false when the state has been reset.
 */
struct LowPass3{
    float x, y, z;
    bool seeded;
};

/**
 * @brief Reset the filter state and mark it as unseeded.
 *
 * @param f Filter state to reset.
 */
void filterReset(LowPass3& f);

/**
 * @brief Update the filter with a new three-axis accelerometer sample.
 *
 * @param f Filter state to update.
 * @param ax X-axis accelerometer sample.
 * @param ay Y-axis accelerometer sample.
 * @param az Z-axis accelerometer sample.
 */
void filterUpdate(LowPass3& f, float ax, float ay, float az);

#endif