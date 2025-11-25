#ifndef hidsdr_h_included
#define hidsdr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hidsdr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     HIDSDR - Host Initiated Data Set Download Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void processS13F2(const CDataItem* pMsgRecv, SECS_B& ACKC13);
void createS13F1(const char* pszDSName, CDataItem& diSendData);
bool sendS13F1(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend);

bool hidsdr(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog, const char* pszDSName, unsigned long ulWaitS13F3, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef hidsdr_h_included
