#ifndef ers_h_included
#define ers_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ers.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ERS -Event Reporting Setup.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"
#include "utils.h"
#include"CfgEquip.h"
#include<map>

bool ers(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		  const char* pszEnableDisable, SECS_U4 uiDataID,
		  mapU4ToIDLst mapReport, mapU4ToIDLst mapCEReport);

bool s2F33(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		   Logger* pLog, const char* pszEnableDisable, SECS_U4 uiDataID,
		   mapU4ToIDLst mapReport, cgem::eSMsgErr& ret);

bool s2F35(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		   Logger* pLog,
		   const char* pszEnableDisable, SECS_U4 uiDataID,
		   mapU4ToIDLst mapCEReport, cgem::eSMsgErr& ret);
bool s2F37(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		   Logger* pLog,
		   const char* pszEnableDisable, SECS_U4 uiDataID,
		   mapU4ToIDLst mapCEReport, cgem::eSMsgErr& ret);

bool disableAllCE(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				  Logger* pLog);
bool enableAllCE(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog);

#endif // #ifndef ers_h_included
