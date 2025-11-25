//
// Copyright (C) LTX-Credence Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UserFuncTest.cpp
// Created: Oct 28, 2008
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <UTL_MidData.h>
#include <TestProg.hxx>
#include <Axis.hxx>

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>
#include <tr1/memory>

using namespace std;

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }
}

EVO_Axis *axis1;
EVO_Axis *axis2;
EVO_Spec *mySpec;
Expr *expr2;

TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(FloatUserFunc)
{
  Expr *myFloat1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Float1");
  myFloat1->Change("2.1");

  Expr *myFloat2 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Float2");
  myFloat2->Change("3.2");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // adds the floats
  Expr expr("FloatFunc(evTP.Float1, evTP.Float2)");
  if (isDumpDebug())
    printf("Rpn list = %s\n", expr.GetRpn());
  CHECK_EQUAL("5.3", expr.GetValue(NATURAL_FORMAT));

  myFloat1->Change("20.2");
  myFloat2->Change("30.3");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be 5.3
  CHECK_EQUAL("5.3", expr.GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);
  // Now should be 50.5 
  CHECK_EQUAL("50.5", expr.GetValue(NATURAL_FORMAT));
}


TEST(BoolUserFunc)
{
  Expr *myBool1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Bool1");
  myBool1->Change("TRUE");

  Expr *myBool2 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Bool2");
  myBool2->Change("FALSE");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Ands the bools
  Expr expr("BoolFunc(evTP.Bool1, evTP.Bool2)");
  CHECK_EQUAL("FALSE", expr.GetValue(NATURAL_FORMAT));

  myBool2->Change("TRUE");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be FALSE
  CHECK_EQUAL("FALSE", expr.GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be TRUE
  CHECK_EQUAL("TRUE", expr.GetValue(NATURAL_FORMAT));
}


TEST(StringUserFunc)
{
  Expr *myString1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "String1");
  myString1->Change("'Foo'");
  Expr *myString2 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "String2");
  myString2->Change("'Foo'");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // concats the strings
  tr1::shared_ptr<Expr> expr(new(BASE_SHMINFO) Expr("StringFunc(evTP.String1, evTP.String2)"));
  CHECK_EQUAL("FooFoo", expr->GetValue(NATURAL_FORMAT));

  myString2->Change("'Bar'");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be FooFoo
  CHECK_EQUAL("FooFoo", expr->GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be FooBar
  CHECK_EQUAL("FooBar", expr->GetValue(NATURAL_FORMAT));

}

TEST(PinUserFunc)
{
  Expr *myPinM1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "PinM1");
  myPinM1->Change("P02");

  Expr *myPinML1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "PinML1");
  myPinML1->Change("P01+P02");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  tr1::shared_ptr<Expr> expr(new(BASE_SHMINFO) Expr("PinMFunc(evTP.PinM1)"));
  CHECK_EQUAL("P02", expr->GetValue(NATURAL_FORMAT));

  // pass single pin to PinML
  tr1::shared_ptr<Expr> expr2(new(BASE_SHMINFO) Expr("PinMLFunc(evTP.PinM1)"));
  CHECK_EQUAL("P02", expr2->GetValue(NATURAL_FORMAT));

  // pass multiple pins to PinML
  tr1::shared_ptr<Expr> expr3(new(BASE_SHMINFO) Expr("PinMLFunc(evTP.PinML1)"));
  CHECK_EQUAL("P01+P02", expr3->GetValue(NATURAL_FORMAT));

}

