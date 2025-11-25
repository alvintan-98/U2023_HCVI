//-----------------------------------------------------------------------------
//
//  Workfile:       TimeMaterialize.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           29/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GemDateTime SV materialization
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           29/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "TimeMaterialize.h"
#include <sys/timeb.h>
#include <time.h>


TimeMaterialize::TimeMaterialize()
{

}

TimeMaterialize::~TimeMaterialize()
{

}

void TimeMaterialize::perform(EquipCfg* pEquipCfg)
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
    pEquipCfg->getVarValue("LocalTimeWhenHostSetTime", 
        &localTimeWhenHostSetTime);
        
    SECS_U8 hostTimeWhenHostSetTime = 0;
    pEquipCfg->getVarValue("HostTimeWhenHostSetTime", 
        &hostTimeWhenHostSetTime);

    time_t totalTime = (time_t)(hostTimeWhenHostSetTime + 
        (curTime.time - localTimeWhenHostSetTime));

    localTime = localtime(&totalTime);

    SECS_U1 nDTFormat;
    pEquipCfg->getVarValue("GemDateTimeFormat", &nDTFormat);
    if(nDTFormat)
    {
        //16 byte format is used
        char chDate[17];
        sprintf(chDate, "%04d%02d%02d%02d%02d%02d%02d", 
            localTime->tm_year + 1900,
            localTime->tm_mon + 1,
            localTime->tm_mday,
            localTime->tm_hour,
            localTime->tm_min,
            localTime->tm_sec,
            curTime.millitm / 10);
        
        pEquipCfg->setVarValue("GemDateTime", chDate, 16);
    }
    else
    {
        //12 byte format is used
        char chDate[13];
        sprintf(chDate, "%02d%02d%02d%02d%02d%02d", 
            (localTime->tm_year + 1900) % 100,
            localTime->tm_mon + 1,
            localTime->tm_mday,
            localTime->tm_hour,
            localTime->tm_min,
            localTime->tm_sec);
        
        pEquipCfg->setVarValue("GemDateTime", chDate, 12);
    }
   
}

