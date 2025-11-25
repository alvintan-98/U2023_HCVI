//-----------------------------------------------------------------------------
//
//  Workfile:       td.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TD-Trace Data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "td.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "TD";
const char SCRIPT_DESC_FULL[] = "Trace Data";

using namespace cgem;

bool td(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
        MultiCustomProc& custProc, MultiLockParam& lockParam,
        TraceParam&  prmTrace, const ListID& lstVID,
		bool bExpectPass)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
            SCRIPT_DESC_BRIEF);

		TraceParam params = {0};		
		TimeValues tmVals = {0};
		
		if(traceInitialize(pDrv, pTestCfg, pLog, prmTrace, lstVID, tmVals, 
			params, bExpectPass))
		{
			if(bExpectPass)
			{
				if(!trace(pDrv, pTestCfg,  pLog,
					custProc, lockParam, params, tmVals, lstVID))
				{
					pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
						"Scenario script %s failed, %s", 
						SCRIPT_DESC_BRIEF, "td window has expired.");
				}
				else
				{
					bRet = true;
				}
			}
			else
			{
				bRet = true;
			}
		}
		if(bRet)
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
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
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown"
			" error", SCRIPT_DESC_BRIEF);
    }

    return bRet;
}

time_t Dsper_to_bin(const char* pszDsper)
{
	std::string sDSPER = pszDsper;
	time_t tm = 0;
	if(sDSPER.size() == 6)
	{
		tm = atoi(sDSPER.substr(4,2).c_str());
		tm += atoi(sDSPER.substr(2,2).c_str()) * 60;
		tm += atoi(sDSPER.substr(0,2).c_str()) * 3600;
	}
	
	return tm;
}

bool traceInitialize(HDrv* pDrv, const TestCfgItem* pTestCfg,
					 Logger* pLog, TraceParam prmTrace, const ListID& lstVID,
					 TimeValues& tmVals, TraceParam& params,
					 bool bExpectPass)
{
	bool bRet = false;	
	initializeParams(prmTrace, tmVals, params);	
	
	CDataItem diSend;
	createS2F23(lstVID, params, diSend);
	if(sendS2F23(pDrv, pLog, diSend, tmVals, bExpectPass))	
	{
		bRet = true;
	}
	
	return bRet;

}
void initializeParams(TraceParam prmTrace, TimeValues& tmVals, 
					  TraceParam& params)
{

	params.m_ulTRID = 1;
	strcpy(params.m_szDSPER, "000001");
	params.m_ulTOTSMP = 1;
	params.m_ulREPGSZ = 1;
	params.m_ulEarlyS6F1 = 2;
	params.m_ulLateS6F1 = 5;
	params.m_ulTraceLimit = 0;

	if (prmTrace.m_ulTraceLimit != -1)
	{
		params.m_ulTraceLimit = prmTrace.m_ulTraceLimit;
	}
	if (prmTrace.m_ulLateS6F1 != -1)
	{
		params.m_ulLateS6F1 = prmTrace.m_ulLateS6F1;
	}
	if (prmTrace.m_ulEarlyS6F1 != -1)
	{
		params.m_ulEarlyS6F1 = prmTrace.m_ulEarlyS6F1;
	}
	if (prmTrace.m_ulREPGSZ != -1)
	{
		params.m_ulREPGSZ = prmTrace.m_ulREPGSZ;
	}
	if (prmTrace.m_ulTOTSMP != -1)
	{
		params.m_ulTOTSMP = prmTrace.m_ulTOTSMP;
	}
	if (prmTrace.m_szDSPER !="")
	{
		strcpy (params.m_szDSPER, prmTrace.m_szDSPER);
	}

	if (prmTrace.m_ulTRID != -1)
	{
		params.m_ulTRID = prmTrace.m_ulTRID;
	}
	tmVals.tmDSPERbin = Dsper_to_bin(params.m_szDSPER);

	//Save trace limit parameter for later
	tmVals.ulTlParm = params.m_ulTraceLimit; 
	if(params.m_ulTraceLimit == 0)
	{
		params.m_ulTraceLimit = params.m_ulTOTSMP/params.m_ulREPGSZ + 
			(params.m_ulTOTSMP % params.m_ulREPGSZ > 0);
	}
	
	//Expected time in seconds between trace reports
	tmVals.tmInterval = tmVals.tmDSPERbin * params.m_ulREPGSZ;
}

