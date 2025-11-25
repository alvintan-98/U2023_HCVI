////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter
// Module:  PatSetupPinModesSUT.cpp
// Created: May 21, 2012
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h

#include <unit_test/LtxSutMacros.h>
#include <BaseObjSupport.h>
#include <PatSetup.hxx>
#include "UTL_ModelInterface.h"
using namespace std;

const string psetup1 = "MPSA";

TEST(PinsTest)
{
    // This is a test of the pins validation of the pattern setup object.
    // This validation currently only checks to ensure that the user is not mixing digital types within a pin.
    // The loadboard selected mixes D96 and GX1 on pin P000, so it should fail.
    UnitTestSetupObjects ut(psetup1.c_str());
    // check for fail status
    EVO_PatSetup *setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol(psetup1.c_str(), EV_PAT_SETUP));
    CHECK_ABORT_FAIL(setup != NULL);
    // make sure that the pattern setup had a failure. The specific failure will be tested by comparing the error message
    // to the golden file.
    CHECK(setup->TimingResolverHasErrors() == true); 
}


// *****************************************************************************
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    UTL_GateModelDriverCalls(true); // This shuts off the Model Interface at UTLModelInterface.cpp

    Loadboard* lb = (Loadboard *)TR_FindSymbol("DPIN96_3Site_MixedDigital", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
    EVO_PatSetup::CheckAndBindPatterns(true);
    return true;
}

bool PresetupPattern()
{
  CompilePatterns("PatSetupPinModesSUT.una", "D96");
  return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatSetupPinModesSUT.una", PresetupPattern, SetupForTests);

