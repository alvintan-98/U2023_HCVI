#ifndef mfdtidf_h_included
#define mfdtidf_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtidf.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTIDF - Message Fault Due to Illegal Message Format.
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

void createS1F11(CDataItem& diSend, SECS_U4 SVID);
bool sendS1F11(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend);

bool mfdtimf(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			 Logger* pLog, SECS_U4 SVID);

#endif // #ifndef mfdtidf_h_included