void createS2F23(const ListID& lstVID, const TraceParam& params, 
				 CDataItem& diSend, bool bShutdown)
{
	//Create SECS message	
	diSend.SetFirstValue(SEMI_L, NULL, 5);
	diSend.SetNextValue(SEMI_U4, &params.m_ulTRID, 1);
	diSend.SetNextValue(SEMI_A, params.m_szDSPER,strlen(params.m_szDSPER));
	if(!bShutdown)
	{
		diSend.SetNextValue(SEMI_U4, &params.m_ulTOTSMP,1);
	}
	else
	{
		SECS_U4 ulTotalSamp = 0;
		diSend.SetNextValue(SEMI_U4,&ulTotalSamp,1);
	}
	diSend.SetNextValue(SEMI_U4, &params.m_ulREPGSZ,1);
	diSend.SetNextValue(SEMI_L, NULL, lstVID.size());
	
	ListID::const_iterator iter;
	for(iter = lstVID.begin() ; iter != lstVID.end(); iter++)
	{
		diSend.SetNextValue(SEMI_U4,&(*iter),1);
	}
}

bool sendS2F23(HDrv* pDrv, Logger* pLog, CDataItem diSend, TimeValues& tmVals,
			   bool bExpectPass, bool bShutdown)
{
	bool bRet = false;
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F23");		 
	SMsg msgSend(2, 23, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{	

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(!bShutdown)
	{
		time(&tmVals.benchmarkTime) ;
		//Expected time of S6F1 arrival
		tmVals.expectedTime = tmVals.benchmarkTime+ tmVals.tmInterval;
	}

	//Wait for reply
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		if((ret == SMSG_ABORTED) && (!bExpectPass))
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Trace initialize %s ",
				cgem::getSMsgDesc(ret));
			return true;
		}
		
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s ",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	SECS_B TIAACK= -1;
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS2F24(&diRecv, TIAACK);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received message S2F24 with TIAACK:%d",
		TIAACK);

	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if (ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
			"Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	if(TIAACK)
	{
		if(bExpectPass)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
			"Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, "non-zero TIACK received.");
			return false;
		}
	}		
		
	return true;
}

bool checkS6F1HasComeAndGone(Logger* pLog, TraceParam params, TimeValues& tmVals, 
							 bool& bFailFlag, time_t& timerValue)
{
	time_t currentTime;
	time(&currentTime);
	
	timerValue = (tmVals.tmInterval + params.m_ulLateS6F1) - 
		(currentTime - tmVals.benchmarkTime);
	if(timerValue < 1) //We are late, S6F1 window has come and gone.
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "td: debug timer value: %d ",
			timerValue);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "EarlyS6F1: %d ",
			params.m_ulEarlyS6F1);
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "LateS6F1: %d ",
			params.m_ulLateS6F1);

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario Script TD failed,"
			" td window has expired");
		
		bFailFlag = true;		
		return false;
	}

	return true;
}
bool waitForS6F1(MultiCustomProc& custProc, MultiLockParam& lockParam, 
				 time_t timerValue, time_t& receivedTime,
				 SMsg& msgRecv)
{	
	if(waitCustom(custProc, lockParam, msgRecv))
	{
		if((msgRecv.m_S == 6) && (msgRecv.m_F == 1))
		{	
			time(&receivedTime);
			lockParam.m_msgRecv.m_S = 0;
			lockParam.m_msgRecv.m_F = 0;
			lockParam.m_bCustomRecv = false;
			
			return true;
		}
	}
		
	return false;
}


