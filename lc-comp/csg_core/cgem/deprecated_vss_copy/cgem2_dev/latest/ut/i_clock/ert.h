#ifndef ert_h_included
#define ert_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ert.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ERT - Equipment requests date and time form the host\
//							and sets its internal clock to the received value.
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

#include "scriptutils.h"
#include "utils.h"

bool ert(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		 MultiCustomProc& custProc , MultiLockParam& lockParam);

bool     waitForS2F17(cgem::HDrv* pDrv,Logger* pLog, unsigned long ulWaitS2F17,
					  SECS_U1 uiTimeFormat, MultiCustomProc& custProc, MultiLockParam& lockParam);
cgem::eSMsgErr setTimeFormat(cgem::HDrv* pDrv, cgem::VID nID);
void processS2F17(CDataItem* pDISend, SECS_U1 uiTimeFormat);
bool checkTime(cgem::HDrv* pDrv, Logger* pLog, SECS_U1 uiTimeFormat, long ulTimeTolerance);

#endif // #ifndef ert_h_included

