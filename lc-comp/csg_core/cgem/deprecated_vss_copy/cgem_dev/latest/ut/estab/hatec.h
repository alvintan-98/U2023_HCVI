#ifndef hatec_h_included
#define hatec_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       hatec.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HATEC - Host Attempts to Establish Communications.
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

bool hatec(fah::HDrv* pDrv, const fah::TestCfgItem* pTestCfg, Logger* pLog, Event* pEvent);

#endif // #ifndef hatec_h_included
