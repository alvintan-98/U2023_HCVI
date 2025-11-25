#ifndef epdr_h_included
#define epdr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       epdr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPDR - Equipment Program Download Request.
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

void copyPPParameterIfExists(PPParam paramSource, PPParam& paramDest);
bool waitForS7F5(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS7F25,
				  char szPPID[MAX_PPID + 1],unsigned int& uiTicket,
				  MultiCustomProc& custProc, MultiLockParam& lockParam);
void processS7F5(CDataItem* pMsgRecv, char szPPID[MAX_PPID + 1]);
bool sendS7F6(cgem::HDrv* pDrv,Logger* pLog, unsigned int uiTicket,
		 char szPPID[MAX_PPID + 1], std::string szBody);

void readPPBody(char szFileName[PATH_MAX +1], std::string& sBody);
bool epdr(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog,PPParam& param,
		   MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef epdr_h_included
