#ifndef mfdtuft_h_included
#define mfdtuft_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtuft.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTUFT - Message Fault Due to Unrecognized Function Type.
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

bool sendS1F99(cgem::HDrv* pDrv, Logger* pLog);
bool mfdtuft(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);


#endif // #ifndef mfdtuft_h_included

