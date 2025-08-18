#ifndef FREERTOS_H
#define FREERTOS_H

#include <stdint.h>
#include <stddef.h>

// FreeRTOS type definitions for testing
typedef long BaseType_t;
typedef unsigned long UBaseType_t;
typedef uint32_t TickType_t;

typedef void* QueueHandle_t;
typedef void* TaskHandle_t;
typedef void* SemaphoreHandle_t;

// FreeRTOS constants
#define pdTRUE          (BaseType_t) 1
#define pdFALSE         (BaseType_t) 0
#define pdPASS          (BaseType_t) 1
#define pdFAIL          (BaseType_t) 0
#define errQUEUE_EMPTY  0
#define errQUEUE_FULL   0
#define portMAX_DELAY   0xFFFFFFFFUL

// Tick conversion macro
#define pdMS_TO_TICKS(xTimeInMs) ((TickType_t)(xTimeInMs))

// Configuration constants
#define configTICK_RATE_HZ 1000


// Mock assert
#define configASSERT(x) do { if(!(x)) { /* handle assert failure in tests */ } } while(0)

// Task management (empty for tests)
#define taskDISABLE_INTERRUPTS() 
#define taskENABLE_INTERRUPTS()

// Stack depth type
typedef uint16_t configSTACK_DEPTH_TYPE;

#endif /* FREERTOS_H */
