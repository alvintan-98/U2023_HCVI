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
#include <BaseObjSupport.h>
//#include <ExprEnums.4>
//#include <utl_PinML.h>
#include "UNO_TestGroup.hxx"
#include "UTL_TimingResolver.h"
#include "UTL_ModelInterface.h"
#include "RunTimeData.hxx"
using namespace std;

const string psetup1 = "MPSA";

TEST(Context)
{    
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    EVO_Spec* acspec = (EVO_Spec*)TR_FindSymbol( "ACSpec", EV_SPEC );
    CHECK (acspec != NULL); if (!acspec) return;
    EVO_Spec* dcspec = (EVO_Spec*)TR_FindSymbol( "DCSpec", EV_SPEC );
    CHECK (dcspec != NULL); if (!dcspec) return;
    CHECK (psetup_obj != NULL); if (!psetup_obj) return;
    CHECK_EQUAL(psetup_obj->ExecPrep(), TRUE);
    UNO_TestGroup* test0 = (UNO_TestGroup*)TR_FindSymbol( "Simple_Tests1_0", EV_TESTGROUP );
    CHECK (test0 != NULL); if (!test0) return;
    UNO_TestGroup* test1 = (UNO_TestGroup*)TR_FindSymbol( "Simple_Tests1_1", EV_TESTGROUP );
    CHECK (test1 != NULL); if (!test1) return;
    UNO_TestGroup* test2 = (UNO_TestGroup*)TR_FindSymbol( "Simple_Tests1_2", EV_TESTGROUP );
    CHECK (test2 != NULL); if (!test2) return;
    UNO_TestGroup* test3 = (UNO_TestGroup*)TR_FindSymbol( "Simple_Tests1_3", EV_TESTGROUP );
    CHECK (test3 != NULL); if (!test3) return;
    UTL_TimingResolver* timing_resolver = psetup_obj->GetTimingResolver();
    CHECK (timing_resolver); if (!timing_resolver) return;
    ev_RunTime.SetLastPatSetup(psetup_obj);
    //
    // setup spec / mask for test 0
    CHECK_EQUAL (test0->NumFlowNodes(), 1);
    test0->GetFlowNode(0)->ExecSpec();
    CHECK (timing_resolver->ContextHasChanged());       // context changed because there is no previous
    int loaded = timing_resolver->GetLastLoadedContext();   // should be -1
    CHECK_EQUAL (loaded, -1);
    int current = timing_resolver->GetCurrentFlowNodeContext(); // should be 0
    CHECK_EQUAL (current, 0);
    CHECK (loaded != current);    
    psetup_obj->LoadTiming();                           // updates context
    //
    // setup spec / mask for test 1
    CHECK_EQUAL (test1->NumFlowNodes(), 1);
    test1->GetFlowNode(0)->ExecSpec();
    CHECK (timing_resolver->ContextHasChanged());       // context changed because there is a different AC mask
    loaded = timing_resolver->GetLastLoadedContext();   // should be 0
    CHECK_EQUAL (loaded, 0);
    current = timing_resolver->GetCurrentFlowNodeContext(); // should be 1
    CHECK_EQUAL (current, 1);
    CHECK (loaded != current);    
    psetup_obj->LoadTiming();                           // updates context
    //
    // setup spec / mask for test 1
    CHECK_EQUAL (test2->NumFlowNodes(), 1);
    test2->GetFlowNode(0)->ExecSpec();
    CHECK (timing_resolver->ContextHasChanged());       // context changed because we are back to the first mask
    loaded = timing_resolver->GetLastLoadedContext();   // should be 1
    CHECK_EQUAL (loaded, 1);
    current = timing_resolver->GetCurrentFlowNodeContext(); // should be 0
    CHECK_EQUAL (current, 0);
    CHECK (loaded != current);    
    psetup_obj->LoadTiming();                           // updates context
    //
    // setup spec / mask for test 1
    CHECK_EQUAL (test3->NumFlowNodes(), 1);
    test3->GetFlowNode(0)->ExecSpec();
    CHECK (!timing_resolver->ContextHasChanged());      // context not changed because only DC mask changed
    loaded = timing_resolver->GetLastLoadedContext();   // should be 0
    CHECK_EQUAL (loaded, 0);
    current = timing_resolver->GetCurrentFlowNodeContext(); // should be 0
    CHECK_EQUAL (current, 0);
    CHECK (loaded == current);    
    psetup_obj->LoadTiming();                           // updates context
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
  CompilePatterns("tc_context.una", "D96");
  return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc_context.una", PresetupPattern, SetupForTests);

