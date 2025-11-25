#ifndef hietst_h_included
#define hietst_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hietst.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     HIETST-Host Attmepts to set date and time on the equipment..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool  sendS2F17AndCountBenchTime(cgem::HDrv* pDrv, Logger*pLog, 
								 unsigned int uiTicket,
								 time_t& lBenchmarkTime, char* szTime);
void createS2F31(SECS_U1 uiTimeFormat, CDataItem& diSend);
bool changeDateTimeFormat(cgem::HDrv* pDrv,const cgem::TestCfgItem* pTestCfg, 
						  Logger* pLog);
bool hietst(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef hietst_h_included