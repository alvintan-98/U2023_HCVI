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
//  Description:    Message Fault Due to Illegal Data Format.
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

void createS1F3(CDataItem& diSend);
bool sendS1F3(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend);

bool mfdtidf(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef mfdtidf_h_included

