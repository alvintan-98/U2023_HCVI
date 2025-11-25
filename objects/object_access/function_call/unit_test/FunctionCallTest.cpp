////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  FunctionCallTest.cpp
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation, rajanee_UTL_118654
//          2008/02/01 Diana Added tests for updates to FunctionCall API, 
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <dlfcn.h>
#include <unistd.h>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UTL_FunctionCall.h>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

using namespace std;


// TESTINT IMPLEMENTATION ******************************************************
TEST(FunctionCall)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());

  // make the shared memory function call object
  // it has two args, arg1 is in integer input arg, arg2 is a float output arg
  // set the input arg to 40
  UTL_FunctionCall *utlFuncCall = new(BASE_SHMINFO) UTL_FunctionCall("MyArithFuncCall");
  utlFuncCall->PutFuncDescriptor("MyArithFunc");
  CHECK(utlFuncCall->ChangeParamExpr("40", 0));

  // make a FunctionCall to access it
  FunctionCall funcCall("MyArithFuncCall");
  int numParams = funcCall.GetNumberOfParameters();
  CHECK_EQUAL(2, numParams);

  VarTypeS svType = funcCall.GetParameterType(0);
  CHECK(svType == SV_INT);
  svType = funcCall.GetParameterType(1);
  CHECK(svType == SV_FLOAT);
  svType = funcCall.GetReturnType();
  CHECK(svType == SV_INT);

  VarConfigS svConfig = funcCall.GetParameterConfig(0);
  CHECK(svConfig == SV_SCALAR_S);
  svConfig = funcCall.GetParameterConfig(1);
  CHECK(svConfig == SV_SCALAR_S);
  svConfig = funcCall.GetReturnConfig();
  CHECK(svConfig == SV_SCALAR_S);

  StringS typeName = funcCall.GetParameterTypeName(0);
  CHECK_EQUAL("int", (const char*)typeName);
  typeName = funcCall.GetParameterTypeName(1);
  CHECK_EQUAL("double", (const char*)typeName);
  typeName = funcCall.GetReturnTypeName();
  CHECK_EQUAL("int", (const char*)typeName);

  BasicVar param = funcCall.GetParameter(0);
  CHECK_EQUAL(40,(int)param.GetIntS());

  BasicVar retVal = funcCall.Execute();
  CHECK_EQUAL(41, (int)retVal.GetIntS());
  param = funcCall.GetParameter(1);
  CHECK_EQUAL(1.0,(double)param.GetFloatS());

  funcCall.SetParameter(0, "50");
  param = funcCall.GetParameter(0);
  CHECK_EQUAL(50,(int)param.GetIntS());
  retVal = funcCall.Execute();
  CHECK_EQUAL(51, (int)retVal.GetIntS());
}


TEST(EnumTypeName)
{
  UTL_FunctionCall *utlFuncCall = 
    new(BASE_SHMINFO) UTL_FunctionCall("MyScopedEnumFuncCall");
  utlFuncCall->PutFuncDescriptor("MyScopedEnumFunc");

  FunctionCall funcCall("MyScopedEnumFuncCall");
  StringS typeName = funcCall.GetParameterTypeName(0);
  CHECK_EQUAL("TM_RESULT", (const char*)typeName);
  typeName = funcCall.GetReturnTypeName();
  CHECK_EQUAL("TM_RESULT", (const char*)typeName);

}


TEST(ArrayOf)
{
  UTL_FunctionCall *utlFuncCall = new(BASE_SHMINFO) UTL_FunctionCall("GetArrayOfIntSElemCall");
  utlFuncCall->PutFuncDescriptor("GetArrayOfIntSElem");
  utlFuncCall->AppendArrayOfElem(0, 1);
  utlFuncCall->AppendArrayOfElem(0, 1);
  utlFuncCall->AppendArrayOfElem(0, 1);

  FunctionCall funcCall("GetArrayOfIntSElemCall");
  int numParams = funcCall.GetNumberOfParameters();
  CHECK_EQUAL(2, numParams);

  funcCall.SetParameter(1, "0");
  funcCall.SetParameter(0, 0, "10");
  funcCall.SetParameter(0, 1, "15");
  funcCall.SetParameter(0, 2, "20");

  Expr * expr = utlFuncCall->GetParam(0,0);
  CHECK(expr != NULL);
  CHECK_EQUAL("10", expr->GetValue(NATURAL_FORMAT));

  expr = utlFuncCall->GetParam(0,1);
  CHECK(expr != NULL);
  CHECK_EQUAL("15", expr->GetValue(NATURAL_FORMAT));

  expr = utlFuncCall->GetParam(0,2);
  CHECK(expr != NULL);
  CHECK_EQUAL("20", expr->GetValue(NATURAL_FORMAT));
}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "MyArithFuncCall";
    const StringS s1(name);
    FunctionCall o1;
    FunctionCall o2(name);
    FunctionCall o3(s1);
    Object obj(name);
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    FunctionCall o4(FunctionCall::Find(name));
    FunctionCall o5(FunctionCall::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    FunctionCall o6(UTL_VOID);
    CHECK(!o6.Valid());
}

// *****************************************************************************

TEST(GetExecName) //new API for SPR146169
{
  const char * name = "MyArithFuncCall";

  FunctionCall funcCall(FunctionCall::Find(name));

  StringS execName = funcCall.GetExecName();
  CHECK_EQUAL("MyArithFunc", (const char*)execName);
}


TEST(SPR178366)
{
    UTL_FunctionCall *utlFuncCall = new(BASE_SHMINFO) UTL_FunctionCall("FunctionCallUserCall");
    utlFuncCall->PutFuncDescriptor("FunctionCallUser");
    FunctionCall fCallback("FunctionCallUserCall");
    
    CHECK(utlFuncCall->ChangeParamExpr("&MyArithFuncCall", 0));
    CHECK_EQUAL(fCallback.GetNumberOfParameters(), 1);

    BasicVar ParamBasicVar = fCallback.GetParameter(0);

    CHECK_EQUAL(ParamBasicVar.GetType(), SV_TYPE::SV_OBJECT);
    CHECK_EQUAL(ParamBasicVar.GetConfig(), SV_SCALAR_M);

    ObjectM ParamObjectS = ParamBasicVar.GetObjectM();
    CHECK((Object)ParamObjectS[SITE_1] != UTL_VOID);
}


// *****************************************************************************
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

// I don't need this adapter board, but you have to load in a uno so the object
// object access array gets setup
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoard5Sites.uno", LoadMyUnso)


