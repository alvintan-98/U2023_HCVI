#ifndef sar_h_included
#define sar_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       sar.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SAR - Send alarm report.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void processS5F1(CDataItem* pMsgRecv, SECS_B& ALCD,
				 SECS_U4& ALID, char szALTX[MAX_ALTX + 1]);
bool waitForS5F1(cgem::HDrv* pDrv, Logger* pLog, 
				 unsigned long ulWaitS5F1, SECS_U4& rcvALID, SECS_B& rcvALEDCode,
				 MultiCustomProc& custProc, MultiLockParam& lockParam);
bool sar(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		 Logger* pLog, SECS_BOOL bALCDSet, SECS_U4 ALID,  unsigned long ulWaitS5F1,
		 MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef sar_h_included
