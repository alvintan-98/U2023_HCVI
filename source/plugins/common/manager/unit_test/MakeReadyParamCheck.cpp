//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MakeReadyParamCheck.cpp
// Created: Jun 12, 2009
// Description:
//

#include <Unison.h>
#include <TMFamily.h>
//#include </vobs/src/include/UTLErrorHandler.hxx>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

using namespace std;

class MakeReadyParamCheck : public TMFamily {
public:
  MakeReadyParamCheck();

  virtual TM_RETURN DoAction(TM_ACTION action);

  EnumM<TM_RESULT> Execute();

  BoolM ParamCheck();
  BoolM RTParamCheck();

private:
  BoolS displayParam1;
  IntS int1;
  BoolS displayParam2;
  FloatS float1;
  IntS outInt;
  FloatM floatM;
  PinML pins;
  IntS intDisplayedIfPins;

  IntS outIntFromParamCheck;
  IntS outIntFromInitialize;

  IntS badName;
};

TMFAMILY_CLASS(MakeReadyParamCheck);

MakeReadyParamCheck::MakeReadyParamCheck()
{
  //AddInputParameter(int1, "MyInt1", "-1");

  AddInputParameter(displayParam1, "DisplayInt1", "TRUE");
  AddInputParameter(int1, "MyInt1", "-1");
  AddOutputParameter(displayParam2, "DisplayFloat");
  AddInputParameter(float1, "MyFloat");
  AddOutputParameter(outInt, "MyOutInt");
  AddInputParameter(floatM, "MyFloatM");
  AddInputParameter(pins, "MyPins");
  AddInputParameter(intDisplayedIfPins, "IntIfPins"); // SPR140236

  //  AddInputParameter(badName, "Bad?Name");

  AddOutputParameter(outIntFromParamCheck, "OutIntFromParamCheck"); // SPR145506
  AddOutputParameter(outIntFromInitialize, "OutIntFromParamCheck");

  SetParameterAttribute("MyInt1", "display-if", "..DisplayInt1");
  SetParameterAttribute("MyFloat", "display-if", "..DisplayFloat");
  SetParameterAttribute("IntIfPins", "display-if", 
                        "if (NumPins(..MyPins)>0, TRUE, FALSE)");

  SetValueType(FloatM());
  
  // Give this a value so I don't have to deal with a UTL_VOID case in my execute
  // Set it to true because until it has a value, TR_NO_FLOAT/TR_NO_INT (not sure
  // which it is for a bool) will look like true.
  displayParam2 = true;
  outInt = 0;

  outIntFromParamCheck = 0;
  outIntFromInitialize = 0;
}


TM_RETURN MakeReadyParamCheck::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  static int callNum = 0;

  callNum++;

  switch (action) {
  case TM_PREPARE_ON_LOAD:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "MakeReadyParamCheck::DoAction(TM_PREPARE_ON_LOAD)",
                    NULL, __FILE__, __LINE__);
    printf("MakeReadyParamCheck::DoAction(TM_PREPARE_ON_LOAD): %d\n", callNum);
    */
    break;
  }
  case TM_PREPARE_ON_DEMAND:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "MakeReadyParamCheck::DoAction(TM_PREPARE_ON_DEMAND)",
                    NULL, __FILE__, __LINE__);
    printf("MakeReadyParamCheck::DoAction(TM_PREPARE_ON_DEMAND): %d\n", callNum);
    */
    break;
  }

  case TM_INITIALIZE:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "MakeReadyParamCheck::DoAction(TM_INITIALIZE)",
                    NULL, __FILE__, __LINE__);
    printf("MakeReadyParamCheck::DoAction(TM_INITIALIZE): %d\n", callNum);
    */
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));

    ++outIntFromInitialize;
    break;
  }

  case TM_PARAMETER_CHANGE:
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "MakeReadyParamCheck::DoAction(TM_PARAMETER_CHANGE)",
                    NULL, __FILE__, __LINE__);
    printf("MakeReadyParamCheck::DoAction(TM_PARAMETER_CHANGE): %d\n", callNum);
    */
    actionReturn = TM_HAS_VALUE;
    SetValue(ParamCheck());

    ++outIntFromParamCheck;

    break;

  case TM_RTV_CHANGE:
    //printf("MakeReadyParamCheck::DoAction(TM_RTV_CHANGE): %d\n", callNum);
    actionReturn = TM_HAS_VALUE;
    SetValue(RTParamCheck());
    break;

  case TM_EXECUTE:
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "MakeReadyParamCheck::DoAction(TM_EXECUTE)",
                    NULL, __FILE__, __LINE__);
    printf("MakeReadyParamCheck::DoAction(TM_EXECUTE): %d\n", callNum);
    cout << "Here's my FloaM: " << floatM << endl;
    */
    //    DEBUG.Breakpoint("DianasBP","Diana's Breakpoint");
    
    actionReturn = TM_HAS_VALUE_AND_RESULT;
    FloatS multVal = float1 * 1.1;
    FloatM retVal(multVal);
    retVal.SetUnits("s");
    SetValue(retVal);
    SetResult(Execute());
    break;
  }

  return actionReturn;
}


