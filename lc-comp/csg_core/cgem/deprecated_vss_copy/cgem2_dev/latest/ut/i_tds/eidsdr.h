#ifndef eidsdr_h_included
#define eidsdr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eidsdr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EIDSDR- Equipment Initated Data Set Download Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"


bool eidsdr(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			Logger* pLog, unsigned long ulWaitS13F3,
			MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef eidsdr_h_included
