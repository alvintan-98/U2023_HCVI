#ifndef eatecd_h_included
#define eatecd_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eatecd.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EATECD-Equipment Attempts to Establish Communications\
//					Denied.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"

bool waitForS1F13Denied(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS1F13, 
						eIEstabScriptType scriptType, MultiCustomProc& custProc, 
						MultiLockParam& lockParam);

bool eatecd(cgem::HDrv* pDrv, const  cgem::TestCfgItem* pTestCfg, 
			Logger* pLog,  eIEstabScriptType& sciprtType,
			MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef eatecd_h_included

