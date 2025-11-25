//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MidTestSource.cpp
// Created: Aug 20, 2007
// Description:
//

#include <cstdlib>
#include <ctime>
#include "SureTestFamily.h"
#include "UnisonInclude.h"
#include "UTLErrorHandler.hxx"

using namespace std;


#include <Unison.h>
#include <TMFamily.h>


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

////////////////////////////////////////////////////////////////////////////////////
//
//     class  MyTestMethod
//

// This is the same class that is in /vobs/methods/common/unit_test/TMFamilyTest.cpp
// I need to centralize it when we have the capability.

TMFAMILY_CLASS(MyTestMethod)

int MyTestMethod::myCounter = 100;
int MyTestMethod::processStartCalls = 0;

MyTestMethod::MyTestMethod()
{
  AddInputParameter(param1, "MyInt", "-1");
  AddOutputParameter(param2, "MyFloat");
  AddOutputParameter(param3, "MyString");
  AddInputParameter(param4, "MyFuncCall");
  AddOutputParameter(param5, "FCRetVal");

  SetParameterAttribute("MyInt", "tooltip", "Int tooltip information");
  SetParameterAttribute("MyInt", "description", "Int description information");
  SetParameterAttribute("MyInt", "needs-minor-id-init", "");
  SetParameterAttribute("MyFloat", "display-if", "TRUE");
  SetParameterAttribute("MyFloat", "parameter-group", "Group1");
  SetParameterAttribute("MyFloat", "needs-minor-id-init", ""); // error case - not allowed
  SetParameterAttribute("MyFuncCall", "parameter-group", "Group1");
  SetParameterAttribute("FCRetVal", "parameter-group", "Group1");

  param2.SetUnits("s");
}


