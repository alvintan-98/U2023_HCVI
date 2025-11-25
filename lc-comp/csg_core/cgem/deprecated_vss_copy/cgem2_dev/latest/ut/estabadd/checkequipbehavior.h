#ifndef checkequipbehavior_h_included
#define checkequipbehavior_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       checkequipbehavior.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/5/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CHEB-Check equipment behavior in case of EstabCommDelay = 0.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/5/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS1F3(CDataItem& diSend, SECS_U4& ECID);
bool sendS1F3(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog,
			  const CDataItem& diSend, SECS_U2& ecEstabCommDelay);
bool getGemEstabCommDelay(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
						  Logger* pLog, SECS_U4 ECID, SECS_U2& ecEstabCommDelay);
void createS2F15(CDataItem& diSend, SECS_U4& ECID, SECS_U2& ECV);
bool setGemEstabCommDelay(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
						  Logger* pLog, SECS_U4 ECID, SECS_U2& ecEstabCommDelay);
void GuiMsgBox1();
bool cheb(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		  Logger* pLog, SECS_U4 ECID, SECS_U4 ulWaitSF, 
		 MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef checkequipbehavior_h_included
