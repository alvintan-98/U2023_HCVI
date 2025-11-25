////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      MethodInterface.cpp
// Created:     Tuesday August 14, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/14/07       Initial implementation, diana_UTL_115408
//
////////////////////////////////////////////////////////////////////////////////
    
#include <unit_test/LtxSutMacros.h>
#include <UTL_BaseMid.h>
#include <UTL_TMBaseExec.h>
#include <UTL_UTest.h>

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

using namespace std;
using namespace UTL;

TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}


TEST(MyTestMethod)
{
  UTL_TMFamily *myMethod
    = (UTL_TMFamily*)TR_FindSymbol("MyTestMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);

  int numParam = myMethod->GetNumParameters();
  CHECK_EQUAL(8, numParam);
  
  CHECK_EQUAL("MyInt", myMethod->GetParamName(0));
  CHECK_EQUAL("MyFloat", myMethod->GetParamName(1));
  CHECK_EQUAL("MyString", myMethod->GetParamName(2));
  CHECK_EQUAL("MyFuncCall", myMethod->GetParamName(3));
  CHECK_EQUAL("FCRetVal", myMethod->GetParamName(4));
  CHECK_EQUAL("MyArrayOfInts", myMethod->GetParamName(5));
  CHECK_EQUAL("MyArrayOfBools", myMethod->GetParamName(6));
  CHECK_EQUAL("MyArrayOfFloats", myMethod->GetParamName(7));


  CHECK_EQUAL(SV_INT, myMethod->GetParamSVType(0));
  CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVConfig(0));
  CHECK_EQUAL(SV_FLOAT, myMethod->GetParamSVType(1));
  CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVConfig(1));
  CHECK_EQUAL(SV_STRING, myMethod->GetParamSVType(2));
  CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVConfig(2));

  // Because we are using the back door to store an Object in the BV header these
  // types are not set.  SV_OBJECT will be set when the BasicVar is an ObjectS, etc.
  // CHECK_EQUAL(SV_OBJECT, myMethod->GetParamSVType(3)); CHECK_EQUAL(SV_SCALAR_S,
  // myMethod->GetParamSVConfig(3));

  CHECK_EQUAL(SV_INT, myMethod->GetParamSVType(4));
  CHECK_EQUAL(SV_SCALAR_S, myMethod->GetParamSVConfig(4));

  CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(0));
  CHECK_EQUAL(UTL_MidData::OUTPUT, myMethod->GetParamDirection(1));
  CHECK_EQUAL(UTL_MidData::OUTPUT, myMethod->GetParamDirection(2));
  CHECK_EQUAL(UTL_MidData::INPUT, myMethod->GetParamDirection(3));
  CHECK_EQUAL(UTL_MidData::OUTPUT, myMethod->GetParamDirection(4));

  CHECK_EQUAL("-1", myMethod->GetParamDefaultValue(0));
  CHECK_EQUAL("Int tooltip information", myMethod->GetParamTooltipStr(0));
  CHECK_EQUAL("Int description information", myMethod->GetParamDescriptionStr(0));
  CHECK(myMethod->ParamNeedsMinorIdInit(0));
  CHECK_EQUAL("TRUE", myMethod->GetParamDisplayIfStr(1));
  CHECK_EQUAL("Group1", myMethod->GetParamGroupName(1));

  // I set this attribute in the method ctor, but this is a float and that is not
  // allowed so the attribute should have been ignored
  CHECK_EQUAL(false, myMethod->ParamNeedsMinorIdInit(1));

  CHECK_EQUAL(7, myMethod->GetParamFixedArrayLength(5));
  CHECK_EQUAL(7, myMethod->GetParamFixedArrayLength(6));
  CHECK_EQUAL(8, myMethod->GetParamFixedArrayLength(7));

  // make sure I have the correct groups
  int numGroups = myMethod->GetNumParamGroups();
  CHECK_EQUAL(4, numGroups);
  CHECK_EQUAL(2, myMethod->GetNumParamsInGroup(0));
  CHECK_EQUAL(3, myMethod->GetNumParamsInGroup(1));
  CHECK_EQUAL(2, myMethod->GetNumParamsInGroup(2));
  CHECK_EQUAL(1, myMethod->GetNumParamsInGroup(3));
  CHECK_EQUAL("Parameters", myMethod->GetParamGroupName(0));
  CHECK_EQUAL("Group1", myMethod->GetParamGroupName(1));
  CHECK_EQUAL("Group2", myMethod->GetParamGroupName(2));
  CHECK_EQUAL("Group3", myMethod->GetParamGroupName(3));

  // print out the dateTimeStamp
  UTL_MidData *midData = myMethod->GetMidData();
  printf("time stamp for myMethod: %s\n", midData->GetDateTimeStamp());

  // I don't have DebugDump finished -- once I do need to be sure to include all the
  // args or else it calls the wrong DebugDump
  //myMethod->DebugDump(stdout, 0, NULL);
}

