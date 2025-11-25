//-----------------------------------------------------------------------------
//
//  Workfile:       ert.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ERT - Equipment requests date and time form the host\
//							and sets its internal clock to the received value.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "ert.h"
#include "EquipDB.h"
#include <sys/timeb.h>
#include <time.h>


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "ERT";
const char SCRIPT_DESC_FULL[] = "Equipment requests date and time form the host"
								"and sets its internal clock to the received"
								" value";

using namespace cgem;
using namespace amcl::mt;



bool ert(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
		 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    unsigned long ulDelay = 10 * 1000;
	long ulTimeTolerance  = 2 ;

    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		std::string sConfigFile = pTestCfg->getEquipConfigPath();
		cgem::EquipDB equipDB( sConfigFile.c_str() );
		VID nID = equipDB.getVarID(EC_GEM_TIMEFORMAT);
	
		// SetGemDateTimeFormat to 1 to use 16 byte format
		/*	eSMsgErr ret = setTimeFormat(pDrv,nID);
			if(ret != SMSG_OK)
			{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
					"Scenario script %s failed: %s",
					SCRIPT_DESC_BRIEF,cgem::getSMsgDesc(ret));
			}*/
		
		// request date time format
		SECS_U1 uiTimeFormat = -1;
	
		if (!getTimeFormat(pDrv, pLog, SCRIPT_DESC_BRIEF, nID, uiTimeFormat))
		{
			pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				SCRIPT_DESC_BRIEF);
		}	
		//wait for S2F17 from equipment
		unsigned long ulWaitS2F17 =  pTestCfg->getWaitSF();		
		if(waitForS2F17(pDrv, pLog, ulWaitS2F17, uiTimeFormat, custProc, 
			lockParam))
		{

			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting to verify time set"
				" correctly on the EQ", SCRIPT_DESC_BRIEF);
			Thread::sleep( ulDelay );		

			if(checkTime(pDrv, pLog, uiTimeFormat, ulTimeTolerance))
			{
				pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed",
					SCRIPT_DESC_BRIEF);
				bRet = true;				
			}
		}
		else
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S2F17 message received", 
				SCRIPT_DESC_BRIEF);
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed",
				SCRIPT_DESC_BRIEF);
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

bool checkTime(HDrv* pDrv, Logger* pLog, SECS_U1 uiTimeFormat, 
			   long ulTimeTolerance)
{
	// request time to check if set correctly
	CDataItem diSend;
	SMsg msgSend(2,17,1,0,diSend.GetBuffer(), 
		diSend.GetActualLength());
	unsigned int uiSecTicket = 0;

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F17");
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiSecTicket);

	time_t lBenchmarkTime;
	time(&lBenchmarkTime);
	
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
                            
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiSecTicket, msgRecv);
	if ( ret != SMSG_OK)
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
		
	//Decode received message
	char szTime[MAX_TIMESTAMP_STR + 1];
	CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F18");
	processS2F18(&diRecv, szTime);				
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiSecTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	
	time_t lEquipmentTime;
	struct tm tmTime ={0};
	tmTime.tm_isdst = -1; // set this member to get correct time_t using in mktime
	stringToTime( szTime , uiTimeFormat, tmTime );
	lEquipmentTime = mktime(&tmTime);			
	if (abs( lBenchmarkTime - lEquipmentTime )  >= ulTimeTolerance) 
	{
		return true;
	}
	else{

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed %s",
			SCRIPT_DESC_BRIEF, "The equipment time has not been set correctly" );
	}

	return false;
}

bool waitForS2F17(HDrv* pDrv, Logger* pLog, unsigned long ulWaitS2F17,
				  SECS_U1 uiTimeFormat, MultiCustomProc& custProc, 
				  MultiLockParam& lockParam)
{
	// Waiting for S2F17 from equipment	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S%uF%u",
			 2,17);		
	
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 2;
	pSF.second = 17;
	lstSF.push_back(pSF);
	SMsg msgRecv;
	
	prepareWait(lstSF, ulWaitS2F17, custProc, lockParam);	
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		cancelWait(custProc, lockParam);
		releaseProcessFinishedSemaphore(lockParam);		
		return false;
	}
	CDataItem diSend;	
	if ((msgRecv.m_S == 2 ) && (msgRecv.m_F == 17 ))
	{
		processS2F17(&diSend, uiTimeFormat);
		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
				diSend.GetBuffer(), diSend.GetActualLength());
		if(sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, lockParam))
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Received primary message S2F17");					
			cancelWait(custProc, lockParam)	;
			releaseProcessFinishedSemaphore(lockParam);
			return true;
		}		
	}
	
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);
	
	return false;	
}
	
eSMsgErr setTimeFormat(HDrv* pDrv, VID nID)
{
		
	//Create SECS message
	CDataItem diSend ;
	diSend.SetFirstValue(SEMI_L, NULL, 1 );
	diSend.SetNextValue(SEMI_L, NULL, 2 );
	diSend.SetNextValue( SEMI_U4,&nID ,1);
	int iVal = 0;
	diSend.SetNextValue(SEMI_U1, &iVal, 1);
	
	
	//Send SECS message
	SMsg msgSend(2, 15, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if (ret!= SMSG_OK)
	{
		return ret;
	}
	
	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		return ret;
	}
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		return ret;		
	}	
	return ret;
}

void processS2F17(CDataItem* pDISend, SECS_U1 uiTimeFormat)
{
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
		pDISend->SetFirstValue(SEMI_A,chDate , 16);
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
		pDISend->SetFirstValue(SEMI_A,chDate , 12);
	}
}


