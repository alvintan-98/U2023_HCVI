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
//  Description:    .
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

bool gss(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		 SECS_U4 svID,SECS_U4 svIDConfigSpool,SECS_U1& uiSpoolState,SECS_U1& uiConfigSpool);

bool chss(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog,SECS_U4 svID,SECS_U4 svIDConfigSpool);

#endif // #ifndef chss_h_included
