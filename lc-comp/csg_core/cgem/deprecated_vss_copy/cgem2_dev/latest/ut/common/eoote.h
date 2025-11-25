#ifndef eoote_h_included
#define eoote_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eoote.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     EOOTE-Event Occurs on the Equipment..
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"
bool waitForEvent(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				  Logger* pLog, const char* pszEventName, 
				  unsigned long ulWaitS6F11,  bool bExpectPass,
				  MultiCustomProc& custProc, MultiLockParam& lockParam);
bool eoote(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		   const char* szExpectedEventID, SECS_U4 ulExpectedEventID,
           bool bExpectPass, unsigned long ulWaitS6F11,
		   CustomProc& custProc, LockParam& lockParam);


bool eoote(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		   const char* szExpectedEventID, SECS_U4 ulExpectedEventID,
		   bool bExpectPass, unsigned long ulWaitS6F11,
		   MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef eoote_h_included

