#ifndef mfdtidf_h_included
#define mfdtidf_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtidf.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    MFDTIDF - Message Fault Due to Illegal Data Format.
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

bool mfdtidf(fah::HDrv* pDrv, const fah::TestCfgItem* pTestCfg, Logger* pLog, Event* pEvent);

#endif // #ifndef mfdtidf_h_included

