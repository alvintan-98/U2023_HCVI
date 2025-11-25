#ifndef eatec_h_included
#define eatec_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eatec.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool waitForS1F13(cgem::HDrv* pDrv, Logger* pLog, 
				  unsigned long ulWaitS1F13, eIEstabScriptType scriptType,
				  const char* pszDesc,
				  MultiCustomProc& custProc, MultiLockParam& lockParam);

bool eatec(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		   eIEstabScriptType& scriptType,  MultiCustomProc& custProc, MultiLockParam& lockParam);
		   //CustomProc& custProc , LockParam& lockParam);

#endif // #ifndef eatec_h_included

