#ifndef hsmbdm_h_included
#define hsmbdm_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hsmbdm.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HSMBDM-Host Sends Multi-Block Display Message. .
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

bool hsmbdm(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog, SECS_B tID, const char* text, 
		   unsigned int iTerminalLines,
		   bool bMultiBlockCapable, unsigned long ulWaitS10F7) ;

#endif // #ifndef hsmbdm_h_included
