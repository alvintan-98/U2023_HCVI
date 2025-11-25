////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter
// Module:  PatternSetupTest.cpp
// Created: May 21, 2012
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h

#include <unit_test/LtxSutMacros.h>
#include <utl_PinML.h>
#include <UTL_TimingResolver.h>
#include <RunTimeData.hxx>
#include "UTL_ModelInterface.h"
using namespace std;
using namespace UTL;
const string psetup1 = "MPSA";

TEST (ValidatePinModes)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    CHECK_EQUAL (psetup_obj->GetTimingResolver()->ValidatePinModes(), true); // should pass
    
    // Insert a duplicate definition into my pin modes panel
    int pinModesRows = psetup_obj->GetNumPinModesRows ();
    CHECK_EQUAL (psetup_obj->GetNumPinModesRows (), 3);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (pinModesRows, -1, EV_PM_BUSPIN, "P016"), true); // this duplicates a pin in the AllBids row
    CHECK_EQUAL (psetup_obj->GetNumPinModesRows (), 4);

    // Delete a required pin from my pin modes panel
    psetup_obj->DeletePinModesRow (0); // this deletes the AllIns row
    CHECK_EQUAL (psetup_obj->GetNumPinModesRows (), 3);
    CHECK_EQUAL (psetup_obj->GetTimingResolver()->ValidatePinModes(), false); // should fail

    // Now restore the pin modes to their original state
    psetup_obj->InsertPinModesRow (0);
    psetup_obj->DeletePinModesRow (3);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_BUSPIN, "AllIns"), true);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_MUX, "Mux:None"), true);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_DIFF, "Diff:None"), true);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_DRIVE, "Drv:Pattern"), true);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_COMPARE, "Cmp:Mask"), true);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_TERMINATION, "Term:Off"), true);
    CHECK_EQUAL (psetup_obj->SetPinModesRowCell (0, -1, EV_PM_CLK_SOURCE, "Clk:T0"), true);

    CHECK_EQUAL (psetup_obj->GetTimingResolver()->ValidatePinModes(), true); // should pass

}

TEST(WaveformCompile)
{
    UnitTestSetupObjects utso ("MPSA_RefAlias");
    CHECK(utso.Valid());
    //
    // This unit test ensures that the waveform compiler is properly adding in reference aliases
    // when only the dspsend is included in the pattern.
    EVO_PatSetup* setup = (EVO_PatSetup*)TR_FindSymbol( "MPSA_RefAlias", EV_PAT_SETUP );
    CHECK (setup != NULL);
    if (!setup) return;

    //
    // These are input and output pins not in terms of their definition in the PinModes, but in how they
    // are used in the pattern. Half of these pins are defined as bidirect, but only used as input or output
    PinML inputs("P000+P001+P002+P003+P004+P005+P006+P007+P024+P025+P026+P027+P028+P029+P030+P031");
    PinML outputs("P008+P009+P010+P011+P012+P013+P014+P015+P016+P017+P018+P019+P020+P021+P022+P023");
    set<char> outAliases, inAliases;
    outAliases.insert('H');
    outAliases.insert('L');
    outAliases.insert('X');
    inAliases.insert('S');
    inAliases.insert('X');
    inAliases.insert('1'); // 0 or 1 aren't actually used in the pattern, they are filled in by the timing resolver
    inAliases.insert('0'); // automatically based on the reference alias

    PatternSetup s1 = RunTime.GetActivePatternSetup();
    CHECK(s1.Valid());

    UTLWFCompilerSupport wfc(s1.GetIdentifier());		// use the digital setup identifier for its wfcompiler support
    PinML pins = wfc.GetPins();
    for (int pin = 0; pin < pins.GetNumPins(); pin++)
    {
        int numCompositeCell = wfc.GetNumCCells(pin);
        set<char> pinAliases;
        for (int cell = 0; cell < numCompositeCell; cell++)
        {
            UTLCCellSupport ccell = wfc.GetCompositeCell (pin, cell);
            pinAliases.insert(ccell.GetAlias());
        }
        set<char> expectAliases;
        if (inputs >= pins[pin]) 
            expectAliases = inAliases;
        else if (outputs >= pins[pin])
            expectAliases = outAliases;
        CHECK (expectAliases == pinAliases); // check that the list of aliase (gcells), matches what is expected
    }
    ev_RunTime.Zap();
}

TEST(WaveformCompileStaticPins)
{
    //
    // Ensure that a static pin works alright
    UnitTestSetupObjects utso("MPSA_ExtraPin");
    CHECK_EQUAL (true, utso.Valid());
}

TEST(WaveformCompileNegativeTest)
{
    //
    // This test will fail because the DSPSend Alias S is not defined in the waveform table
    UnitTestSetupObjects utso("MPSA_RefAliasFail");
    CHECK_EQUAL (false, utso.Valid());
}
// *****************************************************************************
bool SetupForTests()
{
    UTL_GateModelDriverCalls(true);			// This shuts off the Model Interface at UTLModelInterface.cpp so no driver WFCompilers are called.
    EVO_PatSetup::CheckAndBindPatterns(TRUE);
    return true;
}

bool PresetupPattern()
{
  CompilePatterns("tc_timingResolverTest.una", "D96");
  SetUnitTestCheckAdvisory(true);
  return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc_timingResolverTest.una", PresetupPattern, SetupForTests);

