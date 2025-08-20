/*
 * Project: ENCE464 Fitness monitor v2
 * File: IIRFilter.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "IIRFilter.h"


void IIRFilter_writeToBuffer(float value, float* buffer, size_t size) {
    // shift right: [0] is newest
    for (size_t i = size - 1; i > 0; --i) {
        buffer[i] = buffer[i - 1];
    }
    buffer[0] = value;
}

void IIRFilter_updateFilteredBuffer(const FilterCoefficients_t* coeffs, float* outputBuffer, float* inputBuffer)
{
    // 2nd‑order DF1: y[n] = (b0 x[n] + b1 x[n-1] + b2 x[n-2] - a1 y[n-1] - a2 y[n-2]) / a0
    float y =
        coeffs->betas[0] * inputBuffer[0] +
        coeffs->betas[1] * inputBuffer[1] +
        coeffs->betas[2] * inputBuffer[2] -
        coeffs->alphas[1] * outputBuffer[0] -
        coeffs->alphas[2] * outputBuffer[1];

    y /= coeffs->alphas[0];
    IIRFilter_writeToBuffer(y, outputBuffer, FILTER_BUFFER_SIZE);
}