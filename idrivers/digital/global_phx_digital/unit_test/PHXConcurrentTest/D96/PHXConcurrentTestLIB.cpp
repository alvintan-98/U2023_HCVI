
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      PHXConcurrentTestLIB.cpp
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RUNTIMEDATA_HXX
#endif

// #include <hwp.h>
#include <EVO_CTest.hxx>
#include <UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>

using namespace std;

#define DO_LOG
#ifdef DO_LOG
    #define PrintMsg(x) PrintMessage(x)
#else
    #define PrintMsg(x)
#endif

void PrintMessage(string msg)
{
    cout << msg << endl;
}

// Positive Test, No Errors... 
TEST(CTest_SimpleTest2_Serial_Test)
{    
    PrintMsg( "Start of TEST(CTest_SimpleTest2_Serial)" );
    BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_SimpleTest2_Serial", EV_CTEST);
    EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
    CHECK(ctestFN != NULL);   
    ctestFN->Execute();
    PrintMsg( "End  of TEST(CTest_SimpleTest2_Serial)" );
}
TEST(CTest_SimpleTest2_Mixed_Test)
{    
    PrintMsg( "Start of TEST(CTest_SimpleTest2_Mixed)" );
    BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_SimpleTest2_Mixed", EV_CTEST);
    EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
    CHECK(ctestFN != NULL);   
    ctestFN->Execute();
    PrintMsg( "End  of TEST(CTest_SimpleTest2_Mixed)" );
}
// Negative Test, Static Validation... 
TEST(CTest_SimpleTest2_Static_Test)
{    
    PrintMsg( "Start of TEST(CTest_SimpleTest2_Static)" );
    BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_SimpleTest2_Static", EV_CTEST);
    EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
    CHECK(ctestFN != NULL);
    ctestFN->Execute();
    PrintMsg( "End  of TEST(CTest_SimpleTest2_Static)" );
}
/* This test throws Fatal Error which Unit Test infrastructure does not handle.
   Diana is looking into this issues.  We can enable this test later.
// Negative Test, Dynamic Validation... 
TEST(CTest_SimpleTest2_Dynamic_Test)
{    
    PrintMsg( "Start of TEST(CTest_SimpleTest2_Dynamic)" );
    BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_SimpleTest2_Dynamic", EV_CTEST);
    EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
    CHECK(ctestFN != NULL);
    ctestFN->Execute();
    PrintMsg( "End  of TEST(CTest_SimpleTest2_Dynamic)" );
}
*/

TEST(PinConflict)
{
    // create a new ctest group
    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_CTESTGROUP, "CTest_PinConflict");
    CHECK(flownode);
    flownode->CreateCTestGroup();
    EVO_CTest *ctest = flownode->GetCTestGroupExecObj();
    CHECK(ctest);

    // add a new section and execute
    int section = ctest->AddSection("SecA");
    ctest->AddTestToSection(section, "SecA_SimpleTest2");
    ctest->ResyncExecuteTable(false);
    flownode->Execute();  //=> no error

    // add another section causing a pin conflict
    section = ctest->AddSection("SecB");
    ctest->AddTestToSection(section, "SecB_SimpleTest2_Static");
    ctest->ResyncExecuteTable(false);
    flownode->Execute();  //=> gets conflict error

    // resolve the error by removing the added section
    ctest->RemoveSection(section);
    ctest->ResyncExecuteTable(false);
    flownode->Execute();  //=> no error

    // add back the section with a test group causing a pin conflict
    section = ctest->AddSection("SecB");
    ctest->AddTestToSection(section, "SecB_SimpleTest2_Static");
    ctest->ResyncExecuteTable(false);
    flownode->Execute();  //=> gets conflict error

    // resolve the error by removing the added test group
    int testIdx = 0;
    ctest->RemoveTestFromSection(section, testIdx);
    ctest->ResyncExecuteTable(false);
    flownode->Execute();  //=> no error

    // add back the error test group
    ctest->AddTestToSection(section, "SecB_SimpleTest2_Static");
    ctest->ResyncExecuteTable(false);
    flownode->Execute();  //=> gets conflict error

    // resolve the error by replacing with a good entry object
    EVO_Test *test  = ctest->GetTest(section, testIdx); CHECK(test);
    int       entry = 1;
    CHECK_EQUAL("SecB_Seq2_Error",   test->GetSetupObjectName(EVT_ON_ENTRY, entry));
    CHECK      (test->DelSetupObject(EVT_ON_ENTRY, entry));
    CHECK      (test->PutSetupObject(EVT_ON_ENTRY, "SecB_Seq2_NoError", EV_PAT_SETUP, entry));
    CHECK_EQUAL("SecB_Seq2_NoError", test->GetSetupObjectName(EVT_ON_ENTRY, entry));
    ctest->ResyncExecuteTable(false);
    EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE);
    EVO_Flow::UpdatePWT();
    flownode->Execute();  //=> no error
}

