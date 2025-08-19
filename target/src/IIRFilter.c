#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "IIRFilter.h"




void writeToBuffer(float value, float* buffer, size_t size) {
    for (size_t i = size; i > 0; i--) {
        buffer[i] = buffer[i - 1];
    }
    buffer[0] = value;
}

void updateFilteredBuffer(const FilterCoefficients_t* coeffs, float* outputBuffer, float* inputBuffer)
{
    float filteredValue = 0.0f;
    for (size_t i = 0; i < FILTER_BUFFER_SIZE; i++) {
        filteredValue += coeffs->betas[i] * inputBuffer[i];
        if (i > 0) {
            filteredValue -= coeffs->alphas[i] * outputBuffer[i];
        }
    }
    filteredValue *= coeffs->alphas[0]; // Apply the first output buffer value as a scaling factor
    writeToBuffer(filteredValue, outputBuffer, FILTER_BUFFER_SIZE);
}