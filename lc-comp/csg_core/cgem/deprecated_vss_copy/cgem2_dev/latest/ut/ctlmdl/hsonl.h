#ifndef hsonl_h_included
#define hsonl_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hsonl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HSONL-Host Sends On Line. .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool hsonl(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
          const std::string& sEquipState);

#endif // #ifndef hsonl_h_included
