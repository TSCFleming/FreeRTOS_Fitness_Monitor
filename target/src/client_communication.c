/*
 * Project: ENCE464 Fitness monitor v2
 * File: client_communication.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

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
#include "clock.h"

#define STR_LEN_OF__STEPS_EQUALS 7
#define STR_LEN_OF_DISTANCE_EQUALS 9
#define STR_LEN_OF_FM_EXCLAIMATION 3
#define STR_LEN_OF_FMTEST_EXCLAIMATION 7
#define STR_LEN_OF_SET___GOAL_EQUALS 9
#define EQUIVALENT_STR 0

/*******************************************
 *      Public functions
 *******************************************/
void pollClientCommunication(void)
{
    char receiveStr[MAX_SERIAL_STR_LEN + 1];
    
    DeviceStateSnapshot_t snapshot;
    if (deviceStateRequestSnapshot(&snapshot, pdMS_TO_TICKS(10)) != pdPASS) {
        return; // Failed to get snapshot, skip this update
    }
   
    if (serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN)) {
        // Process the received command
        char* response = clientGetResponseJSON(receiveStr, snapshot);
        serialSendWithNewline(response);
    }
}

char* clientGetResponseJSON(char* clientMsg, DeviceStateSnapshot_t deviceState)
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
 
const char* processClientCommand(const char* clientMsg, DeviceStateSnapshot_t deviceState, char* jsonBuffer, uint16_t* offset)
{
    if (strncmp(clientMsg, "fm!test", STR_LEN_OF_FMTEST_EXCLAIMATION) == 0) {
        return handleTestCommand(clientMsg + STR_LEN_OF_FMTEST_EXCLAIMATION, deviceState);
    } else if (strncmp(clientMsg, "fm!", STR_LEN_OF_FM_EXCLAIMATION) == EQUIVALENT_STR) {
        return handleFmCommand(clientMsg + STR_LEN_OF_FM_EXCLAIMATION, deviceState, jsonBuffer, offset);
    } else {
        return "error: invalid fm command";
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
    if (strcmp(command, "get") == 0) return CMD_GET;

    if (strncmp(command, "set_goal=", STR_LEN_OF_SET___GOAL_EQUALS) == 0)
        return CMD_SET_GOAL;

    return CMD_UNKNOWN;
}

const char* handleFmCommand(const char* command, DeviceStateSnapshot_t state, char* buffer, uint16_t* offset)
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

        case CMD_GET:
            return getQueriedJSON(state, GET_ALL, buffer, offset) ? "ok" : "error";

        case CMD_SET_GOAL: {
            if (!isValidNumber(command + STR_LEN_OF_SET___GOAL_EQUALS)) {
                return "error: invalid number";
            }
            uint32_t goal = atoi(command + STR_LEN_OF_SET___GOAL_EQUALS);
            if (goal > UINT16_MAX) {
                return "error: number too large"; // Goal too large
            }
            deviceStatePostSetGoal((uint16_t) goal, 0);
            return "ok";
        }

        default:
            return "error: not a valid operation";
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

const char* handleTestCommand(const char* command, DeviceStateSnapshot_t state)
{
    if ((strncmp(command, "_steps=", STR_LEN_OF__STEPS_EQUALS) == EQUIVALENT_STR)) {
        if (!isValidNumber(command + STR_LEN_OF__STEPS_EQUALS)) {
            return "error: invalid number";
        }
        uint32_t steps = atoi(command + STR_LEN_OF__STEPS_EQUALS);
        deviceStatePostSetSteps(steps, 0);
        return "ok";
    }
    return "error: invalid test command";
}

bool getQueriedJSON(DeviceStateSnapshot_t deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE], uint16_t* jsonBufferOffset)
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
    } else if (query == GET_PROGRESS) {
        *jsonBufferOffset += snprintf(jsonBuffer + *jsonBufferOffset, JSON_BUFFER_SIZE - *jsonBufferOffset,"\"%s\": \"%s/%s %s\", ",
            "goalProgress", deviceStateStrings.stepsTaken, deviceStateStrings.currentGoal, deviceStateStrings.distanceUnitSetting);
    } 

    if (*jsonBufferOffset >= JSON_BUFFER_SIZE) {
        return false;
    }

    return true;
}

deviceStateStrings_t initDeviceStateStringObject(DeviceStateSnapshot_t deviceState)
{
    deviceStateStrings_t deviceStateStrings;
    unsigned long millisSinceLastReset = (readCurrentTick() - deviceState.resetTick) * 1000 / configTICK_RATE_HZ;
    millisSinceLastReset = millisSinceLastReset > 0 ? millisSinceLastReset : 0; // Ensure non-negative
    
    snprintf(deviceStateStrings.stepsTaken, MAX_STR_LEN_JSON_DATA, "%lu", deviceState.stepsTaken);
    snprintf(deviceStateStrings.distanceTravelledKm, MAX_STR_LEN_JSON_DATA, "%lu", deviceState.distanceTravelledKm);
    snprintf(deviceStateStrings.currentGoal, MAX_STR_LEN_JSON_DATA, "%lu", deviceState.currentGoal);
    snprintf(deviceStateStrings.millisSinceLastReset, MAX_STR_LEN_JSON_DATA, "%lu", millisSinceLastReset);

    deviceStateStrings.stepUnitSetting = getDisplayUnitsFromState(deviceState.displayUnits);
    deviceStateStrings.distanceUnitSetting = getDistanceUnitsFromState(deviceState.distanceUnits);
    deviceStateStrings.currentScreenName = getDisplayModeFromState(deviceState.displayMode);
    deviceStateStrings.currentModeName = getOperatingModeFromState(deviceState.debugMode);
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
