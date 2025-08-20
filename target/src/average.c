/*
 * Project: ENCE464 Fitness monitor v2
 * File: average.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include "average.h"
#include <stdlib.h>

Average_t* averageBufferInit(uint8_t bufferSize)
{
    if (bufferSize > UINT8_MAX || bufferSize <= 0) {
        return NULL;
    }
    Average_t* average = malloc(sizeof(Average_t));
    average->data = (int16_t*) calloc(bufferSize, sizeof(int16_t));
    average->length = bufferSize;
    average->writePointer = 0;
    return average;
}


void averageBufferFree(Average_t* average)
{
    if (average != NULL) {
        free(average->data);
        free(average);
    }
}

void averageBufferAddValue(Average_t* average, int16_t value)
{
    if (average->writePointer >= average->length) {
        average->writePointer = 0;
    }
    average->data[average->writePointer] = value;
    average->writePointer++;
}


int16_t averageBufferContents(Average_t* averageBuffer)
{
    int32_t average = 0;
    int32_t divisor = averageBuffer->length;
    for (uint8_t i = 0; i < averageBuffer->length; i++) {
        average+= averageBuffer->data[i];
    }
    return (int16_t) (average/divisor);
}