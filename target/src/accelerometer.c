/*
 * Project: ENCE464 Fitness monitor v2
 * File: accelerometer.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

/*
 * Acceleration Manager
 * Matt Suter, Tim Preston-Marshall, Daniel Rabbidge
 * ENCE361 2022
 *
 * FitnessThur9-1
 */

#include "accelerometer.h"


void accelerometerInit(void)
{
    accelerometer_hal_init();
}

// Return the acceleration
vector3_t accelerometerGet(void)
{
    vector3_t acceleration = accelerometer_hal_get();
    return acceleration;
}

float accelerometer_convert_to_mg(float raw_value)
{
    // Convert raw value to milli-g
    return accelerometer_hal_convert_to_mg((int16_t)raw_value);
}