bool sendS6F2(HDrv* pDrv, SMsg msgRecv, bool& bFailFlag)
{
	//Create SECS message
	SECS_B ACKC6 = 0;	
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_B, &ACKC6, 1);
	
	//Send SECS message
	SMsg msgRep(6, 2, 1, msgRecv.m_T, diSend.GetBuffer(), 
		diSend.GetActualLength());	
	
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgRep, uiTicket);
	if (ret != SMSG_OK) 
	{
		bFailFlag = true;
		return false;
	}

    //Drop ticket
	ret = pDrv->dropPrimaryRecv(msgRecv.m_T);
	if (ret != SMSG_OK) 
	{
		bFailFlag = true;
		return false;
	}
	
	return true;
}

bool checkIfS6F1CameOnInTime(Logger* pLog,const char* pszRecvTime, 
							S6F1TimeParams& S6F1tmParams, bool& bFailFlag)
{
	// check to see if S6F1 came in on time	
	if(strlen(pszRecvTime) == 0)
	{
		//sTime in S6F1 is empty
		if(S6F1tmParams.bFirstS6F1)
		{
			S6F1tmParams.bUsesTime = false;
		}
		else
		{
			if(S6F1tmParams.bUsesTime)
			{
				//STime was on first S6F1 must be on all others;
				pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario Script TD failed," 
					" in S6F1 is missing expected STIME.");
				bFailFlag = true;

				return false;
			}
		}
		S6F1tmParams.receivedSTime = 0;
	}
	else
	{
		struct tm tmTime ={0};
		// set this member to get correct time_t using in mktime
		tmTime.tm_isdst = -1; 
		stringToTime(pszRecvTime, strlen(pszRecvTime), tmTime);
		S6F1tmParams.receivedSTime = mktime(&tmTime);
		if(S6F1tmParams.bFirstS6F1)
		{
			//set up to use STIME to test timing of trace reports
			S6F1tmParams.bUsesTime = true;
			S6F1tmParams.priorSTime = S6F1tmParams.receivedSTime;
		}
	}

	return true;
}

bool shutdownTrace(HDrv* pDrv, Logger* pLog, TraceParam params,
				   const ListID& lstVID,SMsg& msgRecv)
{
	// this logic shuts down tracing at equipment immediately in case of failure
	//or desired premature trace shutdown as directed by trace limit parameter
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
		"td: Turn off data trace at the equipment");

	CDataItem diSend;
	createS2F23(lstVID, params, diSend, true);
	
	TimeValues tmVals = {0};
	return sendS2F23(pDrv, pLog, diSend, tmVals, true);
}

