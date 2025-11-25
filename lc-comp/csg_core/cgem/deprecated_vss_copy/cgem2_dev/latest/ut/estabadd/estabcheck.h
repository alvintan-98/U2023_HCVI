#ifndef estabcheck_h_included
#define estabcheck_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       estabcheck.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     ESTABADD - Additional variable type and range checking..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include "CfgItemEC.h"
struct EC
{
	SECS_U4 m_ECID;
	char m_szName[MAX_VAR_NAME_STR + 1];
	CDataItem m_diMin;
	CDataItem m_diMax;
	CDataItem m_diDefault;
};

void createS2F29(CDataItem& diSend, SECS_U4 ECID);
bool sendS2F29(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			   const CDataItem& diSend, const cgem::CfgItemEC* pEC);
void processS2F30(CDataItem* pMsgRecv, EC& ecEstabCommDelay);
bool checkRanges(const cgem::CfgItemEC* pEC, EC& ecEstabCommDelay);
bool checkTypeandRange(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
					   Logger* pLog, const cgem::CfgItemEC* pEC);

#endif // #ifndef estabcheck_h_included