TM_RETURN MyTestMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    printf("MyTestMethod::DoAction(TM_INITIALIZE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE:
    printf("MyTestMethod::DoAction(TM_EXECUTE)\n");
    actionReturn = TM_HAS_RESULT;
    SetResult(Execute());
    break;
  case TM_PARAMETER_CHANGE:
    printf("MyTestMethod::DoAction(TM_PARAMETER_CHANGE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(ParamCheck());
    break;
  case TM_RTV_CHANGE:
    printf("MyTestMethod::DoAction(TM_RTV_CHANGE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  return actionReturn;
}

const EnumM<TM_RESULT> MyTestMethod::Execute()
{
  // need to return a TMResultS but use int for now
  int stat = 0;
  
  // use int value to trigger pass or fail return result
  // values greater than 0 will execute and return pass
  // otherwise fail
  if (param1 > 0) {
    stat = 1;
    
    // Double the integer and assign it to the float
    FloatS theIntToFloat = param1;
    float theIntToFloat2 = (float)theIntToFloat;

    // cout << "param2 before assignment: " << param2 << endl; 
    param2 = theIntToFloat2 * 2;
    // cout << "param2 after assignment: " << param2 << endl; 

    // simple way to see if I have a function call
    if (param4.Valid()) {
      // execute the function call and set param5 to its return value
      IntS retVal = param4.Execute().GetIntS();
      param5 = retVal;

      // change the string 
      param3 = "Executed";
    }
    else 
      param3 = "Not Executed";
  }
  
  return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM MyTestMethod::ParamCheck()
{
  BoolM isGood(false);
  
  // make sure the integer is less than 100
  if (param1 < 100)
    isGood = true;

  return isGood;
}


void MyTestMethod::HandleError() const
{
  printf("MyTestMethod::HandleError called...\n");
}

void MyTestMethod::ProcessStart()
{
  processStartCalls++;
  printf("MyTestMethod::ProcessStart called.. processStartCalls = \n", processStartCalls);
}

IntS MyTestMethod::GetNumProcessStartCalls()
{
  return processStartCalls;
}


////////////////////////////////////////////////////////////////////////////////////
namespace Denise {
    class DeniseAddMethod : public TMFamily {
        public:
            DeniseAddMethod();

            virtual TM_RETURN DoAction(TM_ACTION action);
            virtual void HandleError() const;
            static int GetAddCounter() { return addCounter++; }

        private:
            IntS param1;
            IntS param2;
            IntS param3;
            static int addCounter;
    };

    class DeniseSubtractMethod : public TMFamily {
        public:
            DeniseSubtractMethod();

            virtual TM_RETURN DoAction(TM_ACTION action);
            const BoolM ParamCheck();
            virtual void HandleError() const;
            static int GetSubCounter() { return subCounter--; }

        private:
            IntS param1;
            IntS param2;
            IntS param3;
            static int subCounter;
    };
    int DeniseAddMethod::addCounter = 0; 
    int DeniseSubtractMethod::subCounter = 1000;
}

using namespace Denise; 


TMFAMILY_CLASS(DeniseAddMethod)

DeniseAddMethod::DeniseAddMethod()
{
  AddInputParameter(param1, "param1", "10");
  AddInputParameter(param2, "param2", "20");
  AddOutputParameter(param3, "RetVal");
}


TM_RETURN DeniseAddMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    printf("DeniseAddMethod::DoAction(TM_INITIALIZE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE:
    printf("DeniseAddMethod::DoAction(TM_EXECUTE)\n");
    actionReturn = TM_HAS_RESULT;
    param3 = param1 + param2;
    SetResult(EnumM<TM_RESULT>(TM_PASS));
    break;
  case TM_PARAMETER_CHANGE:
    printf("DeniseAddMethod::DoAction(TM_PARAMETER_CHANGE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  case TM_RTV_CHANGE:
    printf("DeniseAddMethod::DoAction(TM_RTV_CHANGE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  return actionReturn;
}

void DeniseAddMethod::HandleError() const
{
  printf("DeniseAddMethod::HandleError called...\n");
}


TMFAMILY_CLASS(Denise::DeniseSubtractMethod)

DeniseSubtractMethod::DeniseSubtractMethod()
{
  AddInputParameter(param1, "param1", "10");
  AddInputParameter(param2, "param2", "20");
  AddOutputParameter(param3, "RetVal");
}


TM_RETURN DeniseSubtractMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    printf("DeniseSubtractMethod::DoAction(TM_INITIALIZE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE:
    printf("DeniseSubtractMethod::DoAction(TM_EXECUTE)\n");
    actionReturn = TM_HAS_RESULT;
    param3 = param1 - param2;
    SetResult(EnumM<TM_RESULT>(TM_PASS));
    break;
  case TM_PARAMETER_CHANGE:
    printf("DeniseSubtractMethod::DoAction(TM_PARAMETER_CHANGE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(ParamCheck());
    break;
  case TM_RTV_CHANGE:
    printf("DeniseSubtractMethod::DoAction(TM_RTV_CHANGE)\n");
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  return actionReturn;
}


const BoolM DeniseSubtractMethod::ParamCheck()
{
  BoolM isGood(false);
  
  // make sure param1 >= param2
  if (param1 >= param2)
    isGood = true;

  return isGood;
}

void DeniseSubtractMethod::HandleError() const
{
  printf("DeniseSubtractMethod::HandleError called...\n");
}


namespace Denise {
  IntS DeniseAddFunc(IntS i1, IntS i2) { return i1 + i2; }
  IntS DeniseSubtractFunc(IntS i1, IntS i2) { return i1 - 12; }
}

////////////////////////////////////////////////////////////////////////////////////
//
//     Functions: MyArithFunc and MyFunc2
//



// add two args together and return as an int
// initialze arg2 to 1 and increment it on each subsequent call
IntS MyArithFunc(IntS arg1, FloatS &arg2)
{
  // don't know how to deal with INPUT_OUTPUT args on expr side, so references are
  // really only output with the caveat that previous values will be passed back in
  // upshot is that the first time this is called there will be no value in arg2, so
  // set it if arg2 is equal to UTL_VOID
  // Note that this fixed the previous hack that only allowed me to use this function 
  // in one context (I had a static var that I set the first time the func was called)
  if (arg2 == UTL_VOID) {
    arg2 = 1.0;
  }
  else
    arg2 = arg2 + 1;
  
  IntS theFloatToInt = arg2;

//   cout << "MyArithFunc arg1 = " << arg1 << endl;
//   cout << "MyArithFunc arg2 = " << arg2 << endl;
  
  return arg1 + theFloatToInt;
}


// multiply the sum of the floats by the sum of the ints
FloatS MyFunc2(FloatS f1, FloatS f2, IntS int1, IntS int2)
{
  FloatS sum1 = f1 + f2;
  FloatS sum2 = int1 + int2;
  return sum1 * sum2;
}


void SetMultiSiteArrayFunc(IntM1D IM1DIn, IntM1D &IM1DOut)
{
    IM1DOut = IM1DIn;
}


void SetIntS(IntS inInt, IntS &outInt)
{
  outInt = inInt;
}

void SetIntM(IntM inInt, IntM &outInt)
{
  outInt = inInt;

//   cout << "SetIntM received: " << inInt << " returning: " << outInt << endl;
}



////////////////////////////////////////////////////////////////////////////////////
//
//     Functions that use Arrays
//
IntS1D IntArrayFunc(IntS1D iarr)
{
  int size = iarr.GetSize();
  IntS1D retVal(size);
  for (int i = 0; i < size; i++)
    retVal[i] = iarr[i] * 2;
  return retVal;
}


////////////////////////////////////////////////////////////////////////////////////
//
//  Enum
//

enum COLOR { RED, GREEN, BLUE };

StringS EnumFunc(EnumS<COLOR> color, EnumS<COLOR> &colorOut)
{
  colorOut = RED;

  char buf[10];
  sprintf(buf, ":%d", color.GetIntVal());
  StringS retVal(color.GetEnumName());
  retVal += buf;
  return retVal;
}


IntS FunctionCallUser(FunctionCall myFuncCall)
{
  return myFuncCall.GetNumberOfParameters();
}



////////////////////////////////////////////////////////////////////////////////////
//
//     class  MyTestMethod2
//

class MyTestMethod2 : public TMFamily {
public:
  enum COLOR2 { BLUE, ORANGE, YELLOW };

  MyTestMethod2();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  BoolS param1;
  FloatS param2;
  EnumS<COLOR> param3;
  EnumS<COLOR2> param4;
  EnumS<COLOR2> param5;
};



TMFAMILY_CLASS(MyTestMethod2)

MyTestMethod2::MyTestMethod2()
{
  AddInputParameter(param1, "MyBool", "TRUE");
  AddOutputParameter(param2, "MyFloat");
  AddInputParameter(param3, "MyEnum", "COLOR:RED");
  AddInputParameter(param4, "MyEnum2", "COLOR2:YELLOW");
  AddOutputParameter(param5, "MyEnumOut");

  param2.SetUnits("s");
}


TM_RETURN MyTestMethod2::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      param5 = param4;

      actionReturn = TM_HAS_RESULT;
      SetResult(EnumM<TM_RESULT>(TM_PASS));
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}


////////////////////////////////////////////////////////////////////////////////////
//
//     class  GreaterThanMethod
//

class GreaterThan : public TMFamily {
public:

  GreaterThan();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS a;
  IntS b;
};


TMFAMILY_CLASS_NAMED(GreaterThan, GreaterThanMethod)

GreaterThan::GreaterThan()
{
  AddInputParameter(a, "a", StringS());
  AddInputParameter(b, "b", StringS());
}


TM_RETURN GreaterThan::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      EnumM<TM_RESULT> result(TM_FAIL);
      if (a > b)
        result = TM_PASS;
      actionReturn = TM_HAS_RESULT;
      SetResult(result);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}



////////////////////////////////////////////////////////////////////////////////////
//
//     class  MultiGreaterThanMethod
//

class MultiGreaterThanMethod : public TMFamily {
public:

  MultiGreaterThanMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntM a;
  IntM b;
};


TMFAMILY_CLASS(MultiGreaterThanMethod)

MultiGreaterThanMethod::MultiGreaterThanMethod()
{
  AddInputParameter(a, "a", StringS());
  AddInputParameter(b, "b", StringS());
}


TM_RETURN MultiGreaterThanMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      EnumM<TM_RESULT> result(TM_FAIL);

      // I'm hard coding this for 5 sites cause that't what my unit tests always have
      if (a[SITE_1] > b[SITE_1])
        result[SITE_1] = TM_PASS;
      if (a[SITE_2] > b[SITE_2])
        result[SITE_2] = TM_PASS;
      if (a[SITE_3] > b[SITE_3])
        result[SITE_3] = TM_PASS;
      if (a[SITE_4] > b[SITE_4])
        result[SITE_4] = TM_PASS;
      if (a[SITE_5] > b[SITE_5])
        result[SITE_5] = TM_PASS;

      actionReturn = TM_HAS_RESULT;
      SetResult(result);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}



////////////////////////////////////////////////////////////////////////////////////
//
//     Functions and test methods that use ArrayOf
//
IntS GetArrayOfIntSElem(ArrayOfIntS myArrayOf, IntS index)
{
  printf("Inside GetArrayOfIntSElem: array has %d elems, index requested is %d\n",
         (int)myArrayOf.GetSize(), (int)index);
  if (index < myArrayOf.GetSize())
    printf("Value at index %d is %d\n", (int)index, (int)myArrayOf[index]);
  return myArrayOf[index];
}

IntM GetArrayOfIntMElem(ArrayOfIntM myArrayOf, IntS index)
{
  printf("Inside GetArrayOfIntMElem: array has %d elems, index requested is %d\n",
         (int)myArrayOf.GetSize(), (int)index);
  if (index < myArrayOf.GetSize())
    printf("Value at index %d, at site 1 is %d\n", (int)index, 
           (int)myArrayOf[index][SITE_1]);
  return myArrayOf[index];
}

IntS1D GetArrayOfIntS1DElem(ArrayOfIntS1D myArrayOf, IntS index)
{
  printf("Inside GetArrayOfIntS1DElem: array has %d elems, index requested is %d\n",
         (int)myArrayOf.GetSize(), (int)index);
  IntS1D intS1D = myArrayOf[index];
  int arrSize = (int)intS1D.GetSize();
  printf("array elem %d has %d elems, the first is %d\n", (int)index, 
         arrSize, (arrSize > 0 ? (int)intS1D[0] : -42));
  return intS1D;
}



IntS FillOutArrayOf(ArrayOfIntS &myArrayOf, IntS numElem, IntS factor)
{
  myArrayOf.Resize(numElem);

  for (int i = 0; i < numElem; i++)
    myArrayOf[i] = i * factor;

  return numElem;
}


IntS FillOutArrayOfArray(ArrayOfIntS1D &myArrayOf, IntS numElem,
                         IntS1D firstElem, IntS factor)
{
  myArrayOf.Resize(numElem);

  for (int i = 0; i < numElem; i++)
    myArrayOf[i] = firstElem * (i+1) * factor;

  return numElem;
}


BoolS MultipleArrayOfGroups(ArrayOfIntS array1, ArrayOfFloatS array2, IntS simpleInt1,
                            ArrayOfIntS array3, ArrayOfFloatS array4, IntS simpleInt2)
{
  return true;
}

BoolS MultipleArrayOfGroups2(ArrayOfIntS intArray1, ArrayOfIntS intArray2, 
                             IntS simpleInt, ArrayOfStringS stringArray1, 
                             ArrayOfStringS stringArray2, StringS simpleString)
{  
  bool status = true;
  /*
   * this was for when I had the simple as outputs, and i may change them back later, 
   but for now I don't need to execute this in UTest.ut where I have it (I tested
   execution in MidArrayOfTest.ut) -- for this I want to see the ascii and the
   interleaving of columns...
  int arrSize1 = (int)intArray1.GetSize();
  int arrSize2 = (int)intArray2.GetSize();

  if (arrSize1 >= 0  &&  arrSize2 >= 0) 
    simpleInt = intArray1[0] + intArray2[0];
  else
    status = false;

  arrSize1 = (int)stringArray1.GetSize();
  arrSize2 = (int)stringArray2.GetSize();

  if (arrSize1 >= 0  &&  arrSize2 >= 0) 
    simpleString = stringArray1[0] + stringArray2[0];
  else
    status = false;
  */
  return status;
}

/* I'm not sure if this needs to be supported or not...
ArrayOfIntS FillOutArrayOfRetVal(IntS numElem, IntS factor)
{
  ArrayOfIntS myArrayOf;
  myArrayOf.Resize(numElem);

  for (int i = 0; i < numElem; i++)
    myArrayOf[i] = i * factor;

  return myArrayOf;
}
*/



class ArrayOfTimesFive : public TMFamily {
public:
  ArrayOfTimesFive();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  ArrayOfFloatS myFloatArrayOfIn;
  ArrayOfFloatS myFloatArrayOfOut;
};

TMFAMILY_CLASS(ArrayOfTimesFive);

ArrayOfTimesFive::ArrayOfTimesFive()
{
  AddInputParameter(myFloatArrayOfIn, "myFloatArrayOfIn", "10.0");
  AddOutputParameter(myFloatArrayOfOut, "myFloatArrayOfOut");
}

TM_RETURN ArrayOfTimesFive::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      EnumM<TM_RESULT> stat(TM_PASS);
      int len = myFloatArrayOfIn.GetSize();
      myFloatArrayOfOut.Resize(len);
      for (int i = 0; i < len; i++)
        myFloatArrayOfOut[i] = myFloatArrayOfIn[i] * 5.0;
      actionReturn = TM_HAS_RESULT;
      SetResult(stat);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}




class ArrayOfTimesTen : public TMFamily {
public:
  ArrayOfTimesTen();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  ArrayOfFloatS myFloatArrayOfIn;
  ArrayOfFloatS myFloatArrayOfOut;
};

TMFAMILY_CLASS(ArrayOfTimesTen);

ArrayOfTimesTen::ArrayOfTimesTen()
{
  AddInputParameter(myFloatArrayOfIn, "myFloatArrayOfIn", "100.0");
  AddOutputParameter(myFloatArrayOfOut, "myFloatArrayOfOut");
}

TM_RETURN ArrayOfTimesTen::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      EnumM<TM_RESULT> stat(TM_PASS);
      int len = myFloatArrayOfIn.GetSize();
      myFloatArrayOfOut.Resize(len);
      for (int i = 0; i < len; i++)
        myFloatArrayOfOut[i] = myFloatArrayOfIn[i] * 5.0;
      actionReturn = TM_HAS_RESULT;
      SetResult(stat);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}

class MultArrayOf : public TMFamily {
public:
  MultArrayOf();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  // two groups of ArrayOf in the same param group
  ArrayOfFloatS myFloatArrayOfIn;
  ArrayOfFloatS myFloatArrayOfOut;
  FloatS fMultiplier;
  ArrayOfIntS myIntArrayOfIn;
  ArrayOfIntS myIntArrayOfOut;
  IntS iMultiplier;
};

TMFAMILY_CLASS(MultArrayOf);

MultArrayOf::MultArrayOf()
{
  AddInputParameter(myFloatArrayOfIn, "myFloatArrayOfIn", "10.0");
  SetParameterAttribute("myFloatArrayOfIn", "parameter-group","Execute");
  AddOutputParameter(myFloatArrayOfOut, "myFloatArrayOfOut");
  SetParameterAttribute("myFloatArrayOfOut", "parameter-group","Execute");
  AddInputParameter(fMultiplier, "fMultiplier", "10.0");
  AddInputParameter(myIntArrayOfIn, "myIntArrayOfIn", "20");
  SetParameterAttribute("myIntArrayOfIn", "parameter-group","Execute");
  AddOutputParameter(myIntArrayOfOut, "myIntArrayOfOut");
  SetParameterAttribute("myIntArrayOfOut", "parameter-group","Execute");
  AddInputParameter(iMultiplier, "iMultiplier", "100");
}

TM_RETURN MultArrayOf::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      int len = myFloatArrayOfIn.GetSize();
      myFloatArrayOfOut.Resize(len);
      for (int i = 0; i < len; i++)
        myFloatArrayOfOut[i] = myFloatArrayOfIn[i] * fMultiplier;

      len = myIntArrayOfIn.GetSize();
      myIntArrayOfOut.Resize(len);
      for (int i = 0; i < len; i++)
        myIntArrayOfOut[i] = myIntArrayOfIn[i] * iMultiplier;

      EnumM<TM_RESULT> stat(TM_PASS);
      actionReturn = TM_HAS_RESULT;
      SetResult(stat);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}





