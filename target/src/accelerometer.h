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


#endif /* ACCL_MANAGER_H_ */
