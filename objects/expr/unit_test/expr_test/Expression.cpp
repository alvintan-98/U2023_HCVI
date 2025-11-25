//
// Copyright (C) LTX-Credence Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: Expression.cpp
// Created: Oct 22, 2008
// Description:
//   Unit test for general expression testing.
//

#include <unit_test/LtxSutMacros.h>
#include <Axis.hxx>
#include <UTL_UTest.h>
#include <UTL_MidData.h>
#include "include/PrivacyEnum.h"
#include "Levels.hxx"
#include "object_load.hxx"
#include "UNO_TestGroup.hxx"
#include "include/UTL_LimitTable.h"


//for dlopen
#include <dlfcn.h>
#include <unistd.h>

using namespace std;

TEST(InstallTable) 
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}

TEST(NewEnumDisplay)
{
  const char *pass = "TM_RESULT:TM_PASS";
  Expr expr(pass);
  CHECK_EQUAL(pass,expr.GetValue(NATURAL_FORMAT));

  const char *multi = "TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_NOTEST,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL";

  Expr expr2("Site(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_NOTEST, TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL)");

  CHECK_EQUAL(multi, expr2.DisplayCell(ev_ShowMultiValue));

  CHECK_EQUAL("TM_PASS", expr.GetEnumValueOnly());
  CHECK_EQUAL("TM_PASS,TM_FAIL,TM_NOTEST,TM_PASS,TM_FAIL", expr2.GetEnumValueOnly(ev_AllSites));
}


TEST(UnsignedExprArray)
{
  static unsigned uarrExpected[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
  Expr expr("UnsignedArray(1,2,3,4,5,6,7,8,9)");
  printf ("my unsigned array: %s\n", expr.GetValue(NATURAL_FORMAT));
  const ExprType *arrDataType = expr.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());

  ev_ArrayId arrId = expr.GetArrayId();
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, arrId.GetPrimitiveDataType());
  unsigned *uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected, uarr, 9);

  static unsigned uarrExpected2[] = { 10, 20, 30, 40, 50, 60, 70, 80, 90 };
  Expr expr2("Array(10U,20U,30U,40U,50U,60U,70U,80U,90U)");
  printf ("my unsigned array2: %s\n", expr2.GetValue(NATURAL_FORMAT));
  arrDataType = expr.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr2.GetArrayId().GetPrimitiveDataType());
  arrId = expr2.GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected2, uarr, 9);

  static unsigned uarrExpected3[] = 
  { 3294967295U, 3294967296U, 3294967297U, 3294967298U,3294967299U };
  Expr expr3("UnsignedArray(3294967295, 3294967296, 3294967297, 3294967298,3294967299)");
  printf ("my unsigned array3: %s\n", expr3.GetValue(NATURAL_FORMAT));
  arrDataType = expr3.GetExprType().GetIndirectType();
  CHECK(arrDataType != NULL);
  if (arrDataType != NULL)
    CHECK_EQUAL(EXPR_UNSIGNED, arrDataType->GetType());
  CHECK_EQUAL(ev_ArrayId::UNSIGNED_DATA, expr2.GetArrayId().GetPrimitiveDataType());
  arrId = expr3.GetArrayId();
  uarr = arrId.GetUnsignedArray();
  CHECK(uarr != NULL);
  if (uarr != NULL)
    CHECK_ARRAY_EQUAL(uarrExpected3, uarr, 5);

}


TEST(RenameBaseSymbol_SPR130312)
{
  EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis("DianaAxis");

  Expr *axisExpr = new(BASE_SHMINFO) Expr("&DianaAxis");

  axis->Rename("DianaNewAxis");

  CHECK_EQUAL("&DianaNewAxis", axisExpr->GetString());

  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTest");
  flowNode->CreateTestGroup("EnumFunc");
  UUT_Block *block = flowNode->GetTestGroupExecObj()->GetBlock(0); CHECK(block);
  block->SetTitle("DianaTest");     // to make sure this does not get changed

  Expr *blockExpr = new(BASE_SHMINFO) Expr("DianaTest.DianaTest.Enable");
  flowNode->Rename("DianaNewTest");
  CHECK_EQUAL("DianaNewTest.DianaTest.Enable", blockExpr->GetString());

  EVO_FlowNode *flowNode2 = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaNewTest2");

  Expr *anotherExpr = new(BASE_SHMINFO) Expr;
  anotherExpr->Change("if (DianaNewTest.DianaTest.Enable, &DianaNewTest, &DianaNewTest2)");
  flowNode->Rename("AnotherNewTest");
  CHECK_EQUAL("if (AnotherNewTest.DianaTest.Enable, &AnotherNewTest, &DianaNewTest2)",
              anotherExpr->GetString());
}


TEST(CopyFixedTypes)
{
  // check fixed types are copied corretly

  ExprType type(EXPR_OBJECT_REF);
  type.SetObjectGroupType(EV_MARGIN);

  Expr expr;
  expr.FixType(type);
  const ExprType *ftype = expr.GetArrayType(0); CHECK(ftype);
  CHECK_EQUAL(1,               expr.GetNumFixedTypes());
  CHECK_EQUAL(EXPR_OBJECT_REF, expr.GetFundementalType());
  CHECK_EQUAL(EV_MARGIN,       ftype->GetObjectGroupType());

  Expr copy(expr);
  const ExprType *ctype = copy.GetArrayType(0); CHECK(ctype);
  CHECK_EQUAL(1,               copy.GetNumFixedTypes());
  CHECK_EQUAL(EXPR_OBJECT_REF, copy.GetFundementalType());
  CHECK_EQUAL(EV_MARGIN,       ctype->GetObjectGroupType());

  copy = expr; // assign again
  ctype = copy.GetArrayType(0); CHECK(ctype);
  CHECK_EQUAL(1,               copy.GetNumFixedTypes());
  CHECK_EQUAL(EXPR_OBJECT_REF, copy.GetFundementalType());
  CHECK_EQUAL(EV_MARGIN,       ctype->GetObjectGroupType());
}

