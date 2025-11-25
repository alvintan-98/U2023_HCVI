#ifndef mfdtttt_h_included
#define mfdtttt_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtttt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    MFDTTT - Message Fault Due to Transaction Timer Timeout.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool mfdtttt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
			 unsigned long ulWaitS9F9,unsigned long ulWaitAnyPrimary, 
			 MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForAnyPrimary(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitForAnyPrimary,
					   MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForS9F9(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS9F9,
				MultiCustomProc& custProc, MultiLockParam& lockParam);
void processS9F9(CDataItem* pMsgRecv, SECS_B* SHEAD);

#endif // #ifndef mfdtttt_h_included

