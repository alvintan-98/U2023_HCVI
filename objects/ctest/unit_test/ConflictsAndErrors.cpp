// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: CTestConflicts.cpp
// Created: Apr 09, 2012
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <EVO_CTest.hxx>
#include <UTL_UTest.h>
#include <UTL_BaseMid.h>


/////////////////////////////////////////////////////////////////////////////////
//
//   Test general errors
//
TEST(SectionAndTestInsertionErrors)
{
  printf("\n\nBegin SectionAndTestInsertionErrors\n\n");

  EVO_FlowNode *ctfn = new(BASE_SHMINFO) EVO_FlowNode(EV_CTESTGROUP, "NewCTest");  
  ctfn->CreateCTestGroup();
  EVO_CTest *ctest = ctfn->GetCTestGroupExecObj();
  CHECK(ctest != NULL);

  int secIndex = ctest->AddSection("S1");
  CHECK_EQUAL(0, secIndex);	
  secIndex = ctest->AddSection("S2");	
  CHECK_EQUAL(1, secIndex);	

  // expect error - duplicate section name
  secIndex = ctest->AddSection("S1");	
  CHECK_EQUAL(-1, secIndex);

  ctest->AddTestToSection(0, "UTestForCTest1");
  ctest->AddTestToSection(1, "UTestForCTest2");

  // expect error -- duplicate test -- error is in .err file
  ctest->AddTestToSection(0, "UTestForCTest2");

  // expect error -- empty test object  -- error is in .err file
  EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "NewUTest");  
  flownode->CreateTestGroup();

  ctest->AddTestToSection(0, "NewUTest");

  // expect error - bad number of phases -- error is in .err file
  UTL_UTest *utest = TR_FindTestGroupUTest("NewUTest");
  UUT_Block *ublock = utest->AppendBlock();
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("BadPhases", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  ublock->PutExecObject(*myMethod);
  ctest->AddTestToSection(0, "NewUTest");

  printf("\n\nEnd SectionAndTestInsertionErrors\n\n");
}


TEST(BadSectionName)
{
  printf("\n\nBegin BadSectionName\n\n");

  EVO_FlowNode *fnode = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("CTest_1", EV_CTEST));
  CHECK(fnode);
  EVO_CTest    *ctest = static_cast<EVO_CTest *>(fnode->GetCTestGroupExecObj());
  CHECK(ctest);

  ctest->AddSection(" NewName"); // invalid name error

  printf("\n\nEnd BadSectionName\n\n");
}


TEST(BadExecRowMoves)
{
  printf("\n\nBegin BadExecRowMoves\n\n");

  EVO_CTest *ctest =  TR_FindTestGroupCTest("CTest_1"); 
  CHECK(ctest != NULL);

  if (ctest != NULL) {
    EV_String errMsg;

    // try to move rows 4 and 5 (first two rows for UTestForCTest2 in section 0)
    // before row 2 (first row of Block_1 in UTestForCTest1 in section 0)
    bool moveStatus = ctest->IsExecMovableBefore(4, 2, 3, true, &errMsg);
    CHECK_EQUAL(false, moveStatus);

    const char *expectedMsg = "Attempt to move rows 5 - 6 before row 4 is invalid: Rows may not be moved across tests in the same section.";
    CHECK_EQUAL(expectedMsg, errMsg.getString());


    // try to move row 3 (last row of Block_1 in UTestForCTest1 in section 0)
    // after row 5 (last row of Block_0 in UTestForCTest2 in section 0)
    moveStatus = ctest->IsExecMovableAfter(3, 1, 5, true, &errMsg);
    CHECK_EQUAL(false, moveStatus);
    expectedMsg = "Attempt to move rows 4 - 4 after row 6 is invalid: Rows may not be moved across tests in the same section.";
    CHECK_EQUAL(expectedMsg, errMsg.getString());
  }

  printf("\n\nEnd BadExecRowMoves\n\n");
}


/////////////////////////////////////////////////////////////////////////////////
//
//   Test conflicts
//

// so I can access private status functions
EV_String conflictErrMsg;
EVCT_Status::State whichConflict;
void EVO_CTest::Test()
{
  switch (whichConflict) {
  case EVCT_Status::SPEC_CONFLICT:
    CheckForSpecConflict(true, &conflictErrMsg);
    break;
  case EVCT_Status::OUT_OF_SYNC:
    CheckForNeedsResync(true, &conflictErrMsg);
    break;
  }
}