TEST(GetPrivacyFlag)
{
    Levels *level = new(BASE_SHMINFO) Levels("NewLevel");
    Expr* ee = new (BASE_SHARED_SHMINFO) Expr (level);
    Expr* noParent = new (BASE_SHARED_SHMINFO) Expr ();

    level->SetDerivedPrivacy(stgcore::Privacy::Private);
    CHECK_EQUAL(ee->GetDerivedPrivacy(), stgcore::Privacy::Private);
    level->SetDerivedPrivacy(stgcore::Privacy::Public);
    CHECK_EQUAL(ee->GetDerivedPrivacy(), stgcore::Privacy::Public);

    CHECK_EQUAL(noParent->GetDerivedPrivacy(), stgcore::Privacy::Public);
    level->Destruct();
}

// TestBlock and LimitStruct are more complicated because they are not base symbols.
// Their parents are base symbols, so we need to take the name of the expression and 
// use it to look up the relevant test block or limit struct inside of their parent
// objects
TEST(GetPrivacyFlagTestBlockLimitStruct) {
    ObjectProcess::StandAloneLoading("ExprPrivacyTest.uno");

    // Test Block expressions
    UNO_TestGroup *testGroup = static_cast<UNO_TestGroup *>(TR_FindSymbol("OnLoadConnections"));
    CHECK_ABORT_FAIL(testGroup);
    const UTL_UTest *utest = static_cast<const UTL_UTest*>(testGroup->GetTestGroupExecObj());
    CHECK_ABORT_FAIL(utest);
    UUT_Block *block0 = utest->GetBlock(0);
    CHECK_ABORT_FAIL(block0);
    Expr *block0ArgExpr = block0->GetBuiltInArgExpr(0);
    UUT_Block *block1 = utest->GetBlock(1);
    CHECK_ABORT_FAIL(block1);
    Expr *block1ArgExpr = block1->GetBuiltInArgExpr(0);
    CHECK_ABORT_FAIL(block0ArgExpr);
    CHECK_ABORT_FAIL(block1ArgExpr);

    block0->SetDerivedPrivacy(stgcore::Privacy::Public);
    CHECK_EQUAL(stgcore::Privacy::Public, block0ArgExpr->GetDerivedPrivacy());
    block0->SetDerivedPrivacy(stgcore::Privacy::Private);
    CHECK_EQUAL(stgcore::Privacy::Private, block0ArgExpr->GetDerivedPrivacy());

    block1->SetDerivedPrivacy(stgcore::Privacy::Public);
    CHECK_EQUAL(stgcore::Privacy::Public, block1ArgExpr->GetDerivedPrivacy());
    block1->SetDerivedPrivacy(stgcore::Privacy::Private);
    CHECK_EQUAL(stgcore::Privacy::Private, block1ArgExpr->GetDerivedPrivacy());

    // Limit Struct expressions
    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable*>(TR_FindSymbol("LimitTable1"));
    CHECK_ABORT_FAIL(limitTable);

    UTL_LimitStruct *limitStruct = limitTable->GetLimit(10);
    CHECK_ABORT_FAIL(limitStruct);
    Expr* limitExpr = limitStruct->GetLowLimit(0);
    CHECK_ABORT_FAIL(limitExpr);
    limitStruct->SetDerivedPrivacy(stgcore::Privacy::Public);
    CHECK_EQUAL(stgcore::Privacy::Public, limitExpr->GetDerivedPrivacy());
    limitStruct->SetDerivedPrivacy(stgcore::Privacy::Private);
    CHECK_EQUAL(stgcore::Privacy::Private, limitExpr->GetDerivedPrivacy());

    // Try an expression in the default struct. It has different naming on the expressions
    UTL_LimitStruct *defaultLimitStruct = limitTable->GetLimitDefault();
    CHECK_ABORT_FAIL(defaultLimitStruct);
    Expr* defaultLimitExpr = defaultLimitStruct->GetLowLimit(0);
    CHECK_ABORT_FAIL(defaultLimitExpr);
    defaultLimitStruct->SetDerivedPrivacy(stgcore::Privacy::Public);
    CHECK_EQUAL(stgcore::Privacy::Public, defaultLimitExpr->GetDerivedPrivacy());
    defaultLimitStruct->SetDerivedPrivacy(stgcore::Privacy::Private);
    CHECK_EQUAL(stgcore::Privacy::Private, defaultLimitExpr->GetDerivedPrivacy());

    
}

#include <dev/UTLDriverManager.h>
bool MyPreSetup()
{
#if 0
  // Got this code from Sean who got it from Mark
  // This only loads one driver so the test starts up faster

  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  //
  //		dmd_system must be loaded first
  //
  pDM->LoadDriver("dmd_system");
  if (pDM->GetDriver("dmd_system") == NULL) 
        fprintf(stdout, "\n    Driver dmd_system failed to load\n");
  pDM->LoadDriver("global_dmd_digital");
  if (pDM->GetDriver("global_dmd_digital") == NULL)
    fprintf(stdout, "\n    Driver global_dmd_digital failed to load\n");
  pDM->LoadDriver("dpin96_digital");
  if (pDM->GetDriver("dpin96_digital") == NULL)
    fprintf(stdout, "\n    Driver dpin96_digital failed to load\n");

  pDM->Initialize();
#endif

  return true;
}

#include "expr/unit_test/getUNSOFile.h"
bool LoadMyUnso()
{
  const char* sourceFile = getUnso();

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup, LoadMyUnso)

