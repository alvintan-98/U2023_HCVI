//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Denise Nguyen
// Module: PerfTestSource.cpp
// Created: June 01, 2009
// Description:
//
#include <Unison.h>
#include <TMFamily.h>

#include "UnisonInclude.h"

////////////////////////////////////////////////////////////////////////////////////
//
//     class  SimpleMethod
//

// This is the same class that is in /vobs/methods/common/unit_test/TMFamilyTest.cpp
// I need to centralize it when we have the capability.


class ComplexArgsDoNothingMethod : public TMFamily {
public:
  ComplexArgsDoNothingMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);


private:
  IntS int1;
  IntS int2;
  IntS1D iarr; 
                          
  FloatS f1;
  FloatS f2;
  FloatS1D farr;
};

TMFAMILY_CLASS(ComplexArgsDoNothingMethod)

ComplexArgsDoNothingMethod::ComplexArgsDoNothingMethod()
{
  AddInputParameter(int1,"int1");
  AddInputParameter(int2,"int2");
  AddInputParameter(iarr,"iarr");
  AddInputParameter(f1,"f1");
  AddInputParameter(f2,"f2");
  AddInputParameter(farr,"farr");
}


TM_RETURN ComplexArgsDoNothingMethod::DoAction(TM_ACTION action)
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
    actionReturn = TM_HAS_RESULT;
    SetResult(TM_PASS);
    break;
  case TM_PARAMETER_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  return actionReturn;
}




// return pow(arg1, arg2), 
// init arg2 to 1 and increment it by 1 on each subsequence call
FloatS MyPowerFunc(IntS arg1, IntS &arg2)
{
  // Now that output args are cleared everytime through added this var so each call
  // could increment the power.
  static IntS argVal(1);

    
  FloatS retVal = 1.0;
  int count = argVal;
 
  arg2 = argVal + 1;
  ++argVal; 
 
  for (int i = 0; i < count; i++)
    retVal = retVal * arg1;

  return retVal;

}



// multiply two args together and return an IntS
// initalize arg2 to 1 and increment it by 1 each subsequence call
IntS MyMultFunc(IntS arg1, IntS &arg2)
{
  // Now that output args are cleared everytime through added this var so each call
  // could increment the power.
  static IntS argVal(1);

//  cout << "MyMultFunc arg1 = " << arg1 << endl;
//  cout << "MyMultFunc arg2 = " << arg2 << endl;

   IntS retVal = arg1 * arg2;
   arg2 = argVal + 1;
   ++argVal;
;
   return retVal;
}



// Add integers together and add floats together. Use that to multiply the value with
// each element in the corresponding array type, and sum these all together for each
// array. Then multiply the result of int with float and return result
FloatS ComplexFunc(IntS int1, IntS int2, IntS1D iarr, FloatS f1, FloatS f2, IntS1D iarr2)
{  
  IntS intAdd = int1 + int2;
  FloatS floatAdd = f1 + f2;
  int iSize = iarr.GetSize();
  int fSize = iarr2.GetSize(); 
  IntS iarrRes = 0;
  FloatS farrRes = 0;

  for (int i = 0; i < iSize; i++)
    iarrRes += (iarr[i] * intAdd);
  for (int i = 0; i < fSize; i++)
    farrRes += (iarr2[i] * floatAdd);
  return iarrRes * farrRes;
}


void ComplexArgsDoNothing(IntS int1, IntS int2, IntS1D iarr, 
                          FloatS f1, FloatS f2, FloatS1D farr)
{
}


// Multiple all elements in myArrayOf with arg1, add them all up and return result
FloatS AddArrayOfIntMult(IntS arg1, ArrayOfIntS myArrayOf)
{
  FloatS retVal = 0.0;
  for (int i = 0; i <  myArrayOf.GetSize(); i++)
  {
      retVal = retVal + (myArrayOf[i] * arg1);
  }
  return retVal;
}


// Return the sum of all site1 value that has been multiply with arg1
FloatM AddSite1ArrayIntM1DMult(IntM arg1, IntM1D imarr)
{
   FloatM retVal(0.0);
   int iSize = imarr.GetSize();
   for (int i = 0; i < iSize; i++)
      retVal = retVal + (imarr[i][SITE_1] * arg1);
   return retVal;
}

// Return the data of first site in index of myarrayof
IntM GetSite1ArrayOfIntMElem(ArrayOfIntM myArrayOf, IntS index)
{
  if ((int)index < myArrayOf.GetSize())
     return IntM(myArrayOf[index][SITE_1]);
  else return UTL_VOID;
}

// this is to generate enum mid data for TM_RESULT
void TmResultTest(EnumS<TM_RESULT> myParam)
{
}
