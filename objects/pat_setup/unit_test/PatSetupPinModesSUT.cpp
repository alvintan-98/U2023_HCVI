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
#include <PatSetup.hxx>
#include <utl_PinML.h>
#include <boost/foreach.hpp>
#include "UnisonDriver.h"       // DIGITAL
#include "PWTResolver.h"        // PWTResolver
#include "UTL_ModelInterface.h"
using namespace std;

const string psetup1 = "MPSA";

TEST(PinModes)
{
    PatternSetup psetup(psetup1.c_str());
    PinM comparePatternPin1("P000"); // an output pin that is initially compare pattern
    PinM comparePatternPin2("P001");
    PinM comparePatternPin3("P016"); // a bidirect pin that is initially compare pattern
    PinM compareMaskPin1("P008");    // an input pin that is initially compare mask
    PinM compareMaskPin2("P009");   // another input pin that is initially compare mask
    PinM outsidePatternSetupPin("Extra");
    PinML allIns("AllIns");
    PinML allOuts("AllOuts");
    PinML allBids("AllBids");
    PinML allPattern(allOuts+allBids);
    PinML allMask(allIns+outsidePatternSetupPin);
    PinML allDigitalPins("AllPins+Extra");

    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    PWTResolver::Instance()->ExecuteSingle("MPSA");
    psetup_obj->LoadTiming();
    //
    // This unit test is currently not working because simlation support for the D96 compare mode
    // register does not work. Once SPR154501 is completed, we can re-enable this test. This SUT
    // will run on hardware if you uncomment it.
#if 0
    //
    // Note the document attached to SPR153045 for more background on these tests.
    //
    // Enable comparators on all pins, most of them will be masked and I want to see them change
    DIGITAL.SetCompareMode (PinML("AllPins+Extra"), DIGITAL_CMP_MODE_PATTERN);
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allDigitalPins));
    //
    // Load PatSetup pin modes and verify
    // AllIns = MASK, AllOuts = PATTERN, AllBids = PATTERN, non pattern setup pin = MASK
    ((BaseSymbol*)psetup_obj)->Execute(); // Load Pin Modes as defined in the PinModes panel
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask));

    // 
    // Test 1, set active pins on comparePattern pin, compare Mask pin, non-pattern setup pin.
    // all pattern pins change to mask (other than the pin we set as active), compare Mask pin
    // cannot be enabled so it stays mask, outide patsetup pin will not be changed so it stays mask
    psetup.SetActivePins(comparePatternPin3+compareMaskPin1+outsidePatternSetupPin);
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(comparePatternPin3));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, UTL::DIGITAL.GetCompareMode(allPattern-comparePatternPin3));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, UTL::DIGITAL.GetCompareMode(allMask));
    // restore pattern setup pin modes and verify
    psetup.Restore();
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask));
    //
    // Test 2, make sure that SetActivePins with a UTL_VOID argument restores the pin modes setup
    psetup.SetActivePins(comparePatternPin3+compareMaskPin1+outsidePatternSetupPin);
    psetup.SetActivePins(UTL_VOID);
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask));
     //
    // Test 3, Check SetCompareMode, it should affect all of the pins passed to it
    PinML setMaskPins(comparePatternPin1);
    PinML setPatternPins(comparePatternPin2+comparePatternPin3+compareMaskPin1+outsidePatternSetupPin);
    DIGITAL.SetCompareMode (setMaskPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode (setPatternPins, DIGITAL_CMP_MODE_PATTERN);
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(setPatternPins));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(setMaskPins));
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern-setMaskPins));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask-compareMaskPin1-outsidePatternSetupPin));
    // restore pattern setup pin modes and verify
    psetup.Restore();
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask));
    //
    // Test 4, SetActivePins followed by SetCompareMode
    psetup.SetActivePins (comparePatternPin1+compareMaskPin1);
    DIGITAL.SetCompareMode (comparePatternPin1+compareMaskPin1, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode (comparePatternPin2+compareMaskPin2+outsidePatternSetupPin, DIGITAL_CMP_MODE_PATTERN);
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(comparePatternPin1+compareMaskPin1));
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(comparePatternPin2+compareMaskPin2+outsidePatternSetupPin));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, UTL::DIGITAL.GetCompareMode(allPattern-comparePatternPin2)); // these were masked by the SetActivePins call
    // restore pattern setup pin modes and verify
    psetup.Restore();
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask));
    //
    // Test 5, SetCompareMode followed by SetActivePins
    DIGITAL.SetCompareMode (comparePatternPin1+compareMaskPin1, DIGITAL_CMP_MODE_PATTERN);
    DIGITAL.SetCompareMode (comparePatternPin2+compareMaskPin2+outsidePatternSetupPin, DIGITAL_CMP_MODE_PATTERN);
    psetup.SetActivePins (comparePatternPin1+compareMaskPin1);
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(comparePatternPin2+compareMaskPin1));
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(comparePatternPin1+outsidePatternSetupPin));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, UTL::DIGITAL.GetCompareMode(allPattern-comparePatternPin1)); // these were masked by the SetActivePins call    // restore pattern setup pin modes and verify
    psetup.Restore();
    CHECK_EQUAL (DIGITAL_CMP_MODE_PATTERN, UTL::DIGITAL.GetCompareMode(allPattern));
    CHECK_EQUAL (DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(allMask));
#endif
}


// *****************************************************************************
bool SetupForTests()
{
    EVO_PatSetup::CheckAndBindPatterns(true);
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    UTL_GateModelDriverCalls(false); // This shuts off the Model Interface at UTLModelInterface.cpp
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);     // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT);   // sets vale of CSCDPIN96Type::m_stopCounter and CSCDPIN96Type::m_storageMode correctly
    return true;
}

bool PresetupPattern()
{
  CompilePatterns("PatSetupPinModesSUT.una", "D96");
  return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatSetupPinModesSUT.una", PresetupPattern, SetupForTests);

