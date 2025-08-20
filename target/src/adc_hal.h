/*
 * Project: ENCE464 Fitness monitor v2
 * File: adc_hal.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef ADC_HAL_H
#define ADC_HAL_H

#include <stdint.h>

typedef uint32_t id_t;

typedef void(*adc_complete_callback_t) (uint32_t);

void adc_hal_register(id_t id, adc_complete_callback_t callback);

void adc_hal_start_conversion(uint8_t id);

#endif