#ifndef pdr_h_included
#define pdr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       pdr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    PDR-Program Directory Reuqest.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool pdr( cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);
bool sendS7F19(cgem::HDrv* pDrv, Logger* pLog,
			   std::vector<const char*>& vPPID);

#endif // #ifndef pdr_h_included
