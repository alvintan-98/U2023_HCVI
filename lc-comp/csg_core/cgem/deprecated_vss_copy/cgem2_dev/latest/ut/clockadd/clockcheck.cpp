//-----------------------------------------------------------------------------
//
//  Workfile:       clockcheck.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SWT - Set wrong time.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "clockcheck.h"
#include <sys/timeb.h>
#include <time.h>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "SWT";
const char SCRIPT_DESC_FULL[] = "Set wrong time";								

using namespace cgem;
bool swt(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
    bool bRet = true;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		//set time in 18 bytes
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Trying to set time with 18 bytes");
		CDataItem diSend;
		createWrongS2F31(diSend);
		if(!sendS2F31(pDrv, pLog, diSend, SCRIPT_DESC_BRIEF, false))
		{
			bRet = false;
		}	

		//set time that contains illegal data
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Trying to set time that contains "
				 "illegal data");
		createWrongS2F31(diSend, 1);	
		if(!sendS2F31(pDrv, pLog, diSend, SCRIPT_DESC_BRIEF, false))
		{
			bRet = false;
		}	
		//set time that contains symbols instead of digits.
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Trying to set time that contains "
				 "symbols");
		createWrongS2F31(diSend, 2);	
		if(!sendS2F31(pDrv, pLog, diSend, SCRIPT_DESC_BRIEF, false))
		{
			bRet = false;
		}	
		if(bRet)
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",SCRIPT_DESC_BRIEF);
		}
    }
    catch (CGEMErr& FErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return bRet;   
}
void createWrongS2F31(CDataItem& diSend, int iErrType)
{
	struct timeb curTime;
	ftime(&curTime);
	struct tm* localTime = localtime(&curTime.time);
	if(iErrType == 0)
	{
		//send 18 bytes	
		char chDate[19] = {0};	
		sprintf(chDate, "%04d%02d%02d%02d%02d%02d%02d%02d", 
				localTime->tm_year + 1900,
				localTime->tm_mon + 1,
				localTime->tm_mday,
				localTime->tm_hour,
				localTime->tm_min,
				localTime->tm_sec,
				curTime.millitm / 10,
				curTime.millitm / 10);
				
		diSend.SetFirstValue(SEMI_A, chDate, sizeof(chDate));
	}
	else if(iErrType == 1)
	{
		//send 18 bytes	
		char chDate[MIN_TIMESTAMP_STR + 1] = {0};
		sprintf(chDate, "%02d%02d%02d%02d%02d%02d", 
			(localTime->tm_year + 1900) % 100,
			localTime->tm_mon + 50,
			localTime->tm_mday,
			localTime->tm_hour,
			localTime->tm_min,
			localTime->tm_sec);

		diSend.SetFirstValue(SEMI_A, chDate, MIN_TIMESTAMP_STR);
	}
	else if(iErrType == 2)
	{
		char chDate[MIN_TIMESTAMP_STR + 1] = {0};
		strncpy(chDate, "a", strlen(chDate));

		diSend.SetFirstValue(SEMI_A, chDate , MIN_TIMESTAMP_STR);
	}
}

