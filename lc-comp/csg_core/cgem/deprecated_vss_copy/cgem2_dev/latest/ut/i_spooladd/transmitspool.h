#ifndef transmitspool_h_included
#define transmitspool_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       transmitspool.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TS - Tranmit Spool.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"

bool ts(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		SECS_U4& ulRcvEventId,  
		MultiCustomProc& custProc, MultiLockParam& lockParam,
		bool  bExpectPass = true);


#endif // #ifndef transmitspool_h_included

