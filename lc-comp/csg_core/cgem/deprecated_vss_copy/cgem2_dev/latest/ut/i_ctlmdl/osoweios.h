#ifndef osoweios_h_included
#define osoweios_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       osoweios.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    OSOWEIOS-Operator Sets On-Line When Equipment In Off-Line State.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include "scriptutils.h"

bool osoweios(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			  Logger* pLog,
			  unsigned long ulWaitS1F1, unsigned long ulWaitS6F11,
			  std::vector<SECS_U4>& vUnwantedCEID,
			  MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForS6F11(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				  Logger* pLog,
				  unsigned long ulWaitS6F11,
				  const std::vector<SECS_U4>& vUnwantedCEID,
				  MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForS1F1AndAbort(cgem::HDrv* pDrv, Logger* pLog, 
						 unsigned long ulWaitS1F1,
						 MultiCustomProc& custProc, MultiLockParam& lockParam);

#endif // #ifndef osoweios_h_included
