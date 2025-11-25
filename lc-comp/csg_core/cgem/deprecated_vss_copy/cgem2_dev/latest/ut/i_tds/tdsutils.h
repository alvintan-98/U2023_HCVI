#ifndef tdsutils_h_included
#define tdsutils_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       tdsutils.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDS utilty functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "utils.h"

struct OpenDataSetData
{
	SECS_U4 m_uiHandle;
	char m_szDSName[MAX_DSNAME_STR + 1];
	SECS_B m_binACKC13; 
	SECS_U1 m_uiRType;
	SECS_U2 m_uiRecLen;
};

//process functions
void processS13F1(const CDataItem* pMsgRecv, char* pszDSName);
void processS13F3(const CDataItem* pMsgRecv, SECS_U4& uiHandle,
				  cgem::DataSet& param);
void processS13F4(CDataItem* pMsgRecv, OpenDataSetData& dsData);
void processS13F5(const CDataItem* pMsgRecv, SECS_U4& uiHandle, 
				  SECS_U4& uiReadLn);
void processS13F6(const CDataItem* pMsgRecv,
				  SECS_U2 uiDSBufSize,
				  SECS_U4& uiCkPnt,
				  SECS_U4& uiHandle,
				  SECS_B& ACKC13,
				  SECS_B* pFileBuf,
				  SECS_U2& uiBufSize);
void processS13F7(const CDataItem* pMsgRecv, SECS_U4 uiHandle);
void processS13F8(const CDataItem* pMsgRecv, SECS_B& ACKC13);


//create functions
void createS13F2(const char* pszDSName, SECS_B ACKC13,
				 CDataItem& diSendData);
void createS13F3(SECS_U4 uiHandle, const char* pszDSName, SECS_U4 uiChkPnt,
				 CDataItem& diSendData);
void createS13F4(const cgem::DataSet& param,  SECS_U4 uiHandle,
				 SECS_B ACKC13, CDataItem& diSendData);
void createS13F5(SECS_U4 uiHandle, SECS_U2 uiReadLn,
				 CDataItem& diSendData);
void createS13F6(const cgem::DataSet& param, SECS_U4 uiHandle,
				 SECS_U4 uiReadLn,
				 SECS_B ACKC13,
				 SECS_B* pFileBuf,
				 SECS_U4 uiBufSize,
				 CDataItem& diSendData);
void createS13F7(SECS_U4 uiHandle, CDataItem& diSendData);
void createS13F8(SECS_U4 uiHandle, SECS_B ACKC13,		
				 CDataItem& diSendData);

//send functions
bool sendS13F3(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF);
bool sendS13F3(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend,
			   SECS_B expectedACKC13, const char* SCRIPT_DESC_BRIEF);
bool sendS13F5(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF, 
			   SECS_U2 uiDSBufSize,
			   SECS_B* pFileBuf, SECS_U2& uiBufSize,
			   SECS_B& ACKC13, SECS_B binExpectedACKC13 = 0);
bool sendS13F7(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF,
			   SECS_B binExpectedACKC13 = 0);

bool sendS13F9(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const char* SCRIPT_DESC_BRIEF);


#endif // #ifndef tdsutils_h_included
