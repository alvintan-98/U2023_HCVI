////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "EVO_CTest.hxx"
#include "UTL_MidData.h"

#include "dlfcn.h"
#include <UTL_UTest.h>
#include <RunTimeData.hxx>



TEST(ExecuteCTest)
{
  BaseSymbol *ctestBS = TR_FindDisplaySymbol("CTest_1", EV_CTEST);
  EVO_FlowNode *ctestFN = (EVO_FlowNode*)ctestBS;
  CHECK(ctestFN != NULL);

  ctestFN->Execute();

  // Check the output values to make sure they correspond to what they should if the
  // spec's category and mask are getting setup properly
  // Note that I can't look at the inputs at this point because their values now will 
  // be from the last cat/mask exec'd.  But the outputs are based on what the input
  // values were at the time of that execution.

  // The input values that drive these output should come from 
  // DianaSpec, Cat1, DianaMask which is the Typ column
  Expr expr("UTestForCTest1.Block_0.MyFloat2");
  CHECK_EQUAL("21", expr.GetValue(NATURAL_FORMAT));
  expr.Change("UTestForCTest1.Block_1.MyFloat2");
  CHECK_EQUAL("420", expr.GetValue(NATURAL_FORMAT));

  // The input values that drive these output should come from 
  // DianaSpec, Cat2, DianaMask2 which is the Max column
  expr.Change("UTestForCTest2.Block_0.MyFloat2");
  CHECK_EQUAL("54", expr.GetValue(NATURAL_FORMAT));
  expr.Change("UTestForCTest2.Block2.MyFloat2");
  CHECK_EQUAL("650", expr.GetValue(NATURAL_FORMAT));

  // The input values that drive these output should come from 
  // DianaSpec2, Cat2, DianaMask3 which is the Typ column
  expr.Change("UTestForCTest3.Block1.MyFloat2");
  CHECK_EQUAL("420", expr.GetValue(NATURAL_FORMAT));

  // now make sure the output parameter from the the first entry FunctionCall in the
  // CTest has the value of 1 -- it's input value should be coming from DianaSpec,
  // DianaMask, cat1 if the cat/mask for the first test in each section were exec'd
  // before its entry objects were exec'd
  Expr *entryExpr = new (BASE_SHMINFO) Expr("EntryFunc0.outVal");
  CHECK_EQUAL("1", entryExpr->GetValue(NATURAL_FORMAT));

  // the first run always has the right thing, executing the test again will leave
  // cat2 active and the input value will be -1 if the cat/mask of the first tests
  // were not exec'd
  ctestFN->Execute();
  CHECK_EQUAL("1", entryExpr->GetValue(NATURAL_FORMAT));
}



TEST(breakpoints)
{
    // add breakpoints in utest and block and verify they end up in the 
    // correct UTL_BreakpointSet
    const char* block1_name = "breakBlock1";
    const char* block2_name = "breakBlock2";
    const int blk1_bb_cnt = 4;
    const int blk2_bb_cnt = 4;
    const int test_bb_cnt = 4;
    const int glob_bb_cnt = 4;
    const char blk1_bb_names[blk1_bb_cnt][10] = {"b1break1","b1break2","b1break3","b1break4"};
    const char blk2_bb_names[blk2_bb_cnt][10] = {"b2break1","b2break2","b2break3","b2break4"};
    const char test_bb_names[test_bb_cnt][10] = {"t1break1","t1break2","t1break3","t1break4"};
    const char glob_bb_names[glob_bb_cnt][10] = {"GBreak1","GBbreak2","GBbreak3","b1break4"};

    EVO_FlowNode *flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "breakUTest");  
    flownode->CreateTestGroup();

    UTL_UTest *utest = TR_FindTestGroupUTest("breakUTest");
    UUT_Block *ublock1 = utest->AppendBlock();
    UUT_Block *ublock2 = utest->AppendBlock();
    ublock1->SetTitle(block1_name);
    ublock2->SetTitle (block2_name);
    CHECK(ublock1->GetParent() == utest);
    CHECK_EQUAL(ublock1->GetTitle(), block1_name);
    CHECK(ublock2->GetParent() == utest);
    CHECK_EQUAL(ublock2->GetTitle(), block2_name);
 
    flownode->SyncMethodsToShared();
    ev_RunTime.RegisterFlowNode(flownode);
   
    // Add breakpoints to each block and test
    for (int ii=0; ii<blk1_bb_cnt; ii++) {
	ublock1->AddNewBreakpoint(blk1_bb_names[ii]);
    }
    int num_blocks = utest->GetNumBlocks();
    CHECK_EQUAL (3, num_blocks); // dummy block is added to each test autmatically so account for it.
    bool blk_ok = utest->ValidBlockIndex(1);
    CHECK(blk_ok == true);
    for (int ii=0; ii<blk2_bb_cnt; ii++) {
	utest->AddNewBlockBreakpoint(1, blk2_bb_names[ii]);
    }
    for (int ii=0; ii<test_bb_cnt; ii++) {
	utest->AddNewBreakpoint(test_bb_names[ii]);
    }

    // Create a CTest flownode and a CTest object.
    EVO_FlowNode *ctfn = new(BASE_SHMINFO) EVO_FlowNode(EV_CTESTGROUP, "breakCTest");
    ctfn->CreateCTestGroup();
    EVO_CTest *ctest = ctfn->GetCTestGroupExecObj();
    CHECK(ctest != NULL);

    ctest->InsertSectionCellCol(0, "sec0");	
    ctest->InsertSectionCellRow(1, 0, "breakUTest");

    // Check the breakpointlist of the ctest
    // The breakpoint APIs are tested under the UTest unit_test
    // This test just verifies that utest breakpoints are transferred to the CTest.
    UTL_BreakpointList test_blist = ctest->GetBreakpointList();
    CHECK_EQUAL (blk1_bb_cnt+blk2_bb_cnt+test_bb_cnt, test_blist.size());
    int xx=0, yy=0, zz=0;
    int jj=0;
    for(UTL_BreakpointList::const_iterator iter = test_blist.begin(); iter != test_blist.end(); iter++) {
	//fprintf(stdout, "Name=%s\n",iter->name.c_str()); 
	//fprintf(stdout, "Name=%s\n",iter->GetFullName()); 
	if (jj < blk1_bb_cnt) {
	  CHECK_EQUAL (iter->name.c_str(), blk1_bb_names[xx++]);  
	}
	else if (jj < (blk1_bb_cnt + blk2_bb_cnt)) {
	    CHECK_EQUAL (iter->name.c_str(), blk2_bb_names[yy++]);
	}
	else {
	    CHECK_EQUAL (iter->name.c_str(), test_bb_names[zz++]);
	}
	jj++;
    }
}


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
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("CTest.una", init);