// use scoped TM_RESULT in a function
EnumS<UTL::TM_RESULT>  MyScopedEnumFunc(EnumS<UTL::TM_RESULT> result)
{
  return result;
}




////////////////////////////////////////////////////////////////////////////////////
//
//     class UnitsTestMethod
//
class UnitsTestMethod : public TMFamily {
public:
  UnitsTestMethod();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS floatSVolts;
  FloatM floatMOhms;
  FloatS floatSScalar;  // in DoAction check to make sure these two are either 
  FloatM floatMScalar;  // amps or ohms
};

TMFAMILY_CLASS(UnitsTestMethod);


UnitsTestMethod::UnitsTestMethod()
{
  AddInputParameter(floatSVolts, "floatSVolts", "5V");
  AddInputParameter(floatMOhms, "floatMOhms", "15Ohm");
  AddInputParameter(floatSScalar, "floatSScalar", "10");
  AddInputParameter(floatMScalar, "floatMScalar", "20");
}


TM_RETURN UnitsTestMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_PARAMETER_CHANGE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_EXECUTE:
    {
      EnumM<TM_RESULT> result(TM_PASS);

      // these have to be volts and ohms resp. if the expr interface is working
      // but make sure 
      const StringS units1 = floatSVolts.GetUnits();
      if (units1 != "V")
        result = TM_FAIL;
      const StringS units2 = floatMOhms.GetUnits();
      if (units2 != "Ohm")
        result = TM_FAIL;

      // make sure the scalar ones got their units
      // only allow amps or hertz
      const StringS units3 = floatSScalar.GetUnits();
      if (units3 != "A"  &&  units3 != "Hz")
        result = TM_FAIL;
      const StringS units4 = floatMScalar.GetUnits();
      if (units4 != "A"  &&  units4 != "Hz")
        result = TM_FAIL;

      actionReturn = TM_HAS_RESULT;
      SetResult(result);
      break;
    }
  }

  return actionReturn;
}


