#ifndef hrt_h_included
#define hrt_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hrt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HRT - Host Requests Time..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/6/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool sendS2F17(cgem::HDrv* pDrv, Logger* pLog);
bool hrt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog);

#endif // #ifndef hrt_h_included
