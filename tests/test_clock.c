#include "unity.h"
#include "clock.h"
#include "clock_hal.h"

#include "fff.h"
DEFINE_FFF_GLOBALS

#include "tiva_mocks/sysctl_mock.h"
#include "FreeRTOS.h"
#include "task_mock.h"


void reset_fff(void)
{
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
}


void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{

}

void test_clock_initialises_correctly(void)
{
    //Act
    clockInit();

    //Assert
    TEST_ASSERT_EQUAL(1, SysCtlClockSet_fake.call_count);
}


void test_clock_reads_current_tick(void)
{
    //Act
    unsigned long currentTick = readCurrentTick();

    //Assert
    TEST_ASSERT_EQUAL(1, xTaskGetTickCount_fake.call_count);
}