////////////////////////////////////////////////////////////////////////////////////
//
//     class  DisplayIfMethod
//

class DisplayIfMethod : public TMFamily {
public:

  DisplayIfMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  EnumS<COLOR> displays_b_when_red;
  IntS a;
  IntS b;
  IntS c;
};


TMFAMILY_CLASS(DisplayIfMethod)

DisplayIfMethod::DisplayIfMethod()
{
  AddInputParameter(displays_b_when_red, "displays_b_when_red", "COLOR:RED");
  AddInputParameter(a, "a", "1");
  AddInputParameter(b, "b", "2");
  AddInputParameter(c, "c", "3");

  SetParameterAttribute("b", "display-if", "..displays_b_when_red = COLOR:RED");
}


TM_RETURN DisplayIfMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      EnumM<TM_RESULT> result(TM_FAIL);
      if (a > b)
        result = TM_PASS;
      actionReturn = TM_HAS_RESULT;
      SetResult(result);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}


////////////////////////////////////////////////////////////////////////////////////
//
//     class  ValueMethod
//

class ValueMethod : public TMFamily {
public:

  ValueMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS a;
  IntS b;
};


TMFAMILY_CLASS(ValueMethod)


ValueMethod::ValueMethod()
{
  AddInputParameter(a, "a", "10");
  AddInputParameter(b, "b", "20");
}


TM_RETURN ValueMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      IntS val = a + b;
      actionReturn = TM_HAS_VALUE;
      SetValue(val);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}


////////////////////////////////////////////////////////////////////////////////////
//
//     class  ValueAndResultMethod
//

class ValueAndResultMethod : public TMFamily {
public:

  ValueAndResultMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS a;
  IntS b;
};


TMFAMILY_CLASS(ValueAndResultMethod)


ValueAndResultMethod::ValueAndResultMethod()
{
  AddInputParameter(a, "a", "10");
  AddInputParameter(b, "b", "20");
}


