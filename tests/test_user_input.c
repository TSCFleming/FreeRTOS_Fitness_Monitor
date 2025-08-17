#include "unity.h"
#include "user_input.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/gpio_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "display_mock.h"
#include "buttons4_mock.h"
#include "switches_mock.h"
#include "device_state_mock.h"
#include "adc_read_mock.h"

deviceState_t state;


void reset_fff(void) 
{
    FFF_GPIO_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_DISPLAY_FAKES_LIST(RESET_FAKE);
    FFF_BUTTONS4_FAKES_LIST(RESET_FAKE);
    FFF_SWITCHES_FAKES_LIST(RESET_FAKE);
    FFF_ADC_READ_FAKES_LIST(RESET_FAKE);
    FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);
}


void setUp()
{
    reset_fff();
    state.stepsTaken = 1000;
    state.distanceTravelledKm = 5;
    state.currentGoal = 2000;
    state.millisSinceLastReset = 123456789;
    state.displayUnits = UNITS_ALTERNATE;
    state.distanceUnits = UNITS_ALTERNATE;
    state.displayMode = DISPLAY_DISTANCE;
    state.debugMode = false;
}

void tearDown()
{

}

void test_user_input_init_initialises_user_inputs(void)
{
    // Act
    userInputInit();

    // ASSERT
    TEST_ASSERT_EQUAL(1, initButtons_fake.call_count); 
    TEST_ASSERT_EQUAL(1, initSwitch_fake.call_count);
    TEST_ASSERT_EQUAL(1, initADC_fake.call_count);

}


void test_user_inputUpdateState_calls_updateButtons_updateSwitch_pollADC(void)
{
    // Arrange
    deviceState_t deviceState = {0};

    // Act
    userInputUpdateState(&deviceState);

    // ASSERT
    TEST_ASSERT_EQUAL(1, updateButtons_fake.call_count);
    TEST_ASSERT_EQUAL(1, updateSwitch_fake.call_count);
    TEST_ASSERT_EQUAL(1, pollADC_fake.call_count);

}
