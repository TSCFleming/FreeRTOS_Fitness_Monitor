
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>


#include "device_state.h"
#include "client_communication.h"


#define JSON_BUFFER_SIZE 4096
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
static bool getQueriedJSON(deviceStateInfo_t* deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE], uint16_t* jsonBufferOffset);
static const char* processClientCommand(const char* clientMsg, deviceStateInfo_t* deviceState, char* jsonBuffer, uint16_t* offset);
static const char* handleTestCommand(const char* command, deviceStateInfo_t* state);
static const char* handleFmCommand(const char* command, deviceStateInfo_t* state, char* buffer, uint16_t* offset);

/*******************************************
 *      Public functions
 *******************************************/
char* clientGetResponseJSON(char* clientMsg, deviceStateInfo_t* deviceState)
{
    static char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t jsonBufferOffset = 0;

    jsonBufferOffset += snprintf(jsonBuffer, sizeof(jsonBuffer), "{\n");

    const char* statusMessage = processClientCommand(clientMsg, deviceState, jsonBuffer, &jsonBufferOffset);

    jsonBufferOffset += snprintf(jsonBuffer + jsonBufferOffset, JSON_BUFFER_SIZE - jsonBufferOffset,
                                 "  \"status\": \"%s\"\n}", statusMessage);

    return jsonBuffer;
}



/*******************************************
 *      Private functions
 *******************************************/

 
static const char* processClientCommand(const char* clientMsg, deviceStateInfo_t* deviceState, char* jsonBuffer, uint16_t* offset)
{
    if (strncmp(clientMsg, "!fm", 3) == 0) {
        return handleFmCommand(clientMsg + 3, deviceState, jsonBuffer, offset);
    } else if (strncmp(clientMsg, "!fmtest", 7) == 0) {
        return handleTestCommand(clientMsg + 7, deviceState);
    } else {
        return "error";
    }
}

static const char* handleFmCommand(const char* command, deviceStateInfo_t* state, char* buffer, uint16_t* offset)
{
    if (strcmp(command, "get") == 0) {
        return getQueriedJSON(state, GET_ALL, buffer, offset) ? "ok" : "error";
    } else if (strcmp(command, "distance_screen") == 0) {
        state->displayMode = DISPLAY_DISTANCE;
        return "ok";
    } else if (strcmp(command, "step_screen") == 0) {
        state->displayMode = DISPLAY_STEPS;
        return "ok";
    } else if (strcmp(command, "switch_units_SI") == 0) {
        state->displayUnits = UNITS_SI;
        state->distanceUnits = UNITS_SI;
        return "ok";
    } else if (strcmp(command, "switch_units_Alt") == 0) {
        state->displayUnits = UNITS_ALTERNATE;
        state->distanceUnits = UNITS_ALTERNATE;
        return "ok";
    } else if (strcmp(command, "get_goal_progress") == 0) {
        return getQueriedJSON(state, GET_PROGRESS, buffer, offset) ? "ok" : "error";
    } else if (strcmp(command, "reset") == 0) {
        resetDeviceState(state);
        return "ok";
    } else if (strcmp(command, "test_mode") == 0) {
        state->debugMode = true;
        return "ok";
    } else if (strcmp(command, "normal_mode") == 0) {
        state->debugMode = false;
        return "ok";
    } else if (strncmp(command, "set_goal=", 9) == 0) {
        uint16_t goal = atoi(command + 9);
        state->currentGoal = goal;
        return "ok";
    }

    return "error";
}

static const char* handleTestCommand(const char* command, deviceStateInfo_t* state)
{
    if ((strncmp(command, "steps=", 6) == 0) && (state->debugMode)) {
        state->stepsTaken = atoi(command + 6);
        return "ok";
    } else if ((strncmp(command, "distance=", 9) == 0) && (state->debugMode)) {
        state->distanceTravelledKm = atoi(command + 9);
        return "ok";
    }
    return "error";
}