TM_RETURN ValueAndResultMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      IntS val = a * b;
      actionReturn = TM_HAS_VALUE_AND_RESULT;
      SetValue(val);
      SetResult(EnumM<TM_RESULT>(TM_PASS));
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}



///////////////////////////////////////////////////////////////////////
//
//     Various functions and methods with Unsigned args
//
//
UnsignedS MultUnsignedS(UnsignedS val, UnsignedS factor)
{
  return val * factor;
}

UnsignedM MultUnsignedM(UnsignedM val, UnsignedS factor)
{
  return val * factor;
}

UnsignedS1D GetUM1DArrElem(UnsignedM1D um1d, IntS siteNum)
{
  int siteAsInt = (int)siteNum;
  return um1d[(SITE)siteAsInt];
}



class UnsignedMethod : public TMFamily {
public:

  UnsignedMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  UnsignedM val;
  UnsignedM outVal;
  UnsignedS factor;
};


TMFAMILY_CLASS(UnsignedMethod)


UnsignedMethod::UnsignedMethod()
{
  AddInputParameter(val, "val");
  AddInputParameter(factor, "factor", "unsigned(2)");
  AddOutputParameter(outVal, "outVal");
}


TM_RETURN UnsignedMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      unsigned ufactor = (unsigned)factor;  // so I can see it in the debugger
      UnsignedM retval = val * factor;
      actionReturn = TM_HAS_VALUE_AND_RESULT;
      SetValue(retval);
      SetResult(EnumM<TM_RESULT>(TM_PASS));

      UnsignedS val1 = val[SITE_1];
      unsigned uval1 = (unsigned)val1;
      UnsignedS retval1 = retval[SITE_1];
      unsigned uretval1 = (unsigned)retval1;

      outVal = retval;
      unsigned outVal1 = (unsigned)outVal[SITE_1];
      unsigned outVal2 = (unsigned)outVal[SITE_2];
      unsigned outVal3 = (unsigned)outVal[SITE_3];
      unsigned outVal4 = (unsigned)outVal[SITE_4];
      unsigned outVal5 = (unsigned)outVal[SITE_5];

      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}




class UnsignedArrMethod : public TMFamily {
public:

  UnsignedArrMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS siteNum;
  UnsignedM1D arrIn;
  UnsignedS1D arrOut;
};


TMFAMILY_CLASS(UnsignedArrMethod)


UnsignedArrMethod::UnsignedArrMethod()
{
  AddInputParameter(siteNum, "siteNum");
  AddInputParameter(arrIn, "arrIn");
  AddOutputParameter(arrOut, "arrOut");
}


TM_RETURN UnsignedArrMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      actionReturn = TM_HAS_RESULT;
      SetResult(EnumM<TM_RESULT>(TM_PASS));

      int siteAsInt = (int)siteNum;
      arrOut = arrIn[(SITE)siteAsInt];

      //cout <<"arrIn = " << arrIn << endl;
      //cout <<"arrOut = " << arrOut << endl;

      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}


///////////////////////////////////////////////////////////////////////////////
//
//  Method for testing bug fixed in 124706
//   -- if SV output array is given units, but no data is put in it, 
//      the jam (that was trying to jam and invalid array) was failing the type check
//      because I did not contruct the array id correctly (it was making data which
//      defaults to being SCALAR[INTEGER]
//

class Test124706Method : public TMFamily {
public:

  Test124706Method();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS arrSize;
  FloatS arrVal;
  FloatS1D outArr;;
};

TMFAMILY_CLASS(Test124706Method);

Test124706Method::Test124706Method()
{
  AddInputParameter(arrSize, "arrSize");
  AddInputParameter(arrVal, "arrVal");
  outArr.SetUnits("s");
  AddOutputParameter(outArr, "outArr");
}


TM_RETURN Test124706Method::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      // If the value is seconds, then fill the array with that value upto size
      // otherwise empty the array
      // This is my way of being able to pass in something "bad" and have the output
      // array be empty so that the jam in the BasicVarInterface will jam an invalid 
      // array...
      actionReturn = TM_HAS_RESULT;
      if (arrVal.GetUnits() == "s") {
        SetResult(EnumM<TM_RESULT>(TM_PASS));
        outArr.Resize((int)arrSize, arrVal, SV_CONTENT_LOSE);
      }
      else {
        SetResult(EnumM<TM_RESULT>(TM_FAIL));
        outArr.Resize(0, SV_CONTENT_LOSE);
      }

      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}


class BreakpointTestMethod : public TMFamily {
public:
  BreakpointTestMethod();

  
private:
};

TMFAMILY_CLASS(BreakpointTestMethod)

BreakpointTestMethod::BreakpointTestMethod()
{
  // add breakpoints
  const int numnames = 3;
  const char bpnames[numnames][10] = {"Break1", "Break2", "Break3"};
  const char bpgnames[numnames][10] = {"Breakg1", "Breakg2", "Breakg3"};
  for (int jj=0; jj<numnames; jj++) {
      AddLocalBreakpoint(bpnames[jj]);
  }
  for (int jj=0; jj<numnames; jj++) {
      AddGlobalBreakpoint(bpgnames[jj]);
  }

}


PinML MyPinMLFunc(PinML pinML)
{
  PinML pinMLret = pinML;
//   cout << "MyPinMLFunc received " << pinML << " returning " << pinMLret << endl;
  
  return pinMLret;
}

BoolS MyPinMLFuncOutArg(PinML pinMLin, PinML &pinMLout)
{
  pinMLout = pinMLin;
//   cout << "MyPinMLFuncOutArg received " << pinMLin << " returning " << pinMLout << endl;
  
  return pinMLout.Valid();
}

PinM MyPinMFunc(PinM pinM)
{
  return pinM;
}

BoolS MyPinMFuncOutArg(PinM pinMin, PinM &pinMout)
{
  pinMout = pinMin;
//   cout << "MyPinMFuncOutArg received " << pinMin << " returning " << pinMout << endl;
  
  return pinMout.Valid();
}


BoolS MyArrayOfPinMLFunc(ArrayOfPinML pinMLin, ArrayOfPinML &pinMLout)
{
  pinMLout = pinMLin;
  return pinMLin.Valid();
}

