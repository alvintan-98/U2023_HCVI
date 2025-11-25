#ifndef td_h_included
#define td_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       td.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"


struct TraceParam
{
	SECS_U4 m_ulTraceLimit;
	SECS_U4 m_ulLateS6F1;
	SECS_U4 m_ulEarlyS6F1;
	SECS_U4 m_ulREPGSZ;
	SECS_U4 m_ulTOTSMP;
	char  m_szDSPER[MAX_DSPER_STR + 1];
	SECS_U4 m_ulTRID;
};
struct TimeValues
{
	time_t tmDSPERbin; 
	SECS_U4 ulTlParm;
	time_t tmInterval;
	time_t expectedTime;
	time_t benchmarkTime;
};
struct S6F1TimeParams
{
	bool bFirstS6F1;
	bool bUsesTime;
	time_t receivedSTime ;
	time_t priorSTime;
	time_t early ;
	time_t late ;
};
bool sendS6F2(cgem::HDrv* pDrv, cgem::SMsg msgRecv, bool& bFailFlag);
void createS2F23(const ListID& lstVID,const TraceParam& params,  CDataItem& diSend,
				 bool bShutdown = false);
bool sendS2F23(cgem::HDrv* pDrv, Logger* pLog, CDataItem diSend, TimeValues& tmVals,
			   bool bExpectPass = true, bool bShutdown = false);
bool  processMsgS6F1(cgem::HDrv* pDrv, Logger* pLog, time_t receivedTime, 
					 TimeValues& tmVals, TraceParam& params, 
					 cgem::SMsg msgRecv, bool& bFailFlag,
					 std::list<SECS_U4>& lstVID);
time_t Dsper_to_bin(const char* pszDSPER);
bool checkS6F1HasComeAndGone(Logger* pLog, TraceParam params, TimeValues& tmVals, 
						bool& bFailFlag, time_t& timerValue);
bool checkIfS6F1CameOnInTime(Logger* pLog,const char* pszRecvTime, 
							 S6F1TimeParams& S6F1tmParams, bool& bFailFlag);
void checkVIDNumInS6F1(Logger* pLog, const ListID& lstVID, TraceParam params,
					   SECS_COUNT S6F1Count, bool& bFailFlag);
bool ifSTIMEForFirstS6F1(Logger* pLog, time_t receivedTime, 
						 TimeValues& tmVals, S6F1TimeParams& S6F1tmParams, 
						 TraceParam params,bool& bFailFlag);
bool ifSTIMEForNotFirstS6F1(Logger* pLog, time_t receivedTime, 
							TimeValues& tmVals, S6F1TimeParams& S6F1tmParams,
							TraceParam params,  bool& bFailFlag);
void initializeParams(TraceParam prmTrace, TimeValues& tmVals, TraceParam& params);
bool isTraceShutDown(cgem::HDrv* pDrv, Logger* pLog, bool bPrepareWait, bool& bFailFlag, 
					 time_t timerValue,  TraceParam& params,
					 MultiCustomProc& custProc, MultiLockParam& lockParam);
bool shutdownTrace(cgem::HDrv* pDrv, Logger* pLog, TraceParam params,
				   const ListID& lstVID, cgem::SMsg& msgRecv);
bool waitForS6F1(MultiCustomProc& custProc, MultiLockParam& lockParam, 
				 time_t timerValue, time_t& receivedTime, 
				 cgem::SMsg& msgRecv);
bool trace(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		   MultiCustomProc& custProc, MultiLockParam& lockParam,
		   TraceParam& params,
		   TimeValues& tmVals, std::list<SECS_U4> lstVID);
bool traceInitialize(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg,
					 Logger* pLog,TraceParam prmTrace, const ListID& lstVID,
					 TimeValues& tmVals, TraceParam& params, bool bExpectPass = true);
bool td(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		Logger* pLog, MultiCustomProc& custProc, MultiLockParam& lockParam, 
		TraceParam&  prmTrace, const ListID& lstVID, bool bExpectPass = true);

#endif // #ifndef td_h_included
