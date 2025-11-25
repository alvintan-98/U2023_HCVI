#ifndef hrecn_h_included
#define hrecn_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hrecn.h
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

void createS2F29(std::list<VarParam>& lstParams, CDataItem& diSend);
bool sendS2F29(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   std::list<VarParam>& lstParams);
bool hrecn(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog,std::list<VarParam>& lstParams);

#endif // #ifndef hrecn_h_included
