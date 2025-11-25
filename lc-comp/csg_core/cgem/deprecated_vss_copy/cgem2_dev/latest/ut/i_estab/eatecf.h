#ifndef eatecf_h_included
#define eatecf_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eatecf.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EATECF-Equipment Attempts to Establish Communications\
//					Failed.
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

bool waitForS1F13Failed(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS1F13,
						MultiCustomProc& custProc, MultiLockParam& lockParam);
bool eatecf(cgem::HDrv* pDrv, const  cgem::TestCfgItem* pTestCfg, 
			Logger* pLog,  eIEstabScriptType& sciprtType, MultiCustomProc& custProc,
			MultiLockParam& lockParam);

#endif // #ifndef eatecf_h_included