TEST(SpecConflict)
{
  printf("\n\nBegin SpecConflict\n\n");

  BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTestWithCatConflict", EV_CTEST);
  EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
  CHECK(ctestFN != NULL);

  // This should produce a spec conflict because of non-matching categories across
  // the sections.  The error message only says the test has an invalid setup and
  // refers to the previous advisory messages for details, and the unit test
  // framework filters out the advisories. But I added API so I can retrieve the
  // message -- this is checked below.
  ctestFN->Execute();

  EVO_CTest *ctest = ctestFN->GetCTestGroupExecObj();
  CHECK(ctest != NULL);

  EVCT_Status::State state;
  if (ctest != NULL) 
    state = ctest->GetState();
  CHECK_EQUAL(EVCT_Status::SPEC_CONFLICT, state);

  // Write Test() so it can call the private conflict checkers
  whichConflict = EVCT_Status::SPEC_CONFLICT;
  ctest->Test();
  const char* expectedMsg = 
    "Concurrent Test, CTestWithCatConflict, has the following spec conflicts:\n"
    "Spec DianaSpec is used in TestGroups across sections,\n"
    "so all mask and category selections for it must be the same.\n"
    "Its category selection in TestGroup UTest1ForCTest2 is category Cat1,\n"
    "but its category selection in TestGroup UTest2ForCTest2 is category Cat2.\n"
    "Its category selection in TestGroup UTest1ForCTest2 is category Cat1,\n"
    "but its category selection in TestGroup UTest3ForCTest2 is category Cat2.\n";
  CHECK_EQUAL(expectedMsg, conflictErrMsg.getString());

  ctestBS = TR_FindDisplaySymbol("CTestWithMaskConflict", EV_CTEST);
  ctestFN = (EVO_FlowNode*)ctestBS;
  CHECK(ctestFN != NULL);

  // This should produce a spec conflict because of non-matching masks across
  // the sections.  Same issue with error message as with non-matching categories
  // across the sections.  But I added API so I can retrieve the message -- this is
  // checked below. 
  ctestFN->Execute();

  ctest = ctestFN->GetCTestGroupExecObj();
  CHECK(ctest != NULL);

  EVCT_Status::State state2;
  if (ctest != NULL) 
    state2 = ctest->GetState();
  CHECK_EQUAL(EVCT_Status::SPEC_CONFLICT, state2);

  ctest->Test();
  expectedMsg = 
    "Concurrent Test, CTestWithMaskConflict, has the following spec conflicts:\n"
    "Spec DianaSpec is used in TestGroups across sections.\n"
    "so all mask and category selections for it must be the same.\n"
    "It is masked with DianaMask in TestGroup UTest1ForCTest3,\n"
    "and is also masked with DianaMask2 in TestGroup UTest3ForCTest3\n"
    "It is masked with DianaMask1 in TestGroup UTest2ForCTest3,\n"
    "and is also masked with DianaMask2 in TestGroup UTest3ForCTest3\n";
  CHECK_EQUAL(expectedMsg, conflictErrMsg.getString());

  printf("\n\nEnd SpecConflict\n\n");
}


TEST(RemoveAndAddTestGroup) 
{
  printf("\n\nBegin RemoveAndAddTestGroup\n\n");

  EVO_CTest *ctest =  TR_FindTestGroupCTest("CTest_1"); 
  CHECK(ctest != NULL);

  BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_1", EV_CTEST);
  EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
  CHECK(ctestFN != NULL);

  if (ctest != NULL  &&  ctestFN != NULL) {
    int numTestsInSection0 = ctest->GetNumTestsInSection(0);
    CHECK_EQUAL(2, numTestsInSection0);

    int numExecEntries = ctest->GetNumExecEntries();
    CHECK_EQUAL(10, numExecEntries);

    // Remove second test from first section
    ctest->RemoveTestFromSection(0, 1);
    numTestsInSection0 = ctest->GetNumTestsInSection(0);
    CHECK_EQUAL(1, numTestsInSection0);

    // We should be out-of-sync and the exec entries should be removed
    CHECK_EQUAL(EVCT_Status::OUT_OF_SYNC, ctest->GetState());
    numExecEntries = ctest->GetNumExecEntries();
    CHECK_EQUAL(6, numExecEntries);

    // Now try to execute it 
    // Even though our status was changed to out-of-sync we will find the exec
    // entries in sync because we removed the test's entries so this will pass and
    // return the state to Good
    ctestFN->Execute();
    Expr *result = ctest->GetResultPtr();
    CHECK_EQUAL("TM_RESULT:TM_PASS", result->GetValue(NATURAL_FORMAT));
    CHECK_EQUAL(EVCT_Status::GOOD, ctest->GetState());

    // Add the test back, and now it should not execute because there are no entries
    // for it in the exec table
    ctest->AddTestToSection(0, "UTestForCTest2");
    CHECK_EQUAL(EVCT_Status::OUT_OF_SYNC, ctest->GetState());
    ctestFN->Execute();
    CHECK_EQUAL("TM_RESULT:TM_PARAM_FAIL", result->GetValue(NATURAL_FORMAT));

    // Get the error message.  Test() can call the private conflict checkers
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();
    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CTest_1\" is \"Out Of Sync\".\n"
      "TestGroup UTestForCTest2 does not have any entries in the ExecutionTable.\n"
      "It has probably been added to the ConcurrentTestGroup since it was last resynced.\n";
    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    // Now resync and exec again
    ctest->ResyncExecuteTable();
    CHECK_EQUAL(EVCT_Status::GOOD, ctest->GetState());
    ctestFN->Execute();
    CHECK_EQUAL("TM_RESULT:TM_PASS", result->GetValue(NATURAL_FORMAT));


    //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());

  }

  printf("\n\nEnd RemoveAndAddTestGroup\n\n");
}


