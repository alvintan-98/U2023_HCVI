////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatBurstSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include "RunTimeData.hxx"
#include "TestProg_Stage3.hxx"

#include "unit_test/LtxEutMacros.h"
#include "BaseObjSupport.h"
#include "UTL_ModelInterface.h"

// *****************************************************************************

const char *Setup1 = "DigSetup";
const char *Setup2 = "DigSetup2";
const char *Setup3 = "DigSetup3";
const char *LB1 = "Site2";

// ***************************************************************************** 

bool SetupForTests()
{
    {
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol(LB1, EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
        if (setup != NULL)
            setup -> ClearPatterns();                           // causes PatternTranslate to happen

        setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
        if (setup != NULL)
            setup -> ClearPatterns();                           // causes PatternTranslate to happen

        setup = (EVO_PatSetup *)TR_FindSymbol(Setup3);
        if (setup != NULL) 
            setup -> ClearPatterns();                           // causes PatternTranslate to happen

	EV_CURTP->Stage3()->SetBasePeriod(625e-12);
    }
    return true;
}

bool PresetupPattern()
{
    {

        CompilePatterns("PatSetupSupport.una", "D96", "-subr");
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("PatBurstSupportLib.utso", "PatSetupSupport.una", PresetupPattern, SetupForTests);

