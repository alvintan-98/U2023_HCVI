#ifndef hpur_h_included
#define hpur_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hpur.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HPUR-Host Program Upload Request.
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

void copyPPParameters(PPParam paramSource, PPParam& paramDest);
bool sendS7F5(cgem::HDrv* pDrv,Logger* pLog, char szFileName[PATH_MAX +1],
			  CDataItem& diSend);
bool ppSetup(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);
bool hpur(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		  PPParam param);

#endif // #ifndef hpur_h_included
