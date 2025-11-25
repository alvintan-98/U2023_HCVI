//-----------------------------------------------------------------------------
//
//  Workfile:       estab.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ESTAB(Tests the equipment's Communication State Model 
//                        operation).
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

#include "hatec.h"
#include "hiayt.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "ESTAB";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's Communication State Model operation";

using namespace fah;

const char* fahGetScriptVersion()
{
    return SCRIPT_VERSION;
}

const char* fahGetScriptDescBrief()
{
    return SCRIPT_DESC_BRIEF;
}

const char* fahGetScriptDescFull()
{
    return SCRIPT_DESC_FULL;
}

bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, Event* pEvent)
{
    bool bRet = false;

    assert(pDrv != NULL);
    assert(pTestCfg != NULL);
    assert(pLog != NULL);
    assert(pEvent != NULL);

    const char* pszDesc = pDrv->getCfg()->getDesc().c_str();
    
    bool bHatec = hatec(pDrv, pTestCfg, pLog, pEvent);
    bool bHiayt = hiayt(pDrv, pTestCfg, pLog, pEvent);
    
    if(bHatec && bHiayt)
    {
        bRet = true;
    }

    return bRet;
}


