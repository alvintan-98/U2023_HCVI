#ifndef resvr_h_included
#define resvr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       resvr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     RESVR-Request Equipment Status Variable Report.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS1F3(std::list<VarParam>& lstParams, CDataItem& diSend);
bool sendS1F3(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			  std::list<VarParam>& lstParams);
bool resvr(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		  std::list<VarParam>& lstParams);

#endif // #ifndef resvr_h_included