TEST(EnumUserFunc)
{
  Expr *myEnum1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Enum1");
  myEnum1->Change("COLOR:BLUE");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // returns the int value of the enum
  Expr expr("EnumInFunc(evTP.Enum1)");
  CHECK_EQUAL("2", expr.GetValue(NATURAL_FORMAT));

  myEnum1->Change("COLOR:GREEN");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be 2
  CHECK_EQUAL("2", expr.GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be 1
  CHECK_EQUAL("1", expr.GetValue(NATURAL_FORMAT));

  // This one returns translates the string to its enum value
  Expr *myEnumString = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "EnumString");
  myEnumString->Change("'RED'");

  Expr expr2("EnumOutFunc(evTP.EnumString)");
  CHECK_EQUAL("COLOR:RED", expr2.GetValue(NATURAL_FORMAT));

  myEnumString->Change("'BLUE'");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be RED
  CHECK_EQUAL("COLOR:RED", expr2.GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be BLUE
  CHECK_EQUAL("COLOR:BLUE", expr2.GetValue(NATURAL_FORMAT));
}


TEST(IntUserFunc)
{
  Expr *myInt1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Int1");
  myInt1->Change("int(5)");

  Expr *myInt2 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Int2");
  myInt2->Change("int(10)");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // adds the ints
  Expr expr("IntFunc(evTP.Int1, evTP.Int2)");
  CHECK_EQUAL("15", expr.GetValue(NATURAL_FORMAT));

  myInt1->Change("int(50)");
  myInt2->Change("int(100)");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be 15
  CHECK_EQUAL("15", expr.GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be 150
  CHECK_EQUAL("150", expr.GetValue(NATURAL_FORMAT));
}


TEST(UnsignedUserFunc)
{
  Expr *myUnsigned1 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Unsigned1");
  myUnsigned1->Change("3290000000U");

  Expr *myUnsigned2 = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Unsigned2");
  myUnsigned2->Change("unsigned(10)");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // adds the unsigneds
  Expr expr("UFunc(evTP.Unsigned1, evTP.Unsigned2)");
  CHECK_EQUAL("3290000010", expr.GetValue(NATURAL_FORMAT));

  myUnsigned2->Change("50U");

  Expr::SetProcessType(EXPR_PROC_UI);

  // Should still be 10 at the end
  CHECK_EQUAL("3290000010", expr.GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be 50 at the end
  CHECK_EQUAL("3290000050", expr.GetValue(NATURAL_FORMAT));
}


TEST(ArrayUserFunc)
{
  // Input arrays
  Expr::SetProcessType(EXPR_PROC_EXEC);
  Expr expr("IArrFunc(IntArray(1,2,3,4,5), 2)");
  CHECK_EQUAL("3", expr.GetValue(NATURAL_FORMAT));

  Expr expr2("ColorArrFunc1(Array(COLOR:GREEN, COLOR:RED, COLOR:BLUE), 0)");
  CHECK_EQUAL("COLOR:GREEN", expr2.GetValue(NATURAL_FORMAT));


  // Return value arrays - first try out Integer arrays
  Expr *intVal =  EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "IVal");
  intVal->Change("int(2)");

  // this function divides the given array by the given value
  tr1::shared_ptr<Expr> expr3(new(BASE_SHMINFO) Expr("IArrFunc2(IntArray(20,40,60,80), evTP.IVal)"));
  CHECK_EQUAL("10 .. 40[4]", expr3->GetValue(NATURAL_FORMAT));

  intVal->Change("int(5)");
 
  Expr::SetProcessType(EXPR_PROC_UI);
  CHECK_EQUAL("10 .. 40[4]", expr3->GetValue(NATURAL_FORMAT));
  Expr::SetProcessType(EXPR_PROC_EXEC);
  CHECK_EQUAL("4 .. 16[4]", expr3->GetValue(NATURAL_FORMAT));


  // Now returned enum arrays
  Expr *enumArrExpr = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "EnumArray");
  Expr *enumExpr = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "Enum2");
  enumExpr->Change("COLOR:BLUE");


  // make array of size 3 with blue in all
  enumArrExpr->Change("ColorArrFunc2(evTP.Enum2, 3)"); 

  ev_ArrayId aid = enumArrExpr->GetArrayId();
  CHECK_EQUAL(3, aid.GetNumPoints());
  tr1::shared_ptr<Expr> enumVal(new(BASE_SHMINFO) Expr("evTP.EnumArray[1]"));
  CHECK_EQUAL("COLOR:BLUE", enumVal->GetValue(NATURAL_FORMAT));

  enumExpr->Change("COLOR:GREEN");

  Expr::SetProcessType(EXPR_PROC_UI);

  // should still be blue
  CHECK_EQUAL("COLOR:BLUE", enumVal->GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // Now should be green
  CHECK_EQUAL("COLOR:GREEN", enumVal->GetValue(NATURAL_FORMAT));


  // Now try the SLs
  // this just returns its input SL
  tr1::shared_ptr<Expr> expr4(new(BASE_SHMINFO) Expr("IntSLFunc(IntArray(20,40,60,80))"));
  CHECK_EQUAL("20 .. 80[4]", expr4->GetValue(NATURAL_FORMAT));

}


TEST(AxisUserFunc)
{
  axis1= new (BASE_SHMINFO) EVO_Axis("DianaAxis1");
  axis2 = new (BASE_SHMINFO) EVO_Axis("DianaAxis2");

  Expr *axisExpr = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "AxisExpr");
  axisExpr->Change("&DianaAxis1");

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // returns the name of the axis as a string 
  // this part tests that objects work as arguments
  // we've already tested returning strings so not testing anything else for this part
  Expr expr("ObjFunc(evTP.AxisExpr)");
  CHECK_EQUAL("DianaAxis1", expr.GetValue(NATURAL_FORMAT));


  Expr *nameExpr = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "AxisName");
  nameExpr->Change("'DianaAxis2'");

  if (isDumpDebug())
    printf("nameExpr = %s\n", nameExpr->GetValue(NATURAL_FORMAT));

  //make sure I can't pass in anything but Axis
  mySpec =  new (BASE_SHMINFO) EVO_Spec("MySpec");
  if (isDumpDebug())
    printf("\nExpect 2 FAILUREs -- have Spec, expected Axis:\n");
  Expr expr1("ObjFunc(&MySpec)"); // new expr
  CHECK_EQUAL("???", expr1.GetValue(NATURAL_FORMAT));
  if (isDumpDebug())
    printf("End FAILURE\n\n");

  if (isDumpDebug())
    printf("\nExpect 2 FAILUREs -- have Spec, expected Axis:\n");
  expr.Change("ObjFunc(&MySpec)"); // existing expr will have ??
  CHECK_EQUAL("??", expr.GetValue(NATURAL_FORMAT));
  if (isDumpDebug())
    printf("End FAILURE\n\n");

  expr2 = new(BASE_SHMINFO) Expr("FindAxisUF(evTP.AxisName)");
  CHECK_EQUAL("DianaAxis2", expr2->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_OBJECT_REF, expr2->GetFundementalType());

  nameExpr->Change("'DianaAxis1'");

  Expr::SetProcessType(EXPR_PROC_UI);
 
  // should still be axis 2
  CHECK_EQUAL("DianaAxis2", expr2->GetValue(NATURAL_FORMAT));

  Expr::SetProcessType(EXPR_PROC_EXEC);

  // now should be axis 1
  CHECK_EQUAL("DianaAxis1", expr2->GetValue(NATURAL_FORMAT));


}


