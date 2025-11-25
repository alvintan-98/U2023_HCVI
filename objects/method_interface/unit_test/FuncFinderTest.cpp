//
// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: FuncFinderTest.cpp
// Created: Aug 15, 2012
// Description:
//

#include <unit_test/LtxSutMacros.h>

#include <typeinfo>
#include <UTL_BaseMid.h>
#include <UTL_FunctionCall.h>
#include <ExprFinderMetaData.h>

#include <Unison.h>

BasicVar MyFunction(BasicVar *params, int numParams)
{
  return UTL_VOID;
}

TEST(FuncFinderMidData)
{
  const int numParams = 3;
  static FunctionData::ParamData paramData1[numParams] = {
    { "arg1", "StringS", FunctionData::INPUT },
    { "arg2", "IntS", FunctionData::INPUT },
    { "arg3", "StringS", FunctionData::OUTPUT }
  };
    

  static const char *attributes1 = "use-finders arg1 = Pattern, Calibration";
  static FunctionData funcData("MyFunction1", "IntS", attributes1, numParams, paramData1,
                               MyFunction, "date-time-str", "file-name", 1);



}

TEST(FuncFinderAttribute)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());

  UTL_FuncDescriptor *myFunc = 
    (UTL_FuncDescriptor*)TR_FindSymbol("MyFunction1", EV_MID_FUNC_DESCRIPTOR);
  CHECK(myFunc != NULL);

  UTL_MidData *myFuncMidData = myFunc->GetMidData();
  CHECK(myFuncMidData != NULL);

  int numAttr = myFuncMidData->GetNumParamAttributes(0);
  CHECK_EQUAL(1, numAttr);
  UTL_MidData::ParamAttribute attrType = myFuncMidData->GetParamAttribute(0, 0);
  CHECK_EQUAL(UTL_MidData::USE_FINDERS, attrType);
  const char *attrVal = myFuncMidData->GetParamAttributeValue(0, 0);
  CHECK_EQUAL("Pattern, Calibration", attrVal);

  UTL_FunctionCall *funcCall = new(BASE_SHMINFO) UTL_FunctionCall;

  funcCall->PutFuncDescriptor(*myFunc);
  ExprFinderMetaObject *argFinders = funcCall->GetParamFinders(0);
  CHECK(argFinders != NULL);

  // I do not need to test the finder content in depth in this unit test
  // that was done in ExprFinderTest.  I only need to make sure I've got everything
  // setup properly in FunctionCall to get its finders.
  CHECK_EQUAL(2, argFinders->NumFinders());
  CHECK_EQUAL(ExprFinderMetaData::PATTERN, argFinders->GetFinderAtIndex(0)->GetType());
  CHECK_EQUAL(ExprFinderMetaData::CALIBRATION, argFinders->GetFinderAtIndex(1)->GetType());

  UTL_ToolCellData cellData = funcCall->GetCellData(3, 1);
  argFinders = cellData.GetExprFinders();
  CHECK(argFinders != NULL);

  CHECK_EQUAL(2, argFinders->NumFinders());
  CHECK_EQUAL(ExprFinderMetaData::PATTERN, argFinders->GetFinderAtIndex(0)->GetType());
  CHECK_EQUAL(ExprFinderMetaData::CALIBRATION, argFinders->GetFinderAtIndex(1)->GetType());

}


bool MyPreSetup()
{
  UTOverrideDriverLoad();
  return true;
}

SIMPLE_RUN_ALL_WITH_PRE_SETUP(MyPreSetup);
