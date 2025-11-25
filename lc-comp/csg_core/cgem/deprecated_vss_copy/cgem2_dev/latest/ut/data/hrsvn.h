#ifndef hrsvn_h_included
#define hrsvn_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hrsvn.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"

void createS1F11(std::list<VarParam>& lstParams, CDataItem& diSend);
bool sendS1F11(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   std::list<VarParam>& lstParams);
bool hrsvn(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog,std::list<VarParam>& lstParams);

#endif // #ifndef hrsvn_h_included
