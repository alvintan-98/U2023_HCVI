//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ObjectTest.cpp
// Created: Aug 17, 2009
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <Axis.hxx>
#include <RunTimeData.hxx>
#include <UTL_BaseMid.h>
#include <UTL_UTest.h>


#include <dlfcn.h>
#include <unistd.h>
#include <iostream>


using namespace std; 
using namespace UTL; 

TEST(DoSetup)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());

  // Make an active flownode to keep block execute happy... it needs an active
  // flownode to get its breakpoints now.
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaTestGroup");  
  ev_RunTime.RegisterFlowNode(flowNode);

  flowNode->CreateTestGroup();
}


// This test is here to verify the fact that ObjectM and the Object arrays allow
// objects of different types across their sites and elements. We are not going to
// support that from the expr side when these are used as args to the user's 
// test methods and functions.  If that behavior in the ObjectM and Object arrays 
// is ever restricted, i.e. if these tests start failing, then the expr code that
// enforces the restriction on its side could be removed.
TEST(ObjectMWithDiffObjTypes) 
{
  EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis("DianaAxis");
  ObjectS axisObjS("DianaAxis");
  CHECK(axisObjS.Valid());

  EVO_Bin *bin = new(BASE_SHMINFO) EVO_Bin("DianaBin");
  ObjectS binObjS("DianaBin");
  CHECK(binObjS.Valid());

  ObjectM objM;
  objM[SITE_1] = axisObjS;
  objM[SITE_2] = binObjS;
  CHECK(objM.Valid());

  ObjectS isAxis = objM[SITE_1];
  CHECK(isAxis == axisObjS);

  ObjectS isBin = objM[SITE_2];
  CHECK(isBin == binObjS);

  cout << "My objM = " << objM << endl;

  ObjectS1D objS1D(2);
  UTL::Object binObj("DianaBin");
  objS1D[0] = binObj;
  UTL::Object axisObj("DianaAxis");
  objS1D[1] = axisObj;
  cout << "My objS1D[0] = " << objS1D[0] << endl;
  cout << "My objS1D[1] = " << objS1D[1] << endl;
}


