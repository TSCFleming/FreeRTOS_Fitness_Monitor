/*
 * Project: ENCE464 Fitness monitor v2
 * File: average.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef AVERAGE_H
#define AVERAGE_H

#include <stdint.h>
#include <stddef.h>


typedef struct {
    int16_t* data;
    uint8_t length;
    uint8_t writePointer;
} Average_t;


Average_t* averageBufferInit(uint8_t bufferSize);

void averageBufferFree(Average_t* average);

void averageBufferAddValue(Average_t* average, int16_t value);

int16_t averageBufferContents(Average_t* averageBuffer);

#endif