TEST(ObjectUserFunc)
{
  Expr::SetProcessType(EXPR_PROC_EXEC);
  Expr expr("GetObjectFromName('DianaAxis1')");
  CHECK_EQUAL("DianaAxis1", expr.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_ANY_OBJECT_REF, expr.GetFundementalType());

  expr.Change("GetObjectFromName('MySpec')");
  CHECK_EQUAL("MySpec", expr.GetValue(NATURAL_FORMAT));

  Expr expr2("GetNameFromObject(&DianaAxis2)");
  CHECK_EQUAL("DianaAxis2", expr2.GetValue(NATURAL_FORMAT));
  
  expr2.Change("GetNameFromObject(&MySpec)");
  CHECK_EQUAL("MySpec", expr2.GetValue(NATURAL_FORMAT));
}


TEST(ObjectSUserFunc)
{
  Expr::SetProcessType(EXPR_PROC_EXEC);
  Expr expr("GetObjectSFromName('DianaAxis1')");
  CHECK_EQUAL("DianaAxis1", expr.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_ANY_OBJECT_REF, expr.GetFundementalType());

  Expr expr2("GetNameFromObjectS(&DianaAxis2)");
  CHECK_EQUAL("DianaAxis2", expr2.GetValue(NATURAL_FORMAT));
  
}


