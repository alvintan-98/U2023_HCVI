#ifndef hidsur_h_included
#define hidsur_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hidsur.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"			   
bool hidsur(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog, const char* pszDSName,
		   char* tchUploadFilePath,
		   MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef hidsur_h_included
