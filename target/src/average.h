#ifndef AVERAGE_H
#define AVERAGE_H

#include <stdint.h>
#include <stddef.h>


typedef struct {
    int16_t* data;
    uint8_t length;
    uint8_t writePointer;
} average_t;


average_t* averageBufferInit(uint8_t bufferSize);

void averageBufferFree(average_t* average);

void averageBufferAddValue(average_t* average, int16_t value);

int16_t averageBufferContents(average_t* averageBuffer);

#endif