static bool getQueriedJSON(deviceStateInfo_t* deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE], uint16_t* jsonBufferOffset)
{

    deviceStateStrings_t deviceStateStrings = createDeviceStateStringObject(deviceState);

    JsonField fields[] = {
        {"stepCount", deviceStateStrings.stepsTaken},
        {"distanceTravelledKm", deviceStateStrings.distanceTravelledKm},
        {"stepGoal", deviceStateStrings.currentGoal},
        {"stepUnitSetting", deviceStateStrings.stepUnitSetting},
        {"distanceUnitSetting", deviceStateStrings.distanceUnitSetting},
        {"currentScreenName", deviceStateStrings.currentScreenName},
        {"currentModeName", deviceStateStrings.currentModeName},
        {"millisSinceLastReset", deviceStateStrings.millisSinceLastReset},
    };

    uint8_t numFields = 8;

    if (query == GET_ALL) {
        for (uint8_t i = 0; i < numFields; i++) {
            *jsonBufferOffset += snprintf(jsonBuffer + *jsonBufferOffset, JSON_BUFFER_SIZE - *jsonBufferOffset,
                "  \"%s\": \"%s\",\n", fields[i].key, fields[i].value);
        }
    } else if (query == GET_PROGRESS) {
        *jsonBufferOffset += snprintf(jsonBuffer + *jsonBufferOffset, JSON_BUFFER_SIZE - *jsonBufferOffset, "  \"goalProgress\": %lu / %lu,\n", deviceState->stepsTaken, deviceState->currentGoal);
    } 

    if (*jsonBufferOffset >= JSON_BUFFER_SIZE) {
        return false;
    }

    return true;
}

static deviceStateStrings_t createDeviceStateStringObject(deviceStateInfo_t* deviceState)
{
    deviceStateStrings_t deviceStateStrings;
    deviceStateStrings.stepsTaken = "";
    deviceStateStrings.distanceTravelledKm = "";
    deviceStateStrings.currentGoal = "";
    deviceStateStrings.millisSinceLastReset = "";

    snprintf(deviceStateStrings.stepsTaken, MAX_STRING_SIZE_U32, "%lu", deviceState->stepsTaken);
    snprintf(deviceStateStrings.distanceTravelledKm, MAX_STRING_SIZE_U32, "%lu", deviceState->distanceTravelledKm);
    snprintf(deviceStateStrings.currentGoal, MAX_STRING_SIZE_U32, "%lu", deviceState->currentGoal);
    snprintf(deviceStateStrings.millisSinceLastReset, MAX_STRING_SIZE_U64, "%llu", deviceState->millisSinceLastReset);
    deviceStateStrings.stepUnitSetting = getDisplayUnitsFromState(deviceState->displayUnits); // TODO: fix the display units name
    deviceStateStrings.distanceUnitSetting = getDistanceUnitsFromState(deviceState->distanceUnits);
    deviceStateStrings.currentScreenName = getDisplayModeFromState(deviceState->displayMode);
    deviceStateStrings.currentModeName = getOperatingModeFromState(deviceState->debugMode);
    return deviceStateStrings;
}

static char* getDisplayUnitsFromState(displayUnits_t displayUnits)
{
    char* str = "unknown";
    switch(displayUnits)
    {
        case (UNITS_SI):
            str = "steps";
            break;
        case(UNITS_ALTERNATE):
            str = "percentage";
            break;
        case(UNITS_NUM_TYPES):
            break; 
    }
    return str;
}

static char* getDistanceUnitsFromState(displayUnits_t distanceUnits)
{
    char* str = "unknown";
    switch(distanceUnits)
    {
        case (UNITS_SI):
            str = "km";
            break;
        case(UNITS_ALTERNATE):
            str = "miles";
            break;
        case(UNITS_NUM_TYPES):
            break;
    }
    return str;
}

static char* getDisplayModeFromState(displayMode_t displayMode)
{
    char* str = "unknown";
    switch(displayMode)
    {
        case (DISPLAY_STEPS):
            str = "Steps";
            break;
        case(DISPLAY_DISTANCE):
            str = "Distance";
            break;
        case(DISPLAY_SET_GOAL):
            str = "Goal Setting";
            break;
        case(DISPLAY_FLASH_MESSAGE):
            str = "Flash Message";
            break;
        case(DISPLAY_NUM_STATES):
            break;
    }
    return str;
}

static char* getOperatingModeFromState(bool debugMode)
{
    char* str = "unknown";
    switch(debugMode)
    {
        case (true):
            str = "Debug";
            break;
        case(false):
            str = "Operation";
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

/*
3. The Fitness Monitor should display the current estimates

   3.1. The Fitness Monitor should allow the user to choose whether to
        to see the estimated number of steps or the estimated distance COMMAND

   3.2. The Fitness Monitor should allow the user to select the units COMMAND
        used to display the steps or distance

4. The Fitness Monitor should allow the user to set a step goal 

   4.1. The Fitness Monitor should display progress towards the current step goal QUERY?

   4.2. The Fitness Monitor should notify the user when a goal is completed TODO: NOTIFY

5. The Fitness Monitor should allow the user to reset the device state, COMMAND
   clearing any stored data

6. The Fitness Monitor should allow the user to put it into a "test mode" COMMAND

   6.1 While the Fitness Monitor is in the "test mode" the user should be COMMAND
       able to directly modify the step count and distance without making 
       any physical steps
*/
