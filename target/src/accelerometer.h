/*
 * Project: ENCE464 Fitness monitor v2
 * File: accelerometer.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

/*
 * accl_manager.h
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter, C.P. Moore 
 *
 *  FitnessThur9-1
 */

#ifndef ACCL_MANAGER_H_
#define ACCL_MANAGER_H_

#include <stdint.h> // needed to init the vector type
#include "accelerometer_hal.h"

void accelerometerInit(void);
vector3_t accelerometerGet(void); // Return the acceleration vector
float accelerometer_convert_to_mg(float raw_value); // Convert raw value to milli-g

#endif /* ACCL_MANAGER_H_ */
