#ifndef epur_h_included
#define epur_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       epur.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPUR - Equipment Program Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "utils.h"

struct EPURParam
{
	char m_szPPFileName[MAX_PATH + 1];
	bool m_bGrantFlag;
	unsigned long m_ulWaitULRequest;
	bool m_bProgramType;
};

bool epur(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		  Logger* pLog,EPURParam param,
		  MultiCustomProc& custProc, MultiLockParam& lockParam);

void copyEPURParameterIfExists(EPURParam paramSource, EPURParam& paramDest);
bool waitForS7F3(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS7F3,
				 char szPPID[MAX_PPID + 1], std::vector<SECS_B>& vPPBody,
				 unsigned int& uiTicket, MultiCustomProc& custProc, 
				 MultiLockParam& lockParam);

void processS7F3(CDataItem* pMsgRecv, char szPPID[MAX_PPID + 1], std::vector<SECS_B>& vPPBody);
bool sendS7F4(cgem::HDrv* pDrv,Logger* pLog, unsigned int uiTicket, SECS_B& ACKC7);

void writePPBody(char szFileName[PATH_MAX +1],const std::string& sBody);

#endif // #ifndef epur_h_included
