#ifndef clockcheck_h_included
#define clockcheck_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       clockcheck.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        1/6/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SWT - Set wrong time.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           1/6/2006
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

void createWrongS2F31(CDataItem& diSend, int iErrType = 0);
bool swt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef clockcheck_h_included
