#ifndef eda_h_included
#define eda_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eda.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EDA-Enable/Disable Alarms.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS5F3(SECS_B ALEDCode, SECS_U4 ALID, CDataItem& diSend);
bool sendS5F3(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			  SECS_B ALEDCode, SECS_U4 ALID, bool bReplyExpected);
void processS5F4(CDataItem* pMsgRecv, SECS_B& ACKC5);

bool eda(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
		 const std::string& ALED, SECS_U4 ALID, bool bReplyExpected = true);

#endif // #ifndef eda_h_included
