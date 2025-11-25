//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TMFamilyTest.cpp
// Created: Aug 07, 2007
// Description:
//   Unit test for the TMFamily class. I have derived a simple subclass of TMFamily
//   below called MyTestMethod. It is the constructor of my class that is calling
//   AddParameter and AddAttribute. The test below then retrieves the parameter
//   information and verifies that it is correct.
//


#include <unit_test/LtxSutMacros.h>
#include <TMFamily.h>

using namespace UTL; 

class MyTestMethod : public TMFamily {
public:
  MyTestMethod();

  IntS GetParam1() { return param1; }
  FloatS GetParam2() { return param2; }
  StringS GetParam3() { return param3; }

  void UpdateAttributes();
  
private:
  IntS param1;
  FloatS param2;
  StringS param3;
  BoolS badParam4;
  BoolS badParam5;
  Object badInputObj;

  IntS badOutParam;
  Object badOutObj;
};

const char *breakpoints[] = {"break1", "break2", "break3", "break4"};

MyTestMethod::MyTestMethod()
{
  AddInputParameter(param1, "MyInt", "-1");
  AddOutputParameter(param2, "MyFloat");
  AddInputParameter(param3, "MyString", "'Foo'");

  SetParameterAttribute("MyInt", "tooltip", "int tooltip stuff");
  SetParameterAttribute("MyInt", "description", "int description stuff");
  SetParameterAttribute("MyFloat", "display_if", "some expression stuff");
  SetParameterAttribute("MyFloat", "other_attr", "other attr value");

  // Test all the bad name error messages
  AddInputParameter(badParam4, "My Bad Name");
  AddInputParameter(badParam5, "My?Other?Bad?Name");
  AddInputParameter(badInputObj, "Bad In Obj Name");
  AddOutputParameter(badOutParam, "Bad out param name");
  AddOutputParameter(badOutObj, "Bad out obj name");

}

void MyTestMethod::UpdateAttributes()
{
  // make sure updating them works
  SetParameterAttribute("MyFloat", "display_if", "some changed expression stuff");
  SetParameterAttribute("MyFloat", "other_attr", "other attr new value");
}


TEST(TMFamilyTest)
{
  MyTestMethod myMethod;

  CHECK_EQUAL(8, myMethod.GetNumParameters());

  CHECK(myMethod.GetParameterName(0) == "MyInt");
  CHECK(myMethod.GetParameterName(1) == "MyFloat");
  CHECK(myMethod.GetParameterName(2) == "MyString");

  CHECK_EQUAL("-1", myMethod.GetParameterDefault(0));
  CHECK_EQUAL("'Foo'", myMethod.GetParameterDefault(2));
  
  CHECK(myMethod.GetParameterDirection(0) == TM_INPUT_PARAM);
  CHECK(myMethod.GetParameterDirection(1) == TM_OUTPUT_PARAM);
  CHECK(myMethod.GetParameterDirection(2) == TM_INPUT_PARAM);

  myMethod.SetParameterValue(0, IntS(42));
  CHECK(myMethod.GetParam1()  == 42);
  CHECK(myMethod.GetParameterValue(0).GetIntS() == 42);
  CHECK_EQUAL(0, myMethod.GetParameterIndex("MyInt"));
  CHECK_EQUAL("int tooltip stuff",
              (const char*)myMethod.GetParameterAttribute(0, "tooltip"));
  CHECK_EQUAL("int description stuff",
              (const char*)myMethod.GetParameterAttribute(0, "description"));
  
  
  myMethod.SetParameterValue(1, FloatS(42.42));
  CHECK(myMethod.GetParam2()  == 42.42);
  CHECK(myMethod.GetParameterValue(1).GetFloatS() == 42.42);
  
  myMethod.SetParameterValue(2, StringS("42"));
  CHECK(myMethod.GetParam3()  == "42");
  CHECK(myMethod.GetParameterValue(2).GetStringS() == "42");

  CHECK_EQUAL(1, myMethod.GetParameterIndex("MyFloat"));

  CHECK_EQUAL("some expression stuff",
              (const char*)myMethod.GetParameterAttribute(1, "display_if"));
  CHECK_EQUAL("other attr value",
              (const char*)myMethod.GetParameterAttribute(1, "other_attr"));
  

  myMethod.UpdateAttributes();
  
  CHECK_EQUAL("some changed expression stuff",
              (const char*)myMethod.GetParameterAttribute(1, "display_if"));
  CHECK_EQUAL("other attr new value",
              (const char*)myMethod.GetParameterAttribute(1, "other_attr"));
}

const int numbpnames = 3;
const char bpnames[numbpnames][10] = {"Break1", "Break2", "Break3"};
const char bpgnames[numbpnames][10] = {"Breakg1", "Breakg2", "Breakg3"};

class BreakpointTestMethod : public TMFamily {
public:
  BreakpointTestMethod();

  
private:
};

BreakpointTestMethod::BreakpointTestMethod()
{
  // add breakpoints
  for (int jj=0; jj<numbpnames; jj++) {
      AddLocalBreakpoint(bpnames[jj]);
  }
  for (int jj=0; jj<numbpnames; jj++) {
      AddGlobalBreakpoint(bpgnames[jj]);
  }

}

TEST (BreakpointTest)
{
  // breakpoint tests
  BreakpointTestMethod myMethod;

  const StringS1D& myString = myMethod.GetLocalBreakpoints();
  CHECK_EQUAL(numbpnames, myString.GetSize());
  for (int jj=0; jj<numbpnames; jj++) {
      CHECK_EQUAL(bpnames[jj], (const char*)myString[jj]);
  }

  const StringS1D& myString2 = myMethod.GetGlobalBreakpoints();
  CHECK_EQUAL(numbpnames, myString2.GetSize());
  for (int jj=0; jj<numbpnames; jj++) {
      CHECK_EQUAL(bpgnames[jj], (const char*)myString2[jj]);
  }

}

SIMPLE_RUN_ALL()
