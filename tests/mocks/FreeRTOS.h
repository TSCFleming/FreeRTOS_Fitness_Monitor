#ifndef FREERTOS_H
#define FREERTOS_H

#include <stdint.h>
#include <stddef.h>

// FreeRTOS type definitions for testing
#ifndef BaseType_t
typedef struct {} BaseType_t;
#endif
#ifndef UBaseType_t
typedef struct {} UBaseType_t;
#endif
#ifndef TickType_t
typedef uint32_t TickType_t;
#endif
typedef void* QueueHandle_t;
typedef void* TaskHandle_t;
typedef void* SemaphoreHandle_t;

// FreeRTOS constants
#define pdTRUE          1
#define pdFALSE         0
#define pdPASS          1
#define pdFAIL          0
#define errQUEUE_EMPTY  0
#define errQUEUE_FULL   0
#define portMAX_DELAY   0xFFFFFFFFUL

// Tick conversion macro
#define pdMS_TO_TICKS(xTimeInMs) ((TickType_t)(xTimeInMs))

// Configuration constants
#define configTICK_RATE_HZ 1000

// Mock variables for testing
extern uint32_t mock_tick_count;
extern int mock_queue_send_result;
extern int mock_queue_receive_result;

// Mock function declarations
TickType_t xTaskGetTickCount(void);
QueueHandle_t xQueueCreate(UBaseType_t uxQueueLength, UBaseType_t uxItemSize);
BaseType_t xQueueSend(QueueHandle_t xQueue, const void *pvItemToQueue, TickType_t xTicksToWait);
BaseType_t xQueueReceive(QueueHandle_t xQueue, void *pvBuffer, TickType_t xTicksToWait);
void vTaskDelay(const TickType_t xTicksToDelay);
void vTaskStartScheduler(void);

// Mock assert
#define configASSERT(x) do { if(!(x)) { /* handle assert failure in tests */ } } while(0)

// Task management (empty for tests)
#define taskDISABLE_INTERRUPTS() 
#define taskENABLE_INTERRUPTS()

// Stack depth type
typedef uint16_t configSTACK_DEPTH_TYPE;

#endif /* FREERTOS_H */
