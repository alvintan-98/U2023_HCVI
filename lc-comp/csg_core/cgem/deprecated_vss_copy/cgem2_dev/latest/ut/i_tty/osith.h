#ifndef osith_h_included
#define osith_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       osith.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        18/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    OSITH - Operator Sends Information to Host.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           18/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
bool osith(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		   Logger* pLog, unsigned long ulWaitS10F1, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam);
bool sendS10F2(cgem::HDrv* pDrv, Logger* pLog, unsigned int uiTicket, 
			   SECS_B& ACKC10);
void processS10F1(CDataItem* pMsgRecv);
bool waitForS10F1(cgem::HDrv* pDrv, Logger* pLog, unsigned long ulWaitS7F3,
				 MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef osith_h_included