bool ifSTIMEForFirstS6F1(Logger* pLog, time_t receivedTime, 
				 TimeValues& tmVals, S6F1TimeParams& S6F1tmParams, 
				 TraceParam params, bool& bFailFlag)
{
	bool bRet = true;
	// use this leg to check when no STIME is present or when the first S6F1
	S6F1tmParams.early = tmVals.benchmarkTime + tmVals.tmInterval - 
		params.m_ulEarlyS6F1;
	S6F1tmParams.late = tmVals.benchmarkTime + tmVals.tmInterval + 
		params.m_ulLateS6F1;
	if(receivedTime < S6F1tmParams.early)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario Script TD failed,"
			" S6F1 was received early.");
		bFailFlag = true;
		bRet = false;
	}

	if(receivedTime > S6F1tmParams.late)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario Script TD failed,"
			" S6F1 was received late.");
		bFailFlag = true;
		bRet = false;
	}

	return bRet;
}
bool ifSTIMEForNotFirstS6F1(Logger* pLog, time_t receivedTime, 
							TimeValues& tmVals, S6F1TimeParams& S6F1tmParams,
							TraceParam params,  bool& bFailFlag)
{
	bool bRet = true;	
	
	//Use this leg to check when STIME is present and not the first S6F1 
	S6F1tmParams.early = S6F1tmParams.priorSTime + tmVals.tmInterval - 
		params.m_ulEarlyS6F1;
	S6F1tmParams.late = S6F1tmParams.priorSTime + tmVals.tmInterval + 
		params.m_ulLateS6F1;
	if(receivedTime < S6F1tmParams.early)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario Script TD failed,"
			" STIME in S6F1 was early.");
		bFailFlag = true;
		bRet = false;
	}
	if(receivedTime < S6F1tmParams.late)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario Script TD failed,"
			"  STIME in S6F1 was late.");
		bFailFlag = true;
		bRet = false;
	}
	//To check actual STIME in next received S6F1;
	S6F1tmParams.priorSTime = S6F1tmParams.receivedSTime; 

	return bRet;
}
void checkVIDNumInS6F1(Logger* pLog, const ListID& lstVID, TraceParam params,
					   SECS_COUNT S6F1Count, bool& bFailFlag)
{
	//Check  out the number of vid items and the vid format codes in the S6F1
	int VIDListCount = lstVID.size();
	if ((VIDListCount * params.m_ulREPGSZ) != S6F1Count)
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF,"Scenario Script TD failed,"
			      "incorrect number of VIDs in S6F1");
		bFailFlag = true;
	}
}

bool trace(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
		   MultiCustomProc& custProc, MultiLockParam& lockParam,
		   TraceParam& params, TimeValues& tmVals, std::list<SECS_U4> lstVID)
{
	bool bFailFlag  = false;
	std::list<pairSF> lstSF;
	
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 1;
	lstSF.push_back(pSF);
	 //10 is initial value, custproc timer will be initialized later
	prepareWait(lstSF, 10, custProc, lockParam);

	while (params.m_ulTraceLimit > 0)
	{
		time_t timerValue = 0;
 		if(!checkS6F1HasComeAndGone(pLog, params, tmVals, bFailFlag, timerValue))
		{
			break;
		}		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "td: Waiting %d sec for td report"
			" from equipment", timerValue);		
		time_t receivedTime;
		bool bRecv = false;
		SMsg msgRecv;	
		
		reinitCustProcTimer(timerValue, custProc, lockParam);
 		while(!bFailFlag)
		{
			if(waitForS6F1(custProc, lockParam ,timerValue, receivedTime, 
				msgRecv))
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S6F1");
				bRecv = true;
			}
			if (bRecv)
			{
				if(processMsgS6F1(pDrv, pLog, receivedTime, tmVals, params, msgRecv, 
					bFailFlag, lstVID))
				{
					releaseProcessFinishedSemaphore(lockParam);					
					continue;
				}
				else
				{
					releaseProcessFinishedSemaphore(lockParam);					
					break;
				}
			}
			else
			{
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S6F1 message received", 
					SCRIPT_DESC_BRIEF);
				bFailFlag = 1;
			}	
			releaseProcessFinishedSemaphore(lockParam);					
		}//while(!bFailFlag)		
		
		if(bFailFlag)
		{
			break;
		}
		params.m_ulTraceLimit--;
	}//while (ulTraceLimit > 0)
	cancelWait(custProc, lockParam);
	releaseProcessFinishedSemaphore(lockParam);					
	
	
	bool bPrepareWait = false;
	if(bFailFlag || tmVals.ulTlParm)
	{
		SMsg msgRecv;		
		if(!shutdownTrace(pDrv,pLog,params,lstVID,msgRecv))
		{
			return false;
		}
	}

	//wait to make sure trace is really shutdown at equipment
	SMsg msgRecv;		
	time_t timerValue = (tmVals.tmDSPERbin * (params.m_ulREPGSZ + 1)) +
		params.m_ulLateS6F1;
	prepareWait(lstSF, timerValue, custProc, lockParam);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "td: Waiting %d sec for unwanted late"
		" td report", timerValue);

	if(isTraceShutDown(pDrv, pLog, bPrepareWait, bFailFlag, timerValue, params,
				 custProc, lockParam))
	{
		cancelWait(custProc,lockParam);
		releaseProcessFinishedSemaphore(lockParam);							
		return true;
	}	
	
	
	cancelWait(custProc,lockParam);
	releaseProcessFinishedSemaphore(lockParam);							
	
	return false;
}