EnumM<TM_RESULT> MakeReadyParamCheck::Execute()
{
  // switch the float display on/off on every call
  displayParam2 = !displayParam2;

  // increment this every time we are called
  ++outInt;

  return TM_PASS;
}


BoolM MakeReadyParamCheck::ParamCheck()
{
  // require the float to be bigger than the int
  FloatS intToFloat = int1;
  if (float1 > intToFloat)
    return true;

  return false;
}


BoolM MakeReadyParamCheck::RTParamCheck()
{
  // require the float to be at least twice as big than the int
  FloatS intToFloat = int1;
  if (float1 >= (2*intToFloat))
    return true;

  return false;
}


IntS MyOnLoadAddFunc(IntS int1, IntS int2, FloatS &outVal)
{
  cout << endl << endl << "MyOnLoadAddFunc is executing...";;

  // These two do not compile -- ctor for this is explicit
  //FloatS paramVal = StringS("Param1.Typ.Cat1");
  //FloatS paramVal = "Param1.Typ.Cat1";

  // But it does have StringS op= so it works like this
  FloatS paramVal;
  paramVal = "Param1.Typ.Cat1";

  outVal = paramVal;
  cout << "  retrieved Param1.Typ.Cat1 = " << paramVal << endl << endl;

  return int1 + int2;
}


FloatM MyFloatMFunc(FloatM f1)
{
  cout << "Here's f1: " << f1 << endl;
  return f1;
}

BasicVar FunctionCaller(FunctionCall myFunc)
{
  cout << "FunctionCaller is calling: " << myFunc << endl;

  BasicVar result = myFunc.Execute();

  cout << "function returned: " << result << endl;

  return result;
}

void SetTestTempFor137953(StringS val)
{
    TestProg.SetLotInfo("TestTemp", val);
}

TMResultM GreaterThan3(FloatM myVal)
{
  TMResultM isGreater(TM_FAIL);

  cout << "GreaterThan3 isGreater before = " << isGreater << endl;
  cout << "isGreater[SITE_1] = " << isGreater[SITE_1] << endl;
  cout << "isGreater[SITE_2] = " << isGreater[SITE_2] << endl;
  cout << "isGreater[SITE_3] = " << isGreater[SITE_3] << endl;

  SiteIter site_iter = ActiveSites.Begin();
  for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
    cout << "GreaterThan3 in loop for site " << site_iter.GetValue() << endl;
    if (myVal[site_iter.GetValue()] > 3)
      isGreater[site_iter.GetValue()] = TM_PASS;
  }

  cout << "GreaterThan3 isGreater after = " << isGreater << endl;

  return isGreater;
}


// for SPR130916 try DigitalLoadModeS
DigitalLoadModeS TryDigitalLoadModeM(DigitalLoadModeM mode)
{
  const DigitalLoadModeS modeS = mode[SITE_1];

  cout << "TryDigitalLoadModeM received " << mode << " returning " << modeS << endl;

  return modeS;
}


BoolM TryThisForMahesh(IntM Var1, IntM& Var2)
{
  IntM intM;
  int i = 1;
    SiteIter site_iter = ActiveSites.Begin();
    SITE EVs_site;
    for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
         EVs_site = site_iter.GetValue();        
         printf("Site : %d, Var1 : %d\n", EVs_site,(int)Var1[EVs_site]);
         intM[EVs_site] = 5 * i++; 
         //Var2 = 5; <= works fine
         //Var2[EVs_site] = 5; //<= does not work
        //Var2[SITE_1] = 5 <= does not work
        // Var2[EVs_site] = Var1[EVs_site];  <= does not work

    }

    Var2 = intM;

    return(true);
}


