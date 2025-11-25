#ifndef rodsd_h_included
#define rodsd_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       rodsd.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    RODSD- Request Or Delete Spooled Data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool rodsd(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		  SECS_U1 RODSD);

#endif // #ifndef rodsd_h_included

