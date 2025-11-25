#include "time.h"
#include "EVm_Trace.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <exception>

static const int MAX_PROFILE_ID = 1024;

typedef const char* FUNC_NAME_TYPE;

static FUNC_NAME_TYPE PROFILE_FUNC_NAME[MAX_PROFILE_ID];
static double PROFILE_EXEC_TIME[MAX_PROFILE_ID];
static signed int PROFILE_NUM_CALLS[MAX_PROFILE_ID];

static clock_t PROFILE_START_TIME[MAX_PROFILE_ID];
static bool PROFILING_ENABLED = false;

void PROFILE_IN(int id, const char* funcName)
{
    if (!PROFILING_ENABLED) 
        return;
    
    if (PROFILE_FUNC_NAME[id]) {
        if (PROFILE_FUNC_NAME[id] != funcName) {
            sprintf(traceBuf, "Profile ID %d used with different name. Old name is \"%s\", new name is \"%s\".", id, PROFILE_FUNC_NAME[id], funcName);
            TraceDebug(traceBuf);
            throw std::exception();
        }
    }
    else {
        PROFILE_FUNC_NAME[id] = funcName;
    }

    PROFILE_NUM_CALLS[id]++;
    PROFILE_START_TIME[id] = clock();
}

void PROFILE_OUT(int id)
{
    if (!PROFILING_ENABLED) 
        return;

    clock_t endTime = clock();
    double execTime = double(endTime - PROFILE_START_TIME[id]);
    PROFILE_EXEC_TIME[id] += execTime;
}
