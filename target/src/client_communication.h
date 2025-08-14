#ifndef CLIENT_COMMUNICATION_H
#define CLIENT_COMMUNICATION_H

#include "device_state.h"


#define MAX_STR_LEN_JSON_DATA 256
#define JSON_BUFFER_SIZE 4096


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


char* clientGetResponseJSON(char* clientMsg, deviceStateInfo_t* deviceState);

char* getDisplayUnitsFromState(displayUnits_t displayUnits);

char* getDistanceUnitsFromState(displayUnits_t distanceUnits);

char* getDisplayModeFromState(displayMode_t displayMode);

char* getOperatingModeFromState(bool debugMode);

deviceStateStrings_t initDeviceStateStringObject(deviceStateInfo_t* deviceState);

bool getQueriedJSON(deviceStateInfo_t* deviceState, QueryType_t query, char jsonBuffer[JSON_BUFFER_SIZE], uint16_t* jsonBufferOffset);

const char* processClientCommand(const char* clientMsg, deviceStateInfo_t* deviceState, char* jsonBuffer, uint16_t* offset);

const char* handleTestCommand(const char* command, deviceStateInfo_t* state);

const char* handleFmCommand(const char* command, deviceStateInfo_t* state, char* buffer, uint16_t* offset);

#endif