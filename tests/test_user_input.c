#include "unity.h"
#include "user_input.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/gpio_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "display_mock.h"
#include "buttons4_mock.h"
#include "switches_mock.h"
#include "adc_read_mock.h"



void reset_fff(void) 
{
    FFF_GPIO_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_DISPLAY_FAKES_LIST(RESET_FAKE);
    FFF_BUTTONS4_FAKES_LIST(RESET_FAKE);
    FFF_SWITCHES_FAKES_LIST(RESET_FAKE);
    FFF_ADC_READ_FAKES_LIST(RESET_FAKE);
}


void setUp()
{
    reset_fff();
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
    TEST_ASSERT_EQUAL(1, initADC_fake.call_count)
}


