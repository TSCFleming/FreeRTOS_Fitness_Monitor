#ifndef TASK_H
#define TASK_H
#include "FreeRTOS.h"

void vTaskDelay(const TickType_t xTicksToDelay);
void vTaskStartScheduler(void);
TickType_t xTaskGetTickCount(void);

#endif // TASK_H