BoolS MyArrayOfPinMFunc(ArrayOfPinM pinMin, ArrayOfPinM &pinMout)
{
  pinMout = pinMin;
  return pinMin.Valid();
}


namespace Diana_MTS_NS {
  IntS MyIntAddFunc(IntS arg1, IntS arg2) {
    return arg1 + arg2;
  }
};


class Test128129Method : public TMFamily {
public:

  Test128129Method();
  virtual TM_RETURN DoAction(TM_ACTION action);

  bool SetValues();

private:
  IntS intS;
  IntM intM;
  FloatS floatS;
  FloatM floatM;
  StringS stringS;
  StringM stringM;
  EnumS<COLOR> enumS;
  EnumM<COLOR> enumM;
  IntS1D intS1D;
  IntM1D intM1D;
  FloatS1D floatS1D;
  FloatM1D floatM1D;
  ArrayOfIntS arrayOfIntS;
  ArrayOfFloatM arrayOfFloatM;

  int whichCall;
};

TMFAMILY_CLASS(Test128129Method);

Test128129Method::Test128129Method() : whichCall(0)
{
  AddOutputParameter(intS, "intS");
  AddOutputParameter(intM, "intM");
  AddOutputParameter(floatS, "floatS");
  AddOutputParameter(floatM, "floatM");
  AddOutputParameter(stringS, "stringS");
  AddOutputParameter(stringM, "stringM");
  AddOutputParameter(enumS, "enumS");
  AddOutputParameter(enumM, "enumM");
  AddOutputParameter(intS1D, "intS1D");
  AddOutputParameter(intM1D, "intM1D");
  AddOutputParameter(floatS1D, "floatS1D");
  AddOutputParameter(floatM1D, "floatM1D");
  AddOutputParameter(arrayOfIntS, "arrayOfIntS");
  AddOutputParameter(arrayOfFloatM, "arrayOfFloatM");
  floatS.SetUnits("A");
  floatM.SetUnits("V");
  floatS1D.SetUnits("W");
  floatM1D.SetUnits("s");
}

bool SetTheValues(  
  IntS &intS,
  IntM &intM,
  FloatS &floatS,
  FloatM &floatM,
  StringS &stringS,
  StringM &stringM,
  EnumS<COLOR> &enumS,
  EnumM<COLOR> &enumM,
  IntS1D &intS1D,
  IntM1D &intM1D,
  FloatS1D &floatS1D,
  FloatM1D &floatM1D,
  ArrayOfIntS &arrayOfIntS,
  ArrayOfFloatM &arrayOfFloatM,
  int whichCall
)
{
  bool good = true;

  if (whichCall > 1) {
    // make sure all the values have been reset, that the floats still have their
    // units, the enums know their type and the ArrayOfs retained their size but
    // their elements are reset
    
    good == (intS == 0);
    if (good) good = (intS1D.GetSize() == 0);

    if (good) good = (floatS == 0);
    if (good) good = (floatS.GetUnits() == "A");

    if (good) good = (floatS1D.GetSize() == 0);
    if (good) good = (floatS1D.GetUnits() == "W");

    if (good) good = (stringS.Length() == 0);

    if (good) good = (enumS == 0);
    if (good) good = (enumS.GetEnumName() == "COLOR");
    if (good) good = (enumM.GetEnumName() == "COLOR");

    if (good) good = (floatM.GetUnits() == "V");
    if (good) good = (floatM1D.GetUnits() == "s");


    SiteIter site_iter = ActiveSites.Begin();
    SITE EVs_site;
    for(site_iter.Begin(); !site_iter.End() && good; ++site_iter) {
      EVs_site = site_iter.GetValue();

      good = (intM[EVs_site] == 0);
      if (good) good = (floatM[EVs_site] == 0);
      if (good) good = (stringM[EVs_site].Length() == 0);
      if (good) good = (enumM[EVs_site] == 0);

      if (good) good = (intM1D[EVs_site].GetSize() == 0);
      if (good) good = (floatM1D[EVs_site].GetSize() == 0);

    }

    if (good) good = (arrayOfIntS.GetSize() == 3);
    if (good) good = (arrayOfFloatM.GetSize() == 3);
    
    for (int i = 0; i < 3 && good; i++) {
      good = (arrayOfIntS[i] == 0);
      if (good) good = (arrayOfFloatM[i] == 0);
    }
  }

  if (good) {
    intS = whichCall;
    floatS = 2;
    enumS = GREEN;
    stringS = "FooFoo";
    intS1D.Resize(10, 42);
    intM1D.Resize(15, 24);
    floatS1D.Resize(20, 4.2);
    floatM1D.Resize(25, 2.4);

    arrayOfIntS.Resize(3, 12);
    arrayOfFloatM.Resize(3, 1.2);

    SiteIter site_iter = ActiveSites.Begin();
    SITE EVs_site;
    for(site_iter.Begin(); !site_iter.End() && good; ++site_iter) {
      EVs_site = site_iter.GetValue();
      intM[EVs_site] = 1 * EVs_site;
      floatM[EVs_site] = 2 * EVs_site;
      enumM[EVs_site] = BLUE;
      stringM[EVs_site] = "FooBar";

    }
  }


  return good;
}

bool Test128129Method::SetValues()
{
  whichCall++;

  return  SetTheValues(intS, intM, floatS, floatM, stringS, stringM, enumS, enumM,
                       intS1D, intM1D, floatS1D, floatM1D, arrayOfIntS, arrayOfFloatM,
                       whichCall);
}



TM_RETURN Test128129Method::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }
  case TM_EXECUTE: 
    {
      // If the value is seconds, then fill the array with that value upto size
      // otherwise empty the array
      // This is my way of being able to pass in something "bad" and have the output
      // array be empty so that the jam in the BasicVarInterface will jam an invalid 
      // array...
      actionReturn = TM_HAS_RESULT;
      bool valsGood = SetValues();
      if (valsGood) {
        SetResult(EnumM<TM_RESULT>(TM_PASS));
      }
      else {
        SetResult(EnumM<TM_RESULT>(TM_FAIL));
      }

      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}



