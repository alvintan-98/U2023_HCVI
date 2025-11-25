#ifndef epcsmt_h_included
#define epcsmt_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       epcsmt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EPCSMT-Equipment processing control state model test.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include "scriptutils.h"

bool epcsmt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			Logger* pLog,unsigned long ulWaitS6F11, unsigned long ulDuration,
			SECS_U4 startCEID, SECS_U4 stopCEID,
			const std::vector<SECS_U4>& vCEID,
			MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef epcsmt_h_included
