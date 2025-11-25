#ifndef hrer_h_included
#define hrer_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hrer.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HRER-Host Requests Event Report.
//
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS6F15(cgem::CEID ceID, CDataItem& diSend);
bool sendS6F15(cgem::HDrv* pDrv, Logger* pLog, CDataItem diSend,  mapU4ToIDLst& mapCERep);
bool hrer(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		  Logger* pLog,cgem::CEID ceID, mapU4ToIDLst& mapCERep);

#endif // #ifndef hrer_h_included