TEST(AddAndRemoveBlocks) 
{
  printf("\n\nBegin AddAndRemoveBlocks\n\n");

  EVO_CTest *ctest =  TR_FindTestGroupCTest("CTest_1"); 
  CHECK(ctest != NULL);

  UTL_UTest *utest =  TR_FindTestGroupUTest("UTestForCTest1");
  CHECK(utest != NULL);

  if (ctest != NULL  && utest != NULL) {
    utest->AppendBlock();

    // The ctest should be out-of-sync
    CHECK_EQUAL(EVCT_Status::OUT_OF_SYNC, ctest->GetState());

    // Get the error message.  Test() can call the private conflict checkers
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();

    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CTest_1\" is \"Out Of Sync\".\n"
      "There are no entries for Block Block3 in TestGroup UTestForCTest1.\n"
      "This block was probably added since the last resync.\n";
    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_1", EV_CTEST);
    EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
    CHECK(ctestFN != NULL);
    if (ctestFN != NULL) {
      // Execute it, and see that it failed
      ctestFN->Execute();
      Expr *result = ctest->GetResultPtr();
      CHECK_EQUAL("TM_RESULT:TM_PARAM_FAIL", result->GetValue(NATURAL_FORMAT));

      // Now Resync and status should go to Good and execution should succeed
      ctest->ResyncExecuteTable();
      CHECK_EQUAL(EVCT_Status::GOOD, ctest->GetState());
      ctestFN->Execute();
      CHECK_EQUAL("TM_RESULT:TM_PASS", result->GetValue(NATURAL_FORMAT));

      // Now remove the block and it should be out-of-sync again
      utest->DeleteBlock(2);
      CHECK_EQUAL(EVCT_Status::OUT_OF_SYNC, ctest->GetState());

      // Get the error message.  Test() can call the private conflict checkers
      whichConflict = EVCT_Status::OUT_OF_SYNC;
      ctest->Test();
      expectedErrMsg = "ConcurrentTestGroup \"CTest_1\" is \"Out Of Sync\".\n"
        "TestGroup UTestForCTest1 contains execution entry for phase 0\n"
        "of block Block3, but that TestGroup has no block named Block3.\n";
      CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

      // Execute, see it fail, resync and see it pass
      ctestFN->Execute();
      CHECK_EQUAL("TM_RESULT:TM_PARAM_FAIL", result->GetValue(NATURAL_FORMAT));
      ctest->ResyncExecuteTable();
      CHECK_EQUAL(EVCT_Status::GOOD, ctest->GetState());
      ctestFN->Execute();
      CHECK_EQUAL("TM_RESULT:TM_PASS", result->GetValue(NATURAL_FORMAT));


      //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());
    }
  }

  printf("\n\nEnd AddAndRemoveBlocks\n\n");
}



