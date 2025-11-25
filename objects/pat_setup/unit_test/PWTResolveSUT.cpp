////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Pete Reiter
// Module:  PWTResolveEUT.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <dlfcn.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxSutMacros.h>
#include "PWTResolver.h"

// ***************************************************************************** 
TEST(PWTResolveMain)
{
    extern bool LtxUnitTestProgram;                     \
    void doExecuteProgramLoad(); // in Ghost.cxx

    EVO_Flow *mainFlow = dynamic_cast<EVO_Flow *>(TR_FindSymbol("FlowMain"));
    EVO_PatSetup *patSetupOnStart = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MPSA", EV_PAT_SETUP));        // a patsetup object in the onstart flow
    EVO_PatSetup *patSetupOnLoad = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MPSA_Inherit", EV_PAT_SETUP)); // a patsetup object in the onload flow
    EVO_SubFlow *subFlow = dynamic_cast<EVO_SubFlow*>(TR_FindSymbol("PWTFlow_OnStart__0", EV_SUBFLOW)); 
    CHECK(patSetupOnStart != NULL);
    if (!patSetupOnStart) return;
    CHECK(patSetupOnLoad != NULL);
    if (!patSetupOnLoad) return;
    CHECK(subFlow != NULL);
    if (!subFlow) return;

    CHECK(mainFlow != NULL);
    if (!mainFlow) return;
    //
    // Fresh program load, everything is dirty
    CHECK_EQUAL (EVG_PWT_CHANGE, EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE)); // global flag is dirty
    CHECK_EQUAL (patSetupOnStart->GetPWTResolverTransactionTracker()->IsCurrent(), false); // patsetup not up to date with latest PWTResolve
    CHECK_EQUAL (patSetupOnLoad->GetPWTResolverTransactionTracker()->IsCurrent(), false); // patsetup not up to date with latest PWTResolve
    //
    // execute the onload flow. This will do a PWTResolve only on the onload flow
    doExecuteProgramLoad(); // will execute the OnLoad flow
    CHECK_EQUAL (EVG_PWT_CHANGE, EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE)); // since the PWTResolve context changes from OnLoad to OnStart, 
                                                                             //the global flag is marked dirty
    CHECK_EQUAL (patSetupOnStart->GetPWTResolverTransactionTracker()->IsCurrent(), false); // the patsetup from OnStart flow is still dirty
    CHECK_EQUAL (patSetupOnLoad->GetPWTResolverTransactionTracker()->IsCurrent(), true);   // the patsetup from the OnLoad flow is resolved
    //
    // Now execute the main flow, this will PWTResolve the OnStart flow
    mainFlow->Execute();  // will execute the OnStart flow
    CHECK_EQUAL (FALSE, EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE));                       // PWTResolve is now clean for the OnStartFlow
    CHECK_EQUAL (patSetupOnStart->GetPWTResolverTransactionTracker()->IsCurrent(), true); // the patsetup from the OnStart flow is now clean
    CHECK_EQUAL (patSetupOnLoad->GetPWTResolverTransactionTracker()->IsCurrent(), true); // the patsetup from the OnLoad flow is clean as well
    // 
    // Modify the start point, this will mark PWT dirty
    int startState = subFlow->GetStartState();
    subFlow->SetStartState(startState); // just rewrite the same value, it still flags it dirty
    CHECK_EQUAL (EVG_PWT_CHANGE, EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE)); // PWT is now dirty
    // Execute the OnStart flow, this will call PWTResolve
    mainFlow->Execute();                                            // will execute the OnStart flow
    CHECK_EQUAL (FALSE, EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE)); // PWTResolve is now clean for the OnStartFlow
}

TEST(PWTResolveErrorHandling)
{
    EVO_Flow *mainFlow = dynamic_cast<EVO_Flow *>(TR_FindSymbol("FlowMain"));
    EVO_PatSetup *patSetupOnStart = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MPSA", EV_PAT_SETUP));        // a patsetup object in the onstart flow
    CHECK(patSetupOnStart != NULL);
    if (!patSetupOnStart) return;

    CHECK(mainFlow != NULL);
    if (!mainFlow) return;
    //
    // Create an error condition in the WFCompiler
    patSetupOnStart->SetPinModesRowCell (0, 0, EV_PM_DRIVE, "Drv:NoSuchPinMode");
    //
    // Execute the OnStart flow
    mainFlow->Execute();  

    CHECK(PWTResolver::GetPWTResolverStatus() == false);
    //
    // Fix the error condition
    patSetupOnStart->SetPinModesRowCell (0, 0, EV_PM_DRIVE, "Drv:Pattern");
    //
    // Execute the OnStart flow
    mainFlow->Execute();  // will execute the OnStart flow, it passes

    CHECK(PWTResolver::GetPWTResolverStatus() == true);
}


bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    UTL_GateModelDriverCalls(true); // This shuts off the Model Interface at UTLModelInterface.cpp so no driver WFCompilers are called.
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("PWTResolveSUT.una", "D96");
    return true;
}


// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PWTResolveSUT.una", PresetupPattern, SetupForTests);

