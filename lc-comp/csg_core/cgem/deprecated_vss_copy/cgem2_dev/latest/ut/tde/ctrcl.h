#ifndef ctrcl_h_included
#define ctrcl_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctrcl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     CTRCL - Create Table, Replace Columns..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool replaceCols(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog,				 
				 const std::list<CDataItem>& lstTblReplaceRows);
bool ctrcl(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef ctrcl_h_included
