#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "device_state.h"
#include "client_communication.h"
#include "serial_hal.h"
#include "serial_interface.h"
#include "FreeRTOS.h"

// Queue post API (implemented in device_state.c)
BaseType_t deviceStatePostSetDisplayMode(uint8_t mode, TickType_t ticksToWait);
BaseType_t deviceStatePostSetUnits(uint8_t units, TickType_t ticksToWait);
BaseType_t deviceStatePostResetWorkout(TickType_t ticksToWait);
BaseType_t deviceStatePostSetDebug(bool debug, TickType_t ticksToWait);
BaseType_t deviceStatePostSetGoal(uint32_t goal, TickType_t ticksToWait);
BaseType_t deviceStatePostSetSteps(uint32_t steps, TickType_t ticksToWait);
BaseType_t deviceStatePostSetFlashMessage(const char* msg, TickType_t ticksToWait);

#define STR_LEN_OF_STEPS_EQUALS 6
#define STR_LEN_OF_DISTANCE_EQUALS 9
#define STR_LEN_OF_FM_EXCLAIMATION 3
#define STR_LEN_OF_FMTEST_EXCLAIMATION 7
#define STR_LEN_OF_SET___GOAL_EQUALS 9
#define EQUIVALENT_STR 0

/*******************************************
 *      Public functions
 *******************************************/
void pollClientCommunication(deviceState_t* deviceState)
{
    char receiveStr[MAX_SERIAL_STR_LEN + 1];
    
    if (serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN)) {
        // Process the received command
        char* response = clientGetResponseJSON(receiveStr, deviceState);
        serialSendWithNewline(response);
    }
}

char* clientGetResponseJSON(char* clientMsg, deviceState_t* deviceState)
{
    static char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t jsonBufferOffset = 0;

    jsonBufferOffset += snprintf(jsonBuffer, sizeof(jsonBuffer), "{");

    const char* statusMessage = processClientCommand(clientMsg, deviceState, jsonBuffer, &jsonBufferOffset);

    jsonBufferOffset += snprintf(jsonBuffer + jsonBufferOffset, JSON_BUFFER_SIZE - jsonBufferOffset,
                                 "\"status\": \"%s\"}", statusMessage);

    return jsonBuffer;
}

/*******************************************
 *      Private functions
 *******************************************/
static bool isValidNumber(const char* str);
 
const char* processClientCommand(const char* clientMsg, deviceState_t* deviceState, char* jsonBuffer, uint16_t* offset)
{
    if (strncmp(clientMsg, "fm!test", STR_LEN_OF_FMTEST_EXCLAIMATION) == 0) {
        return handleTestCommand(clientMsg + STR_LEN_OF_FMTEST_EXCLAIMATION, deviceState);
    } else if (strncmp(clientMsg, "fm!", STR_LEN_OF_FM_EXCLAIMATION) == EQUIVALENT_STR) {
        return handleFmCommand(clientMsg + STR_LEN_OF_FM_EXCLAIMATION, deviceState, jsonBuffer, offset);
    } else {
        return "error";
    }
}

FmCommand_t parseFmCommand(const char* command) {
    if (strcmp(command, "distance_screen") == 0) return CMD_DISTANCE_SCREEN;
    if (strcmp(command, "step_screen") == 0) return CMD_STEP_SCREEN;
    if (strcmp(command, "goal_screen") == 0) return CMD_GOAL_SCREEN;
    if (strcmp(command, "switch_units_SI") == 0) return CMD_SWITCH_UNITS_SI;
    if (strcmp(command, "switch_units_Alt") == 0) return CMD_SWITCH_UNITS_ALT;
    if (strcmp(command, "get_goal_progress") == 0) return CMD_GET_GOAL_PROGRESS;
    if (strcmp(command, "reset") == 0) return CMD_RESET;
    if (strcmp(command, "set_test_mode") == 0) return CMD_TEST_MODE;
    if (strcmp(command, "set_normal_mode") == 0) return CMD_NORMAL_MODE;
    if (strcmp(command, "get") == 0) return CMD_GET;

    if (strncmp(command, "set_goal=", STR_LEN_OF_SET___GOAL_EQUALS) == 0)
        return CMD_SET_GOAL;

    return CMD_UNKNOWN;
}

