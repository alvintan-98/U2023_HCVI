#ifndef ctumwle_h_included
#define ctumwle_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctumwle.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/2/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTUMWLE - Create Table, Use Messages With Logical Errors.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/2/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool createTableWhichAlreadyExists(cgem::HDrv* pDrv, 
								   const cgem::TestCfgItem* pTestCfg, 
								   Logger* pLog);
bool deleteTableWhichDoesNotExist(cgem::HDrv* pDrv, 
								  const cgem::TestCfgItem* pTestCfg, 
								  Logger* pLog);
bool  addRow(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			 Logger* pLog, 
			 bool bIgnoreTBLACK = false);
bool creatTableWithRowsWhichHaveSameID(cgem::HDrv* pDrv, 
									   const cgem::TestCfgItem* pTestCfg,
									   Logger* pLog);
bool createTableWithFloatRowID(cgem::HDrv* pDrv, 
							   const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog);

bool replaceRowWhichDoesNotExist(cgem::HDrv* pDrv, 
								 const cgem::TestCfgItem* pTestCfg, 
								 Logger* pLog);
bool replaceColWhichDoesNotExist(cgem::HDrv* pDrv, 
								 const cgem::TestCfgItem* pTestCfg, 
								 Logger* pLog);

bool  ctumwle(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			  Logger* pLog);


#endif // #ifndef ctumwle_h_included
