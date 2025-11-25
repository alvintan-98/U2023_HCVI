#ifndef mfdtust_h_included
#define mfdtust_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtust.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     MFDTUST - Message Fault Due to Unrecognized Stream Type.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool sendS99F1(cgem::HDrv* pDrv, Logger* pLog);
bool mfdtust(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef mfdtust_h_included


