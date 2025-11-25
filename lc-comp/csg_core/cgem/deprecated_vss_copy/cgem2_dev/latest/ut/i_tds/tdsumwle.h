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
//  Description:    TDSUMWLE - Transfer Data Sets, Use Messages With Logical Errors.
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

bool openDSTwice(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
				 const char* pszDSName);
bool openDSWithNotExistingName(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog, const char* pszDSName);
bool openDSWithChkPntTooBig(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg,
							Logger* pLog, const char* pszDSName);
bool readDSWithInvalidHandle(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
							 Logger* pLog);
bool closeDSTwice(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
				  const char* pszDSName);
bool closeNotExistingDS(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
						Logger* pLog);

bool  tdsumwle(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			  Logger* pLog, const char* pszDSName);


#endif // #ifndef ctumwle_h_included
