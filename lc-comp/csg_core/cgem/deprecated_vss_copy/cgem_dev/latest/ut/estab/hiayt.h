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

bool hiayt(fah::HDrv* pDrv, const fah::TestCfgItem* pTestCfg, Logger* pLog, Event* pEvent);

#endif // #ifndef hiayt_h_included