bool isTraceShutDown(HDrv* pDrv, Logger* pLog, bool bPrepareWait, bool& bFailFlag, 
					 time_t timerValue, TraceParam& params, 
					 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	while(!bFailFlag)
	{
		//If the script has already failed we aren't really 
		//interested in this succeeding or failing
		bool bRecv = false;
		time_t receivedTime;
		SMsg msgRecv;		
		if(waitForS6F1(custProc, lockParam, timerValue, receivedTime,
			msgRecv))
		{
			bRecv = true;
		}
		if (!bRecv)
		{
			return true; 
		}
		else
		{

			//Check received thread ID if not ours pass it on and keep waiting
			CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
			SECS_U4 ulRecvTRID;
			char szRecvTime[MAX_TIMESTAMP_STR + 1];
			SECS_U4 ulRecvSMPLN;
			std::list<SECS_U4> lstS6F1VID;
			SECS_COUNT S6F1MsgCount;
			processS6F1(&diRecv,ulRecvTRID,ulRecvSMPLN,szRecvTime,S6F1MsgCount);
			if(ulRecvTRID != params.m_ulTRID)
			{
				releaseProcessFinishedSemaphore(lockParam);					
				continue;
			}
			else
			{
				pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario Script %s  failed "
					"unexpected S6F1 received", SCRIPT_DESC_BRIEF);
				if (msgRecv.m_W)
				{
					if(!sendS6F2(pDrv,msgRecv,bFailFlag))
					{
						break;
					}
				}
			}
		}
		bFailFlag = 1;
		releaseProcessFinishedSemaphore(lockParam);					
	} // while(!bFailFlag)

	return false;
}

bool  processMsgS6F1(HDrv* pDrv, Logger* pLog, time_t receivedTime, 
					 TimeValues& tmVals,
					 TraceParam& params, SMsg msgRecv, bool& bFailFlag,
					 std::list<SECS_U4>& lstVID)
{
	SECS_U4 ulRecvTRID;	
	SECS_U4 ulRecvSMPLN;
	SECS_COUNT S6F1Count;
	char szRecvTime[MAX_TIMESTAMP_STR + 1];
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);

	processS6F1(&diRecv, ulRecvTRID, ulRecvSMPLN, szRecvTime, S6F1Count);
	if(ulRecvTRID  !=  params.m_ulTRID)
	{
		return true ;//continue;
	}
	SMsg myS6F1msg = msgRecv;
	if (msgRecv.m_W)
	{
		if(!sendS6F2(pDrv,msgRecv,bFailFlag))
		{
			return false; //break;
		}
	}

	S6F1TimeParams S6F1tmParams = {0};
	if (!checkIfS6F1CameOnInTime(pLog, szRecvTime, S6F1tmParams, bFailFlag))
	{
		return false; 
	}
	if(S6F1tmParams.bFirstS6F1 ||S6F1tmParams. bUsesTime)
	{
		if(!ifSTIMEForFirstS6F1(pLog, receivedTime, tmVals, 
			S6F1tmParams, params, bFailFlag))
		{
			return false;
		}
	}
	else
	{
		if(!ifSTIMEForNotFirstS6F1(pLog, receivedTime, tmVals, 
			S6F1tmParams, params, bFailFlag))
		{
			return false; 
		}
	}				
	S6F1tmParams.bFirstS6F1 = false;
	tmVals.benchmarkTime = receivedTime; //Base of wait time for next S6F1;
	checkVIDNumInS6F1(pLog,lstVID, params, S6F1Count, bFailFlag);

	return false;
}