TEST(EnumBoolDefaultValues)
{
  UTL_TMFamily *myMethod
    = (UTL_TMFamily*)TR_FindSymbol("MyTestMethod2", EV_MID_TM_FAMILY);
  CHECK(myMethod != NULL);

  int numParam = myMethod->GetNumParameters();
  CHECK_EQUAL(5, numParam);
  
  CHECK_EQUAL("MyBool", myMethod->GetParamName(0));
  CHECK_EQUAL("MyFloat", myMethod->GetParamName(1));
  CHECK_EQUAL("MyEnum", myMethod->GetParamName(2));
  CHECK_EQUAL("MyEnum2", myMethod->GetParamName(3));
  CHECK_EQUAL("MyEnumOut", myMethod->GetParamName(4));

  CHECK_EQUAL("TRUE", myMethod->GetParamDefaultValue(0));
  CHECK_EQUAL("COLOR:RED", myMethod->GetParamDefaultValue(2));
  CHECK_EQUAL("COLOR2:YELLOW", myMethod->GetParamDefaultValue(3));

  CHECK_EQUAL("EnumS<COLOR>", myMethod->GetParamTypeStr(2));
  CHECK_EQUAL("EnumS<COLOR2>", myMethod->GetParamTypeStr(3));
  CHECK_EQUAL("EnumS<COLOR2>", myMethod->GetParamTypeStr(4));
}

TEST(MyArithFunc)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArithFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  int numParam = myFunc->GetNumParameters();
  CHECK_EQUAL(2, numParam);
  
  CHECK_EQUAL("arg1", myFunc->GetParamName(0));
  CHECK_EQUAL("arg2", myFunc->GetParamName(1));

  CHECK_EQUAL(SV_INT, myFunc->GetParamSVType(0));
  CHECK_EQUAL(SV_SCALAR_S, myFunc->GetParamSVConfig(0));
  CHECK_EQUAL(SV_FLOAT, myFunc->GetParamSVType(1));
  CHECK_EQUAL(SV_SCALAR_S, myFunc->GetParamSVConfig(1));

  CHECK_EQUAL(UTL_MidData::INPUT, myFunc->GetParamDirection(0));
  CHECK_EQUAL(UTL_MidData::OUTPUT, myFunc->GetParamDirection(1));

  CHECK_EQUAL(SV_INT, myFunc->GetReturnSVType());
  CHECK_EQUAL(SV_SCALAR_S, myFunc->GetReturnSVConfig());

  UTL_MidData *midData = myFunc->GetMidData();
  printf("time stamp for MyArithFunc: %s\n", midData->GetDateTimeStamp());

}


// Note: The test for function execution is below.
// I cannot test method execution without a test object and a flownode
// So that is done in the test for UTL_UTest
TEST(FunctionExecute)
{
  EVO_FlowNode *flowNode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "DummyNode");
  flowNode->CreateTestGroup();
  UTL_UTest *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);

  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyArithFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("arg1", execObject->GetParamName(0));
  CHECK_EQUAL("arg2", execObject->GetParamName(1));

  CHECK(execObject->ChangeParamExpr("40", 0));
  
  execObject->Execute();

  Expr expr;
  expr.SetOutputExpr();
  expr.Change("#");
  execObject->JamReturnValue(&expr);
//const BasicVar &retValue = execObject->GetReturnValue();
//int retInt = (int)(retValue.GetIntS());
  CHECK_EQUAL(41, expr.GetIntValue());

  // execute it again
  // originally, the output args retained their values from run to run, and the code
  // in this function increments arg2 so after the second run it was 2 and the second 
  // return value was 42  -- but not the output args are cleared, so now the return
  // should be 41 just like the first run now
  execObject->Execute();
  execObject->JamReturnValue(&expr);
//const BasicVar &retValue2 = execObject->GetReturnValue();
//retInt = (int)(retValue2.GetIntS());
  //CHECK_EQUAL(42, expr.GetIntValue());
  CHECK_EQUAL(41, expr.GetIntValue());

  execObject->Destruct();
}


