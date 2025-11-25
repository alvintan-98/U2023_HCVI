//-----------------------------------------------------------------------------
//
//  Workfile:       VarMatTime.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    "GemDateTime" SV materialization.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "VarMatTime.h"
#include "CfgEquip.h"

#include <sys/timeb.h>
#include <time.h>

using namespace cgem;

void VarMatTime::perform(CfgEquip* pCfgEquip)
throw (CGEMErr)
{
    struct timeb curTime;
    ftime(&curTime);
    struct tm* localTime = localtime(&curTime.time);

    // In order to calculate the time we should calculate 
    // the following expression: 
    // totalTime = hostTimeWhenHostSetTime + 
    //             (u8CurrentTime - localTimeWhenHostSetTime)
    // this total time then we need to assign to GemDateTime SV

    SECS_U8 localTimeWhenHostSetTime = 0;
    pCfgEquip->getVarValue("LocalTimeWhenHostSetTime", 
        &localTimeWhenHostSetTime);

    SECS_U8 hostTimeWhenHostSetTime = 0;
    pCfgEquip->getVarValue("HostTimeWhenHostSetTime", 
        &hostTimeWhenHostSetTime);

    time_t totalTime = (time_t)(hostTimeWhenHostSetTime + 
        (curTime.time - localTimeWhenHostSetTime));

    localTime = localtime(&totalTime);

    SECS_U1 nDTFormat;
    pCfgEquip->getVarValue("GemTimeFormat", &nDTFormat);
    if(nDTFormat)
    {
        //16 byte format is used
        char chDate[MAX_TIMESTAMP_STR + 1];
        sprintf(chDate, "%04d%02d%02d%02d%02d%02d%02d", 
            localTime->tm_year + 1900,
            localTime->tm_mon + 1,
            localTime->tm_mday,
            localTime->tm_hour,
            localTime->tm_min,
            localTime->tm_sec,
            curTime.millitm / 10);

        pCfgEquip->setVarValue("GemDateTime", chDate, MAX_TIMESTAMP_STR);
    }
    else
    {
        //12 byte format is used
        char chDate[MIN_TIMESTAMP_STR + 1];
        sprintf(chDate, "%02d%02d%02d%02d%02d%02d", 
            (localTime->tm_year + 1900) % 100,
            localTime->tm_mon + 1,
            localTime->tm_mday,
            localTime->tm_hour,
            localTime->tm_min,
            localTime->tm_sec);

        pCfgEquip->setVarValue("GemDateTime", chDate, MIN_TIMESTAMP_STR);
    }

}
