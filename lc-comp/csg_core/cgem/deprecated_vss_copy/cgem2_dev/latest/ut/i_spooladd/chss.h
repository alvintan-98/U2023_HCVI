#ifndef chss_h_included
#define chss_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       chss.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CHSS-Check Spooling State..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool gsv(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		 Logger* pLog,SECS_U4 svID, SECS_U1& uiVal);

bool chss(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog,SECS_U4 svID,SECS_U4 svIDConfigSpool);
bool gsv(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		 SECS_U4 ecIDMaxSpoolTransmit,SECS_U4& uiMaxSpoolTransmit);

#endif // #ifndef chss_h_included