// for SPR130312 - propagating object renaming into expr that refer to them
// since the spr was written For a levels object, want to try it on that explicitly
// Note: updated my unit test to try it for Axis and that is passing
StringS MyLevelsFunc(Levels levObj)
{
  return levObj.GetName();
}


StringS MyObjectFunc(Object obj)
{
  return obj.GetName();
}
// for debugging SPR140799 -- ArrayOfFloatS isn't getting its units set
BoolS CheckUnitsFor140799(FloatS myFloatS, ArrayOfFloatS myArrayOfFloatS)
{
  BoolS status = true;
 
  cout << "In CheckUnitsFor140799, myFloatS = ";
  myFloatS.Print();
  cout << "myArrayOfFloatS = ";
  myArrayOfFloatS.Print();

  StringS floatUnits = myFloatS.GetUnits();
  cout << "In CheckUnitsFor140799, units of myFloatS = " << floatUnits << endl;

  if (floatUnits.Length() == 0) status = false;

  floatUnits = const_cast<const ArrayOfFloatS&>(myArrayOfFloatS)[0].GetUnits();
  cout << "In CheckUnitsFor140799, units of myArrayOfFloatS = " << floatUnits << endl;


  if (floatUnits.Length() == 0) status = false;

  return status;
}


// for debugging SPR145273, CONV.IntToString returns NULL if int is 0
StringS CallConvIntToString(IntS val)
{
  StringS str = CONV.IntToString(val);
  return str;
}

// for debugging SPR146031, CONV.FloatToFractionalInt crashes
IntM1D CallConvFloatToFractionalInt()
{
  FloatM1D InArr(10, 0.5V);
  UnsignedS SBits = 16;
  FloatS Scale = 0.9V;
  IntM1D OutArr = CONV.FloatToFractionalInt(InArr, SBits, Scale); 

  return OutArr;
}

// SPR140236
class DisplayIfPins : public TMFamily {
public:
  DisplayIfPins();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  PinML pins;
  IntS intDisplayedIfPins;
  
};

TMFAMILY_CLASS(DisplayIfPins);

DisplayIfPins::DisplayIfPins()
{
  AddInputParameter(pins, "MyPins");
  AddInputParameter(intDisplayedIfPins, "IntIfPins"); // SPR140236

  SetParameterAttribute("IntIfPins", "display-if", 
                        "if (NumPins(..MyPins)>0, TRUE, FALSE)");
}


TM_RETURN DisplayIfPins::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  static int callNum = 0;

  callNum++;

  switch (action) {
  case TM_PREPARE_ON_LOAD:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "DisplayIfPins::DoAction(TM_PREPARE_ON_LOAD)",
                    NULL, __FILE__, __LINE__);
    printf("DisplayIfPins::DoAction(TM_PREPARE_ON_LOAD): %d\n", callNum);
    */
    break;
  }
  case TM_PREPARE_ON_DEMAND:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "DisplayIfPins::DoAction(TM_PREPARE_ON_DEMAND)",
                    NULL, __FILE__, __LINE__);
    printf("DisplayIfPins::DoAction(TM_PREPARE_ON_DEMAND): %d\n", callNum);
    */
    break;
  }

  case TM_INITIALIZE:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "DisplayIfPins::DoAction(TM_INITIALIZE)",
                    NULL, __FILE__, __LINE__);
    printf("DisplayIfPins::DoAction(TM_INITIALIZE): %d\n", callNum);
    */
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  case TM_PARAMETER_CHANGE:
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "DisplayIfPins::DoAction(TM_PARAMETER_CHANGE)",
                    NULL, __FILE__, __LINE__);
    printf("DisplayIfPins::DoAction(TM_PARAMETER_CHANGE): %d\n", callNum);
    */
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_RTV_CHANGE:
    //printf("DisplayIfPins::DoAction(TM_RTV_CHANGE): %d\n", callNum);
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_EXECUTE:
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "DisplayIfPins::DoAction(TM_EXECUTE)",
                    NULL, __FILE__, __LINE__);
    printf("DisplayIfPins::DoAction(TM_EXECUTE): %d\n", callNum);
    */
    actionReturn = TM_HAS_RESULT;
   
    SetResult(TMResultM(TM_PASS));
    break;
  }

  return actionReturn;
}

///////////////////////////////////////////////////////////////////////////

class ArrayOfMethod : public TMFamily {
public:
  ArrayOfMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS int1;
  ArrayOfBoolS boolArrOf;
  ArrayOfIntS intArrOf;
  ArrayOfFloatS floatArrOf;
  FloatS float1;
};

