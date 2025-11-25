//-----------------------------------------------------------------------------
//
//  Workfile:       hietst.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HIETST-Host Attmepts to set date and time on the equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "hietst.h"
#include "EquipDB.h"
#include <time.h>

#include <sys/timeb.h>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HIETST";
const char SCRIPT_DESC_FULL[] = "Host Attempts to set date and time on the "
								 "Equipment";

#define VARID_GEMTIMEFORMAT	"GemTimeFormat"

using namespace cgem;
using namespace amcl::mt;

bool hietst(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
    const unsigned long ulDelay = 10 * 1000;
	const long ulTimeTolerance  = 2 ;

    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		// Get VID of  EC_GEM_TIMEFORMAT		
		cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
		SECS_U4 nID = equipDB.getVarID(EC_GEM_TIMEFORMAT);		
		
		// SetGemDateTimeFormat to 1 to use 16 byte format		
		/*
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Change time format");
		if(!changeDateTimeFormat(pDrv,pTestCfg,pLog))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
			SCRIPT_DESC_BRIEF);
			return false;
		}*/
    
		
		//get TimeFormat
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Get time format");
		SECS_U1 uiTimeFormat = 0;
		unsigned int uiTicket = 0;		
		if(!getTimeFormat(pDrv, pLog, SCRIPT_DESC_BRIEF, nID, uiTimeFormat))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				SCRIPT_DESC_BRIEF);
			return false;
		}
		
		//Request date and time
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request date and time");
		CDataItem diSend;
		createS2F31(uiTimeFormat, diSend);
		if(!sendS2F31(pDrv, pLog, diSend, SCRIPT_DESC_BRIEF))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				SCRIPT_DESC_BRIEF);
			return false;
		}
				
		//Wait to verify time is set correctly on Equipment
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting to verify time "
			"set correctly on the EQ", SCRIPT_DESC_BRIEF);
		Thread::sleep(ulDelay);
				
		//Send S2F17, count benchmark time and process reply
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request date and time");

		char szTime[MAX_TIMESTAMP_STR + 1] = {0};
		time_t lBenchmarkTime = 0;
		uiTicket = 0;

		if(!sendS2F17AndCountBenchTime(pDrv, pLog, uiTicket,
			lBenchmarkTime, szTime))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				SCRIPT_DESC_BRIEF);
			return false;
		}

		//Validate time difference less than ulTimeTolerance seconds
		struct tm tmTime ={0};
		tmTime.tm_isdst = -1; //set this member to get correct time_t using in mktime
		stringToTime(szTime , uiTimeFormat, tmTime);
		time_t  lEquipmentTime = mktime(&tmTime);				

		if (abs(lBenchmarkTime - lEquipmentTime)  >= ulTimeTolerance) 
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				      SCRIPT_DESC_BRIEF);
			return true;   
		}
		else
		{						
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s",
					  SCRIPT_DESC_BRIEF, "The equipment time has not been set "
					  "correctly");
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

	return false;
}


bool changeDateTimeFormat(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	
	VID nID = equipDB.getVarID(EC_GEM_TIMEFORMAT);
	
	//Create SECS message
	CDataItem diSend ;
	diSend.SetFirstValue(SEMI_L, NULL, 1 );
	diSend.SetNextValue(SEMI_L, NULL, 2 );
	diSend.SetNextValue( SEMI_U4,&nID ,1);
	int iVal = 0;
	diSend.SetNextValue(SEMI_U1, &iVal, 1);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F15");
	SMsg msgSend(2, 15, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());

	//Send SECS message
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if (ret!= SMSG_OK )
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
		SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
		SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
		return false;
	}
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F16");
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
		SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}			
	
	return true;
}

bool  sendS2F17AndCountBenchTime(HDrv* pDrv, Logger*pLog,
								 unsigned int uiTicket,
								 time_t& lBenchmarkTime, char* szTime)
{
	bool bRet = false;
	
	//Create SECS message
	CDataItem diSendS2F17;
	SMsg msgSend(2, 17, 1, 0, diSendS2F17.GetBuffer(), 
		diSendS2F17.GetActualLength());
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F17");
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if (ret != SMSG_OK)
	{					
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return bRet;
	}

	//Count benchmark time
	time(&lBenchmarkTime);

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{	
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return bRet;
	}

	//Process reply
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F18");
	CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
	processS2F18(&diRecv, szTime);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));			
	}

	return true;
}

void createS2F31(SECS_U1 uiTimeFormat, CDataItem& diSend)
{
	//Create SECS message
	struct timeb curTime;
	ftime(&curTime);
	struct tm* localTime = localtime(&curTime.time);			
	
	if(uiTimeFormat)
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
			curTime.millitm / 10 );
		diSend.SetFirstValue(SEMI_A,chDate , 16);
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
			localTime->tm_sec );
		diSend.SetFirstValue(SEMI_A, chDate, 12);
	}
}