BoolS Test128129Function(  
  IntS &intS,
  IntM &intM,
  FloatS &floatS,
  FloatM &floatM,
  StringS &stringS,
  StringM &stringM,
  EnumS<COLOR> &enumS,
  EnumM<COLOR> &enumM,
  IntS1D &intS1D,
  IntM1D &intM1D,
  FloatS1D &floatS1D,
  FloatM1D &floatM1D,
  ArrayOfIntS &arrayOfIntS,
  ArrayOfFloatM &arrayOfFloatM
)
{
  static int whichCall = 0;

  whichCall++;

  if (whichCall == 1) {
    floatS.SetUnits("A");
    floatM.SetUnits("V");
    floatS1D.SetUnits("W");
    floatM1D.SetUnits("s");
  }

  return SetTheValues(intS, intM, floatS, floatM, stringS, stringM, enumS, enumM,
                      intS1D, intM1D, floatS1D, floatM1D, arrayOfIntS, arrayOfFloatM,
                      whichCall);
}

////////////////////////////////////////////////////////////////////////////////////
class TypeFixMethod : public TMFamily {
public:
  TypeFixMethod();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS   float1;
  FloatM1D float2;
  FloatS1D float3;
  FloatS1D float4;
};

TMFAMILY_CLASS(TypeFixMethod)

TypeFixMethod::TypeFixMethod()
{
  AddInputParameter(float1, "Float1");
  AddInputParameter(float2, "Float2");
  AddInputParameter(float3, "Float3", "Array(1s,2s,3s)");
  AddInputParameter(float4, "Float4", "Array(4,5,6)"); // for scalar test

  float1.SetUnits("s");
  float2.SetUnits("V");
}

TM_RETURN TypeFixMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
  case TM_INITIALIZE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_EXECUTE: 
    {
      actionReturn = TM_HAS_RESULT;
      SetResult(EnumM<TM_RESULT>(TM_PASS));
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  case TM_RTV_CHANGE:
    {
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
    }
  }

  return actionReturn;
}

// This is identical to the SureTestFamily method defined in TMExecutiveBaseTest.cpp.
StringS FormatBreakpointMessage(
    const StringS TestName,
    const StringS EventName,
    const StringS MethodMessage,
    const StringS ExtraMessage,
    const TMResultM result_break
) {
    StringS finalMessage = "  " + TestName + " " + MethodMessage
        + ": After " + ExtraMessage;
    StringS eventString = " test ";
    IntS Zero = 0;
  
    if (EventName.Find("OnFail") == Zero)
    {
        eventString = " fail ";
    }
    else if (EventName.Find("AfterSetup") == Zero)
    {
        eventString = " setup ";
    }
    else if (EventName.Find("AfterPreset") == Zero)
    {
        eventString = " preset ";
    }

    finalMessage = finalMessage+eventString;
  
    if (result_break != UTL_VOID)
    {
        //finalMessage = finalMessage+result_break;
        // SPR 132780
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            finalMessage = finalMessage + "Site" + (IntS)siteItr.GetValue()
                + ":" + result_break[*siteItr] + " ";
        }
    }

    // For next line and extra information for test methods themselves.
    finalMessage = finalMessage + "\n" + "   ";

    return finalMessage;
}

class InstalledSureTestMid : public SureTestFamily
{
public:
    InstalledSureTestMid(); 
    virtual ~InstalledSureTestMid() {}

    UTL::ArrayOfPinML pins;
    UTL::ArrayOfIntS numAverages;
    UTL::ArrayOfObjectS limitStructure;
    UTL::ArrayOfIntS rpResults;

    virtual UTL::TM_RETURN Execute(const BoolS& /* isShmoo */) override;
    virtual UTL::TM_RETURN ExecuteRow(const IntS& /* RowIndex */, const BoolS& /* IsShmoo */) override;
    virtual UTL::BoolM ParamCheck() override;
    virtual UTL::BoolM Initialize() override { return BoolM(true); }
    virtual UTL::StringS DisplayValue(const IntS& /* rowIndex */, const StringS& /* parameter */) const override { return UTL::StringS(); }
    virtual void Debug(const IntS& /*rowIndex*/, const BoolS& /* executeRow */) override {}
};

SURETEST_CLASS(InstalledSureTestMid);

InstalledSureTestMid::InstalledSureTestMid()
    : pins(0)
    , numAverages(0)
    , rpResults(0)
{
    AddInputParameter(pins, "Pins");
    AddInputParameter(numAverages, "NumAverages");
    AddOutputParameter(rpResults, "RpResults");
    AddInputParameter(limitStructure, "LimitStructure");
    SetRowValueType(ArrayOfFloatM());
    
    // register breakpoints
    AddLocalBreakpoint("AfterSetup");
    AddLocalBreakpoint("AfterTest");
    AddLocalBreakpoint("OnFail");
    AddGlobalBreakpoint("A");
}

UTL::TM_RETURN InstalledSureTestMid::Execute(const BoolS& /* isShmoo */)
{
    SetRowResult(0, UTL::TM_PASS);
    SetRowResult(1, UTL::TM_FAIL);
    SetRowValue(0, FloatM(1.0));
    SetRowValue(1, FloatM(1.5));

    UTL::IntM intm;
    SetValueType(intm);

    SetResult(TM_PASS); 
    IntS accumulator;
    for (int row = 0; row < numAverages.GetSize(); ++row)
    {
        accumulator += numAverages[row];
        rpResults[row] = numAverages[row];
        Breakpoint(row);
    }
    SetValue(accumulator);
    return TM_HAS_VALUE_AND_RESULT;
}

UTL::TM_RETURN InstalledSureTestMid::ExecuteRow(const IntS& RowIndex, const BoolS& /* IsShmoo */) 
{ 
    // cout << numAverages.GetText() << endl;
    IntS na = numAverages[RowIndex];
    SetRowValue(RowIndex, FloatM(na * 2.0));

    return TM_NO_RETURN; 
}

BoolM InstalledSureTestMid::ParamCheck() { 
    return CheckCommonParameters(); 
}

