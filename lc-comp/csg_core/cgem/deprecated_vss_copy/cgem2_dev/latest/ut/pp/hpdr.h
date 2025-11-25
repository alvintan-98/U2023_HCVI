#ifndef hpdr_h_included
#define hpdr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       hpdr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    HPDR-Host Program Download Request. .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void copyPPParameterIfExists(PPParam paramSource, PPParam& paramDest);
bool sendS7F1(cgem::HDrv* pDrv, Logger* pLog, CDataItem& diSend);
bool sendS7F3(cgem::HDrv* pDrv, Logger* pLog,CDataItem& diSend, SECS_B& ACKC7);
void readPPBody(char szFileName[PATH_MAX +1], std::string& sBody);
bool hpdr(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		  PPParam param);

#endif // #ifndef hpdr_h_included
