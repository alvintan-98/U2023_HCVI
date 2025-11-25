#ifndef hdl_h_included
#define hdl_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hdl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HDL-Host Defines Limits.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS2F45(SECS_U4 ulDataID,  Limits  varLimit, CDataItem& diSend, 
				 bool bIsVarLimitInitialized);
bool sendS2F45(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend);
bool hdl(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		 Logger* pLog, SECS_U4 ulDataID, Limits varLimit, 
		 bool bIsVarLimitInitialized = true);

#endif // #ifndef hdl_h_included