TEST(UnsignedFunctionExecute)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MultUnsignedS", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("val", execObject->GetParamName(0));
  CHECK_EQUAL("factor", execObject->GetParamName(1));

  CHECK(execObject->ChangeParamExpr("unsigned(1700000042)", 0));
  CHECK(execObject->ChangeParamExpr("unsigned(2)", 1));
  execObject->Execute();

  Expr expr;
  expr.SetOutputExpr();
  expr.JamType(EXPR_UNSIGNED);
  expr.Change("#");
  execObject->JamReturnValue(&expr);
  unsigned32 exprVal;
  CHECK(expr.GetUnsignedValue(exprVal));
  CHECK_EQUAL(3400000084U, exprVal);
  execObject->Destruct();

  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MultUnsignedM", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK(execObject->ChangeParamExpr("Site(unsigned(1700000000), unsigned(1700000001), unsigned(1700000002),unsigned(1700000003),unsigned(1700000004))", 0));
  CHECK(execObject->ChangeParamExpr("unsigned(2)", 1));
  execObject->Execute();
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("3400000000,3400000002,3400000004,3400000006,3400000008", 
              expr.DisplayCell(ev_ShowMultiValue));
  execObject->Destruct();

  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("GetUM1DArrElem", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  CHECK(execObject->ChangeParamExpr("Site(Array(3400000000U,3400000001U),Array(3400000002U,3400000003U),Array(3400000004U, 3400000005U),Array(3400000006U,3400000007U),Array(3400000008U,3400000009U))", 0));
  CHECK(execObject->ChangeParamExpr("2", 1));
  execObject->Execute();

  Expr expr2;
  expr2.SetOutputExpr();
  expr2.JamType("UNSIGNED[INTEGER]");
  expr2.Change("#");
  execObject->JamReturnValue(&expr2);
  ev_ArrayId outArr = expr2.GetArrayId();
  CHECK_EQUAL(1, outArr.GetNumDimensions());
  CHECK_EQUAL(2, outArr.GetNumPoints());
  CHECK_EQUAL(EXPR_UNSIGNED, outArr.GetDataType().GetType());
  ev_ArrayUnsigned uval;
  CHECK(outArr.GetUnsignedValue(uval, 0));
  CHECK_EQUAL(3400000002U, uval);
  CHECK(outArr.GetUnsignedValue(uval, 1));
  CHECK_EQUAL(3400000003U, uval);

  execObject->Destruct();
}


TEST(UserEnums)
{
  Expr myEnumExpr;

  // This enum should have been created in expr land as a result of loading in my utso
  myEnumExpr.Change("COLOR:RED");
  CHECK_EQUAL(0, myEnumExpr.GetIntValue());

  myEnumExpr.Change("COLOR:GREEN");
  CHECK_EQUAL(1, myEnumExpr.GetIntValue());

  myEnumExpr.Change("COLOR:BLUE");
  CHECK_EQUAL(2, myEnumExpr.GetIntValue());


  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("EnumFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  CHECK_EQUAL(SV_ENUM, myFunc->GetParamSVType(0));

  const ExprType& etype = myFunc->GetParamExprType(0);
  CHECK_EQUAL("COLOR:", etype.PrintType());

  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("color", execObject->GetParamName(0));
  CHECK_EQUAL("colorOut", execObject->GetParamName(1));

  CHECK(execObject->ChangeParamExpr("COLOR:BLUE", 0));
  
  execObject->Execute();

  Expr *outArg = execObject->GetParam(1);
  CHECK_EQUAL("COLOR:RED", outArg->GetValue(NATURAL_FORMAT));

  Expr expr;
  expr.SetOutputExpr();
  expr.Change("#");
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("COLOR:2", expr.GetStringValue());

  execObject->Destruct();
}


TEST(PinMandPinML)
{
  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);

  // PinM input and output args
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyPinMFuncOutArg", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("pinMin", execObject->GetParamName(0));
  CHECK_EQUAL("pinMout", execObject->GetParamName(1));

  CHECK(execObject->ChangeParamExpr("P02", 0));
  
  execObject->Execute();

  Expr *outArg = execObject->GetParam(1);
  CHECK_EQUAL("P02", outArg->GetValue(NATURAL_FORMAT));
  execObject->Destruct();

 // PinM input arg and return value
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyPinMFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  CHECK_EQUAL(1, execObject->GetNumParams());
  CHECK_EQUAL("pinM", execObject->GetParamName(0));
  CHECK(execObject->ChangeParamExpr("P03", 0));
  execObject->Execute();

  Expr expr;
  expr.SetOutputExpr();
  expr.JamType(EXPR_PIN);
  expr.Change("#");
  execObject->JamReturnValue(&expr);
  CHECK_EQUAL("P03", expr.GetValue(NATURAL_FORMAT));
  execObject->Destruct();

  // PinML input and output args
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyPinMLFuncOutArg", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  CHECK_EQUAL(2, execObject->GetNumParams());
  CHECK_EQUAL("pinMLin", execObject->GetParamName(0));
  CHECK_EQUAL("pinMLout", execObject->GetParamName(1));

  CHECK(execObject->ChangeParamExpr("P01+P02", 0));
  
  execObject->Execute();

  outArg = execObject->GetParam(1);
  CHECK_EQUAL("P01+P02", outArg->GetValue(NATURAL_FORMAT));
  execObject->Destruct();

  // PinML input arg and return value
  myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyPinMLFunc", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);
  execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);
  CHECK_EQUAL(1, execObject->GetNumParams());
  CHECK_EQUAL("pinML", execObject->GetParamName(0));

  CHECK(execObject->ChangeParamExpr("P01+P02", 0));
  execObject->Execute();

  execObject->JamReturnValue(&expr);

  CHECK_EQUAL("P01+P02", expr.GetValue(NATURAL_FORMAT));
  execObject->Destruct();

  // note that the ArrayOfs for PinM and PinML are done in the MidArrayOfTest and the 
  // multi-site error checking test is done in BVIntfTest in the
  // /vobs/objects/expr/unit_test 
}


