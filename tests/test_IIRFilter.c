#include "unity.h"
#include "IIRFilter.h"

#define BUFFER_SIZE 3
float inputBuffer [BUFFER_SIZE];
float outputBuffer [BUFFER_SIZE];

const FilterCoefficients_t coefficients = {
    .alphas = {0.1f, 0.2f, 0.3f},
    .betas = {0.4f, 0.5f, 0.6f}
};



void setUp(void) {
    // Initialize the IIR filter with some coefficients
}

void tearDown(void) {
    // Clean up if necessary
}   


void test_IIRFilter_writeToBuffer(void) 
{
    float input = 1.0f;
    IIRFilter_writeToBuffer(input, inputBuffer, BUFFER_SIZE);
    TEST_ASSERT_EQUAL_FLOAT(input, inputBuffer[0]);
}

void test_IIRFilter_writeToBuffer_overflow(void) 
{
    for (int i = 0; i < BUFFER_SIZE; i++) {
        IIRFilter_writeToBuffer(i, inputBuffer, BUFFER_SIZE);
    }
    // After writing 0, 1, 2: buffer should be [2, 1, 0]
    // The newest value should be at index 0
    TEST_ASSERT_EQUAL_FLOAT(2.0f, inputBuffer[0]);  // newest
    TEST_ASSERT_EQUAL_FLOAT(1.0f, inputBuffer[1]);  // middle
    TEST_ASSERT_EQUAL_FLOAT(0.0f, inputBuffer[2]);  // oldest
}

void test_IIRFilter_updateFilteredBuffer(void) 
{
    // Initialize buffers to zero
    for (int i = 0; i < BUFFER_SIZE; i++) {
        inputBuffer[i] = 0.0f;
        outputBuffer[i] = 0.0f;
    }
    
    // Set input values
    inputBuffer[0] = 2.0f; // x[n]
    inputBuffer[1] = 1.0f; // x[n-1]  
    inputBuffer[2] = 0.0f; // x[n-2]

    IIRFilter_updateFilteredBuffer(&coefficients, outputBuffer, inputBuffer);
    
    // Expected: y = (0.4*2 + 0.5*1 + 0.6*0 - 0.2*0 - 0.3*0) / 0.1 = 1.3/0.1 = 13
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 13.0f, outputBuffer[0]);
}

void test_IIRFilter_updateFilteredBuffer_with_previous_output(void) 
{
    // Initialize buffers to zero
    for (int i = 0; i < BUFFER_SIZE; i++) {
        inputBuffer[i] = 0.0f;
        outputBuffer[i] = 0.0f;
    }
    
    // Set input values
    inputBuffer[0] = 2.0f; // x[n]
    inputBuffer[1] = 1.0f; // x[n-1]  
    inputBuffer[2] = 0.0f; // x[n-2]

    outputBuffer[0] = 5.0f; // y[n-1]
    outputBuffer[1] = 3.0f; // y[n-2]
    
    IIRFilter_updateFilteredBuffer(&coefficients, outputBuffer, inputBuffer);
    
    // Expected: y = (0.4*2 + 0.5*1 + 0.6*0 - 0.2*5 - 0.3*3) / 0.1
    // y = (0.8 + 0.5 - 1 - 0.9) / 0.1 = (-0.6) / 0.1 = -6
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -6.0f, outputBuffer[0]);
}
