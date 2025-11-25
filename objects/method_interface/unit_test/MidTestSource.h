//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MidTestSource.h
// Created: Aug 20, 2007
// Description:
//

#ifndef MIDTESTSOURCE_H
#define MIDTESTSOURCE_H

#include <Unison.h>
#include <TMFamily.h>
#include <SureTestFamily.h>


// This is the same class that is in /vobs/methods/common/unit_test/TMFamilyTest.cpp
// I need to centralize it when we have the capability.
class MyTestMethod : public TMFamily {
public:
  MyTestMethod();

  UTL::IntS GetParam1() { return param1; }
  UTL::FloatS GetParam2() { return param2; }
  UTL::StringS GetParam3() { return param3; }
  static int GetMyCounter() { return myCounter; }

  // not needed in this context... void UpdateAttributes();

  virtual TM_RETURN DoAction(TM_ACTION action);

  const EnumM<TM_RESULT> Execute();

  const UTL::BoolM ParamCheck();
  
  virtual void HandleError() const;

  virtual void ProcessStart();

  static IntS GetNumProcessStartCalls();
private:
  UTL::IntS param1;
  UTL::FloatS param2;
  UTL::StringS param3;
  FunctionCall param4;
  UTL::IntS param5;
  UTL::ArrayOfIntS param6;
  UTL::ArrayOfBoolS param7;
  UTL::ArrayOfFloatS param8;
  static int myCounter;

  static int processStartCalls;
};


// add two args together and return as an int
// initialze arg2 to 1 and increment it on each subsequent call
extern UTL::IntS MyArithFunc(UTL::IntS arg1, UTL::FloatS &arg2);

// multiply the sum of the floats by the sum of the ints
extern  UTL::FloatS MyFunc2(UTL::FloatS f1, UTL::FloatS f2, UTL::IntS int1, UTL::IntS int2);

// return result of multiplying elems of iarr by 2
extern UTL::IntS1D IntArrayFunc(UTL::IntS1D iarr);

extern void SetMultiSiteArrayFunc(IntM1D IM1DIn, IntM1D &IM1DOut);

// enum is in cpp so not actually externing this one here
// enum COLOR { RED, GREEN, BLUE };
// returns RED in colorOut, return val is <enum-val>:<int-val>
//extern StringS EnumFunc(EnumS<COLOR> color, EnumS<COLOR> &colorOut)

// returns numParams of myFuncCall
extern UTL::IntS FunctionCallUser(FunctionCall myFuncCall);

// All of these return value at index
extern UTL::IntS GetArrayOfIntSElem(UTL::ArrayOfIntS myArrayOf, UTL::IntS index);
extern UTL::IntM GetArrayOfIntMElem(UTL::ArrayOfIntM myArrayOf, UTL::IntS index);
extern UTL::IntS1D GetArrayOfIntS1DElem(UTL::ArrayOfIntS1D myArrayOf, UTL::IntS index);


// fill out arrays with values
extern UTL::IntS FillOutArrayOf(UTL::ArrayOfIntS &myArrayOf, UTL::IntS numElem, UTL::IntS factor);

extern UTL::IntS FillOutArrayOfArray(UTL::ArrayOfIntS1D &myArrayOf, UTL::IntS numElem,
                                UTL::IntS1D firstElem, UTL::IntS factor);

// these two don't do anything, both return true
extern UTL::BoolS MultipleArrayOfGroups(UTL::ArrayOfIntS array1, UTL::ArrayOfFloatS array2, UTL::IntS simpleInt1,

                                   UTL::ArrayOfIntS array3, UTL::ArrayOfFloatS array4, UTL::IntS simpleInt2);

extern UTL::BoolS MultipleArrayOfGroups2(UTL::ArrayOfIntS intArray1, UTL::ArrayOfIntS intArray2, 
                                    UTL::IntS simpleInt, UTL::ArrayOfStringS stringArray1, 
                                    UTL::ArrayOfStringS stringArray2, UTL::StringS simpleString);

//returns result
extern EnumS<UTL::TM_RESULT>  MyScopedEnumFunc(EnumS<UTL::TM_RESULT> result);

// if axis obj is valid returns true, otherwise false
extern UTL::BoolS AxisFunction(Axis axisObj);

#endif

