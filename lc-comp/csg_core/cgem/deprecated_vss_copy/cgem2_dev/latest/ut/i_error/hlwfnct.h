#ifndef hlwfnct_h_included
#define hlwfnct_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hlwfnct.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HLWFNCT - Host Long Wait for No Conversation Timeout..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool hlwfnct(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			 Logger* pLog, unsigned long ulCtnDelay, const char szPPID[MAX_PPID + 1], 
			 unsigned long ulLength,bool bPPType, MultiCustomProc& custProc, 
			 MultiLockParam& lockParam);
bool sendS7F1(cgem::HDrv* pDrv, Logger* pLog, const char szPPID[MAX_PPID + 1],
			  unsigned long ulLength);
bool sendS7F3(cgem::HDrv* pDrv,Logger* pLog, const char szPPID[MAX_PPID + 1],
			  std::string sPPBody);
bool waitForS9F13(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS9F13,
				  MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef hlwfnct_h_included

