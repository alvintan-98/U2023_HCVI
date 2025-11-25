#ifndef setwrongecd_h_included
#define setwrongecd_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       setwrongecd.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SWECD - Set wrong EstabCommDelay.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "utils.h"
void createS2F15(CDataItem& diSend, SECS_U4& ECID, SECS_U4& ECV);
bool setGemEstabCommDelay(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
						  Logger* pLog, SECS_U4 ECID, SECS_U4& ecEstabCommDelay);
bool swecd(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		   Logger* pLog, SECS_U4 ecGemEstabCommDelay);

#endif // #ifndef setwrongecd_h_included