TEST(PlainBasicVarSFunc)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // This function has a BasicVar input arg, output arg and return value
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyBasicVarFunc", EV_MID_FUNC_DESCRIPTOR);

  newBlock->PutExecObject(*myFunc);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());

  Expr *inArg = newBlock->GetArg(0);
  Expr *outArg = newBlock->GetArg(1);
  Expr *value =
    newBlock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE);

  // Change input arg of func to all different types 
  // The output arg and return value should get set to what the input is.
  newBlock->ChangeArgExpr("42.42", 0); 
  CHECK_EQUAL("42.42", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("ANY_REAL", outArg->GetJamType().PrintType());
  CHECK_EQUAL("ANY_REAL", value->GetJamType().PrintType());
  CHECK_EQUAL("42.42", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("42.42", value->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("42V", 0); 
  CHECK_EQUAL("42V", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("V", outArg->GetJamType().PrintType());
  CHECK_EQUAL("V", value->GetJamType().PrintType());
  CHECK_EQUAL("42V", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("42V", value->GetValue(NATURAL_FORMAT));


  newBlock->ChangeArgExpr("42A", 0); 
  CHECK_EQUAL("42A", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("A", outArg->GetJamType().PrintType());
  CHECK_EQUAL("A", value->GetJamType().PrintType());
  CHECK_EQUAL("42A", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("42A", value->GetValue(NATURAL_FORMAT));


  newBlock->ChangeArgExpr("'foo'", 0); 
  CHECK_EQUAL("foo", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("STRING", outArg->GetJamType().PrintType());
  CHECK_EQUAL("STRING", value->GetJamType().PrintType());
  CHECK_EQUAL("foo", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("foo", value->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("TRUE", 0); 
  CHECK_EQUAL("TRUE", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("BOOLEAN", outArg->GetJamType().PrintType());
  CHECK_EQUAL("BOOLEAN", value->GetJamType().PrintType());
  CHECK_EQUAL("TRUE", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("TRUE", value->GetValue(NATURAL_FORMAT));


  newBlock->ChangeArgExpr("&DianaAxis", 0); 
  CHECK_EQUAL("DianaAxis", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("EXPR_OBJECT_REF<EV_NOTHING>", outArg->GetJamType().PrintType());
  CHECK_EQUAL("EXPR_OBJECT_REF<EV_NOTHING>", value->GetJamType().PrintType());
  CHECK_EQUAL("DianaAxis", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("DianaAxis", value->GetValue(NATURAL_FORMAT));


  newBlock->ChangeArgExpr("TM_RESULT:TM_FAIL", 0); 
  CHECK_EQUAL("TM_RESULT:TM_FAIL", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("TM_RESULT:", outArg->GetJamType().PrintType());
  CHECK_EQUAL("TM_RESULT:", value->GetJamType().PrintType());
  CHECK_EQUAL("TM_RESULT:TM_FAIL", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("TM_RESULT:TM_FAIL", value->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("P01 + P02", 0);  // PinGroup -> PinMl
  CHECK_EQUAL("P01 + P02", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("PIN", outArg->GetJamType().PrintType());
  CHECK_EQUAL("PIN", value->GetJamType().PrintType());
  CHECK_EQUAL("P01 + P02", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("P01 + P02", value->GetValue(NATURAL_FORMAT));

  // Note both groups and single pins are being translated into a PinMl if the
  // SV is a plan BasicVar.  
  newBlock->ChangeArgExpr("P03", 0);  // Pin -> PinMl
  CHECK_EQUAL("P03", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("PIN", outArg->GetJamType().PrintType());
  CHECK_EQUAL("PIN", value->GetJamType().PrintType());
  CHECK_EQUAL("P03", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("P03", value->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("42U", 0); 
  CHECK_EQUAL("42", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("UNSIGNED", outArg->GetJamType().PrintType());
  CHECK_EQUAL("UNSIGNED", value->GetJamType().PrintType());
  CHECK_EQUAL("42", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("42", value->GetValue(NATURAL_FORMAT));

  // now test passing in/out arrays
  newBlock->ChangeArgExpr("Array(10,20,30,40,50)", 0);
  CHECK_EQUAL("10.0 .. 50.0[5]", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("ANY_REAL[INTEGER]", outArg->GetJamType().PrintType());
  CHECK_EQUAL("ANY_REAL[INTEGER]", value->GetJamType().PrintType());
  CHECK_EQUAL("10.0 .. 50.0[5]", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("10.0 .. 50.0[5]", value->GetValue(NATURAL_FORMAT));
}


TEST(PlainBasicVarMFunc)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // This function has a BasicVar input arg, output arg and return value
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyBasicVarFunc", EV_MID_FUNC_DESCRIPTOR);

  newBlock->PutExecObject(*myFunc);

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());

  Expr *inArg = newBlock->GetArg(0);
  Expr *outArg = newBlock->GetArg(1);
  Expr *value =
    newBlock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE);

  // start out single valued, move to multi-valued
  // I can't change it back because I'm keying off of the expr configuration and once 
  // it is multi-valued it stays multi-valued...
  newBlock->ChangeArgExpr("40", 0); 
  CHECK_EQUAL("40", inArg->GetValue(NATURAL_FORMAT));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("40", outArg->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("40", value->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("Site(41,42,43,44,45)", 0); 
  CHECK_EQUAL("41,42,43,44,45", inArg->DisplayCell(ev_ShowMultiValue));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("41,42,43,44,45", outArg->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("41,42,43,44,45", value->DisplayCell(ev_ShowMultiValue));

  // make sure enums and unsigned work, everything else goes through the same
  // template as the real
  newBlock->ChangeArgExpr("Site(TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS)",0);
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS",inArg->DisplayCell(ev_ShowMultiValue));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("TM_RESULT:", outArg->GetJamType().PrintType());
  CHECK_EQUAL("TM_RESULT:", value->GetJamType().PrintType());
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS",outArg->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS",value->DisplayCell(ev_ShowMultiValue));

  newBlock->ChangeArgExpr("Site(41U,42U,43U,44U,45U)", 0); 
  CHECK_EQUAL("41,42,43,44,45", inArg->DisplayCell(ev_ShowMultiValue));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("UNSIGNED", outArg->GetJamType().PrintType());
  CHECK_EQUAL("UNSIGNED", value->GetJamType().PrintType());
  CHECK_EQUAL("41,42,43,44,45", outArg->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("41,42,43,44,45", value->DisplayCell(ev_ShowMultiValue));

  // now test passing in/out M arrays
  newBlock->ChangeArgExpr("Site(Array(10,20,30,40,50),Array(100,200,300,400,500),Array(1000,2000,3000,4000,5000),Array(10000,20000,30000,40000,50000),Array(100000,200000,300000,400000,500000))", 0);
  CHECK_EQUAL("10.0 .. 50.0[5],100 .. 500[5],1.00K .. 5.00K[5],10.0K .. 50.0K[5],100K .. 500K[5]", inArg->DisplayCell(ev_ShowMultiValue));
  newBlock->Execute(activeSites);
  CHECK_EQUAL("ANY_REAL[INTEGER]", outArg->GetJamType().PrintType());
  CHECK_EQUAL("ANY_REAL[INTEGER]", value->GetJamType().PrintType());
  CHECK_EQUAL("10.0 .. 50.0[5],100 .. 500[5],1.00K .. 5.00K[5],10.0K .. 50.0K[5],100K .. 500K[5]", outArg->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("10.0 .. 50.0[5],100 .. 500[5],1.00K .. 5.00K[5],10.0K .. 50.0K[5],100K .. 500K[5]", value->DisplayCell(ev_ShowMultiValue));

}

TEST(PlainBasicVarTM)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyBasicVarMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  newBlock->PutExecObject(*myMethod);

  EVO_FlowNode *flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("DianaTestGroup", EV_UTEST);
  flowNode->SyncMethodsToShared();

  // There's and input BV and an output BV 
  // Return value plain BV doesn't apply here because it isn't declared up front and
  // so when returned will always have a specific type.
  Expr *inArg = newBlock->GetArg(0);  
  Expr *outArg = newBlock->GetArg(1);  


  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());

  newBlock->ChangeArgExpr("42", 0); 
  CHECK_EQUAL("42", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("ANY_REAL", outArg->GetJamType().PrintType());
  CHECK_EQUAL("42", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("42V", 0); 
  CHECK_EQUAL("42V", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("V", outArg->GetJamType().PrintType());
  CHECK_EQUAL("42V", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("42A", 0); 
  CHECK_EQUAL("42A", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("A", outArg->GetJamType().PrintType());
  CHECK_EQUAL("42A", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("'foo'", 0); 
  CHECK_EQUAL("foo", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("STRING", outArg->GetJamType().PrintType());
  CHECK_EQUAL("foo", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("&DianaAxis", 0); 
  CHECK_EQUAL("DianaAxis", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("EXPR_OBJECT_REF<EV_NOTHING>", outArg->GetJamType().PrintType());
  CHECK_EQUAL("DianaAxis", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("TM_RESULT:TM_FAIL", 0); 
  CHECK_EQUAL("TM_RESULT:TM_FAIL", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("TM_RESULT:", outArg->GetJamType().PrintType());
  CHECK_EQUAL("TM_RESULT:TM_FAIL", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("P01 + P02", 0);  // PinGroup -> PinMl
  CHECK_EQUAL("P01 + P02", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("PIN", outArg->GetJamType().PrintType());
  CHECK_EQUAL("P01 + P02", outArg->GetValue(NATURAL_FORMAT));

  // Note both groups and single pins are being translated into a PinMl if the
  // SV is a plan BasicVar.  
  newBlock->ChangeArgExpr("P03", 0);  // Pin -> PinMl
  CHECK_EQUAL("P03", inArg->GetValue(NATURAL_FORMAT));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("PIN", outArg->GetJamType().PrintType());
  CHECK_EQUAL("P03", outArg->GetValue(NATURAL_FORMAT));

  newBlock->ChangeArgExpr("Site(41,42,43,44,45)", 0); 
  CHECK_EQUAL("41,42,43,44,45", inArg->DisplayCell(ev_ShowMultiValue));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("ANY_REAL", outArg->GetJamType().PrintType());
  CHECK_EQUAL("41,42,43,44,45", outArg->DisplayCell(ev_ShowMultiValue));

  newBlock->ChangeArgExpr("Site(TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS)",0);
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS",inArg->DisplayCell(ev_ShowMultiValue));
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  CHECK_EQUAL("TM_RESULT:", outArg->GetJamType().PrintType());
  CHECK_EQUAL("TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS,TM_RESULT:TM_PASS,TM_RESULT:TM_FAIL,TM_RESULT:TM_PASS",outArg->DisplayCell(ev_ShowMultiValue));
}  


TEST(ExprToObjectFuncArg)
{
  // Just do a simple test with a couple of different object types to convince myself
  // that my generalized code for expr->Object is working -- note that all the object 
  // types are tested directly, i.e. not through the block and executor, but in
  // BVIntfTest.

  // Add a block to the utest I made in the TEST above
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // This function arg is an Axis - it returns pass if the axis is valid, fail otherwise
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("AxisFunction", EV_MID_FUNC_DESCRIPTOR);

  newBlock->PutExecObject(*myFunc);

  // Change arg of func to "&DianaAxis"
  newBlock->ChangeArgExpr("&DianaAxis", 0); 

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("TM_RESULT:TM_PASS", value);

  // The arg in this function is Test
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetAxisName", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("&DianaAxis", 0); 

  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("DianaAxis", value);

  // The arg in this function is Object
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetNameFromObject", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("&DianaAxis", 0); 
  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("DianaAxis", value);

  // The arg in this function is PatternSetup
  EVO_PatSetup *myPatSetup = new(BASE_SHMINFO) EVO_PatSetup("MyPatSetup");
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetNameFromPatSetup", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("&MyPatSetup", 0);
  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("MyPatSetup", value);


  // This should just be the one pat setup
  char names[2][20];
  char *namesPtr[2] = { names[0], names[1] };
  int numPatSetup = TR_GetNumOfNames(EV_PAT_SETUP);
  CHECK_EQUAL(1, numPatSetup);
  TR_GetNameList(namesPtr, 2, 20, EV_PAT_SETUP);
  CHECK_EQUAL("MyPatSetup", names[0]);


  // now ask for the entire group
  int numInGroup = TR_GetNumOfNames(EV_PAT_SETUP, NULL, NULL, FALSE, TRUE);
  CHECK_EQUAL(1, numInGroup);
  TR_GetNameList(namesPtr, 2, 20, EV_PAT_SETUP, NULL, NULL, TRUE);
  CHECK_EQUAL("MyPatSetup", names[0]);
}


TEST(ExprToObjectSFuncArg)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetNameFromObjectS", EV_MID_FUNC_DESCRIPTOR);

  newBlock->PutExecObject(*myFunc);

  newBlock->ChangeArgExpr("&DianaAxis", 0); 

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("DianaAxis", value);
}


TEST(ExprToObjectMFuncArg)
{
  // This test is to make sure that the expression will not let me put in different
  // types even in an EXPR_ANY_OBJECT_REF -- because it doesn't the ExprToObjectM
  // translation does not have to have any error checking.
  Expr expr;
  expr.FixType(EXPR_ANY_OBJECT_REF);
  expr.Change("Site(&DianaBin,&DianaAxis,&DianaBin,&DianaAxis,&DianaBin)");
  CHECK_EQUAL("???",expr.DisplayCell(ev_ShowMultiValue));

  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetNamesFromObjectM", EV_MID_FUNC_DESCRIPTOR);

  newBlock->PutExecObject(*myFunc);

  // already have DianaAxis, make a second one
  EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis("DianaAxis2");

  newBlock->ChangeArgExpr("Site(&DianaAxis, &DianaAxis2, &DianaAxis, &DianaAxis2, &DianaAxis)", 0); 

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowMultiValue);
  CHECK_EQUAL("DianaAxis,DianaAxis2,DianaAxis,DianaAxis2,DianaAxis", value);
}



TEST(ObjectFuncArgAndRetToExpr)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // Here the Test is returned as an output arg
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetBinFromName", EV_MID_FUNC_DESCRIPTOR);

  newBlock->PutExecObject(*myFunc);

  newBlock->ChangeArgExpr("'DianaBin'", 0); 

  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("TRUE", value);

  Expr *expr = newBlock->GetArg(1);
  CHECK_EQUAL("DianaBin", expr->GetValue(NATURAL_FORMAT));

  // Here the Bin is the return value
  EVO_FlowNode *flowNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DianaBinFN");  
  EVO_Bin *bin = (EVO_Bin *)TR_FindSymbol("DianaBin", EV_BIN);
  flowNode->PutExecuteObj(bin);

  newBlock = utest->AppendBlock();
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("ReturnBinFromName", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("'DianaBin'", 0); 
  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("DianaBin", value);


  // Here Object is the return value
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetObjectFromName", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("'DianaAxis'", 0); 
  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("DianaAxis", value);

  // Here Object is an output arg
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetObjectFromName2", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("'DianaAxis'", 0); 
  newBlock->Execute(activeSites);
  expr = newBlock->GetArg(1);
  CHECK_EQUAL("DianaAxis", expr->GetValue(NATURAL_FORMAT));

  // Make groups work on return values
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetPatSetupFromName", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("'MyPatSetup'", 0);  
  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowValue);
  CHECK_EQUAL("MyPatSetup", value);
}


TEST(ObjectSFuncArgAndRetToExpr)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // Here the ObjectS is the return value
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetObjectSFromName", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("'DianaAxis'", 0); 
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowMultiValue);
  CHECK_EQUAL("DianaAxis", value);

  // Here the ObjectS is an output arg
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetObjectSFromName2", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("'DianaAxis'", 0); 
  newBlock->Execute(activeSites);
  Expr *expr = newBlock->GetArg(1);  
  CHECK_EQUAL("DianaAxis", expr->GetValue(NATURAL_FORMAT));

}



TEST(ObjectMFuncArgAndRetToExpr)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // Here the ObjectM is the return value
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetObjectMFromNames", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("Site('DianaAxis','DianaAxis2','DianaAxis','DianaAxis2','DianaAxis')", 0); 
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowMultiValue);
  CHECK_EQUAL("DianaAxis,DianaAxis2,DianaAxis,DianaAxis2,DianaAxis", value);

  // Test error handling when ObjectM has different types in it
  newBlock->ChangeArgExpr("Site('DianaAxis','DianaAxis2','DianaBin','DianaAxis2','DianaAxis')", 0);
  newBlock->Execute(activeSites);
  value = newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowMultiValue);
  CHECK_EQUAL("??,??,??,??,??", value);

  // Here the ObjectM is the output arg
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetObjectMFromNames2", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->ChangeArgExpr("Site('DianaAxis','DianaAxis2','DianaAxis','DianaAxis2','DianaAxis')", 0); 
  newBlock->Execute(activeSites);
  Expr *expr = newBlock->GetArg(1);  
  CHECK_EQUAL("DianaAxis,DianaAxis2,DianaAxis,DianaAxis2,DianaAxis", expr->DisplayCell(ev_ShowMultiValue));
}


TEST(ObjectArgsAndReturnTM)
{
  // START HERE
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();
  UTL_TMFamily *myMethod =
    (UTL_TMFamily *)TR_FindSymbol("MyObjectMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);
  newBlock->PutExecObject(*myMethod);

  EVO_FlowNode *flowNode = (EVO_FlowNode *)TR_FindDisplaySymbol("DianaTestGroup", EV_UTEST);
  flowNode->SyncMethodsToShared();

  // first arg is name of a bin object, second arg is that bin obj as output arg
  newBlock->ChangeArgExpr("'DianaBin'", 0); 

  // third arg is axis object, fourth arg is the name of that axis obj as output arg
  newBlock->ChangeArgExpr("&DianaAxis", 2);

  // fifth arg is pat setup name, sixth arg is that pat setup obj as output arg
  newBlock->ChangeArgExpr("'MyPatSetup'", 4);

  // seventh arg is pat setup obj, eight arg is the name of that pat setup obj as output
  newBlock->ChangeArgExpr("&MyPatSetup", 6);

  // ninth arg is the name of an ObjectS, tenth arg is that ObjectS as output arg
  newBlock->ChangeArgExpr("'DianaBin'", 8);

  // eleventh arg is an ObjectS, twelveth arg is that objectS's name as output arg
  newBlock->ChangeArgExpr("&DianaBin", 10);

  // ditto for Object in args 13 and 15
  // Note this has been updated for TestGroup
  newBlock->ChangeArgExpr("'DianaTestGroup'", 12);
  newBlock->ChangeArgExpr("&DianaTestGroup", 14);

  // arg 17 is an input ArrayOfObjectS, and arg 18 is a copy of it in an output arg
  int startRow = UUT_Block::GetStaticNumRows();
  newBlock->AppendArrayOfElem(startRow + 1,17);
  newBlock->AppendArrayOfElem(startRow + 1,17);
  newBlock->ChangeArgExpr("&DianaBin", 16, 0);
  newBlock->ChangeArgExpr("&DianaAxis", 16, 1);

  // execute it
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);

  Expr *expr = newBlock->GetArg(1);  
  CHECK_EQUAL("DianaBin", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_OBJECT_REF, expr->GetFundementalType());

  expr = newBlock->GetArg(3);  
  CHECK_EQUAL("DianaAxis", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_STRING, expr->GetFundementalType());

  expr = newBlock->GetArg(5);  
  CHECK_EQUAL("MyPatSetup", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_OBJECT_REF, expr->GetFundementalType());

  expr = newBlock->GetArg(7);  
  CHECK_EQUAL("MyPatSetup", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_STRING, expr->GetFundementalType());

  expr = newBlock->GetArg(9);  
  CHECK_EQUAL("DianaBin", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_ANY_OBJECT_REF, expr->GetFundementalType());

  expr = newBlock->GetArg(11);  
  CHECK_EQUAL("DianaBin", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_STRING, expr->GetFundementalType());

  expr = newBlock->GetArg(13);  
  CHECK_EQUAL("DianaTestGroup", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_ANY_OBJECT_REF, expr->GetFundementalType());

  expr = newBlock->GetArg(15);  
  CHECK_EQUAL("DianaTestGroup", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_STRING, expr->GetFundementalType());

  expr = newBlock->GetArg(17,0);
  CHECK_EQUAL("DianaBin", expr->GetValue(NATURAL_FORMAT));
  expr = newBlock->GetArg(17,1);
  CHECK_EQUAL("DianaAxis", expr->GetValue(NATURAL_FORMAT));

  // The return value is an ObjectS containing the test object I passed in
  Expr *value =
    newBlock->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::VALUE);
  CHECK_EQUAL("DianaBin", value->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_ANY_OBJECT_REF, value->GetFundementalType());

  // change the PatternSetup values to use a pattern sequence and 
  // put a diff object type in the ObjectS's
  newBlock->ChangeArgExpr("'DianaAxis'", 8);
  newBlock->ChangeArgExpr("&DianaAxis", 10);

  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);

  expr = newBlock->GetArg(9);  
  CHECK_EQUAL("DianaAxis", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_ANY_OBJECT_REF, expr->GetFundementalType());
  expr = newBlock->GetArg(11);  
  CHECK_EQUAL("DianaAxis", expr->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL(EXPR_STRING, expr->GetFundementalType());
}


TEST(ArrayOfObjectSandM)
{
  UTL_UTest *utest = TR_FindTestGroupUTest("DianaTestGroup");
  UUT_Block *newBlock = utest->AppendBlock();

  // ArrayOfObjectS
  int startRow = UUT_Block::GetStaticNumRows();
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArrayOfObjectSFunc", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->AppendArrayOfElem(startRow + 1,1);
  newBlock->AppendArrayOfElem(startRow + 1,1);
  newBlock->ChangeArgExpr("&DianaAxis", 0, 0); 
  newBlock->ChangeArgExpr("&DianaBin", 0, 1); 
  ev_SiteInfo activeSites(EV_CURTP->GetEnabledSites());
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  const char *value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowMultiValue);
  CHECK_EQUAL("TRUE", value);

  Expr *expr1 = newBlock->GetArg(0, 0);
  Expr *expr2 = newBlock->GetArg(0, 1);
  CHECK(expr1 != NULL);
  CHECK(expr2 != NULL);
  CHECK_EQUAL("DianaAxis", expr1->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("DianaBin", expr2->GetValue(NATURAL_FORMAT));


  // ArrayOfObjectM
  EVO_Bin *bin = new(BASE_SHMINFO) EVO_Bin("DianaBin2");
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArrayOfObjectMFunc", EV_MID_FUNC_DESCRIPTOR);
  newBlock->PutExecObject(*myFunc);
  newBlock->AppendArrayOfElem(startRow + 1,1);
  newBlock->AppendArrayOfElem(startRow + 1,1);
  newBlock->ChangeArgExpr("Site(&DianaAxis, &DianaAxis2, &DianaAxis2, &DianaAxis, &DianaAxis2)", 0, 0); 
  newBlock->ChangeArgExpr("Site(&DianaBin, &DianaBin, &DianaBin2, &DianaBin, &DianaBin2)", 0, 1); 
  newBlock->ExecParamCheck(activeSites);
  newBlock->ExecInitialize(activeSites);
  newBlock->Execute(activeSites);
  value =
    newBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::VALUE, ev_ShowMultiValue);
  CHECK_EQUAL("TRUE", value);

  expr1 = newBlock->GetArg(0, 0);
  expr2 = newBlock->GetArg(0, 1);
  CHECK(expr1 != NULL);
  CHECK(expr2 != NULL);
  CHECK_EQUAL("DianaAxis,DianaAxis2,DianaAxis2,DianaAxis,DianaAxis2", expr1->DisplayCell(ev_ShowMultiValue));
  CHECK_EQUAL("DianaBin,DianaBin,DianaBin2,DianaBin,DianaBin2", expr2->DisplayCell(ev_ShowMultiValue));

}

TEST(ParamCheckFail)
{
  EVO_FlowNode *fnode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "TestGroup1");
  ev_RunTime.RegisterFlowNode(fnode);
  fnode->CreateTestGroup();

  UTL_UTest    *utest  = fnode->GetTestGroupExecObj(); CHECK(utest);
  UUT_Block    *block  = utest->AppendBlock();
  UTL_TMFamily *method = (UTL_TMFamily *)TR_FindSymbol("ParamCheckFailTest", EV_MID_TM_FAMILY);
  CHECK(method);
  block->PutExecObject(*method);
  fnode->SyncMethodsToShared();

  ////////////////////////////////////////////////////////////////////////
  //
  //  First test that the cell attribute gets set for a BasicVar ParamFail
  //

  // Set Object value to good one (expects a Parameter)
  block->ChangeArgExpr("&Parallel_1pin_AllSites_Array", 3);
  Expr *expr1 = block->GetArg(3);
  CHECK(expr1 != NULL);
  CHECK_EQUAL("Parallel_1pin_AllSites_Array", expr1->GetValue(NATURAL_FORMAT));

  // generate ParamCheck fail on the IntS (fails for values >= 100)
  block->ChangeArgExpr("100", 1);
  utest->ExecParamCheck();   // ParamCheckFailTest Error

  // intVal cell
  int row = UUT_Block::GetStaticNumRows() + 1;
  int col = 2;
  CHECK_EQUAL(row + 1, block->GetNumCellRows());
  CHECK_EQUAL(7, block->GetNumCellCols(0));

  // check PARAM_CHECK_FAILED bit is set
  UTL_ToolCellInfo::CellAttributes attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);

  // execute and check PARAM_CHECK_FAILED bit is still set
  utest->Execute();          // ParamCheckFailTest Error
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);

  // remove ParamCheck fail
  block->SetCellValue(row, col, "99");
  utest->ExecParamCheck(); // this is called from SetCellValue() if run in utlrt

  // check PARAM_CHECK_FAILED bit is cleared
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);

  // generate ParamCheck fail again
  block->ChangeArgExpr("101", 1);
  utest->ExecParamCheck();   // ParamCheckFailTest Error

  // check PARAM_CHECK_FAILED bit is set
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);

  // clear ParamCheck fail
  block->ChangeArgExpr("98", 1);
  utest->ExecParamCheck();

  // check PARAM_CHECK_FAILED bit is cleared
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);


  ////////////////////////////////////////////////////////////////////////
  //
  //  Now test that the cell attribute gets set for an Object ParamFail
  //

  // Set Object value to good one (expects a Parameter)
  block->ChangeArgExpr("&DianaAxis", 3);
  expr1 = block->GetArg(3);
  CHECK(expr1 != NULL);
  CHECK_EQUAL("DianaAxis", expr1->GetValue(NATURAL_FORMAT));
  utest->ExecParamCheck();

  // objVal cell
  row = UUT_Block::GetStaticNumRows() + 1;
  col = 4;

  // check PARAM_CHECK_FAILED bit is set
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);

  // remove the failure by setting the block arg back to a Parameter reference
  block->ChangeArgExpr("&Parallel_1pin_AllSites_Array", 3);
  expr1 = block->GetArg(3);
  CHECK(expr1 != NULL);
  CHECK_EQUAL("Parallel_1pin_AllSites_Array", expr1->GetValue(NATURAL_FORMAT));

  utest->ExecParamCheck();
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);

  // now fill out the array of 
  block->PreSizeArrayOf(4, 4);
  block->ChangeArgExpr("5", 4, 0);
  expr1 = block->GetArg(4,0);
  CHECK(expr1 != NULL);

  block->ChangeArgExpr("5", 4, 1);
  expr1 = block->GetArg(4,1);
  CHECK(expr1 != NULL);

  block->ChangeArgExpr("5", 4, 2);
  expr1 = block->GetArg(4,2);
  CHECK(expr1 != NULL);

  block->ChangeArgExpr("5", 4, 3);
  expr1 = block->GetArg(4,3);
  CHECK(expr1 != NULL);

  utest->ExecParamCheck();
  attr = block->GetCellData(row, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 1, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 2, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 3, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);

  // now make it have size 5 and it will fail for all the cells
  block->PreSizeArrayOf(4, 5);
  block->ChangeArgExpr("5", 4, 4);
  expr1 = block->GetArg(4, 4);
  CHECK(expr1 != NULL);

  utest->ExecParamCheck();

  col = 5;
  // check the PARAM_CHECK_FAILED arrOfVal is set in all the cells
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);
  attr = block->GetCellData(row + 1, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);
  attr = block->GetCellData(row + 2, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);
  attr = block->GetCellData(row + 3, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);
  attr = block->GetCellData(row + 4, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);

  // now remove the last row and it will pass again
  block->DeleteArrayOfElem(row + 4,5);
  utest->ExecParamCheck();
  attr = block->GetCellData(row, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 1, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 2, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 3, 5).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);

  // now change one of the values to 6 (the param chech wants all the vals to be 5)
  // and only that cell should have PARAM_CHECK_FAILED
  block->ChangeArgExpr("6", 4, 1);
  utest->ExecParamCheck();
  attr = block->GetCellData(row, col).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 1, col).GetCellAttributes();
  CHECK(attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED);
  attr = block->GetCellData(row + 2, col).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);
  attr = block->GetCellData(row + 3, col).GetCellAttributes();
  CHECK((attr & UTL_ToolCellInfo::PARAM_CHECK_FAILED) == 0);

}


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

bool LoadMyUnso()
{
  const char* sourceFile = "./libObjectTestSource.un.so";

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