#include <PatSetup.hxx>
TEST(PatSetupUserFunc)
{
  Expr::SetProcessType(EXPR_PROC_EXEC);
  EVO_PatSetup *patSetup = new(BASE_SHMINFO) EVO_PatSetup("MyPatSetup");

  Expr expr("GetNameFromPatSetup(&MyPatSetup)");
  CHECK_EQUAL("MyPatSetup", expr.GetValue(NATURAL_FORMAT));

  Expr expr2("GetPatSetupFromName('MyPatSetup')");
  CHECK_EQUAL("MyPatSetup", expr2.GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_OBJECT_REF, expr2.GetFundementalType());

  patSetup->Destruct();
}


TEST(PlainBasicVarUserFunc)
{
  Expr::SetProcessType(EXPR_PROC_EXEC);

  // I can't support this in 1.0 -- this should give me a parse error
  if (isDumpDebug())
    printf("\nExpect FAILURE -- cannot use this as a user function:\n");
  Expr expr("MyBasicVarFunc('foo')");
  if (isDumpDebug())
    printf("End FAILURE\n\n");

  //CHECK_EQUAL("foo", expr.GetValue(NATURAL_FORMAT));

}


#include <Unison.h>

TEST(MultisiteTest)
{
  // FloatS CheckSite(FloatS val)
  int siteCount;
  SiteIter it = ActiveSites.Begin();
  for(siteCount = 0; !it.End(); ++it, ++siteCount) { }
  CHECK_EQUAL(5,siteCount);
  CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_4) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_5) == true);
  Expr *checkSiteExpr = EV_CURTP->CreateGlobalExpr(BASE_SHMINFO, "CheckSite");

  checkSiteExpr->Change("CheckSite(Site(1.1,1.2,1.3,1.4,1.5))");
  CHECK_EQUAL("2.1,3.2,4.3,5.4,6.5", checkSiteExpr->DisplayCell(ev_ShowMultiValue));
  for(siteCount = 0, it.Begin(); !it.End(); ++it, ++siteCount) { }
  CHECK_EQUAL(5,siteCount);
  CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_4) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_5) == true);

  Expr checkSiteRecursive("CheckSiteRecursive()");
  // Because the ActiveSites are changed to be SITE_1 inside of this function,
  // the .GetText() function will only return the value of SITE_1 from the internal CheckSite
  CHECK_EQUAL("2.1",checkSiteRecursive.GetValue(NATURAL_FORMAT));
  for(siteCount = 0, it.Begin(); !it.End(); ++it, ++siteCount) { }
  CHECK_EQUAL(5,siteCount);
  CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_4) == true);
  CHECK(ActiveSites.IsSiteEnabled(SITE_5) == true);

}


TEST(UserFuncInNamespace)
{
  Expr addInNS("DianaNS::MyAddFunc(40, 2)");
  CHECK_EQUAL("42",addInNS.GetValue(NATURAL_FORMAT));

}


TEST(CallingBadFuncs)
{
  // These functions call API that is not allowed to be called from user functions
  // They still return their values and that's ok. 
  // The error file for this unit test contains the expected warning:
  //   "Invalid call from user function" 
  // 
  Expr bad1("BadFunc1(41)");
  CHECK_EQUAL("41", bad1.GetValue(NATURAL_FORMAT));

  Expr bad2("BadFunc2(42)");
  CHECK_EQUAL("42", bad2.GetValue(NATURAL_FORMAT));
}



bool MyPreSetup()
{
  // Got this code from Sean who got it from Mark
  // This only loads one driver so the test starts up faster

#if 0
  UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

  pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
  //      these are the only physical drivers we need
  pDM->LoadDriver( "global_xs_digital" );
  if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
    printf( "\n    Driver global_xs_digital failed to load\n" );
  }
  pDM->Initialize();
#endif

  return true;
}


bool LoadMyUnso()
{
  const char *sourceFile = "./libUserFuncSource.un.so";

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
    cout << "FAILED: access(sourceFile, F_OK)" << endl;
    dlstat = false;
  }

  return dlstat;
}

// eventually I will need sites so just go ahead and load in the adapter board now
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("AdapterBoard5Sites.uno", MyPreSetup, LoadMyUnso)
