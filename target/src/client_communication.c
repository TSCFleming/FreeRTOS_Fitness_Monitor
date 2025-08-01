
#include <stdbool.h>
#include <stdint.h>

#include "device_state.h"
#include "client_communication.h"


#define JSON_BUFFER_SIZE 512


/*******************************************
 *      Forward Declarations
 *******************************************/
static char* getDisplayUnitsFromState(displayUnits_t displayUnits);
static char* getDistanceUnitsFromState(displayUnits_t distanceUnits);
static char* getDisplayModeFromState(displayMode_t displayMode);
static char* getOperatingModeFromState(bool debugMode);
static char* serialCreateDeviceStateJSON(deviceStateInfo_t* deviceState);


/*******************************************
 *      Private functions
 *******************************************/
static char* getDisplayUnitsFromState(displayUnits_t displayUnits)
{
    char* str;
    switch(displayUnits)
    {
        case (UNITS_SI):
            str = "steps\0";
            break;
        case(UNITS_ALTERNATE):
            str = "percentage\0";
            break;
        case(UNITS_NUM_TYPES):
            break; 
    }
    return str;
}

static char* getDistanceUnitsFromState(displayUnits_t distanceUnits)
{
    char* str;
    switch(distanceUnits)
    {
        case (UNITS_SI):
            str = "km\0";
            break;
        case(UNITS_ALTERNATE):
            str = "miles\0";
            break;
        case(UNITS_NUM_TYPES):
            break;
    }
    return str;
}


static char* getDisplayModeFromState(displayMode_t displayMode)
{
    char* str;
    switch(displayMode)
    {
        case (DISPLAY_STEPS):
            str = "Steps\0";
            break;
        case(DISPLAY_DISTANCE):
            str = "Distance\0";
            break;
        case(DISPLAY_SET_GOAL):
            str = "Goal Setting\0";
            break;
        case(DISPLAY_FLASH_MESSAGE):
            str = "Flash Message\0";
            break;
    }
    return str;
}

static char* getOperatingModeFromState(bool debugMode)
{
    char* str;
    switch(debugMode)
    {
        case (true):
            str = "Debug\0";
            break;
        case(false):
            str = "Operation\0";
            break;
    }
    return str;
}


// TODO make these the device state variables
static char* serialCreateDeviceStateJSON(deviceStateInfo_t* deviceState)
{
    char jsonBuffer[JSON_BUFFER_SIZE];
    char* stepUnitSetting = getDisplayUnitsFromState(deviceState->displayUnits); // TODO fix the display units name
    char* distanceUnitSetting = getDistanceUnitsFromState(deviceState->distanceUnits);
    char* currentScreenName = getDisplayModeFromState(deviceState->displayMode);
    char* currentModeName = getOperatingModeFromState(deviceState->debugMode);
    char* msgStatus = true ? "ok\0" : "error\0";

    snprintf(jsonBuffer, sizeof(jsonBuffer),
        "{\n"
        "  \"status\": %s,\n"
        "  \"stepCount\": %ul,\n"
        "  \"distanceTravelledKm\": %ul,\n"
        "  \"stepGoal\": %ul,\n"
        "  \"stepUnitSetting\": \"%s\",\n"
        "  \"distanceUnitSetting\": \"%s\",\n"
        "  \"currentScreenName\": \"%s\",\n"
        "  \"currentModeName\": \"%s\",\n"
        "  \"millisSinceLastReset\": %ull\n"
        "}",
        msgStatus,
        deviceState->stepsTaken,
        deviceState->distanceTravelledKm,
        deviceState->currentGoal,
        stepUnitSetting,
        distanceUnitSetting,
        currentScreenName,
        currentModeName,
        deviceState->millisSinceLastReset
    );

    return jsonBuffer;
}


/*
3. The Fitness Monitor should display the current estimates

   3.1. The Fitness Monitor should allow the user to choose whether to
        to see the estimated number of steps or the estimated distance

   3.2. The Fitness Monitor should allow the user to select the units
        used to display the steps or distance

4. The Fitness Monitor should allow the user to set a step goal 

   4.1. The Fitness Monitor should display progress towards the current step goal

   4.2. The Fitness Monitor should notify the user when a goal is completed

5. The Fitness Monitor should allow the user to reset the device state, 
   clearing any stored data

6. The Fitness Monitor should allow the user to put it into a "test mode"

   6.1 While the Fitness Monitor is in the "test mode" the user should be 
       able to directly modify the step count and distance without making 
       any physical steps
*/