TEST(breakpoints)
{
    UTL_TMFamily *myMethod
	= (UTL_TMFamily*)TR_FindSymbol("BreakpointTestMethod", EV_MID_TM_FAMILY);
    CHECK(myMethod != NULL);

    // Get the breakpoints from the test method
    const int numnames = 3;
    const char bpnames[numnames][10] = {"Break1", "Break2", "Break3"};
    const char bpgnames[numnames][10] = {"Breakg1", "Breakg2", "Breakg3"};

    int numlocs = myMethod->NumLocalBreakpoints();
    CHECK_EQUAL(numnames, numlocs);
    for (int jj=0; jj<numnames; jj++) {
	CHECK_EQUAL(bpnames[jj], myMethod->GetLocalBreakpoint(jj));
    }
    int numglobs = myMethod->NumGlobalBreakpoints();
    CHECK_EQUAL(numnames, numglobs);
    for (int jj=0; jj<numnames; jj++) {
	CHECK_EQUAL(bpgnames[jj], myMethod->GetGlobalBreakpoint(jj));
    }

}

TEST(ProcessStartCalls)
{
  UTL_FuncDescriptor *myFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("MyTestMethod::GetNumProcessStartCalls", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  EVO_FlowNode *flowNode  = (EVO_FlowNode *)TR_FindDisplaySymbol("DummyNode", EV_UTEST);
  UTL_UTest    *dummyTest = flowNode->GetTestGroupExecObj(); CHECK(dummyTest);
  UTL_FuncCallExec *execObject =
    new(BASE_SHMINFO) UTL_FuncCallExec(*dummyTest, *myFunc, 0, NULL);

  execObject->Execute();

  Expr expr;
  expr.SetOutputExpr();
  expr.Change("#");
  execObject->JamReturnValue(&expr);

  // make sure the entry point was only called once
  CHECK_EQUAL(1, expr.GetIntValue());

  execObject->Destruct();
}

TEST(TypeFixMethod)
{
  UTL_TMFamily *myMethod = (UTL_TMFamily *)TR_FindSymbol("TypeFixMethod", EV_MID_TM_FAMILY);
  CHECK(myMethod);
  CHECK_EQUAL(4, myMethod->GetNumParameters());

  // check the type is fixed when a unit is set for float
  CHECK_EQUAL("s",                 myMethod->GetParamExprType(0).PrintType());
  CHECK_EQUAL("V[INTEGER]",        myMethod->GetParamExprType(1).PrintType());

  // check the type is fixed when the default value has a unit
  CHECK_EQUAL("s[INTEGER]",        myMethod->GetParamExprType(2).PrintType());

  // check the type is not fixed when the default value has no unit
  CHECK_EQUAL("ANY_REAL[INTEGER]", myMethod->GetParamExprType(3).PrintType());
}

bool LoadMyUnso()
{
  const char *sourceFile = "./libMidTestSource.un.so";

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

// updated this so the object table gets setup
//SIMPLE_RUN_ALL_WITH_SETUP(LoadMyUtso)
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoard5Sites.uno", LoadMyUnso)
