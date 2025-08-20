/*
 * Project: ENCE464 Fitness monitor v2
 * File: accelerometer_hal.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef ACCELEROMTER_HAL_H
#define ACCELEROMTER_HAL_H
#include <stdint.h>
#include <stdbool.h>

typedef struct{
    int16_t x;
    int16_t y;
    int16_t z;
} vector3_t;

void accelerometer_hal_init(void);        // set up library
vector3_t accelerometer_hal_get(void);   // Return acceleration vector
float accelerometer_hal_convert_to_mg(int16_t raw_value); // Convert raw value to g
#endif