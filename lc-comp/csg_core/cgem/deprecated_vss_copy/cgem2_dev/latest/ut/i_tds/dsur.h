#ifndef dsur_h_included
#define dsur_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       dsur.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    DSUR - Data Set Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "tdsutils.h"

bool dsur(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		  Logger* pLog, const char* pszDSName,
		  char* tchUploadFilePath,
		  MultiCustomProc& custProc, MultiLockParam& lockParam);



#endif // #ifndef dsur_h_included
