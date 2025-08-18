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
#endif