#ifndef hsited_h_included
#define hsited_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hsited.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     HSITED-Host Sends Information to Equipment Display. .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "utils.h"

bool hsited(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog, SECS_B tID, const char* text);

#endif // #ifndef hsited_h_included
