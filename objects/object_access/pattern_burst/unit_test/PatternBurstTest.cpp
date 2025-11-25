////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTXC Corporation  2007-2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  PatternBurstTest.cpp
// Created: Thursday August 02, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/02       Initial implementation, shunter_UTL_115391
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
// enVision header files must be included before Unison.h
#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

const char* setupOnlyName = "MPSA";
const char* burstOnlyName = "MPSABurst";
const char* burstFullName = "MPSA.MPSABurst";

// TESTINT IMPLEMENTATION ******************************************************
TEST(PatternBurst)
{
    PatternBurst b1(burstFullName);
    CHECK(b1.Valid());

    CHECK_EQUAL(99, b1.GetIgnoreCount());
    b1.SetIgnoreCount(1);
    CHECK_EQUAL(1, b1.GetIgnoreCount());
    b1.SetIgnoreCount(99); // restore

    CHECK_EQUAL(100, b1.GetStopCount());
    b1.SetStopCount(2);
    CHECK_EQUAL(2, b1.GetStopCount());
    b1.SetStopCount(100); // restore
}

TEST(PatternBurstRowInfo)
{
    PatternBurst b1(burstFullName);
    CHECK(b1.Valid());

    CHECK_EQUAL(2, b1.GetNumberOfRows());

    PatternBurstRowInfo info = b1.GetRowInfo(0);
    CHECK_EQUAL("MPatARow", info.Tag);
    CHECK_EQUAL("MPatA.first_vector_label", info.StartLabel.GetInputString());
    CHECK_EQUAL(UTL_VOID, info.EndLabel);
    CHECK_EQUAL(ACTION_ENTER, info.Action); // first execute action converted to Enter
    CHECK_EQUAL("Burst:Execute", info.ActionExpr.GetInputString());
    CHECK_EQUAL(Pattern("MPatA"), info.Pat);

    info = b1.GetRowInfo(1);
    CHECK_EQUAL(UTL_VOID, info.Tag);
    CHECK_EQUAL(UTL_VOID, info.StartLabel);
    CHECK_EQUAL("MPatB.last_vector_label", info.EndLabel.GetInputString());
    CHECK_EQUAL(ACTION_EXIT, info.Action); // last execute action converted to Exit
    CHECK_EQUAL("Burst:Execute", info.ActionExpr.GetInputString());
    CHECK_EQUAL(Pattern("MPatB"), info.Pat);
}

TEST(Constructors)
{
    const char * name = burstFullName;

    const StringS s1(name);
    PatternBurst o1;
    PatternBurst o2(name);
    PatternBurst o3(s1);
    CHECK_EQUAL(false, o1.Valid());
    CHECK(o2.Valid());
    CHECK(o3.Valid());
    CHECK_EQUAL(100, o2.GetStopCount());
    CHECK_EQUAL(100, o3.GetStopCount());

    o1 = o2;
    CHECK(o1.Valid());
    CHECK_EQUAL(o1,o2);
    CHECK_EQUAL(100, o1.GetStopCount());

    PatternBurst o4(PatternBurst::Find(name));
    PatternBurst o5(PatternBurst::Find(s1));
    CHECK(o4.Valid());
    CHECK(o5.Valid());
    CHECK_EQUAL(100, o4.GetStopCount());
    CHECK_EQUAL(100, o5.GetStopCount());

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    PatternBurst o6(UTL_VOID);
    CHECK(!o6.Valid());
    PatternBurst o7(o1);
    CHECK(o7.Valid());
    CHECK_EQUAL(100, o7.GetStopCount());
}

TEST(ExecutePattern)
{
    PatternBurst b1(burstFullName);
    CHECK(b1.Valid());

    // Execute burst
    BaseSymbol *symb = TR_FindSymbol(setupOnlyName);
    EVO_PatSetup *setup = (EVO_PatSetup *)symb;
    ev_RunTime.SetLastPatSetup(setup, true);
    boolean stat = symb->Execute();
    int cid = ev_RunTime.GetLastSpecCxt ();
    setup->LoadTiming();
    ev_RunTime.RegisterPatSetup(setup);

    DIGITAL.ExecutePattern(burstOnlyName);


    // The checks required pattern execution
    CHECK_EQUAL(0, b1.GetIdentifier());
    CHECK_EQUAL(2, b1.GetNumberOfPatterns());
    CHECK_EQUAL("MPatA", b1.GetPattern(0).GetName());
    CHECK_EQUAL("MPatB", b1.GetPattern(1).GetName());

    PatternSetup patSetup(setupOnlyName);
    patSetup.GetLastPatternBurst();
    CHECK_EQUAL(burstOnlyName, patSetup.GetLastPatternBurst());
}

TEST(NegativeTest)
{
    PatternBurst obj1("");
    CHECK_EQUAL(false, obj1.Valid()); 

    StringS obj2_str;
    PatternBurst obj2(obj2_str);
    CHECK_EQUAL(false, obj2.Valid());

    PatternBurst obj3(UTL_VOID);
    CHECK_EQUAL(false, obj3.Valid());

    PatternBurst obj4(burstOnlyName);
    CHECK_EQUAL(false, obj4.Valid());

    PatternBurst obj5(setupOnlyName);
    CHECK_EQUAL(false, obj5.Valid());

    DIGITAL.ExecutePattern("");
    DIGITAL.ExecutePattern(UTL_VOID);
}

// *****************************************************************************
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("tc.una", "D96");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", PresetupPattern, SetupForTests);

