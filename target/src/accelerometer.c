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




