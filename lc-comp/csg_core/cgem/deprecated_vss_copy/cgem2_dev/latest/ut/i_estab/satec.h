#ifndef satec_h_included
#define satec_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       satec.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:   SATEC-Simultaneous Attempts to Establish Communications .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"

bool satec(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		   eIEstabScriptType& scriptType,
		   MultiCustomProc& custProc, MultiLockParam& lockParam);
#endif // #ifndef satec_h_included

