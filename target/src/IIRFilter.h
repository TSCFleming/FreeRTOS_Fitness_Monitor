/*
 * Project: ENCE464 Fitness monitor v2
 * File: IIRFilter.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef IIRFILTER_H_
#define IIRFILTER_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define FILTER_BUFFER_SIZE 3


typedef struct {
    float alphas[FILTER_BUFFER_SIZE];
    float betas[FILTER_BUFFER_SIZE];
} FilterCoefficients_t;


void IIRFilter_writeToBuffer(float value, float* buffer, size_t size);
void IIRFilter_updateFilteredBuffer(const FilterCoefficients_t* coeffs, float* outputBuffer, float* inputBuffer);


#endif // IIRFILTER_H_