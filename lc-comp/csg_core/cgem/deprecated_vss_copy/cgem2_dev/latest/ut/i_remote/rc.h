#ifndef hrecn_h_included
#define hrecn_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hrecn.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    RC - Remote Commands.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "scriptutils.h"

bool sendS2F41(cgem::HDrv* pDrv, Logger* pLog, std::string sRCMD, SECS_B& HCACK);
bool sendS2F49(cgem::HDrv* pDrv, Logger* pLog, std::string sRCMD, 
			   std::list<std::pair<std::string, std::string > > lstParams,
			   SECS_B& HCACK);
void processS2F42(CDataItem* pMsgRecv,SECS_B& HCACK);
void processS2F50(CDataItem* pMsgRecv,SECS_B& HCACK);

bool rc(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
		Logger* pLog, std::string sCommand, 
		std::list<std::pair<std::string, std::string > > lstParams,
		bool bExpectPass, 
		bool bSendS2F49);

#endif // #ifndef hrecn_h_included
