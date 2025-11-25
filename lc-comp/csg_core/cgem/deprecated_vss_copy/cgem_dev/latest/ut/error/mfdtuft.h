#ifndef mfdtuft_h_included
#define mfdtuft_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtuft.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    MFDTUFT - Message Fault Due to Unrecognized Function Type.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool mfdtuft(fah::HDrv* pDrv, const fah::TestCfgItem* pTestCfg, Logger* pLog, Event* pEvent);

#endif // #ifndef mfdtuft_h_included

