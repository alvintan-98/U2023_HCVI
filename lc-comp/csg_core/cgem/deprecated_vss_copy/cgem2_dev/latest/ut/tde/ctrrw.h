#ifndef ctrrw_h_included
#define ctrrw_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctrrw.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     CTRRW - Create Table, Replace Rows.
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

void createRowsListToReplace(std::list<CDataItem>& lstRowsToReplace);
bool replaceRows(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog,				 
				 const std::list<CDataItem>& lstTblReplaceRows);
bool ctrrw(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef ctrrw_h_included
