////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Peter Reiter
// Module:      UTLTimingResolverTest.cpp
// Created:     May 19, 2011
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
using namespace std;

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <PatSetup.hxx>
#include <RunTimeData.hxx>
/*
#include <PatternMap.hxx>
#include <TIPattern.hxx>
#include <PatternLV.hxx>
#include <EV_Attr.hxx>
*/

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <dev/UTLDriverManager.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxSutMacros.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
static string unaFileName = "TimingValidateTest.una";
std::vector <std::string> patSetups;
static string loadboardName = "FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096";

TEST(TimingValidateTest)
{	
    for (std::vector <std::string>::iterator patSetupsIter = patSetups.begin(); patSetupsIter != patSetups.end(); patSetupsIter++)
    {
	EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patSetupsIter->c_str(), EV_PAT_SETUP);
	if (pat_setup)
	{
	    printf ("Executing Timing Validate on %s\n", EV_NS(pat_setup->GetName()));
	    pat_setup->TimingValidate ( EVW_TValToAsciiFile, EVC_HEADER_ON, 0);
	    printf ("Executing Tester Resource Report on %s for %s\n", EV_NS(pat_setup->GetName()), EV_NS(pat_setup->GetPatSetupPgid().GetName()));
	    pat_setup->GetCompileInfo ( pat_setup->GetPatSetupPgid());
	}
    }
}

bool SetupForTests()
{
    bool rval = true;
    patSetups.push_back("TimingValidateTest");
    patSetups.push_back("TimingValidateMuxTest");

    {
    	SharedMemory::lock shmLock;
	EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
      	Loadboard* lb = (Loadboard *)TR_FindSymbol(loadboardName.c_str(), EV_LOADBOARD);
      	if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

	EVO_PatSetup::CheckAndBindPatterns(TRUE);


	// The following code is for MSDI patterns 
	for (std::vector <std::string>::iterator patSetupsIter = patSetups.begin(); patSetupsIter != patSetups.end(); patSetupsIter++)
	{	
	    BaseSymbol *symb = (EVO_PatSetup*)TR_FindSymbol(patSetupsIter->c_str(), EV_PAT_SETUP);
	    if (symb)
	    {
                EVO_PatSetup* pat_setup = (EVO_PatSetup*)symb;
                ev_RunTime.SetLastPatSetup(pat_setup, true);
                if (!symb -> Execute())
                    rval = false;
                int cid = ev_RunTime.GetLastSpecCxt ();
                pat_setup -> LoadTiming();
                ev_RunTime.RegisterPatSetup(pat_setup);
//		pat_setup->EvaluatePatterns();
//		pat_setup->EvaluatePatternExecs();
	    }
            else
                rval = false;
	}
    }
    return rval;
}

bool PresetupPattern()
{
    bool stat = false;
    {
        stat = CompilePatterns(unaFileName.c_str(), "FX");

	PatternLV::SetArtSegmentTest();
    }
    //return stat;
    return TRUE;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP(unaFileName.c_str(), PresetupPattern, SetupForTests);
