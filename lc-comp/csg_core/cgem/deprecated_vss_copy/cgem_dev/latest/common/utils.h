#ifndef utils_h_included
#define utils_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       utils.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    UT utilities functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <cassert>
#include "HostCfg.h"
#include "TestCfg.h"
#include "HostAPI.h"
#include "Logger.h"

void processS1F2(CDataItem* pMsgRecv);
void processS1F14(CDataItem* pMsgRecv, SECS_B& COMMACK);

#endif // #ifndef utils_h_included
