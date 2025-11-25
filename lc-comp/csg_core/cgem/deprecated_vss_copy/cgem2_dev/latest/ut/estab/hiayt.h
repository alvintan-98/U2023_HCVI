#ifndef hiayt_h_included
#define hiayt_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       hiayt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HIAYT - Host-Initiated Are You There.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

void createS1F1(CDataItem& diSend);
bool sendS1F1(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend);
bool hiayt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef hiayt_h_included

