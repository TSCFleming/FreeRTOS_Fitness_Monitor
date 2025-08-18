#include "FreeRTOS.h"
#include "task.h"
#include "fff.h"

#define FFF_TASK_FAKES_LIST(FUNC) \
    FUNC(vTaskDelay) \
    FUNC(xTaskGetTickCount) \
    FUNC(vTaskStartScheduler) 

DECLARE_FAKE_VOID_FUNC(vTaskDelay, TickType_t);
DECLARE_FAKE_VALUE_FUNC(TickType_t, xTaskGetTickCount);
DECLARE_FAKE_VOID_FUNC(vTaskStartScheduler);
