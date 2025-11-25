#ifndef ctumwwc_h_included
#define ctumwwc_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctumwwc.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/2/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTUMWWC - Create Table, Use Messages With Wrong Content..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/2/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool createTableWithWrongType(cgem::HDrv* pDrv, 
							  const cgem::TestCfgItem* pTestCfg, 
							  Logger* pLog, std::string sTblType);
bool createTableWithWrongTBLTYPE(cgem::HDrv* pDrv, 
								 const cgem::TestCfgItem* pTestCfg, 
								 Logger* pLog);
bool createTableWithWrongID(cgem::HDrv* pDrv, 
							const cgem::TestCfgItem* pTestCfg, 
							Logger* pLog, std::string sTblID);
bool createTableWithWrongTBLID(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog);
void createWrongAttrList(SECS_U4 uiWrongAttrID, 
						 std::list<CDataItem>& lstAttr);
void createWrongAttrList(std::string sWrongAttrID, 
						 std::list<CDataItem>& lstAttr);
bool createTableWithWrongAttrList(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, std::string sWrongAttrID);
bool createTableWithWrongAttrList(cgem::HDrv* pDrv,
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog, SECS_U4 uiWrongAttrID);
bool createTableWithWrongATTRID(cgem::HDrv* pDrv, 
								const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog);
bool createRowsListWithMoreElThanCols(cgem::HDrv* pDrv,
									  const cgem::TestCfgItem* pTestCfg, 
									  Logger* pLog);
bool createTableWithWrongRowsList(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog);
bool  ctumwwc(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef ctumwwc_h_included
