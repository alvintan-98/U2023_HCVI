#ifndef ctrscl_h_included
#define ctrscl_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctrscl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTRSCL - Create Table, Retrieve Specific Columns.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void getCols(std::list<CDataItem>& lstTableRows, 
			 std::list<CDataItem>& lstTableCols,
			 std::list<CDataItem>& lstTblFilter, 
			 std::list<CDataItem>& lstTblRows);
bool requestTableWithSpecificColumns(cgem::HDrv* pDrv, 
									 const cgem::TestCfgItem* pTestCfg, 
									 Logger* pLog,
									 const char* SCRIPT_DESC_BRIEF, 
									 const std::list<CDataItem>& lstTblReqCols,
									 TableParam& tblRcvParam);
bool ctrscl(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef ctrscl_h_included