TMFAMILY_CLASS(ArrayOfMethod);

ArrayOfMethod::ArrayOfMethod()
{
  AddInputParameter(int1, "MyInt1");
  AddInputParameter(boolArrOf, "MyBoolArrOf");
  AddInputParameter(intArrOf, "MyIntArrOf");
  AddInputParameter(float1, "MyFloat");
  AddInputParameter(floatArrOf, "MyFloatArrOf");
  //AddInputParameter(float1, "MyFloat");
}


TM_RETURN ArrayOfMethod::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  static int callNum = 0;

  callNum++;

  switch (action) {
  case TM_PREPARE_ON_LOAD:
  {
    break;
  }
  case TM_PREPARE_ON_DEMAND:
  {
    break;
  }

  case TM_INITIALIZE:
  {
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  case TM_PARAMETER_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_RTV_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_EXECUTE:
    actionReturn = TM_HAS_RESULT;
   
    SetResult(TMResultM(TM_PASS));
    break;
  }

  return actionReturn;
}


///////////////////////////////////////////////////////////


FloatM1D FuncFor141863(FloatM1D FloatIn, FloatM1D &FloatOut)
{
  FloatOut = FloatIn;
  return FloatOut;
}
class TMFor141863 : public TMFamily {
public:
  TMFor141863();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatM1D FloatIn;
  FloatM1D FloatOut;
};

TMFAMILY_CLASS(TMFor141863);

TMFor141863::TMFor141863()
{
  AddInputParameter(FloatIn, "FloatIn");
  AddOutputParameter(FloatOut, "FloatOut");
}


TM_RETURN TMFor141863::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  static int callNum = 0;

  callNum++;

  switch (action) {
  case TM_PREPARE_ON_LOAD:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "TMFor141863::DoAction(TM_PREPARE_ON_LOAD)",
                    NULL, __FILE__, __LINE__);
    printf("TMFor141863::DoAction(TM_PREPARE_ON_LOAD): %d\n", callNum);
    */
    break;
  }
  case TM_PREPARE_ON_DEMAND:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "TMFor141863::DoAction(TM_PREPARE_ON_DEMAND)",
                    NULL, __FILE__, __LINE__);
    printf("TMFor141863::DoAction(TM_PREPARE_ON_DEMAND): %d\n", callNum);
    */
    break;
  }

  case TM_INITIALIZE:
  {
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "TMFor141863::DoAction(TM_INITIALIZE)",
                    NULL, __FILE__, __LINE__);
    printf("TMFor141863::DoAction(TM_INITIALIZE): %d\n", callNum);
    */
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;
  }

  case TM_PARAMETER_CHANGE:
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "TMFor141863::DoAction(TM_PARAMETER_CHANGE)",
                    NULL, __FILE__, __LINE__);
    printf("TMFor141863::DoAction(TM_PARAMETER_CHANGE): %d\n", callNum);
    */
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_RTV_CHANGE:
    //printf("TMFor141863::DoAction(TM_RTV_CHANGE): %d\n", callNum);
    actionReturn = TM_HAS_VALUE;
    SetValue(BoolM(true));
    break;

  case TM_EXECUTE:
    /*
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                    "TMFor141863::DoAction(TM_EXECUTE)",
                    NULL, __FILE__, __LINE__);
    printf("TMFor141863::DoAction(TM_EXECUTE): %d\n", callNum);
    */
    FloatOut = FloatIn;
    actionReturn = TM_HAS_RESULT;
   
    SetResult(TMResultM(TM_PASS));
    break;
  }

  return actionReturn;
}

void UseUpTheMemory(IntS dummyArg)
{
  std::cout << "Starting..." << std::endl;

  unsigned long long total = 0;
  void *first = 0;
  
  for (unsigned long size = 0x80000000; size > 0; size >>= 2)
  {
    void *ptr;
    while ((ptr = malloc(size)) != 0)
    {
      if (first == 0)
        first = ptr;
      total += size;
      std::cout << size << " "
                << total << "b "
                << total/1024 << "kb "
                << total/(1024*1024) << "mb "
                << total/(1024*1024*1024.0) << "gb" << std::endl;
    }
  }

  free(first);
  sleep(20);
}

FloatS MicroAmpFuncFor146960(PinML pin)
{
  FloatS val = 20uA;
  cout << "val = " << val << endl;

  VI.SetMeasureIRange(pin, 20uA);
  return val;
}

