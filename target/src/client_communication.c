
#include <stdbool.h>
#include <stdint.h>

#include "device_state.h"
#include "client_communication.h"


#define JSON_BUFFER_SIZE 512
#define MAX_STRING_SIZE_U32 88
#define MAX_STRING_SIZE_U64 168

/*******************************************
 *      Forward Declarations
 *******************************************/
static char* getDisplayUnitsFromState(displayUnits_t displayUnits);
static char* getDistanceUnitsFromState(displayUnits_t distanceUnits);
static char* getDisplayModeFromState(displayMode_t displayMode);
static char* getOperatingModeFromState(bool debugMode);
static deviceStateStrings_t createDeviceStateStringObject(deviceStateInfo_t* deviceState);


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

/*
7. The Fitness Monitor should provide a client/server interface to a mobile app
   (the client) through a wireless network connection (see [Assumptions](#assumptions)).

   7.1. The Fitness Monitor should act as a server that produces a single response
        to each command or query from the client

   7.2. The Fitness Monitor must format all responses as strings containing
       [JSON](https://en.wikipedia.org/wiki/JSON) objects.

   7.3. Every response must contain a `"status"` field with a value of `"ok"`
        (indicating that the command or query was successful)
        or `"error"` (indicating that the command or query failed or was 
        not understood).        

   7.4. The Fitness Monitor should provide a set of commands that allow the
        client to perform all actions available through the user interface
        (_Behaviour.3._ through _Behaviour.6._)       

   7.5. Each command or query must be prefixed by the string `"fm!"`

   7.6. The Fitness Monitor should respond to an `"fm!get"` query with 
        a JSON object containing at least the following data:

     - Step count
     - Distance travelled in km
     - Step goal
     - Step unit setting
     - Distance unit setting
     - Current screen name
     - Current mode name
     - Time in milliseconds since last reset */


static deviceStateStrings_t createDeviceStateStringObject(deviceStateInfo_t* deviceState)
{
    deviceStateStrings_t deviceStateStrings;
    snprintf(deviceStateStrings.stepsTaken, MAX_STRING_SIZE_U32, deviceState->stepsTaken);
    snprintf(deviceStateStrings.distanceTravelledKm, MAX_STRING_SIZE_U32, deviceState->distanceTravelledKm);
    snprintf(deviceStateStrings.currentGoal, MAX_STRING_SIZE_U32, deviceState->currentGoal);
    deviceStateStrings.stepUnitSetting = getDisplayUnitsFromState(deviceState->displayUnits); // TODO: fix the display units name
    deviceStateStrings.distanceUnitSetting = getDistanceUnitsFromState(deviceState->distanceUnits);
    deviceStateStrings.currentScreenName = getDisplayModeFromState(deviceState->displayMode);
    deviceStateStrings.currentModeName = getOperatingModeFromState(deviceState->debugMode);
    snprintf(deviceStateStrings.millisSinceLastReset, MAX_STRING_SIZE_U64, deviceState->millisSinceLastReset);
    return deviceStateStrings;
}


static char* getQueriedJSON(deviceStateInfo_t* deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE])
{

    deviceStateStrings_t deviceStateStrings = createDeviceStateStringObject(deviceState);
    char temp[JSON_BUFFER_SIZE];


    if (query == GET_ALL) {
        snprintf(temp, sizeof(temp), "  \"stepCount\": %s,\n", deviceStateStrings.stepsTaken);
        strcat(jsonBuffer, temp);

        snprintf(temp, sizeof(temp), "  \"distanceTravelledKm\": %s,\n", deviceStateStrings.distanceTravelledKm);
        strcat(jsonBuffer, temp);
        
        snprintf(temp, sizeof(temp), "  \"stepGoal\": %s,\n", deviceStateStrings.currentGoal);
        strcat(jsonBuffer, temp);

        snprintf(temp, sizeof(temp), "  \"stepUnitSetting\": \"%s\",\n", deviceStateStrings.stepUnitSetting);
        strcat(jsonBuffer, temp);

        snprintf(temp, sizeof(temp), "  \"distanceUnitSetting\": \"%s\",\n", deviceStateStrings.distanceUnitSetting);
        strcat(jsonBuffer, temp);

        snprintf(temp, sizeof(temp), "  \"currentScreenName\": \"%s\",\n", deviceStateStrings.currentScreenName);
        strcat(jsonBuffer, temp);

        snprintf(temp, sizeof(temp), "  \"currentModeName\": \"%s\",\n", deviceStateStrings.currentModeName);
        strcat(jsonBuffer, temp);

        snprintf(temp, sizeof(temp), "  \"millisSinceLastReset\": %s\n", deviceStateStrings.millisSinceLastReset);
        strcat(jsonBuffer, temp);

    };



    return jsonBuffer;
}


//TODO: finish this function
char* clientGetResponseJSON(char* clientMsg, deviceStateInfo_t* deviceState)
{
    static char jsonBuffer[JSON_BUFFER_SIZE];
    char temp[JSON_BUFFER_SIZE];
    char* statusMessage;

    
    snprintf(jsonBuffer, sizeof(jsonBuffer), "{\n");

    snprintf(temp, sizeof(temp), "  \"status\": %s,\n");
    strcat(jsonBuffer, temp);

    snprintf(temp, sizeof(temp), "}");
    strcat(jsonBuffer, temp);


}

/*
3. The Fitness Monitor should display the current estimates

   3.1. The Fitness Monitor should allow the user to choose whether to
        to see the estimated number of steps or the estimated distance COMMAND

   3.2. The Fitness Monitor should allow the user to select the units COMMAND
        used to display the steps or distance

4. The Fitness Monitor should allow the user to set a step goal 

   4.1. The Fitness Monitor should display progress towards the current step goal QUERY?

   4.2. The Fitness Monitor should notify the user when a goal is completed NOTIFY

5. The Fitness Monitor should allow the user to reset the device state, COMMAND
   clearing any stored data

6. The Fitness Monitor should allow the user to put it into a "test mode" COMMAND

   6.1 While the Fitness Monitor is in the "test mode" the user should be COMMAND
       able to directly modify the step count and distance without making 
       any physical steps
*/
