/*
 * Project: ENCE464 Fitness monitor v2
 * File: client_communication.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef CLIENT_COMMUNICATION_H
#define CLIENT_COMMUNICATION_H

#include "device_state.h"


#define MAX_STR_LEN_JSON_DATA 64
#define JSON_BUFFER_SIZE 256


typedef struct {
    char stepsTaken[MAX_STR_LEN_JSON_DATA];
    char distanceTravelledKm[MAX_STR_LEN_JSON_DATA];
    char currentGoal[MAX_STR_LEN_JSON_DATA];
    char millisSinceLastReset[MAX_STR_LEN_JSON_DATA];
    char* stepUnitSetting;
    char* distanceUnitSetting;
    char* currentScreenName;
    char* currentModeName;
} deviceStateStrings_t;

typedef enum {
    GET_ALL = 0,
    GET_PROGRESS
} QueryType_t;


typedef struct {
    const char* key;
    const char* value;
} JsonField;


typedef enum {
    CMD_DISTANCE_SCREEN,
    CMD_STEP_SCREEN,
    CMD_GOAL_SCREEN,
    CMD_SWITCH_UNITS_SI,
    CMD_SWITCH_UNITS_ALT,
    CMD_GET_GOAL_PROGRESS,
    CMD_RESET,
    CMD_GET,
    CMD_SET_GOAL,
    CMD_UNKNOWN
} FmCommand_t;

void pollClientCommunication(void);

char* clientGetResponseJSON(char* clientMsg, DeviceStateSnapshot_t deviceState);


// Functions are public for testing purposes
char* getDisplayUnitsFromState(displayUnits_t displayUnits);

char* getDistanceUnitsFromState(displayUnits_t distanceUnits);

FmCommand_t parseFmCommand(const char* command);

char* getDisplayModeFromState(displayMode_t displayMode);

char* getOperatingModeFromState(bool debugMode);

deviceStateStrings_t initDeviceStateStringObject(DeviceStateSnapshot_t deviceState);

bool getQueriedJSON(DeviceStateSnapshot_t deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE], uint16_t* jsonBufferOffset);

const char* processClientCommand(const char* clientMsg, DeviceStateSnapshot_t deviceState, char* jsonBuffer, uint16_t* offset);

const char* handleTestCommand(const char* command, DeviceStateSnapshot_t state);

const char* handleFmCommand(const char* command, DeviceStateSnapshot_t state, char* buffer, uint16_t* offset);

#endif