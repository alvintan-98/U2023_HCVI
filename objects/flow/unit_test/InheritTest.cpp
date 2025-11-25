////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include <UNO_TestGroup.hxx>
#include <UTL_BaseMid.h>
#include <object_load.hxx>
#include <dlfcn.h>

using namespace std;

namespace {
  UNO_TestGroup *testGrp1 = 0;
  UNO_TestGroup *testGrp2 = 0;
  UNO_TestGroup *testGrp3 = 0;
  UNO_TestGroup *testGrp4 = 0;
}

//-----------------------------------------------------------------------------
TEST(LoadUTest2)
{
  CHECK_EQUAL(false,        testGrp1->IsInherited());
  CHECK_EQUAL(true,         testGrp1->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(true,         testGrp1->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(true,         testGrp1->IsLocal(EVT_MASK));
  CHECK_EQUAL(true,         testGrp1->IsPortDefinitionLocal());
  CHECK_EQUAL(true,         testGrp1->IsAllBlocksLocal());
  CHECK_EQUAL(true,         testGrp1->IsGlobalResultLocal());
  
  // inherits from me
  UNO_TestGroup *from = testGrp2->GetInheritsFrom();
  CHECK_EQUAL(testGrp1,     from);
  CHECK_EQUAL(1,            from->NumInheritsFromMe());
  CHECK_EQUAL(testGrp2,     from->GetInheritsFromMe(0));
  CHECK_EQUAL(1,            testGrp2->NumInheritsFromMe());
  CHECK_EQUAL(testGrp3,     testGrp2->GetInheritsFromMe(0));

  CHECK_EQUAL(true,         testGrp2->IsInherited());
  CHECK_EQUAL(true,         testGrp2->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(false,        testGrp2->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(false,        testGrp2->IsLocal(EVT_MASK));
  CHECK_EQUAL(false,        testGrp2->IsPortDefinitionLocal());
  CHECK_EQUAL(false,        testGrp2->IsAllBlocksLocal());
  CHECK_EQUAL(false,        testGrp2->IsGlobalResultLocal());

  // test blocks
  UTL_UTest *utest2 = testGrp2->GetTestGroupExecObj(); CHECK(utest2);
  CHECK_EQUAL(2,            utest2->GetNumBlocks(false));
  CHECK_EQUAL(false,        utest2->GetBlock(0)->HasAnyLocalExpr());
  CHECK_EQUAL(true,         utest2->GetBlock(1)->HasAnyLocalExpr());

  // setup objects
  CHECK_EQUAL(1,            utest2->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(1,            utest2->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL(0,            utest2->GetNumOfSetupObjects(EVT_MASK));
  CHECK_EQUAL("EntryFunc2", utest2->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("ExitFunc1",  utest2->GetSetupObjectName(EVT_ON_EXIT, 0));

  // results processing objects
  // We already made sure there are two blocks above, so no need to bounds
  // check index 1 here.
  UUT_Block *block1 = utest2->GetBlock(1);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(false,        rp->IsLocal());

  // global result
  Expr *globalRes = utest2->GetGlobalResultExpr();
  CHECK(globalRes && globalRes->IsInherited() && !globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2, utest2->GetNumOfPortExprs());
  Expr *port0 = utest2->GetPortPtr(0);
  Expr *port1 = utest2->GetPortPtr(1);
  CHECK(port0 && port0->IsInherited() && !port0->IsValueLocal());
  CHECK(port1 && port1->IsInherited() &&  port1->IsValueLocal());

  // port action
  CHECK_EQUAL(1, utest2->GetNumOfPortActions());
  Expr *portAct0 = utest2->GetPortActionPtr(0);
  CHECK(portAct0 && portAct0->IsInherited() && !portAct0->IsValueLocal());
}

//-----------------------------------------------------------------------------
TEST(LoadUTest3)
{
  CHECK_EQUAL(true,         testGrp3->IsInherited());
  CHECK_EQUAL(false,        testGrp3->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(false,        testGrp3->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(false,        testGrp3->IsLocal(EVT_MASK));
  CHECK_EQUAL(false,        testGrp3->IsPortDefinitionLocal());
  CHECK_EQUAL(false,        testGrp3->IsAllBlocksLocal());
  CHECK_EQUAL(false,        testGrp3->IsGlobalResultLocal());
  
  // inherits from me
  UNO_TestGroup *from = testGrp3->GetInheritsFrom();
  CHECK_EQUAL(testGrp2,     from);
  CHECK_EQUAL(1,            from->NumInheritsFromMe());
  CHECK_EQUAL(testGrp3,     from->GetInheritsFromMe(0));

  // test blocks
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);
  CHECK_EQUAL(2,            utest3->GetNumBlocks(false));
  CHECK_EQUAL(false,        utest3->GetBlock(0)->HasAnyLocalExpr());
  CHECK_EQUAL(true,         utest3->GetBlock(1)->HasAnyLocalExpr());

  // setup objects
  CHECK_EQUAL(1,            utest3->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(1,            utest3->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL(0,            utest3->GetNumOfSetupObjects(EVT_MASK));
  CHECK_EQUAL("EntryFunc2", utest3->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("ExitFunc1",  utest3->GetSetupObjectName(EVT_ON_EXIT, 0));

  // results processing objects
  // We already made sure there are two blocks above, so no need to bounds
  // check index 1 here.
  UUT_Block *block1 = utest3->GetBlock(1);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(false,        rp->IsLocal());

  // global result
  Expr *globalRes = utest3->GetGlobalResultExpr();
  CHECK(globalRes && globalRes->IsInherited() && !globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2, utest3->GetNumOfPortExprs());
  Expr *port0 = utest3->GetPortPtr(0);
  Expr *port1 = utest3->GetPortPtr(1);
  CHECK(port0 && port0->IsInherited() && !port0->IsValueLocal());
  CHECK(port1 && port1->IsInherited() && !port1->IsValueLocal());

  // port action
  CHECK_EQUAL(1, utest3->GetNumOfPortActions());
  Expr *portAct0 = utest3->GetPortActionPtr(0); CHECK(portAct0);
  CHECK(portAct0 && portAct0->IsInherited() && portAct0->IsValueLocal());
}

//-----------------------------------------------------------------------------
TEST(Save)
{
  /*
   * // Make one of the inheriting ResultsProcessing parameters local.
   * const char *inputExpressionName = "UTest3.Block_1.myInt.RP1";
   * Expr *inputExpression = BaseSymbol::ExprLookup(inputExpressionName)
   *     ?: Expr::ExprLookup(inputExpressionName);
   * CHECK(inputExpression);
   * if (inputExpression == nullptr)
   * {
   *     cerr << "Could not find expression " << inputExpressionName << "." << std::endl;
   *     return;
   * }
   * // myInt is 8 in the inherited block.  Change it to 7.
   * inputExpression->Change("7");
   */

  // remove the previous file
  unlink("save.uno");

  // find the first object to save
  BaseSymbol *subflow = TR_FindSymbol("Start", EV_SHARED_SUBFLOW);
  CHECK(subflow);

  // save to a file
  ObjectProcess::StandAloneSaving("save.uno", subflow);

  // compare the saved file ignoring the first line
  CHECK(system("diff -I Unison: Inherit.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(GetInheritableNameList)
{
  int   len = 21;
  char  name[len][40];
  char *names[] = { name[0], name[1], name[2], name[3], name[4], name[5], name[6],
                    name[7], name[8], name[9], name[10], name[11], name[12],
                    name[13], name[14], name[15], name[16], name[17], name[18], name[19], name[20] };

  CHECK_EQUAL(18, testGrp1->GetInheritableNameList(names, len, 40));
  CHECK_EQUAL("DianaTest1",                    names[0]);
  CHECK_EQUAL("DianaTest2",                    names[1]);
  CHECK_EQUAL("DianaTest3",                    names[2]);
  CHECK_EQUAL("DianaTest4",                    names[3]);
  CHECK_EQUAL("DianaTest5",                    names[4]);
  CHECK_EQUAL("DianaTestForClone",             names[5]);
  CHECK_EQUAL("DianaTestForCopy",              names[6]);
  CHECK_EQUAL("DianaTestForInsertDeleteBlock", names[7]);
  CHECK_EQUAL("DianaTestForMakeLocalTest",     names[8]);
  CHECK_EQUAL("DianaTestForRecompile",         names[9]);
  CHECK_EQUAL("DianaTestForRecompile2",        names[10]);
  CHECK_EQUAL("TG_DeviceSetupParent",          names[11]);
  CHECK_EQUAL("TG_MakeDeviceSetupLocal",       names[12]);
  CHECK_EQUAL("TG_ResultsProcessingInherit",   names[13]);
  CHECK_EQUAL("TG_ResultsProcessingParent",    names[14]);
  CHECK_EQUAL("TestGrp_10",                    names[15]);
  CHECK_EQUAL("TestGrp_11",                    names[16]);
  CHECK_EQUAL("UTest4",                        names[17]);

  CHECK_EQUAL(19, testGrp2->GetInheritableNameList(names, len, 40));
  CHECK_EQUAL("UTest1",                        names[17]);
  CHECK_EQUAL("UTest4",                        names[18]);

  CHECK_EQUAL(20, testGrp3->GetInheritableNameList(names, len, 40));
  CHECK_EQUAL("UTest1",                        names[17]);
  CHECK_EQUAL("UTest2",                        names[18]);
  CHECK_EQUAL("UTest4",                        names[19]);
}

//-----------------------------------------------------------------------------
TEST(CloneTestGroup)
{
  EVO_SharedFlowNode *shared  = testGrp2->CloneTestGroup("NewUTest"); CHECK(shared);
  UNO_TestGroup      *testGrp = static_cast<UNO_TestGroup *>(shared);

  // check clone keeps the inheritance

  UNO_TestGroup *from = testGrp->GetInheritsFrom();
  CHECK_EQUAL(testGrp2->GetInheritsFrom(), from);
  CHECK_EQUAL(2,                           from->NumInheritsFromMe());
  CHECK_EQUAL(testGrp2,                    from->GetInheritsFromMe(0));
  CHECK_EQUAL(testGrp,                     from->GetInheritsFromMe(1));
  CHECK_EQUAL(0,                           testGrp->NumInheritsFromMe());

  // should be same as UTest2

  CHECK_EQUAL(true,         testGrp->IsInherited());
  CHECK_EQUAL(true,         testGrp->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(false,        testGrp->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(false,        testGrp->IsLocal(EVT_MASK));
  CHECK_EQUAL(false,        testGrp->IsPortDefinitionLocal());
  CHECK_EQUAL(false,        testGrp->IsAllBlocksLocal());

  // test blocks
  UTL_UTest *utest = testGrp->GetTestGroupExecObj(); CHECK(utest);
  CHECK_EQUAL(2,            utest->GetNumBlocks(false));
  CHECK_EQUAL(false,        utest->GetBlock(0)->HasAnyLocalExpr());
  CHECK_EQUAL(true,         utest->GetBlock(1)->HasAnyLocalExpr());

  // setup objects
  CHECK_EQUAL(1,            utest->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(1,            utest->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL(0,            utest->GetNumOfSetupObjects(EVT_MASK));
  CHECK_EQUAL("EntryFunc2", utest->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("ExitFunc1",  utest->GetSetupObjectName(EVT_ON_EXIT, 0));

  // results processing objects
  // We already made sure there are two blocks above, so no need to bounds
  // check index 1 here.
  UUT_Block *block1 = utest->GetBlock(1);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(true, rp->IsLocal());
  CHECK_EQUAL(true, rp->HasAnyLocalExpr());

  // global result
  Expr *globalRes = utest->GetGlobalResultExpr();
  CHECK(globalRes && globalRes->IsInherited() && !globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2, utest->GetNumOfPortExprs());
  Expr *port0 = utest->GetPortPtr(0);
  Expr *port1 = utest->GetPortPtr(1);
  CHECK(port0 && port0->IsInherited() && !port0->IsValueLocal());
  CHECK(port1 && port1->IsInherited() &&  port1->IsValueLocal());

  // port action
  CHECK_EQUAL(1, utest->GetNumOfPortActions());
  Expr *portAct0 = utest->GetPortActionPtr(0);
  CHECK(portAct0 && portAct0->IsInherited() && !portAct0->IsValueLocal());
}

//-----------------------------------------------------------------------------
TEST(AddPortAction)
{
  UTL_UTest *utest1 = testGrp1->GetTestGroupExecObj(); CHECK(utest1);
  UTL_UTest *utest2 = testGrp2->GetTestGroupExecObj(); CHECK(utest2);
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);

  // add a new port action
  int idx = 1;
  Expr *expr1 = utest1->AllocPortAction(idx);
  CHECK(expr1 && !expr1->IsInherited() && expr1->IsValueLocal());
  expr1->Change("ResetCounter(5)");

  // check port action expr creation is propagated to children

  CHECK_EQUAL(2, utest1->GetNumOfPortActions());
  CHECK_EQUAL(2, utest2->GetNumOfPortActions());
  CHECK_EQUAL(2, utest3->GetNumOfPortActions());

  Expr *expr2 = utest2->GetPortActionPtr(idx);
  Expr *expr3 = utest3->GetPortActionPtr(idx);
  CHECK(expr2 && expr2->IsInherited() && !expr2->IsValueLocal());
  CHECK(expr3 && expr3->IsInherited() && !expr3->IsValueLocal());
}

//-----------------------------------------------------------------------------
TEST(MakeTestGroupLocal)
{
  // make test group local
  testGrp2->MakeLocal();

  CHECK_EQUAL(false, testGrp2->IsInherited());
  CHECK_EQUAL(true,  testGrp2->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(true,  testGrp2->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(true,  testGrp2->IsLocal(EVT_MASK));

  // test blocks
  UTL_UTest *utest2 = testGrp2->GetTestGroupExecObj(); CHECK(utest2);
  CHECK_EQUAL(2,    utest2->GetNumBlocks(false));
  CHECK_EQUAL(true, utest2->GetBlock(0)->HasAnyLocalExpr());
  CHECK_EQUAL(true, utest2->GetBlock(1)->HasAnyLocalExpr());

  // results processing objects
  // We already made sure there are two blocks above, so no need to bounds
  // check index 1 here.
  UUT_Block *block1 = utest2->GetBlock(1);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(true,         rp->IsLocal());

  // global result
  Expr *globalRes = utest2->GetGlobalResultExpr(); CHECK(globalRes);
  CHECK(!globalRes->IsInherited() && globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2, utest2->GetNumOfPortExprs());
  Expr *port0 = utest2->GetPortPtr(0);
  Expr *port1 = utest2->GetPortPtr(1);
  CHECK(port0 && !port0->IsInherited() && port0->IsValueLocal());
  CHECK(port1 && !port1->IsInherited() && port1->IsValueLocal());

  // port action
  CHECK_EQUAL(2, utest2->GetNumOfPortActions());
  Expr *portAct0 = utest2->GetPortActionPtr(0);
  Expr *portAct1 = utest2->GetPortActionPtr(1);
  CHECK(portAct0 && !portAct0->IsInherited() && portAct0->IsValueLocal());
  CHECK(portAct1 && !portAct1->IsInherited() && portAct1->IsValueLocal());
}

//-----------------------------------------------------------------------------
TEST(DeletePortExpr)
{
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);

  // deleting a port expr makes all port & port action exprs local for structure change
  utest3->ClearPortPtr(1);

  // all ports are local
  CHECK(utest3->IsPortDefinitionLocal());

  // delete all port & port action exprs to reinherit
  utest3->ClearPortPtr(0);
  utest3->ClearPortActionPtr(0);
  utest3->ClearPortActionPtr(1);

  // all ports are inherited and not local
  CHECK(!utest3->IsPortDefinitionLocal());

  // make all ports local
  utest3->MakePortDefinitionLocal();
  CHECK(utest3->IsPortDefinitionLocal());
}

//-----------------------------------------------------------------------------
TEST(GlobalResult)
{
  UTL_UTest *utest2 = testGrp2->GetTestGroupExecObj(); CHECK(utest2);
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);

  // delete the global result expr of utest2 & utest3
  // the global result expr is deleted if the value is cleared and the expr is not inherited
  utest2->ChangeGlobalResultExpr(0);
  utest3->ChangeGlobalResultExpr(0);
  CHECK(!utest2->GetGlobalResultExpr());
  CHECK(!utest3->GetGlobalResultExpr());
  CHECK_EQUAL(true,  utest2->IsGlobalResultLocal());
  CHECK_EQUAL(false, utest3->IsGlobalResultLocal());

  // add the global result to utest2
  utest2->ChangeGlobalResultExpr("TM_RESULT:TM_PASS");
  CHECK(utest2->GetGlobalResultExpr());

  // check child's global result is recreated and reinherited
  Expr *expr = utest3->GetGlobalResultExpr();
  CHECK(expr && expr->IsInherited() && !expr->IsValueLocal());

  // change child's result to make local
  utest3->ChangeGlobalResultExpr("TM_RESULT:TM_FAIL");
  CHECK(expr && expr->IsInherited() && expr->IsValueLocal());

  // clear the result to reinherit
  utest3->ChangeGlobalResultExpr(0);
  CHECK(expr && expr->IsInherited() && !expr->IsValueLocal());
}

//-----------------------------------------------------------------------------
TEST(SetupObject)
{
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);

  // make enty object local
  testGrp3->MakeSetupObjectLocal(EVT_ON_ENTRY);
  CHECK_EQUAL(true,  testGrp3->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(1,     utest3->GetNumOfSetupObjects(EVT_ON_ENTRY));

  // make exit object local by inserting
  BaseSymbol *obj = TR_FindSymbol("ExitFunc2"); CHECK(obj);
  utest3->InsertSetupObject(EVT_ON_EXIT, 0);
  utest3->PutSetupObject(EVT_ON_EXIT, obj, 0);
  CHECK_EQUAL(true,  testGrp3->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(2,     utest3->GetNumOfSetupObjects(EVT_ON_EXIT));

  // delete all exit objects to be inherited again
  utest3->DelSetupObject(EVT_ON_EXIT, 0);
  utest3->DelSetupObject(EVT_ON_EXIT, 1);
  utest3->SqueezeSetupObject(EVT_ON_ENTRY, 0);
  utest3->SqueezeSetupObject(EVT_ON_ENTRY, 1);
  CHECK_EQUAL(false, testGrp3->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(1,     utest3->GetNumOfSetupObjects(EVT_ON_EXIT));
}

//-----------------------------------------------------------------------------
TEST(ReinheritTestGroup)
{
  // reinherit from UTest4 which deletes the current values first
  testGrp2->Inherit(testGrp4);

  //// check testGrp2

  CHECK_EQUAL(true,         testGrp2->IsInherited());
  CHECK_EQUAL(false,        testGrp2->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(false,        testGrp2->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(false,        testGrp2->IsLocal(EVT_MASK));
  CHECK_EQUAL(false,        testGrp2->IsGlobalResultLocal());
  
  // inherits from me
  UNO_TestGroup *from = testGrp2->GetInheritsFrom();
  CHECK_EQUAL(testGrp4,     from);
  CHECK_EQUAL(1,            from->NumInheritsFromMe());
  CHECK_EQUAL(testGrp2,     from->GetInheritsFromMe(0));
  CHECK_EQUAL(1,            testGrp2->NumInheritsFromMe());
  CHECK_EQUAL(testGrp3,     testGrp2->GetInheritsFromMe(0));

  // # of blocks
  UTL_UTest *utest2 = testGrp2->GetTestGroupExecObj(); CHECK(utest2);
  CHECK_EQUAL(1,            utest2->GetNumBlocks(false));

  // setup objects
  CHECK_EQUAL(1,            utest2->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(1,            utest2->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL(0,            utest2->GetNumOfSetupObjects(EVT_MASK));
  CHECK_EQUAL("EntryFunc2", utest2->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("ExitFunc2",  utest2->GetSetupObjectName(EVT_ON_EXIT, 0));

  // results processing objects
  // We already made sure there is one block above, so no need to bounds
  // check index 0 here.
  UUT_Block *block1 = utest2->GetBlock(0);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(false,        rp->IsLocal());

  // global result
  Expr *globalRes = utest2->GetGlobalResultExpr();
  CHECK(globalRes && globalRes->IsInherited() && !globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2,            utest2->GetNumOfPortExprs());
  Expr *port0 = utest2->GetPortPtr(0);
  Expr *port1 = utest2->GetPortPtr(1);
  CHECK(port0 && port0->IsInherited() && !port0->IsValueLocal());
  CHECK(port1 && port1->IsInherited() && !port1->IsValueLocal());

  // port action
  CHECK_EQUAL(0,            utest2->GetNumOfPortActions());

  //// check testGrp3 has the same values as testGrp2

  CHECK_EQUAL(true,         testGrp3->IsInherited());
  CHECK_EQUAL(false,        testGrp3->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(false,        testGrp3->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(false,        testGrp3->IsLocal(EVT_MASK));
  CHECK_EQUAL(false,        testGrp3->IsGlobalResultLocal());
  
  // inherits from me
  from = testGrp3->GetInheritsFrom();
  CHECK_EQUAL(testGrp2,     from);
  CHECK_EQUAL(1,            from->NumInheritsFromMe());
  CHECK_EQUAL(testGrp3,     from->GetInheritsFromMe(0));
  CHECK_EQUAL(0,            testGrp3->NumInheritsFromMe());

  // # of blocks
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);
  CHECK_EQUAL(1,            utest3->GetNumBlocks(false));

  // setup objects
  CHECK_EQUAL(1,            utest3->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(1,            utest3->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL(0,            utest3->GetNumOfSetupObjects(EVT_MASK));
  CHECK_EQUAL("EntryFunc2", utest3->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("ExitFunc2",  utest3->GetSetupObjectName(EVT_ON_EXIT, 0));

  // results processing objects
  // We already made sure there is one block above, so no need to bounds
  // check index 0 here.
  block1 = utest3->GetBlock(0);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(false,        rp->IsLocal());

  // global result
  globalRes = utest3->GetGlobalResultExpr();
  CHECK(globalRes && globalRes->IsInherited() && !globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2, utest3->GetNumOfPortExprs());
  port0 = utest3->GetPortPtr(0);
  port1 = utest3->GetPortPtr(1);
  CHECK(port0 && port0->IsInherited() && !port0->IsValueLocal());
  CHECK(port0 && port1->IsInherited() && !port1->IsValueLocal());

  // port action
  CHECK_EQUAL(0, utest3->GetNumOfPortActions());
}

//-----------------------------------------------------------------------------
TEST(DeleteTestGroup)
{
  // at this point testGrp2 inherits from testGrp4 and testGrp3 inherits from testGrp2

  UNO_TestGroup *from = testGrp2->GetInheritsFrom();
  int            num  = from->NumInheritsFromMe();
  testGrp2->Destruct(); // delete testGrp2

  // check it's deleted from the parent
  CHECK_EQUAL(num - 1,      from->NumInheritsFromMe());

  //// check the child is disinherited and a local is made

  CHECK_EQUAL(false,        testGrp3->IsInherited());
  CHECK_EQUAL(true,         testGrp3->IsLocal(EVT_ON_ENTRY));
  CHECK_EQUAL(true,         testGrp3->IsLocal(EVT_ON_EXIT));
  CHECK_EQUAL(true,         testGrp3->IsLocal(EVT_MASK));

  // # of blocks
  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj(); CHECK(utest3);
  CHECK_EQUAL(1,            utest3->GetNumBlocks(false));

  // setup objects
  CHECK_EQUAL(1,            utest3->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(1,            utest3->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL(0,            utest3->GetNumOfSetupObjects(EVT_MASK));
  CHECK_EQUAL("EntryFunc2", utest3->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("ExitFunc2",  utest3->GetSetupObjectName(EVT_ON_EXIT, 0));

  // results processing objects
  // We already made sure there is one block above, so no need to bounds
  // check index 0 here.
  UUT_Block *block1 = utest3->GetBlock(0);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(true,        rp->IsLocal());

  // global result
  Expr *globalRes = utest3->GetGlobalResultExpr();
  CHECK(globalRes && !globalRes->IsInherited() && globalRes->IsValueLocal());

  // port
  CHECK_EQUAL(2, utest3->GetNumOfPortExprs());
  Expr *port0 = utest3->GetPortPtr(0);
  Expr *port1 = utest3->GetPortPtr(1);
  CHECK(port0 && !port0->IsInherited() && port0->IsValueLocal());
  CHECK(port0 && !port1->IsInherited() && port1->IsValueLocal());

  // port action
  CHECK_EQUAL(0, utest3->GetNumOfPortActions());
}

TEST(ChangeExecutive)
{
  // Make test group 3 inherit from test group 4.
  testGrp3->Inherit(testGrp4);

  UTL_UTest *utest3 = testGrp3->GetTestGroupExecObj();
  CHECK(utest3);
  UTL_UTest *utest4 = testGrp4->GetTestGroupExecObj();
  CHECK(utest4);
  
  CHECK_EQUAL(false,        testGrp4->IsInherited());
  CHECK_EQUAL(1,            utest4->GetNumBlocks(false));
  CHECK_EQUAL(true,         utest4->BlocksAreLocal());
  CHECK_EQUAL(true,         testGrp3->IsInherited());
  CHECK_EQUAL(1,            utest3->GetNumBlocks(false));
  CHECK_EQUAL(false,        utest3->BlocksAreLocal());

  UUT_Block *block1         = utest3->GetBlock(0);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  UUT_ResultsProcessing *rp = block1->GetResultsProcessing(0);
  CHECK_EQUAL(false,        rp->IsLocal());

  // Lookup a new Mid to use.
  UTL_FuncDescriptor *rpFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("resultsProcessingFunction2", EV_MID_FUNC_DESCRIPTOR);
  CHECK(rpFunc);
  if (rpFunc == nullptr)
  {
    std::cerr << "Could not find resultsProcessingFunction2.  Cannot continue." << std::endl;
    return;
  }
  // Update the ResultsProcessing's executive and then verify that everything is local.
  block1->PutResultsProcessingFunction(0, *rpFunc, true, false, false, true);
  CHECK_EQUAL(true,         utest3->BlocksAreLocal());
  CHECK_EQUAL(true,         rp->IsLocal());

  // Now verify from the other direction.
  testGrp3->Inherit(testGrp4);
  CHECK_EQUAL(false,        testGrp4->IsInherited());
  CHECK_EQUAL(true,         testGrp3->IsInherited());
  block1                    = utest4->GetBlock(0);
  CHECK_EQUAL(1,            block1->GetNumResultsProcessing());
  rp                        = block1->GetResultsProcessing(0);
  CHECK_EQUAL(true,         rp->IsLocal());
  block1->PutResultsProcessingFunction(0, *rpFunc, true, false, false, true);
  CHECK_EQUAL(false,        utest3->BlocksAreLocal());
  block1                    = utest3->GetBlock(0);
  rp                        = block1->GetResultsProcessing(0);
  CHECK_EQUAL(false,        rp->IsLocal());
}

//-----------------------------------------------------------------------------
TEST(InheritTestGroup)
{
  // create new test group
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "NewTestGrp");  
  flowNode->CreateTestGroup();
  UTL_UTest *test = flowNode->GetTestGroupExecObj(); CHECK(test);

  //// test mask

  // set mask
  CHECK(test->PutSetupObject(EVT_MASK, "DianaMask", EV_MASK, 0));
  CHECK(test->GetSetupObject(EVT_MASK, 0));

  // inherit from UTest4 which has no mask
  UNO_TestGroup *testGtp = static_cast<UNO_TestGroup *>(flowNode->GetSharedFlowNode());
  CHECK(testGtp);
  testGtp->Inherit(testGrp4);

  // check the mask is deleted
  CHECK(!test->GetSetupObject(EVT_MASK, 0));

  //// test global result

  test->MakeGlobalResultLocal();       // make child local
  CHECK(test->IsGlobalResultLocal());
  test->ChangeGlobalResultExpr(0);     // clear and
  CHECK(!test->IsGlobalResultLocal()); // check reinherited

  // delete parent global expr and check the child is deleted as well
  UTL_UTest *test4 = testGrp4->GetTestGroupExecObj(); CHECK(test4);
  test4->ChangeGlobalResultExpr(0);
  CHECK(!test->GetGlobalResultExpr());
  CHECK(!test->IsGlobalResultLocal());

  // make child's global result local
  test->MakeGlobalResultLocal();

  // create parent global result
  test4->ChangeGlobalResultExpr("TM_RESULT:TM_FAIL");

  // check child not inheriting global result
  CHECK(!test->GetGlobalResultExpr());
  CHECK(test->IsGlobalResultLocal());
}

//-----------------------------------------------------------------------------

TEST(DianasInheritTest)
{
  EVO_Mask *mask = (EVO_Mask*)TR_FindSymbol("DianaMask");
  mask->Setup();

  UNO_TestGroup *dianaTG1 = (UNO_TestGroup *)TR_FindSymbol("DianaTest1", EV_TESTGROUP);
  UTL_UTest     *dianaUtest1 = dianaTG1->GetTestGroupExecObj();

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest2");  
  flowNode->CreateTestGroup();

  // change enable to false and continue-on-fail to true so they are not their
  // default values and I can verify their inheritance
  UUT_Block *block1 = dianaUtest1->GetBlock(0);
  block1->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE, "FALSE");
  block1->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, "TRUE");

  UTL_UTest *dianaUtest2 = TR_FindTestGroupUTest("DianaUTest2");
  dianaUtest2->Inherit(dianaUtest1);
  //  dianaUtest2->DebugDump(stdout, 0, NULL);

  CHECK_EQUAL(true, dianaUtest2->IsInherited());
  EVO_Test *from = dianaUtest2->GetInheritsFrom();
  CHECK_EQUAL("DianaTest1", from->GetDisplayName());

  // make sure the built-in values and the arguments got inherited
  UUT_Block *block2  = dianaUtest2->GetBlock(0);
  Expr *arg = block2->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block2->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(1);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(2);
  CHECK_EQUAL("foo", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(3, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(3, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(3, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(4);
  CHECK_EQUAL("10 .. 50[5]", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block2->GetArg(5, 0);
  CHECK_EQUAL("#->IntParam", arg->GetString());
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // now change some of the args -- the values should be local now
  block2->ChangeArgExpr("'fred'", 2);
  arg = block2->GetArg(2);
  CHECK_EQUAL("fred", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && arg->IsValueLocal());
  block2->ChangeArgExpr("400.4", 3, 1);
  arg = block2->GetArg(3,1);
  CHECK_EQUAL("400.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && arg->IsValueLocal());

  // now change those args in the DianaTest1 and make sure they stay local in DianaUTest2
  block1->ChangeArgExpr("'wilma'", 2);
  arg = block1->GetArg(2);
  CHECK_EQUAL("wilma", arg->GetValue(NATURAL_FORMAT));
  block1->ChangeArgExpr("500.5", 3, 1);
  arg = block1->GetArg(3,1);
  CHECK_EQUAL("500.5", arg->GetValue(NATURAL_FORMAT));

  arg = block2->GetArg(2);
  CHECK_EQUAL("fred", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(3,1);
  CHECK_EQUAL("400.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && arg->IsValueLocal());

  // now clear the expr in the inherited test and make sure they revert
  block2->ChangeArgExpr("", 2);
  arg = block2->GetArg(2);
  CHECK_EQUAL("wilma", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  block2->ChangeArgExpr("", 3, 1);
  arg = block2->GetArg(3,1);
  CHECK_EQUAL("500.5", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // now disinherit
  dianaUtest2->Disinherit();
  CHECK_EQUAL(false, dianaUtest2->IsInherited());

  arg = block2->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arg = block2->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(1);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(2);
  CHECK_EQUAL("wilma", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(3, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(3, 1);
  CHECK_EQUAL("500.5", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(3, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(4);
  CHECK_EQUAL("10 .. 50[5]", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block2->GetArg(5, 0);
  CHECK_EQUAL("#->IntParam", arg->GetString());
  CHECK(!arg->IsInherited() && arg->IsValueLocal());


  // put original values back in DianaUTest1
  block1->ChangeArgExpr("'foo'", 2);
  arg = block1->GetArg(2);
  CHECK_EQUAL("foo", arg->GetValue(NATURAL_FORMAT));
  block1->ChangeArgExpr("200.2", 3, 1);
  arg = block1->GetArg(3,1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));

}



TEST(TestRecompileExecObject)
{
  // I am not actually doing a recompile in this code.  I am simply doing a
  // PutExecObject with the same mid that the block already has -- this is what will
  // happen at recompile time.  This will then test UTL_TMBaseExec::CopyParams for
  // this case.  In this case we should be reusing the expressions and we should
  // maintain the inheritance. 

  UTL_UTest *dianaTest2 = TR_FindTestGroupUTest("DianaTest2");
  UTL_UTest *dianaCompile = TR_FindTestGroupUTest("DianaTestForRecompile");

  // get expr first so can compare
  UUT_Block *block0 = dianaCompile->GetBlock(0);
  Expr *arg0 = block0->GetArg(0);
  Expr *arg1_0 = block0->GetArg(1, 0);
  Expr *arg1_1 = block0->GetArg(1, 1);
  Expr *arg1_2 = block0->GetArg(1, 2);
  Expr *arg2_0 = block0->GetArg(2, 0);
  Expr *arg2_1 = block0->GetArg(2, 1);
  Expr *arg2_2 = block0->GetArg(2, 2);
  Expr *arg3 = block0->GetArg(3);

  // replace exec object with same one
  block0->PutExecObject("DianaMethod2", true, true);

  // all args should still be inherited and not local
  Expr *arg = block0->GetArg(0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(3);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // expr should all be reused
  CHECK(arg0 == block0->GetArg(0));
  CHECK(arg1_0 == block0->GetArg(1, 0));
  CHECK(arg1_1 == block0->GetArg(1, 1));
  CHECK(arg1_2 == block0->GetArg(1, 2));
  CHECK(arg2_0 == block0->GetArg(2, 0));
  CHECK(arg2_1 == block0->GetArg(2, 1));
  CHECK(arg2_2 == block0->GetArg(2, 2));
  CHECK(arg3 == block0->GetArg(3));

  // before replacing the exec, all the expr names are cleared so that if we have to 
  // make new ones with same name there is no expr ambiguity errors
  // so make sure expr that were reused were named properly 
  Expr expr("DianaTestForRecompile.Block_0.Float1");
  CHECK_EQUAL("100V", expr.GetValue(NATURAL_FORMAT));
  expr.Change("DianaTestForRecompile.Block_0.FloatArrayOf1.tag1");
  CHECK_EQUAL("100.1", expr.GetValue(NATURAL_FORMAT));

  UUT_Block *block1 = dianaCompile->GetBlock(1);
  arg0 = block1->GetArg(0);
  arg1_0 = block1->GetArg(1, 0);
  arg1_1 = block1->GetArg(1, 1);
  arg1_2 = block1->GetArg(1, 2);
  arg2_0 = block1->GetArg(2, 0);
  arg2_1 = block1->GetArg(2, 1);
  arg2_2 = block1->GetArg(2, 2);
  arg3 = block1->GetArg(3);

  block1->PutExecObject("DianaMethod2", true, true);

  // in this block the first arg is local, make sure it stays that way
  arg = block1->GetArg(0);
  CHECK(arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // expr should all still be reused
  CHECK(arg0 == block1->GetArg(0));
  CHECK(arg1_0 == block1->GetArg(1, 0));
  CHECK(arg1_1 == block1->GetArg(1, 1));
  CHECK(arg1_2 == block1->GetArg(1, 2));
  CHECK(arg2_0 == block1->GetArg(2, 0));
  CHECK(arg2_1 == block1->GetArg(2, 1));
  CHECK(arg2_2 == block1->GetArg(2, 2));
  CHECK(arg3 == block1->GetArg(3));
}

TEST(TestRecompileExecObject2)
{
  // Like the test above, I am not actually doing a recompile in this code.  In the
  // test above, PutExecObject is called with the same mid that the block already has
  // and it is telling PutExecObject that this is forLibraryReload -- this is what will
  // happen at recompile time.  It makes sure the that UTL_TMBaseExec::CopyParams 
  // reuses the expressions and  maintain the inheritance. 

  // This test was written to test this scenario: 
  //  1. B inherits from A
  //  2. A new arg is added to the exec used by these and recompiled
  //  3. The reload does the mid replacement in B first and then A, which means when
  //     B is doing its CopyParams, A does not have the new arg yet to inherit from

  UTL_UTest *dianaTest5 = TR_FindTestGroupUTest("DianaTest5");
  UTL_UTest *inheritsTest2 = TR_FindTestGroupUTest("DianaTestForRecompile2");

  UUT_Block *test5Block0 = dianaTest5->GetBlock(0);
  UUT_Block *inheritedBlock0 = inheritsTest2->GetBlock(0);

  // get expr first so can compare
  Expr *parentArg0 = test5Block0->GetArg(0);
  Expr *parentArg1_0 = test5Block0->GetArg(1, 0);
  Expr *parentArg1_1 = test5Block0->GetArg(1, 1);
  Expr *parentArg1_2 = test5Block0->GetArg(1, 2);
  Expr *parentArg2_0 = test5Block0->GetArg(2, 0);
  Expr *parentArg2_1 = test5Block0->GetArg(2, 1);
  Expr *parentArg2_2 = test5Block0->GetArg(2, 2);
  Expr *parentArg3 = test5Block0->GetArg(3);

  Expr *arg0 = inheritedBlock0->GetArg(0);
  Expr *arg1_0 = inheritedBlock0->GetArg(1, 0);
  Expr *arg1_1 = inheritedBlock0->GetArg(1, 1);
  Expr *arg1_2 = inheritedBlock0->GetArg(1, 2);
  Expr *arg2_0 = inheritedBlock0->GetArg(2, 0);
  Expr *arg2_1 = inheritedBlock0->GetArg(2, 1);
  Expr *arg2_2 = inheritedBlock0->GetArg(2, 2);
  Expr *arg3 = inheritedBlock0->GetArg(3);

  UTL_TMFamily *dianaMethod2A =
    (UTL_TMFamily *)TR_FindSymbol("DianaMethod2A", EV_MID_TM_FAMILY);
  CHECK(dianaMethod2A != NULL);

  // Replace exec in inherited block with dianaMethod2A
  // it has an additional arg which is arg at index 1
  inheritedBlock0->PutExecObject(*dianaMethod2A, true, true, false, false);


  // all args should still be inherited and not local, except for the new arg1
  Expr *arg = inheritedBlock0->GetArg(0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal()); // new arg 1
  arg = inheritedBlock0->GetArg(2, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(2, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(2, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(3, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(3, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(3, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = inheritedBlock0->GetArg(4);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // expr should all be reused, except there is nothing to reuse for the new arg1
  CHECK(arg0 == inheritedBlock0->GetArg(0));
  CHECK(arg1_0 == inheritedBlock0->GetArg(2, 0));
  CHECK(arg1_1 == inheritedBlock0->GetArg(2, 1));
  CHECK(arg1_2 == inheritedBlock0->GetArg(2, 2));
  CHECK(arg2_0 == inheritedBlock0->GetArg(3, 0));
  CHECK(arg2_1 == inheritedBlock0->GetArg(3, 1));
  CHECK(arg2_2 == inheritedBlock0->GetArg(3, 2));
  CHECK(arg3 == inheritedBlock0->GetArg(4));

  // now put new exec in parent
  test5Block0->PutExecObject(*dianaMethod2A, true, true, false, false);

  // everything here is not inherited and local
  arg = test5Block0->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal()); // new arg 1
  arg = test5Block0->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(3, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(3, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(3, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = test5Block0->GetArg(4);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  // expr should all be reused, except there is nothing to reuse for the new arg1
  CHECK(parentArg0 == test5Block0->GetArg(0));
  CHECK(parentArg1_0 == test5Block0->GetArg(2, 0));
  CHECK(parentArg1_1 == test5Block0->GetArg(2, 1));
  CHECK(parentArg1_2 == test5Block0->GetArg(2, 2));
  CHECK(parentArg2_0 == test5Block0->GetArg(3, 0));
  CHECK(parentArg2_1 == test5Block0->GetArg(3, 1));
  CHECK(parentArg2_2 == test5Block0->GetArg(3, 2));
  CHECK(parentArg3 == test5Block0->GetArg(4));

  // now the inherited new arg should have gotten inherited
  arg = inheritedBlock0->GetArg(1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal()); // new arg 1  
}


TEST(TestClone)
{
  // For clone, when the block arguments are copied in UTL_TMBaseExec::CopyParams
  // we should not be reusing the expressions but we should maintain inheritance.

  UNO_TestGroup *dianaTestForCloneTG = 
   (UNO_TestGroup *)TR_FindSymbol("DianaTestForClone",EV_TESTGROUP);
  EVO_SharedFlowNode *cloneFN = dianaTestForCloneTG->CloneTestGroup("DianaTestClone");
  UTL_UTest *dianaClone = TR_FindTestGroupUTest("DianaTestClone");

  UNO_TestGroup *dianaCloneTG = (UNO_TestGroup *)cloneFN;
  CHECK_EQUAL(true, dianaCloneTG->IsInherited());
  CHECK_EQUAL("DianaTest2", dianaCloneTG->GetInheritsFrom()->GetName());

  // Block0 is all inherited and should be that way in the clone
  // Block1 has one local expr and the clone should have it local too
  UUT_Block *clonedBlock0 = dianaClone->GetBlock(0);
  UUT_Block *clonedBlock1 = dianaClone->GetBlock(1);
  CHECK_EQUAL(false, clonedBlock0->HasAnyLocalExpr());
  CHECK_EQUAL(true, clonedBlock1->HasAnyLocalExpr());

  // The clone should have all of its own expression objects (as opposed to
  // recompilation which now reuses as many expr as it can)
  UTL_UTest *dianaTestForClone = TR_FindTestGroupUTest("DianaTestForClone");
  UUT_Block *block0 = dianaTestForClone->GetBlock(0);
  UUT_Block *block1 = dianaTestForClone->GetBlock(1);

  for (int b = 0; b < block0->GetNumArgs(); b++) {
    if (block0->ArgIsExpr(b))
      CHECK(block0->GetArg(b) != clonedBlock0->GetArg(b));
    else {
      for (int a = 0; a < block0->GetArgArrayLen(b); a++)
        CHECK(block0->GetArg(b, a) != clonedBlock0->GetArg(b, a));
    }
  }
  for (int b = 0; b < block0->GetNumArgs(); b++) {
    if (block1->ArgIsExpr(b))
      CHECK(block1->GetArg(b) != clonedBlock1->GetArg(b));
    else {
      for (int a = 0; a < block0->GetArgArrayLen(b); a++)
        CHECK(block1->GetArg(b, a) != clonedBlock1->GetArg(b, a));
    }
  }

  // Change a value in DianaTestForClone -- this should not change the value in the clone
  block0->ChangeArgExpr("24", 3);
  CHECK_EQUAL("42", clonedBlock0->GetArg(3)->GetValue(NATURAL_FORMAT));

  // Now put a different exec object into the test I am inheriting from with the
  // exact same args and make sure the expr are all reused.
  UTL_UTest *dianaTestInheritedFrom = TR_FindTestGroupUTest("DianaTest2");
  block0 = dianaTestInheritedFrom->GetBlock(0);
  Expr *arg0 = block0->GetArg(0);
  Expr *arg1_0 = block0->GetArg(1, 0);
  Expr *arg1_1 = block0->GetArg(1, 1);
  Expr *arg1_2 = block0->GetArg(1, 2);
  Expr *arg2_0 = block0->GetArg(2, 0);
  Expr *arg2_1 = block0->GetArg(2, 1);
  Expr *arg2_2 = block0->GetArg(2, 2);
  Expr *arg3 = block0->GetArg(3);

  UTL_TMFamily *dianaMethod3 =
    (UTL_TMFamily *)TR_FindSymbol("DianaMethod3", EV_MID_TM_FAMILY);
  CHECK(dianaMethod3 != NULL);
  block0->PutExecObject(*dianaMethod3);

  CHECK(arg0 == block0->GetArg(0));
  CHECK(arg1_0 == block0->GetArg(1, 0));
  CHECK(arg1_1 == block0->GetArg(1, 1));
  CHECK(arg1_2 == block0->GetArg(1, 2));
  CHECK(arg2_0 == block0->GetArg(2, 0));
  CHECK(arg2_1 == block0->GetArg(2, 1));
  CHECK(arg2_2 == block0->GetArg(2, 2));
  CHECK(arg3 == block0->GetArg(3));

  // Now give arg0 a different name -- it should make a new expr for that
  UTL_TMFamily *dianaMethod4 =
    (UTL_TMFamily *)TR_FindSymbol("DianaMethod4", EV_MID_TM_FAMILY);
  CHECK(dianaMethod4 != NULL);
  block0->PutExecObject(*dianaMethod4);

  CHECK(arg0 != block0->GetArg(0));
  CHECK(arg1_0 == block0->GetArg(1, 0));
  CHECK(arg1_1 == block0->GetArg(1, 1));
  CHECK(arg1_2 == block0->GetArg(1, 2));
  CHECK(arg2_0 == block0->GetArg(2, 0));
  CHECK(arg2_1 == block0->GetArg(2, 1));
  CHECK(arg2_2 == block0->GetArg(2, 2));
  CHECK(arg3 == block0->GetArg(3));

  // the new arg has a default value of 4.2 -- make sure this all got propagated to
  // who inherits from it
  CHECK_EQUAL("DianaMethod4", clonedBlock0->GetExecObjectName());
  CHECK_EQUAL("4.2", clonedBlock0->GetArg(0)->GetValue(NATURAL_FORMAT));

}

TEST(TestCopyPaste)
{
  // For Copy/Paste, when the block arguments are copied in UTL_TMBaseExec::CopyParams
  // we should not be reusing the expressions or maintaining inheritance.

  UTL_UTest *dianaTest2 = TR_FindTestGroupUTest("DianaTest2");
  UTL_UTest *dianaCopy = TR_FindTestGroupUTest("DianaTestForCopy");

  // copy from DianaTestForCopy which inherits from DianaTest2
  //UUT_Block *block1 = dianaCopy->GetBlock(0);
  UUT_Block *block1 = dianaTest2->GetBlock(0);
  UTL_UTestBlockClipboard::Copy(block1);

  // paste it into DianaTest2 -- the inheritance contained in the original block
  // should be gone 
  //UTL_UTestBlockClipboard::Paste(dianaTest2, 1);
  //UUT_Block *blockCopy = dianaTest2->GetBlock(1);
  UTL_UTestBlockClipboard::Paste(dianaTest2, 2);
  UUT_Block *blockCopy = dianaTest2->GetBlock(2);
  CHECK_EQUAL("Block_0_1", blockCopy->GetTitle());

  Expr *arg = blockCopy->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(3);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  // make sure it got propagated to what inherits from me
  CHECK_EQUAL(3, dianaCopy->GetNumBlocks(false));

  // now paste it into a test that is inherited -- this should make all the blocks local
  UTL_UTestBlockClipboard::Paste(dianaCopy, 1);
  CHECK_EQUAL(true, dianaCopy->BlocksAreLocal());

  // Because the pasting of blockCopy in DianaTest2 propagated that block insertion
  // to DianaTestForCopy, DianaTestForCopy now has a block named Block_0_1. So the
  // paste of dianaCopy into DianaTestForCopy will name it Block_0_2.
  blockCopy = dianaCopy->GetBlock(1);
  CHECK_EQUAL("Block_0_2", blockCopy->GetTitle());

  arg = blockCopy->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = blockCopy->GetArg(3);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

}


bool CheckCellInheritance(bool inherited, UUT_Block *block)
{
  bool inheritCheckPassed = true;

  UTL_ToolCellInfo::CellAttributes inheritedAttr = UTL_ToolCellInfo::IS_INHERITED;
  int startRow = UUT_Block::GetStaticNumRows();

  // This expects to be passed Block_0 of DianaUtest3 below that inherited from DianaTest3
  UTL_ToolCellData cellData = block->GetCellData(1, 0); // title
  UTL_ToolCellInfo::CellAttributes cellAttr = cellData.GetCellAttributes();
  bool thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(1, 1); // enable
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(1, 2); // exec
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(1, 3); // value
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(1, 4); // result
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(1, 5); // cof
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(1, 6); // breakpoint is never inherited
  cellAttr = cellData.GetCellAttributes();
  thisPassed = ((cellAttr & inheritedAttr) == 0);
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 1, 1); // Float1
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 1, 2); // Bool1
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 1, 3); // String1
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 1, 4); // FloatArrayOf, row 0
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 2, 4); // FloatArrayOf, row 1
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 3, 4); // FloatArrayOf, row 2
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 1, 5); // IntArray
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  cellData = block->GetCellData(startRow + 1, 6); // OutInt
  cellAttr = cellData.GetCellAttributes();
  thisPassed = (inherited == ((cellAttr & inheritedAttr) != 0));
  if (!thisPassed) inheritCheckPassed = thisPassed;

  return inheritCheckPassed;
}

TEST(MakeBlockLocalAndCellMatrix)
{
  UNO_TestGroup *dianaTG1 = (UNO_TestGroup *)TR_FindSymbol("DianaTest1", EV_TESTGROUP);
  UTL_UTest     *dianaUtest1 = dianaTG1->GetTestGroupExecObj();

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaUTest3");  
  flowNode->CreateTestGroup();

  UTL_UTest *dianaUtest3 = TR_FindTestGroupUTest("DianaUTest3");
  dianaUtest3->Inherit(dianaUtest1);

  // Check the inheritance -- yes this is redundant with test above, but just be sure
  UUT_Block *block1  = dianaUtest3->GetBlock(0);
  Expr *arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block1->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2);
  CHECK_EQUAL("foo", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(4);
  CHECK_EQUAL("10 .. 50[5]", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(5, 0);
  CHECK_EQUAL("#->IntParam", arg->GetString());
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // check the inherited flag in the cell matrix
  CHECK(CheckCellInheritance(true, block1));

  // title cell, exec obj cell, and array-of empty cell should all indicate that
  // editing them will require all blocks to become local -- that part tested in next 3
  // tests -- here just make sure the cell matrix API is working for those cells
  int startRow = UUT_Block::GetStaticNumRows();
  UTL_ToolCellData cellData = dianaUtest3->GetCellData(0, 1, 0); // title
  CHECK_EQUAL("Block_0", cellData.GetDisplayString(ev_ShowValue));
  CHECK(cellData.HasMakeLocalSideEffects());

  cellData = dianaUtest3->GetCellData(0, 1, 2);  // exec object
  CHECK_EQUAL("DianaMethod1", cellData.GetDisplayString(ev_ShowValue));
  CHECK(cellData.HasMakeLocalSideEffects());

  cellData = dianaUtest3->GetCellData(0, startRow + 4, 4); // array-of empty cell
  CHECK(cellData.HasMakeLocalSideEffects());

  // spot check enable cell, float arg and existing array-of cell to make sure
  // HasMakeLocalSideEffects returns false
  cellData = dianaUtest3->GetCellData(0, 1, 1);  // enable
  CHECK_EQUAL("FALSE", cellData.GetDisplayString(ev_ShowValue));
  CHECK(!cellData.HasMakeLocalSideEffects());

  cellData = dianaUtest3->GetCellData(0, startRow + 1, 1);  // Float1 arg
  CHECK_EQUAL("100V", cellData.GetDisplayString(ev_ShowValue));
  CHECK(!cellData.HasMakeLocalSideEffects());

  cellData = dianaUtest3->GetCellData(0, startRow + 3, 4); // last array-of value
  CHECK_EQUAL("300.3", cellData.GetDisplayString(ev_ShowValue));
  CHECK(!cellData.HasMakeLocalSideEffects());


  // Now explicitly make the block local -- the expr are no longer inherited and all
  // the values are local
  dianaUtest3->MakeAllInheritedBlocksLocal();
  CHECK_EQUAL(true, dianaUtest3->BlocksAreLocal());

  // check the inherited flag in the cell matrix
  CHECK(CheckCellInheritance(false, block1));

  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arg = block1->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2);
  CHECK_EQUAL("foo", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(3, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(3, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(3, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(4);
  CHECK_EQUAL("10 .. 50[5]", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(5, 0);
  CHECK_EQUAL("#->IntParam", arg->GetString());
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
}


TEST(TestInsertDeleteBlock)
{
  // DianaTestForInsertDeleteBlock inherits from DianaTest3
  UTL_UTest *dianaTest3 = TR_FindTestGroupUTest("DianaTest3");
  UTL_UTest *dianaIDB = TR_FindTestGroupUTest("DianaTestForInsertDeleteBlock");

  // make sure block insert/delete in DianaTest3 is propagated to 
  // DianaTestForInsertDeleteBlock
  dianaTest3->InsertBlock(1); 
  UUT_Block *block1 = dianaTest3->GetBlock(1);
  block1->PutExecObject("DianaMethod2"); 
  CHECK_EQUAL(3, dianaTest3->GetNumBlocks(false)); // DianaTest3 will have 3 blocks now

  // the inherited block should have 3 blocks 
  // check for equal titles and spot check args for inheritance
  CHECK_EQUAL(3, dianaIDB->GetNumBlocks(false));
  CHECK_EQUAL(dianaTest3->GetBlock(1)->GetTitle(), dianaIDB->GetBlock(1)->GetTitle());
  block1 = dianaIDB->GetBlock(1);
  Expr *arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  CHECK_EQUAL(false, dianaIDB->BlocksAreLocal());
  arg = block1->GetArg(0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());


  // now delete that block that I just added
  dianaTest3->DeleteBlock(1);
  CHECK_EQUAL(2, dianaTest3->GetNumBlocks(false)); // DianaTest3 will have 2 blocks now
  CHECK_EQUAL(2, dianaIDB->GetNumBlocks(false));
  CHECK_EQUAL(dianaTest3->GetBlock(0)->GetTitle(), dianaIDB->GetBlock(0)->GetTitle());
  CHECK_EQUAL(dianaTest3->GetBlock(1)->GetTitle(), dianaIDB->GetBlock(1)->GetTitle());
  CHECK_EQUAL(false, dianaIDB->BlocksAreLocal());

  // Now insert into the inherited test -- this should make all the blocks local
  dianaIDB->InsertBlock(1);  
  CHECK_EQUAL(true, dianaIDB->BlocksAreLocal());
  CHECK_EQUAL(3, dianaIDB->GetNumBlocks(false));
  UUT_Block *block0 = dianaIDB->GetBlock(0);
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  block1 = dianaIDB->GetBlock(1);
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  // now delete all the blocks so it reinherits
  dianaIDB->DeleteBlock(2);
  CHECK_EQUAL(2, dianaIDB->GetNumBlocks(false));
  CHECK_EQUAL(true, dianaIDB->BlocksAreLocal());
  dianaIDB->DeleteBlock(1);
  CHECK_EQUAL(1, dianaIDB->GetNumBlocks(false));
  CHECK_EQUAL(true, dianaIDB->BlocksAreLocal());
  dianaIDB->DeleteBlock(0);
  CHECK_EQUAL(2, dianaIDB->GetNumBlocks(false));
  CHECK_EQUAL(false, dianaIDB->BlocksAreLocal());
}

TEST(TestExecObjectPropagation)
{
  EVO_FlowNode *flowNode = 
    new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTestForExecObjectPropagation");  
  flowNode->CreateTestGroup();

  UTL_UTest *dianaTest4 = TR_FindTestGroupUTest("DianaTest4");
  UTL_UTest *execObjPropTest = TR_FindTestGroupUTest("DianaTestForExecObjectPropagation");
  execObjPropTest->Inherit(dianaTest4);

  //check existing exec object is DianaMethod1
  UUT_Block *test4Block0 = dianaTest4->GetBlock(0);
  CHECK_EQUAL("DianaMethod1", test4Block0->GetExecObject()->GetName());
  UUT_Block *block0 = execObjPropTest->GetBlock(0);
  CHECK_EQUAL("DianaMethod1", block0->GetExecObject()->GetName());

  // change the exec in dianaTest4 and make sure it is propagated
  test4Block0->PutExecObject("DianaMethod2");
  CHECK_EQUAL("DianaMethod2", test4Block0->GetExecObject()->GetName());
  CHECK_EQUAL("DianaMethod2", block0->GetExecObject()->GetName());
  CHECK_EQUAL(false, execObjPropTest->BlocksAreLocal());
}

TEST(MakeLocalWhenTitleChanges)
{
  // NOTE: this test and the next two are almost identical except for what I am changing
  // How can I make this code common??
  // The checks after the change is made are slightly different depending on what I
  // changed.
  UNO_TestGroup *dianaTG1 = 
    (UNO_TestGroup *)TR_FindSymbol("DianaTestForMakeLocalTest", EV_TESTGROUP);
  UTL_UTest     *dianaUtest1 = dianaTG1->GetTestGroupExecObj();

  EVO_FlowNode *flowNode = 
    new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTestForMakeLocalTest2");  
  flowNode->CreateTestGroup();

  UTL_UTest *dianaUtest2 = TR_FindTestGroupUTest("DianaTestForMakeLocalTest2");
  dianaUtest2->Inherit(dianaUtest1);

  // Check the inheritance -- somewhat redundant with above tests, but have 2 blocks now
  UUT_Block *block0  = dianaUtest2->GetBlock(0);
  Expr *arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block0->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK_EQUAL("100.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK_EQUAL("200.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK_EQUAL("300.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(3);
  CHECK_EQUAL("42", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  UUT_Block *block1  = dianaUtest2->GetBlock(1);
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block1->GetArg(0);
  CHECK_EQUAL("200V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK_EQUAL("101.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK_EQUAL("202.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK_EQUAL("303.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK_EQUAL("101.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK_EQUAL("202.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK_EQUAL("303.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK_EQUAL("24", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  CHECK_EQUAL(false, dianaUtest2->BlocksAreLocal());

  // first change the title of a block in dianaUtest1 and make sure it was propagated
  // to dianaUtest2
  UUT_Block *test1Block0  = dianaUtest1->GetBlock(0);
  EV_String origTitle(dianaUtest1->GetTitle(0));
  test1Block0->SetTitle("NewTitleShouldPropagate");
  CHECK_EQUAL("NewTitleShouldPropagate", block0->GetTitle());
  CHECK_EQUAL(false, dianaUtest2->BlocksAreLocal());

  // now change it back in case any other test downstream might be using it
  test1Block0->SetTitle(origTitle.getString());

  // change the title in the second block and make sure everything is local now
  block1->SetTitle("NewTitle");
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(3);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
}

TEST(MakeLocalWhenExecChanges)
{
  // NOTE: this test, the previous one and the next one are almost identical except
  // for what I am changing. How can I make this code common?? 
  // The checks after the change is made are slightly different depending on what I
  // changed.
  UNO_TestGroup *dianaTG1 = 
    (UNO_TestGroup *)TR_FindSymbol("DianaTestForMakeLocalTest", EV_TESTGROUP);
  UTL_UTest     *dianaUtest1 = dianaTG1->GetTestGroupExecObj();

  EVO_FlowNode *flowNode = 
    new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTestForMakeLocalTest3");  
  flowNode->CreateTestGroup();

  UTL_UTest *dianaUtest2 = TR_FindTestGroupUTest("DianaTestForMakeLocalTest3");
  dianaUtest2->Inherit(dianaUtest1);

  // Check the inheritance -- somewhat redundant with above tests, but have 2 blocks now
  UUT_Block *block0  = dianaUtest2->GetBlock(0);
  Expr *arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block0->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK_EQUAL("100.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK_EQUAL("200.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK_EQUAL("300.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(3);
  CHECK_EQUAL("42", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  UUT_Block *block1  = dianaUtest2->GetBlock(1);
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block1->GetArg(0);
  CHECK_EQUAL("200V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK_EQUAL("101.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK_EQUAL("202.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK_EQUAL("303.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK_EQUAL("101.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK_EQUAL("202.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK_EQUAL("303.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK_EQUAL("24", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  CHECK_EQUAL(false, dianaUtest2->BlocksAreLocal());


  // change the exec in the first block and make sure everything is local now
  block0->PutExecObject("DianaMethod1");
  CHECK_EQUAL(true, dianaUtest2->BlocksAreLocal());

  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  // make sure the new exec went in -- it has 6 args
  CHECK_EQUAL(6, block0->GetNumArgs());

  arg = block0->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  // arg 3 is the empty array-of, nothing to check
  arg = block0->GetArg(4);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(5);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
}

TEST(MakeLocalWhenArrayOfChanges)
{
  // NOTE: this test and the previous two are almost identical except for what I am
  // changing. How can I make this code common??
  UNO_TestGroup *dianaTG1 = 
    (UNO_TestGroup *)TR_FindSymbol("DianaTestForMakeLocalTest", EV_TESTGROUP);
  UTL_UTest     *dianaUtest1 = dianaTG1->GetTestGroupExecObj();

  EVO_FlowNode *flowNode = 
    new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTestForMakeLocalTest4");  
  flowNode->CreateTestGroup();

  UTL_UTest *dianaUtest2 = TR_FindTestGroupUTest("DianaTestForMakeLocalTest4");
  dianaUtest2->Inherit(dianaUtest1);

  // Check the inheritance -- somewhat redundant with above tests, but have 2 blocks now
  UUT_Block *block0  = dianaUtest2->GetBlock(0);
  Expr *arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block0->GetArg(0);
  CHECK_EQUAL("100V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK_EQUAL("100.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK_EQUAL("200.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK_EQUAL("300.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(3);
  CHECK_EQUAL("42", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  UUT_Block *block1  = dianaUtest2->GetBlock(1);
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK_EQUAL("TRUE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK_EQUAL("FALSE", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  arg = block1->GetArg(0);
  CHECK_EQUAL("200V", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK_EQUAL("101.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK_EQUAL("202.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK_EQUAL("303.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK_EQUAL("101.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK_EQUAL("202.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK_EQUAL("303.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK_EQUAL("24", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  CHECK_EQUAL(false, dianaUtest2->BlocksAreLocal());
  CHECK_EQUAL(false, block0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(false, block0->IsArrayOfArgLocal(2));
  CHECK_EQUAL(false, block1->IsArrayOfArgLocal(1));
  CHECK_EQUAL(false, block1->IsArrayOfArgLocal(2));

  // add a value to the array-of -- the blocks should not be local only the array-of
  // args in this group in block0
  int startRow = UUT_Block::GetStaticNumRows();
  block0->SetCellValue(startRow + 4, 2, "400.4");
  CHECK_EQUAL(false, dianaUtest2->BlocksAreLocal());
  CHECK_EQUAL(true, block0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(true, block0->IsArrayOfArgLocal(2));
  CHECK_EQUAL(false, block1->IsArrayOfArgLocal(1));
  CHECK_EQUAL(false, block1->IsArrayOfArgLocal(2));

  // now only the cells in the array-of group should be local
  // everything else should still be inherited
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 3);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  CHECK_EQUAL("400.4", arg->GetValue(NATURAL_FORMAT));  // just check the new value
  arg = block0->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(3);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // block 1 should not be effected
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(1, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 0);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 1);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(2, 2);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block1->GetArg(3);
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // there should be 8 rows in the cell matrix and 4 elements in the array-of
  int numCellRows = block0->GetNumCellRows();
  int arrLen = block0->GetArgArrayLen(1);
  int expectedNumRows = UUT_Block::GetStaticNumRows() + 6;
  CHECK_EQUAL(expectedNumRows, numCellRows);
  CHECK_EQUAL(4, arrLen);

  // now delete all the rows in the array-of group, it should reinherit
  // after each deletion make sure it is still local until the last row is deleted
  block0->DeleteArrayOfElem(startRow + 4, 3);
  arg = block0->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arrLen = block0->GetArgArrayLen(1);
  numCellRows = block0->GetNumCellRows();

  block0->DeleteArrayOfElem(startRow + 3, 3);
  arg = block0->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arrLen = block0->GetArgArrayLen(1);
  numCellRows = block0->GetNumCellRows();

  block0->DeleteArrayOfElem(startRow + 2, 3);
  arg = block0->GetArg(1, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK(!arg->IsInherited() && arg->IsValueLocal());

  arrLen = block0->GetArgArrayLen(1);
  numCellRows = block0->GetNumCellRows();

  // this is the last row, now it should be reinherited
  block0->DeleteArrayOfElem(startRow + 1, 3);

  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 0);
  CHECK_EQUAL("100.1", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 1);
  CHECK_EQUAL("200.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(1, 2);
  CHECK_EQUAL("300.3", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 0);
  CHECK_EQUAL("100.2", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 1);
  CHECK_EQUAL("200.4", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());
  arg = block0->GetArg(2, 2);
  CHECK_EQUAL("300.6", arg->GetValue(NATURAL_FORMAT));
  CHECK(arg->IsInherited() && !arg->IsValueLocal());

  // make sure cell matrix was restored
  // there should be 7 rows in the cell matrix and 3 elements in the array-of
  numCellRows = block0->GetNumCellRows();
  arrLen = block0->GetArgArrayLen(1);
  CHECK_EQUAL(startRow + 5, numCellRows);
  CHECK_EQUAL(3, arrLen);
}

TEST(TestDeviceSetupInheritance)
{
    UNO_TestGroup *parentTG = (UNO_TestGroup *)TR_FindSymbol("TG_DeviceSetupParent", EV_TESTGROUP);
    CHECK(parentTG);

    UTL_UTest     *parentUTest = parentTG->GetTestGroupExecObj();
    CHECK(parentUTest);
    parentUTest->IsBeingLoadedByTestTool(); // Force creation of cell matrix

    UNO_TestGroup *inheritedTG = (UNO_TestGroup *)TR_FindSymbol("TG_MakeDeviceSetupLocal", EV_TESTGROUP);
    CHECK(inheritedTG);

    UTL_UTest     *inheritedUTest = inheritedTG->GetTestGroupExecObj();
    CHECK(inheritedUTest);
    inheritedUTest->IsBeingLoadedByTestTool(); // Force creation of cell matrix

    UUT_Block *parentBlock0  = parentUTest->GetBlock(0);
    CHECK(parentBlock0);
    CHECK(parentBlock0->IsDeviceSetupLocal());
    CHECK(parentBlock0->IsExitLocal());

    UUT_Block *parentBlock1  = parentUTest->GetBlock(1);
    CHECK(parentBlock1);
    CHECK(parentBlock1->IsDeviceSetupLocal());
    CHECK(parentBlock1->IsExitLocal());

    UUT_Block *inheritedBlock0  = inheritedUTest->GetBlock(0);
    CHECK(inheritedBlock0);
    CHECK(!inheritedBlock0->IsDeviceSetupLocal());
    CHECK(inheritedBlock0->IsExitLocal());

    // It is the opposite for block 1 for the DeviceSetups
    UUT_Block *inheritedBlock1  = inheritedUTest->GetBlock(1);
    CHECK(inheritedBlock1);
    CHECK(inheritedBlock1->IsDeviceSetupLocal());
    CHECK(!inheritedBlock1->IsExitLocal());

    // for the first block, the Setup DeviceSetup is inherited to the inherited block
    // So they should be the same BaseSymbol object
    CHECK(parentBlock0->GetDeviceSetup() == inheritedBlock0->GetDeviceSetup());
    // The Exit DeviceSetup is local to the block in this test case
    CHECK(parentBlock0->GetExit() != inheritedBlock0->GetExit());

    // The Setup DeviceSetup is not local to the inherited block in this test case
    CHECK(parentBlock1->GetDeviceSetup() != inheritedBlock1->GetDeviceSetup());
    // for the second block, the Exit DeviceSetup is inherited to the inherited block
    // So they should be the same BaseSymbol object
    CHECK(parentBlock1->GetExit() == inheritedBlock1->GetExit());

    static const int startDeviceSetupRow = 15;
    // __Block[0]
    {
        {
            int row = 6;
            // have to reference everything due to CHECK and CHECK_EQUAL
            auto validateRows = [&](int rowI, std::string tagI, std::string taskI, std::string valueI, std::string commentI) -> void
            {
                // parent
                CHECK_EQUAL(tagI, parentBlock0->GetCellData(rowI, 1).GetDisplayString(ev_ShowValue));
                CHECK_EQUAL(taskI, parentBlock0->GetCellData(rowI, 2).GetDisplayString(ev_ShowValue));
                auto ee = parentBlock0->GetCellData(rowI, 4).GetExpr();
                CHECK(ee);
                CHECK_EQUAL(valueI, ee->DisplayCell(ev_ShowValue));
                CHECK_EQUAL(commentI, parentBlock0->GetCellData(rowI, 5).GetDisplayString(ev_ShowValue));

                // inherited
                CHECK_EQUAL(tagI, inheritedBlock0->GetCellData(rowI, 1).GetDisplayString(ev_ShowValue));
                CHECK_EQUAL(taskI, inheritedBlock0->GetCellData(rowI, 2).GetDisplayString(ev_ShowValue));
                ee = inheritedBlock0->GetCellData(rowI, 4).GetExpr();
                CHECK(ee);
                CHECK_EQUAL(valueI, ee->DisplayCell(ev_ShowValue));
                CHECK_EQUAL(commentI, inheritedBlock0->GetCellData(rowI, 5).GetDisplayString(ev_ShowValue));
            };
            // verify the data in parent and inherited
            validateRows(row, "DS4", "Vref", "1.1V", "Parent Row");

            // Modify block in the parent and verify the data IS updated in the inherited DeviceSetups for Entry
            {
                std::string tag = "SR7";
                std::string value = "2.2V";
                std::string comment = "Updated Parent Row";
                // modify parent
                parentBlock0->SetCellValue(row, 1, tag.c_str()); // tag
                parentBlock0->SetCellValue(row, 4, value.c_str()); // value
                parentBlock0->SetCellValue(row, 5, comment.c_str()); // comment

                // verify the data in parent and inherited
                validateRows(row, tag, "Vref", value, comment);
            }
        }

        // Modify block in the parent and verify the data IS NOT updated in the inherited DeviceSetups for Exit
        {
            CHECK_EQUAL(5, parentBlock0->GetExit()->getNumRows());
            CHECK_EQUAL(2, inheritedBlock0->GetExit()->getNumRows());
            CHECK(parentBlock0->GetExit()->getNumRows() != inheritedBlock0->GetExit()->getNumRows());

            CHECK_EQUAL("ES0", parentBlock0->GetCellData(startDeviceSetupRow, 1).GetDisplayString(ev_ShowValue));
            CHECK_EQUAL("ES1", inheritedBlock0->GetCellData(startDeviceSetupRow, 1).GetDisplayString(ev_ShowValue));

            // Modify parent DeviceSetup and verify no change happens to the inherited block
            parentBlock0->SetCellValue(startDeviceSetupRow, 1, "ES6"); // tag
            CHECK_EQUAL("ES6", parentBlock0->GetCellData(startDeviceSetupRow, 1).GetDisplayString(ev_ShowValue));
            CHECK_EQUAL("ES1", inheritedBlock0->GetCellData(startDeviceSetupRow, 1).GetDisplayString(ev_ShowValue));
        }
    }
    parentUTest->IsBeingLoadedByTestTool(); // Force creation of cell matrix
    inheritedUTest->IsBeingLoadedByTestTool(); // Force creation of cell matrix

    // __Block[1]
    {
        {
            std::string tag = "ES2";
            std::string task = "Vref";
            std::string value = "3.5V";
            std::string comment = "ExitParentComment";
            // verify the data in parent and inherited
            CHECK_EQUAL(tag, parentBlock1->GetCellData(startDeviceSetupRow, 1).GetDisplayString(ev_ShowValue));
            CHECK_EQUAL(task, parentBlock1->GetCellData(startDeviceSetupRow, 2).GetDisplayString(ev_ShowValue));
            auto ee = parentBlock1->GetCellData(startDeviceSetupRow, 4).GetExpr();
            CHECK(ee);
            CHECK_EQUAL(value, ee->DisplayCell(ev_ShowValue));
            CHECK_EQUAL(comment, parentBlock1->GetCellData(startDeviceSetupRow, 5).GetDisplayString(ev_ShowValue));

            // inherited
            int inheritRow = 15;
            CHECK_EQUAL(tag, inheritedBlock1->GetCellData(inheritRow, 1).GetDisplayString(ev_ShowValue));
            CHECK_EQUAL(task, inheritedBlock1->GetCellData(inheritRow, 2).GetDisplayString(ev_ShowValue));
            ee = inheritedBlock1->GetCellData(inheritRow, 4).GetExpr();
            CHECK(ee);
            CHECK_EQUAL(value, ee->DisplayCell(ev_ShowValue));
            CHECK_EQUAL(comment, inheritedBlock1->GetCellData(inheritRow, 5).GetDisplayString(ev_ShowValue));

            // Modify block in the parent and verify the data IS updated in the inherited DeviceSetups for Entry
            {
                std::string tag = "ES6";
                // modify parent
                parentBlock1->SetCellValue(startDeviceSetupRow, 1, tag.c_str());
                CHECK_EQUAL(tag, parentBlock1->GetCellData(startDeviceSetupRow, 1).GetDisplayString(ev_ShowValue));
                CHECK_EQUAL(tag, inheritedBlock1->GetCellData(inheritRow, 1).GetDisplayString(ev_ShowValue));
            }
        }
    }
}

/*
TEST(ResultsProcessingInheritTest)
{
    UNO_TestGroup *parentTG = (UNO_TestGroup *)TR_FindSymbol("TG_ResultsProcessingParent", EV_TESTGROUP);
    CHECK(parentTG);

    UTL_UTest     *parentUTest = parentTG->GetTestGroupExecObj();
    CHECK(parentUTest);
    parentUTest->IsBeingLoadedByTestTool(); // Force creation of cell matrix

    UNO_TestGroup *inheritedTG = (UNO_TestGroup *)TR_FindSymbol("TG_ResultsProcessingInherit", EV_TESTGROUP);
    CHECK(inheritedTG);

    UTL_UTest     *inheritedUTest = inheritedTG->GetTestGroupExecObj();
    CHECK(inheritedUTest);
    inheritedUTest->IsBeingLoadedByTestTool(); // Force creation of cell matrix

    // validate the inherited data
    UUT_Block *parentBlock0  = parentUTest->GetBlock(0);
    CHECK(parentBlock0);
    CHECK(parentUTest->BlocksAreLocal() == true);

    UUT_Block *inheritedBlock0  = inheritedUTest->GetBlock(0);
    CHECK(inheritedBlock0);
    CHECK(inheritedUTest->BlocksAreLocal() == false);

    {
        // Validate inherited data cells match, where applicable
        int startRpRow = 7;
        auto parentCell = parentBlock0->GetCellData(startRpRow, 1);
        auto inheritCell = inheritedBlock0->GetCellData(startRpRow, 1);
        CHECK(parentCell.GetDisplayString(ev_ShowValue) == inheritCell.GetDisplayString(ev_ShowValue)); // Tag

        // TODO: Currently, inheritance for this is broken
        // parentCell = parentBlock0->GetCellData(startRpRow, 2);
        // inheritCell = inheritedBlock0->GetCellData(startRpRow, 2);
        // CHECK(parentCell.GetDisplayString(ev_ShowValue) == inheritCell.GetDisplayString(ev_ShowValue)); // Enable

        parentCell = parentBlock0->GetCellData(startRpRow, 3);
        inheritCell = inheritedBlock0->GetCellData(startRpRow, 3);
        CHECK(std::string(parentCell.GetDisplayString(ev_ShowValue)) == std::string(inheritCell.GetDisplayString(ev_ShowValue))); // Exec

        parentCell = parentBlock0->GetCellData(startRpRow, 5);
        inheritCell = inheritedBlock0->GetCellData(startRpRow, 5);
        CHECK(std::string(parentCell.GetDisplayString(ev_ShowValue)) == std::string(inheritCell.GetDisplayString(ev_ShowValue))); // Comment

        {
            // change data in parent and validate propagation
            std::string tagValue = "RP22";
            parentBlock0->SetCellValue(startRpRow, 1, tagValue.c_str()); // Change Value

            parentCell = parentBlock0->GetCellData(startRpRow, 1);
            inheritCell = inheritedBlock0->GetCellData(startRpRow, 1);
            CHECK(std::string(parentCell.GetDisplayString(ev_ShowValue)) == tagValue); // Check cell string changed to expected in parent
            CHECK(std::string(parentCell.GetDisplayString(ev_ShowValue)) == std::string(inheritCell.GetDisplayString(ev_ShowValue))); // Tag

        }
    }

    // UUT_Block *parentBlock1  = parentUTest->GetBlock(1);
    // CHECK(parentBlock1);
    // CHECK(parentBlock1->IsDeviceSetupLocal());
    // CHECK(parentBlock1->IsExitLocal());

    // UUT_Block *inheritedBlock1  = inheritedUTest->GetBlock(1);
    // CHECK(inheritedBlock1);
    // CHECK(inheritedBlock1->IsDeviceSetupLocal());
    // CHECK(!inheritedBlock1->IsExitLocal());

}
*/
TEST(ArrayOfTagNameChanges)
{
  UTL_UTest *dianaUtest2 = TR_FindTestGroupUTest("DianaTest2");

  EVO_FlowNode *flowNode = 
    new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTestForTagNames");  
  flowNode->CreateTestGroup();

  UTL_UTest *dianaForNames = TR_FindTestGroupUTest("DianaTestForTagNames");
  dianaForNames->Inherit(dianaUtest2);

  // verify array-of group is not local
  UUT_Block *forNamesBlock0 = dianaForNames->GetBlock(0);
  CHECK_EQUAL(false, forNamesBlock0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(false, forNamesBlock0->IsArrayOfArgLocal(2));

  // change tag name in dianaUtest2 and see that it propagates
  UUT_Block *test2Block0 = dianaUtest2->GetBlock(0);
  test2Block0->SetArrayOfGroupTagName(1, 0, "NewTagName");
  CHECK_EQUAL("NewTagName", forNamesBlock0->GetArrayOfGroupTagName(1, 0));
  CHECK_EQUAL(false, forNamesBlock0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(false, forNamesBlock0->IsArrayOfArgLocal(2));

  // now change tag name in dianaForNames and see that the array-of becomes local
  forNamesBlock0->SetArrayOfGroupTagName(1, 0, "AnotherNewTagName");
  CHECK_EQUAL("AnotherNewTagName", forNamesBlock0->GetArrayOfGroupTagName(1, 0));
  CHECK_EQUAL(true, forNamesBlock0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(true, forNamesBlock0->IsArrayOfArgLocal(2));

  // delete all the rows so that it reinherits
  int startRow = UUT_Block::GetStaticNumRows();
  forNamesBlock0->DeleteArrayOfElem(startRow + 3, 3);
  forNamesBlock0->DeleteArrayOfElem(startRow + 2, 3);
  forNamesBlock0->DeleteArrayOfElem(startRow + 1, 3);
  CHECK_EQUAL("NewTagName", forNamesBlock0->GetArrayOfGroupTagName(1, 0));
  CHECK_EQUAL(false, forNamesBlock0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(false, forNamesBlock0->IsArrayOfArgLocal(2));

  // now add a row by setting the tag name
  forNamesBlock0->SetArrayOfGroupTagName(1, 3, "YetAnotherNewTagName");
  CHECK_EQUAL("YetAnotherNewTagName", forNamesBlock0->GetArrayOfGroupTagName(1, 3));
  CHECK_EQUAL(true, forNamesBlock0->IsArrayOfArgLocal(1));
  CHECK_EQUAL(true, forNamesBlock0->IsArrayOfArgLocal(2));
}

//-----------------------------------------------------------------------------

bool loadMyUnso()
{
  // load my .un.so
  const char *unso = "./libTestFunc.un.so";
  bool dlstat = true;
  if (access(unso, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(unso, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso << ", F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat)
    return UTL_MidData::InstallTableIntoSharedMemory();

  return dlstat;
}

//-----------------------------------------------------------------------------
bool findSymbols()
{
  setenv("UT_BYPASS_DESTROY", "set", 1);
  testGrp1 = static_cast<UNO_TestGroup *>(TR_FindSymbol("UTest1", EV_TESTGROUP));
  testGrp2 = static_cast<UNO_TestGroup *>(TR_FindSymbol("UTest2", EV_TESTGROUP));
  testGrp3 = static_cast<UNO_TestGroup *>(TR_FindSymbol("UTest3", EV_TESTGROUP));
  testGrp4 = static_cast<UNO_TestGroup *>(TR_FindSymbol("UTest4", EV_TESTGROUP));
  return (testGrp1 && testGrp2 && testGrp3 && testGrp4);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("Inherit.uno", loadMyUnso, findSymbols);

//==============================================================================
