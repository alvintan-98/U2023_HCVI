////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  DLOGTestEUT.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <dlfcn.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxEutMacros.h>

// ***************************************************************************** 

bool SetupForTests()
{
    {
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
	UTL_GateModelDriverCalls(true);
      	Loadboard* lb = (Loadboard *)TR_FindSymbol("Site2", EV_LOADBOARD);
      	if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("SetupVLSI");
        if (setup != NULL) {
            setup->ClearPatterns(); // causes PatternTranslate to happen

            ((BaseSymbol *)setup)->ExecPrep();
	    setup->RegisterPatSetup();
	    int cid = ev_RunTime.GetLastSpecCxt();
	    setup->LoadTiming();
	    setup->EvaluatePatternExecs();
        }
        UTL::TestProg.DefineUnitString("sec");
        UTL::TestProg.DefineUnitString("Tsec", 1e12);
        UTL::TestProg.DefineUnitString("Gsec", 1e9);
        UTL::TestProg.DefineUnitString("Msec", 1e6);
        UTL::TestProg.DefineUnitString("ksec", 1e3);
        UTL::TestProg.DefineUnitString("Ksec", 1e3);
        UTL::TestProg.DefineUnitString("msec", 1e-3);
        UTL::TestProg.DefineUnitString("usec", 1e-6);
        UTL::TestProg.DefineUnitString("nsec", 1e-9);
        UTL::TestProg.DefineUnitString("psec", 1e-12);
        UTL::TestProg.DefineBaseUnitString("g");
        UTL::TestProg.DefineBaseUnitString("%VDD");
    }

    return true;
}

bool PresetupPattern()
{
    {
      CompilePatterns("DLOGTestEUT.una", "D96");
    }

    return true;
}

// *****************************************************************************

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DLOGTestEUTLib.utso", "DLOGTestEUT.una", PresetupPattern, SetupForTests);