const char* handleFmCommand(const char* command, deviceState_t* state, char* buffer, uint16_t* offset)
{
    switch (parseFmCommand(command)) {
        case CMD_DISTANCE_SCREEN:
            deviceStatePostSetDisplayMode(DISPLAY_DISTANCE, 0);
            return "ok";

        case CMD_STEP_SCREEN:
            deviceStatePostSetDisplayMode(DISPLAY_STEPS, 0);
            return "ok";
        
        case CMD_GOAL_SCREEN:
            deviceStatePostSetDisplayMode(DISPLAY_SET_GOAL, 0);
            return "ok";

        case CMD_SWITCH_UNITS_SI:
            deviceStatePostSetUnits(UNITS_SI, 0);
            return "ok";

        case CMD_SWITCH_UNITS_ALT:
            deviceStatePostSetUnits(UNITS_ALTERNATE, 0);
            return "ok";

        case CMD_GET_GOAL_PROGRESS:
            return getQueriedJSON(state, GET_PROGRESS, buffer, offset) ? "ok" : "error";

        case CMD_RESET:
            deviceStatePostResetWorkout(0);
            deviceStatePostSetFlashMessage("Reset!", 0);
            deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
            return "ok";

        case CMD_TEST_MODE:
            deviceStatePostSetDebug(true, 0);
            state->debugModeSerial = true; // Keep serial override direct
            return "ok";

        case CMD_NORMAL_MODE:
            deviceStatePostSetDebug(false, 0);
            state->debugModeSerial = false; // Keep serial override direct
            return "ok";

        case CMD_GET:
            return getQueriedJSON(state, GET_ALL, buffer, offset) ? "ok" : "error";

        case CMD_SET_GOAL: {
            if (!isValidNumber(command + STR_LEN_OF_SET___GOAL_EQUALS)) {
                return "error";
            }
            uint16_t goal = atoi(command + STR_LEN_OF_SET___GOAL_EQUALS);
            deviceStatePostSetGoal(goal, 0);
            return "ok";
        }

        default:
            return "error";
    }
}

static bool isValidNumber(const char* str)
{
    if (*str == '\0') return false;
    while (*str) {
        if (!isdigit((unsigned char)*str)) {
            return false;
        }
        str++;
    }
    return true;
}

const char* handleTestCommand(const char* command, deviceState_t* state)
{
    if ((strncmp(command, "steps=", STR_LEN_OF_STEPS_EQUALS) == EQUIVALENT_STR) && (state->debugMode)) {
        if (!isValidNumber(command + STR_LEN_OF_STEPS_EQUALS)) {
            return "error";
        }
        uint32_t steps = atoi(command + STR_LEN_OF_STEPS_EQUALS);
        deviceStatePostSetSteps(steps, 0);
        return "ok";
    }
    return "error";
}

bool getQueriedJSON(deviceState_t* deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE], uint16_t* jsonBufferOffset)
{

    deviceStateStrings_t deviceStateStrings = initDeviceStateStringObject(deviceState);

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
                "\"%s\": \"%s\", ", fields[i].key, fields[i].value);
        }
    } else if (query == GET_PROGRESS) { //TODO: Specify units for progress
        *jsonBufferOffset += snprintf(jsonBuffer + *jsonBufferOffset, JSON_BUFFER_SIZE - *jsonBufferOffset,"\"%s\": \"%s/%s\", ", "goalProgress", deviceStateStrings.stepsTaken, deviceStateStrings.currentGoal);
    } 

    if (*jsonBufferOffset >= JSON_BUFFER_SIZE) {
        return false;
    }

    return true;
}

deviceStateStrings_t initDeviceStateStringObject(deviceState_t* deviceState)
{
    deviceStateStrings_t deviceStateStrings;
    snprintf(deviceStateStrings.stepsTaken, MAX_STR_LEN_JSON_DATA, "%lu", deviceState->stepsTaken);
    snprintf(deviceStateStrings.distanceTravelledKm, MAX_STR_LEN_JSON_DATA, "%lu", deviceState->distanceTravelledKm);
    snprintf(deviceStateStrings.currentGoal, MAX_STR_LEN_JSON_DATA, "%lu", deviceState->currentGoal);
    snprintf(deviceStateStrings.millisSinceLastReset, MAX_STR_LEN_JSON_DATA, "%lu", deviceState->millisSinceLastReset);

    deviceStateStrings.stepUnitSetting = getDisplayUnitsFromState(deviceState->displayUnits);
    deviceStateStrings.distanceUnitSetting = getDistanceUnitsFromState(deviceState->distanceUnits);
    deviceStateStrings.currentScreenName = getDisplayModeFromState(deviceState->displayMode);
    deviceStateStrings.currentModeName = getOperatingModeFromState(deviceState->debugMode);
    return deviceStateStrings;
}

char* getDisplayUnitsFromState(displayUnits_t displayUnits)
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

char* getDistanceUnitsFromState(displayUnits_t distanceUnits)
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

char* getDisplayModeFromState(displayMode_t displayMode)
{
    char* str = "unknown";
    switch(displayMode)
    {
        case (DISPLAY_STEPS):
            str = "steps";
            break;
        case(DISPLAY_DISTANCE):
            str = "distance";
            break;
        case(DISPLAY_SET_GOAL):
            str = "goal Setting";
            break;
        case(DISPLAY_FLASH_MESSAGE):
            str = "flash Message";
            break;
        case(DISPLAY_NUM_STATES):
            break;
    }
    return str;
}

char* getOperatingModeFromState(bool debugMode)
{
    char* str = "unknown";
    switch(debugMode)
    {
        case (true):
            str = "debug";
            break;
        case(false):
            str = "operation";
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

   4.1. The Fitness Monitor should display progress towards the current step goal QUERY

   4.2. The Fitness Monitor should notify the user when a goal is completed TODO: NOTIFY

5. The Fitness Monitor should allow the user to reset the device state, COMMAND
   clearing any stored data

6. The Fitness Monitor should allow the user to put it into a "test mode" COMMAND

   6.1 While the Fitness Monitor is in the "test mode" the user should be COMMAND
       able to directly modify the step count and distance without making 
       any physical steps
*/
