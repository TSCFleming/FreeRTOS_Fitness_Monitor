#ifndef AVERAGE_H
#define AVERAGE_H

#include <stdint.h>
#include <stddef.h>


typedef struct {
    int16_t* data;
    uint8_t length;
    uint8_t writePointer;
} Average_t;


Average_t* initAverage(uint8_t bufferSize);

void freeAverage(Average_t* average);

void addValue(Average_t* average, int16_t value);

int16_t averageBufferContents(Average_t* averageBuffer);

#endif