static int rpFunctionCalls = 0;
bool rpFunctionCalled(int rpFunctionIndex)
{
    return (rpFunctionCalls & (1 << rpFunctionIndex));
}

void clearRpFunctionCalls()
{
    rpFunctionCalls = 0;
}

EnumM<TM_RESULT> resultsProcessingFunction(FloatS myFloat, IntS myInt)
{
    cout << __PRETTY_FUNCTION__ << " " << myFloat.GetText() << " " << myInt.GetText() << endl;
    rpFunctionCalls |= (1 << 0);

    FloatS result = myFloat * myInt;
    if (result == 32)
    {
        return TM_PASS;
    }
    else
    {
        return TM_FAIL;
    }
}

EnumM<TM_RESULT> resultsProcessingFunction2(FloatS myFloat2, IntS myInt2)
{
    // cout << __PRETTY_FUNCTION__ << " " << myFloat2 << " " << myInt2 << endl;
    rpFunctionCalls |= (1 << 1);

    FloatS result = myFloat2 * myInt2;
    if (result == 32)
    {
        return TM_PASS;
    }
    else
    {
        return TM_FAIL;
    }
}

EnumM<TM_RESULT> resultsProcessingFunctionWithOutputParameter(FloatS myFloat, IntS myInt, FloatS &outputFloat)
{
    rpFunctionCalls |= (1 << 2);

    // cout << __PRETTY_FUNCTION__ << " " << myFloat << " " << myInt << endl;
    outputFloat = myFloat * myInt;
    if (outputFloat == 32)
    {
        return TM_PASS;
    }
    else
    {
        return TM_FAIL;
    }
}

EnumM<TM_RESULT> resultsProcessingFunctionWithTmResultInputParameter(FloatS myFloat, IntS myInt, EnumM<TM_RESULT> inputResult)
{
    // cout << __PRETTY_FUNCTION__ << " " << myFloat << " " << myInt << " " << inputResult << endl;
    rpFunctionCalls |= (1 << 3);

    FloatS result = myFloat * myInt;
    if (result == 32)
    {
        return inputResult;
    }
    else
    {
        return TM_FAIL;
    }
}

EnumM<TM_RESULT> resultsProcessingNoTestFunction(FloatS myFloat, IntS myInt)
{
    // cout << __PRETTY_FUNCTION__ << " " << myFloat << " " << myInt << endl;
    rpFunctionCalls |= (1 << 4);

    (void) myFloat;
    (void) myInt;

    return TM_NOTEST;
}

EnumM<TM_RESULT> resultsProcessingReplacementFunction(FloatS myFloat, IntS myInt)
{
    rpFunctionCalls |= (1 << 5);

    FloatS result = myFloat * myInt;
    if (result == 32)
    {
        return TM_PASS;
    }
    else
    {
        return TM_FAIL;
    }
}



class TestMethodHasOutParam : public TMFamily
{
public:
    TestMethodHasOutParam();
    virtual ~TestMethodHasOutParam() {}

    virtual UTL::TM_RETURN DoAction(UTL::TM_ACTION action);
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }
private:
    FloatS Param1;
    IntS OutParam1;
};

TMFAMILY_CLASS(TestMethodHasOutParam)

TestMethodHasOutParam::TestMethodHasOutParam()
{
    AddInputParameter(Param1, "Param1");
    AddOutputParameter(OutParam1, "OutParam1");
}

UTL::TM_RETURN TestMethodHasOutParam::DoAction(UTL::TM_ACTION action)
{
    switch (action)
    {
        case TM_EXECUTE: {
            srand(time(0));
            OutParam1 = rand(); // Will generate a new value every execution
            SetValue(BoolM(true));
            return TM_HAS_VALUE;
        }
        case TM_PARAMETER_CHANGE: {
            SetValue(BoolM(true));
            return TM_HAS_VALUE;
        }
        case TM_INITIALIZE: {
            SetValue(BoolM(true));
            return TM_HAS_VALUE;
        }
        default: {
            SetValue(BoolM(false));
            return TM_HAS_VALUE;
        };
    }
    return UTL::TM_NO_RETURN;
}

class TestMethodReferenceOutParam : public TMFamily
{
public:
    TestMethodReferenceOutParam();
    virtual ~TestMethodReferenceOutParam() {}

    virtual UTL::TM_RETURN DoAction(UTL::TM_ACTION action);
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }

private:
    FloatS Param1;
    IntS RunTimeParam;

    int initializedCalledCounter;
    bool parameterChangedCalled;
};

TMFAMILY_CLASS(TestMethodReferenceOutParam)

TestMethodReferenceOutParam::TestMethodReferenceOutParam():
    initializedCalledCounter(0),
    parameterChangedCalled(false)
{
    AddInputParameter(Param1, "Param1");
    // RunTimeParam references an output expression: "TestGroupHasRunTimeVariant.BlockHasOutParam.OutParam1"
    // that is randomized at every execute
    AddInputParameter(RunTimeParam, "RunTimeParam");
    SetParameterAttribute("RunTimeParam", "is-runtime-variant", "");
}

UTL::TM_RETURN TestMethodReferenceOutParam::DoAction(UTL::TM_ACTION action)
{
    switch (action)
    {
        case TM_EXECUTE: {
            // If initializedCalledCounter is 1 or less and parameterChangedCalled is false, then the test passes
            // since we expect initialized to be called during normal loading of the program and TM_PARAMETER_CHANGED not to be be called
            // because "is-runtime-variant" attribute for RunTimeParam
            bool rval = (initializedCalledCounter <= 1 && parameterChangedCalled == false);
            SetResult((rval ? TM_PASS : TM_FAIL)); 
            SetValue(BoolM(rval));
            return TM_HAS_VALUE_AND_RESULT;
        }
        case TM_PARAMETER_CHANGE: {
            parameterChangedCalled = true;
            SetValue(BoolM(true));
            return TM_HAS_VALUE;
        }
        case TM_INITIALIZE: {
            ++initializedCalledCounter;
            SetValue(BoolM(true));
            return TM_HAS_VALUE;
        }
        default: {
            SetValue(BoolM(false));
            return TM_HAS_VALUE;
        };
    }
    return UTL::TM_NO_RETURN;
}
