#include "queue.h"
#include "FreeRTOS.h"
#include "fff.h"

#define FFF_QUEUE_FAKES_LIST(FUNC) \
    FUNC(xQueueCreate) \
    FUNC(xQueueSend) \
    FUNC(xQueueReceive)

DECLARE_FAKE_VALUE_FUNC(QueueHandle_t, xQueueCreate, UBaseType_t, UBaseType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueSend, QueueHandle_t, const void *, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueReceive, QueueHandle_t, void *, TickType_t);