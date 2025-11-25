#ifndef hqefel_h_included
#define hqefel_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hqefel.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HQEFEL - Host Queries Equipment for Existing Limits.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS2F47(Limits  varLimit, CDataItem& diSend);
bool sendS2F47(cgem::HDrv* pDrv, Logger* pLog, 
			   const CDataItem& diSend, Limits  varLimit);
bool hqefel(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog, Limits varLimit) ;

#endif // #ifndef hqefel_h_included
