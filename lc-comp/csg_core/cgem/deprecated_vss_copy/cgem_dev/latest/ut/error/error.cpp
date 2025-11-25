//-----------------------------------------------------------------------------
//
//  Workfile:       error.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ERROR(Tests the equipment's ability to report SECS message 
//                  errors using Stream 9 messages).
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

#include "mfdtidf.h"
#include "mfdtudi.h"
#include "mfdtuft.h"
#include "mfdtust.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "error";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's ability to report" \
                                " SECS message errors using Stream 9 messages";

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
    
    bool bMfdtidf = mfdtidf(pDrv, pTestCfg, pLog, pEvent);
    bool bMfdtudi = mfdtudi(pDrv, pTestCfg, pLog, pEvent);
    bool bMfdtuft = mfdtuft(pDrv, pTestCfg, pLog, pEvent);
    bool bMfdtust = mfdtust(pDrv, pTestCfg, pLog, pEvent);
    
    if(bMfdtidf && 
       bMfdtidf &&
       bMfdtuft &&
       bMfdtust)
    {
        bRet = true;
    }

    return bRet;
}


