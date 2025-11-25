#ifndef ctrsrw_h_included
#define ctrsrw_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctrsrw.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTRSRW - Create Table, Retrieve Specific Rows.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void getRows(std::list<CDataItem>& lstTable, std::list<CDataItem>& lstTblFilter,
			 std::list<CDataItem>& lstTblRows);
bool requestTableWithSpecificRows(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, const char* SCRIPT_DESC_BRIEF, 
								  const std::list<CDataItem>& lstTblReqRows,
								  TableParam& tblRcvParam);
bool ctrsrw(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef ctrsrw_h_included
