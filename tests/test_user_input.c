#include "unity.h"
#include "user_input.h"
#include "user_input_hal.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/gpio_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "display_mock.h"
#include "buttons4_mock.h"
#include "switches_mock.h"
#include "device_state_mock.h"
#include "adc_read_mock.h"
#include "clock_mock.h"

DeviceStateSnapshot_t state;


void reset_fff(void) 
{
    FFF_GPIO_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_DISPLAY_FAKES_LIST(RESET_FAKE);
    FFF_BUTTONS4_FAKES_LIST(RESET_FAKE);
    FFF_SWITCHES_FAKES_LIST(RESET_FAKE);
    FFF_ADC_READ_FAKES_LIST(RESET_FAKE);
    FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);
    FFF_CLOCK_FAKES_LIST(RESET_FAKE);
}

BaseType_t deviceStateRequestSnapshotCustomFake(DeviceStateSnapshot_t* arg0, TickType_t arg1)
{
   
    // You need to copy the state data into the provided buffer
    *arg0 = state;
    (void)arg1;
    
    return pdPASS;
}

uint8_t checkButtonLeftPushedCustomFake(uint8_t arg0) 
{
    if (arg0 == LEFT) {
        return PUSHED;
    }

    return NO_CHANGE;
}

uint8_t checkButtonRightPushedCustomFake(uint8_t arg0)
{
    if (arg0 == RIGHT) {
        return PUSHED;
    }

    return NO_CHANGE;
}

uint8_t checkButtonUpPushedCustomFake(uint8_t arg0)
{
    if (arg0 == UP) {
        return PUSHED;
    }

    return NO_CHANGE;
}

uint8_t checkButtonDownPushedCustomFake(uint8_t arg0)
{
    if (arg0 == DOWN) {
        return PUSHED;
    }

    return NO_CHANGE;
}

unsigned long stepGoalRoundingMath(unsigned long stepgoal)
{
    return (((stepgoal * (20000 / 4095)) / 100) * 100);
}

void reset_state(void)
{
    state.displayMode = DISPLAY_STEPS;
    state.displayUnits = UNITS_SI;
    state.stepsTaken = 123;
    state.currentGoal = 200;
    state.newGoal = 0;
    state.flashMessage = "";
    state.workoutStartTick = 0;  // Add this line
}


void setUp()
{
    reset_fff();
    reset_state();
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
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

    // Act
    userInputUpdateState();

    // Assert
    TEST_ASSERT_EQUAL(1, updateButtons_fake.call_count);
    TEST_ASSERT_EQUAL(1, updateSwitch_fake.call_count);
    TEST_ASSERT_EQUAL(1, pollADC_fake.call_count);

}


void test_user_input_next_screen_switches_to_next_screen(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonLeftPushedCustomFake;
    state.displayMode = DISPLAY_STEPS;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_DISTANCE, deviceStatePostSetDisplayMode_fake.arg0_val);
}

void test_user_input_next_screen_switches_to_display_steps_from_display_set_goal(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonLeftPushedCustomFake;
    state.displayMode = DISPLAY_SET_GOAL;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_STEPS, deviceStatePostSetDisplayMode_fake.arg0_val);
}


void test_user_input_previous_screen_switches_to_previous_screen(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonRightPushedCustomFake;
    state.displayMode = DISPLAY_SET_GOAL;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_DISTANCE, deviceStatePostSetDisplayMode_fake.arg0_val);
}


void test_user_input_previous_screen_switches_to_set_goal_from_display_steps(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonRightPushedCustomFake;
    state.displayMode = DISPLAY_STEPS;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_SET_GOAL, deviceStatePostSetDisplayMode_fake.arg0_val);
}


void test_user_input_enters_debug_mode(void)
{
    //Arrange
    isSwitchUp_fake.return_val = true;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDebug_fake.call_count);
    TEST_ASSERT_EQUAL(true, deviceStatePostSetDebug_fake.arg0_val);
}


void test_user_input_exits_debug_mode(void)
{
    //Arrange
    isSwitchUp_fake.return_val = false;
    state.debugModeSerial = false;

    // Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDebug_fake.call_count);
    TEST_ASSERT_EQUAL(false, deviceStatePostSetDebug_fake.arg0_val);
}


void test_user_input_increments_steps_manually(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonUpPushedCustomFake;
    state.debugMode = true;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostIncrementSteps_fake.call_count);
    TEST_ASSERT_EQUAL(DEBUG_STEP_INCREMENT, deviceStatePostIncrementSteps_fake.arg0_val);
}


void test_user_input_decrements_steps_manually(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonDownPushedCustomFake;
    state.debugMode = true;
    state.stepsTaken = 1000;


    // Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetSteps_fake.call_count);
    TEST_ASSERT_EQUAL(state.stepsTaken - DEBUG_STEP_DECREMENT, deviceStatePostSetSteps_fake.arg0_val);
}


void test_user_input_decrements_steps_to_zero(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonDownPushedCustomFake;
    state.debugMode = true;
    state.stepsTaken = 1;

    // Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetSteps_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostSetSteps_fake.arg0_val);
}


void test_user_input_changes_between_units(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonUpPushedCustomFake;
    state.debugMode = false;
    state.displayUnits = UNITS_SI;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetUnits_fake.call_count);
    TEST_ASSERT_EQUAL(UNITS_ALTERNATE, deviceStatePostSetUnits_fake.arg0_val);

    //Arrange
    state.displayUnits = UNITS_ALTERNATE;

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(2, deviceStatePostSetUnits_fake.call_count);
    TEST_ASSERT_EQUAL(UNITS_SI, deviceStatePostSetUnits_fake.arg0_val);
}


void test_user_input_updates_new_goal(void)
{
    //Arrange
    readADC_fake.return_val = 100;
    unsigned long expectedStepGoal = stepGoalRoundingMath(100);

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetNewGoal_fake.call_count);
    TEST_ASSERT_EQUAL(expectedStepGoal, deviceStatePostSetNewGoal_fake.arg0_val);
}


void test_user_input_updates_minimum_goal(void)
{
        //Arrange
    readADC_fake.return_val = 0;
    
    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetNewGoal_fake.call_count);
    TEST_ASSERT_EQUAL(100, deviceStatePostSetNewGoal_fake.arg0_val);
}


void test_user_input_sets_current_goal(void)
{
    //Arrange
    checkButton_fake.custom_fake = checkButtonDownPushedCustomFake;
    state.displayMode = DISPLAY_SET_GOAL;
    state.newGoal = 1000;
    state.stepsTaken = 1;


    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostSetGoal_fake.call_count);
    TEST_ASSERT_EQUAL(1000, deviceStatePostSetGoal_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetGoalReached_fake.call_count);
    TEST_ASSERT_EQUAL(false, deviceStatePostSetGoalReached_fake.arg0_val);
}


void test_user_input_resets_info(void)
{
    //Arrange
    isDown_fake.return_val = true;
    state.displayMode = DISPLAY_STEPS;
    

    //Act
    userInputUpdateState();

    //Assert
    TEST_ASSERT_EQUAL(1, deviceStatePostResetWorkout_fake.call_count);
}







