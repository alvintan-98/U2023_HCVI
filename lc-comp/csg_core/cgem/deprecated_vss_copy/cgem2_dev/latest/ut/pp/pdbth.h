#ifndef pdbth_h_included
#define pdbth_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       pdbth.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    PDBTH-Program Deletion by the Host..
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

bool sendS7F17(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   SECS_B &ACKC7);
bool pdbth(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		   bool bExpectPass, std::vector<const char*>& vPPID);

#endif // #ifndef pdbth_h_included
