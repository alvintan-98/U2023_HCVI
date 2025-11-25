#ifndef eiayt_h_included
#define eiayt_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eiayt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EIAYT - Equipment Initiated Are You There.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include "scriptutils.h"

bool eiayt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		   unsigned long ulWaitS1F1, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef eiayt_h_included