TEST(BadExecTableOrder)
{
  printf("\n\nBegin BadExecTableOrder\n\n");

  EVO_CTest *ctest =  TR_FindTestGroupCTest("CT_Test2After1HasEntryBefore1");
  CHECK(ctest != NULL);

  if (ctest != NULL) {
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();
    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CT_Test2After1HasEntryBefore1\" is \"Out Of Sync\".\n"
      "TestGroup UTestForCTest2 is after TestGroup UTestForCTest1 in Section Section1,\n"
      "but it has an entry in the ExectionTable\n"
      "that is before the first entry for TestGroup UTestForCTest1.\n"
      "The TestGroups in that Section of the ConcurrentTestGroup\n"
      "have probably been reordered since it was last resynced.\n"
      "TestGroup UTestForCTest1 is before TestGroup UTestForCTest2 in Section Section1,\n"
      "but it has an entry in the ExectionTable\n"
      "that is after the first entry for TestGroup UTestForCTest2.\n"
      "The TestGroups in that Section of the ConcurrentTestGroup\n"
      "have probably been reordered since it was last resynced.\n";

    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());
  }

  ctest =  TR_FindTestGroupCTest("CT_Test1Before2HasEntryAfter2");
  CHECK(ctest != NULL);

  if (ctest != NULL) {
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();
    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CT_Test1Before2HasEntryAfter2\" is \"Out Of Sync\".\n"
      "TestGroup UTestForCTest1 is before TestGroup UTestForCTest2 in Section Section1,\n"
      "but it has an entry in the ExectionTable\n"
      "that is after the first entry for TestGroup UTestForCTest2.\n"
      "The TestGroups in that Section of the ConcurrentTestGroup\n"
      "have probably been reordered since it was last resynced.\n";

    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());
  }

  ctest =  TR_FindTestGroupCTest("CT_TG_BlocksOutOfOrder");
  CHECK(ctest != NULL);

  if (ctest != NULL) {
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();
    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CT_TG_BlocksOutOfOrder\" is \"Out Of Sync\".\n"
      "TestGroup UTestForCTest2 has an entry in the ExectionTable for its block named Block2\n"
      "that is after the entry for its block named Block_0.\n"
      "But block Block_0 is before block Block2 in the TestGroup.\n"
      "The blocks have probably been reordered since\n"
      "the ConcurrentTestGroup was last resynced.\n";

    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());
  }

  ctest =  TR_FindTestGroupCTest("CT_PhasesOutOfOrder");
  CHECK(ctest != NULL);

  if (ctest != NULL) {
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();
    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CT_PhasesOutOfOrder\" is \"Out Of Sync\".\n"
      "The first execution entry for Block Block_1 in TestGroup UTestForCTest1 should "
      "have phase number 1, but it specifies phase number 3.\n";
    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());
  }

  printf("\n\nEnd BadExecTableOrder\n\n");
}

// NOTE: This test removes all the blocks from UTestForCTest1
// So if more tests are added that need that add them before this test
TEST(ResyncAndExecEmptyTestErrors)
{
  printf("\n\nBegin ResyncAndExecEmptyTestErrors\n\n");

  EVO_CTest *ctest =  TR_FindTestGroupCTest("CTest_1"); 
  CHECK(ctest != NULL);

  BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_1", EV_CTEST);
  EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
  CHECK(ctestFN != NULL);

  UTL_UTest *utest =  TR_FindTestGroupUTest("UTestForCTest1");
  CHECK(utest != NULL);

  if (ctest != NULL  &&  ctestFN != NULL  &&  utest != NULL) {

    // make sure we are in a good state 
    ctestFN->Execute();
    Expr *result = ctest->GetResultPtr();
    CHECK_EQUAL("TM_RESULT:TM_PASS", result->GetValue(NATURAL_FORMAT));
    CHECK_EQUAL(EVCT_Status::GOOD, ctest->GetState());

    // Remove all the blocks from UTestForCTest1
    utest->DeleteBlock(1);
    utest->DeleteBlock(0);

    // Try to resync and get error - error is in .err file
    ctest->ResyncExecuteTable(false);

    // Now check needs resync and get the empty test error
    // Get the error message.  Test() can call the private conflict checkers
    whichConflict = EVCT_Status::OUT_OF_SYNC;
    ctest->Test();
    const char *expectedErrMsg = 
      "ConcurrentTestGroup \"CTest_1\" is \"Out Of Sync\".\n"
      "TestGroup UTestForCTest1 does not contain any blocks.\n"
      "To clear this conflict you must either remove the empty TestGroup "
      "from the ConcurrentTestGroup or add one or more blocks to it.\n";
    CHECK_EQUAL(expectedErrMsg, conflictErrMsg.getString());

    //printf("\n\n\n%s\n\n\n", conflictErrMsg.getString());

    // Now try to execute it and it should fail and still be OutOfSync
    ctestFN->Execute();
    result = ctest->GetResultPtr();
    CHECK_EQUAL("TM_RESULT:TM_PARAM_FAIL", result->GetValue(NATURAL_FORMAT));
    CHECK_EQUAL(EVCT_Status::OUT_OF_SYNC, ctest->GetState());

  }

  printf("\n\nEnd ResyncAndExecEmptyTestErrors\n\n");
}


// NOTE: The test above, ResyncAndExecEmptyTestErrors, removes all the blocks from
// UTestForCTest1.  So if more tests are added that need that add them before that test



#include "dlfcn.h"
bool init()
{
  // load my .un.so
  const char *unso = "./libCTestLib.un.so";
  void *uptr = dlopen(unso, RTLD_NOW);
  if (!uptr) {
    std::cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << std::endl;
    return false;
  }

  if (!UTL_MidData::InstallTableIntoSharedMemory()) {
    std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
const char *UnaFiles[] = { "CTest.una", "CTestConflicts.una", NULL };
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP(UnaFiles, init);
