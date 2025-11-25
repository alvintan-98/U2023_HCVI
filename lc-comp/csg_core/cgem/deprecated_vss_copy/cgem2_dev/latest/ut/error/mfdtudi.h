#ifndef mfdtudi_h_included
#define mfdtudi_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtudi.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     MFDTUDI - Message Fault Due to Unrecognized Device ID..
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

bool mfdtudi(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef mfdtudi_h_included

