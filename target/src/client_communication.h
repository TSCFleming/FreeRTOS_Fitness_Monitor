#ifndef CLIENT_COMMUNICATION_H
#define CLIENT_COMMUNICATION_H


typedef struct {
    char* stepsTaken;
    char* distanceTravelledKm;
    char* currentGoal;
    char* stepUnitSetting;
    char* distanceUnitSetting;
    char* currentScreenName;
    char* currentModeName;
    char* millisSinceLastReset;
} deviceStateStrings_t;

typedef enum {
    GET_ALL = 0,
} QueryType_t;

char* getQueriedJSON(char* command, deviceStateInfo_t* deviceState);

#endif