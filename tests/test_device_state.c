#include "device_state.h"
#include "FreeRTOS.h"
#include "fff.h"

DEFINE_FFF_GLOBALS;
#include "task_mock.h"
#include "clock_mock.h"
#include "queue_mock.h"



void reset_fff(void)
{
    FFF_TASK_FAKES_LIST(RESET_FAKE);
    FFF_CLOCK_FAKES_LIST(RESET_FAKE);
    FFF_QUEUE_FAKES_LIST(RESET_FAKE);
}


void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{

}


