////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxSutMacros.h>
#include <EVO_CTest.hxx>
#include <UTL_MidData.h>
#include <dlfcn.h>
#include <Unison.h>

//-----------------------------------------------------------------------------
TEST(CTestGroup)
{
  EVO_CTest *ctest = TR_FindTestGroupCTest("CTest_1");
  CHECK(ctest);

  StringS name("CTest_1");
  TestGroup test(name);
  CHECK(test.Valid());

  CHECK_EQUAL(3,                          test.GetNumberOfEntryObjects());
  CHECK_EQUAL(FunctionCall("EntryFunc0"), test.GetEntryObject(0));
  CHECK_EQUAL(FunctionCall("EntryFunc1"), test.GetEntryObject(1));
  CHECK_EQUAL(FunctionCall("EntryFunc2"), test.GetEntryObject(2));

  CHECK_EQUAL(2,                          test.GetNumberOfExitObjects());
  CHECK_EQUAL(FunctionCall("ExitFunc0"),  test.GetExitObject(0));
  CHECK_EQUAL(FunctionCall("ExitFunc1"),  test.GetExitObject(1));

  Expr *expr = ctest->GetResultPtr(); CHECK(expr);
  expr->Jam("TM_RESULT:TM_FAIL");
  CHECK_EQUAL(TMResultM(TM_FAIL), test.GetTestResult());

  CHECK_EQUAL(-1, test.GetExitedPorts());
  CHECK_EQUAL(2,  test.GetNumberOfPorts());
  expr = ctest->GetPortPtr(0);               CHECK(expr);
  Expression ee = test.GetPortExpression(0); CHECK(ee.Valid());
  CHECK_EQUAL(expr->GetValue(NATURAL_FORMAT), ee.GetDisplayString());

  CHECK_EQUAL(1, test.GetNumberOfPortActions());
  expr = ctest->GetPortActionPtr(0);      CHECK(expr);
  ee   = test.GetPortActionExpression(0); CHECK(ee.Valid());
  CHECK_EQUAL(expr->GetValue(NATURAL_FORMAT), ee.GetDisplayString());

  CHECK_EQUAL(IntM(UTL_VOID), test.GetPortCounts(0));

  CHECK_EQUAL(CONCURRENT_TESTGROUP, test.GetTestGroupType());
  CHECK_EQUAL("1e+06",              test.GetMajorIdString());
  CHECK_EQUAL(1000000,              test.GetMajorId());
  test.SetMajorId(5);
  CHECK_EQUAL(5,                    test.GetMajorId());

  CHECK_EQUAL(3,                    test.GetNumberOfSections());
  CHECK_EQUAL("Section1",           test.GetSectionName(0));
  CHECK_EQUAL("Section2",           test.GetSectionName(1));
  CHECK_EQUAL("Section3",           test.GetSectionName(2));
  CHECK_EQUAL(1,                    test.GetNumberOfTestGroups(0));
  CHECK_EQUAL(0,                    test.GetNumberOfTestGroups(1));
  CHECK_EQUAL(1,                    test.GetNumberOfTestGroups(2));
  CHECK_EQUAL(TestGroup("UTest_0"), test.GetTestGroup(0, 0));
  CHECK_EQUAL(TestGroup("UTest_1"), test.GetTestGroup(2, 0));

  // negative tests: invalid parameter
  test.GetSectionName(5);
  test.GetNumberOfTestGroups(5);
  test.GetTestGroup(5, 0);
  test.GetTestGroup(0, 5);
}

//-----------------------------------------------------------------------------
TEST(CallConstructors)
{
  const char *name = "CTest_1";
  const StringS s1(name);
  TestGroup o1;
  TestGroup o2(name);
  TestGroup o3(s1);
  Object obj(name);
  o1 = o2;
  CHECK_EQUAL(o1,o2);
  o1 = obj;
  CHECK_EQUAL(o1,obj);

  TestGroup o4(TestGroup::Find(name));
  TestGroup o5(TestGroup::Find(s1));

  CHECK_EQUAL(o4,o2);
  CHECK_EQUAL(o5,o2);

  TestGroup o6(UTL_VOID);
  CHECK(!o6.Valid());
}


//-----------------------------------------------------------------------------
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
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("ctest.uno", init);
