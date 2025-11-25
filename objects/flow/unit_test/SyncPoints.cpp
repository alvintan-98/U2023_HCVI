//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: SyncPoints.cpp
// Created: May 17, 2013
// Description:
//

#include <Unison.h>
#include <TMFamily.h>

#include <math.h>

EnumM<TM_RESULT> SyncTestFunction(IntS numPorts, BoolM &port0, BoolM &port1)
{
  int numSites = 0;
  port0 = false;
  port1 = false;
  SiteIter site_iter = ActiveSites.Begin();
  for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
    numSites++;
    SITE site = site_iter.GetValue();
    if (numPorts == 2  &&  fmod(numSites, 2) == 1) {
      port0[site] = true;
    }
    else if (numPorts == 3) {
      int fmodResults = (int)fmod(numSites, 3);
      if (fmodResults == 1)
        port0[site] = true;
      else if (fmodResults == 2)
        port1[site] = true;
    }
  }

  return TM_PASS;
}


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
};

TMFAMILY_CLASS(MakeReadyParamCheck);



MakeReadyParamCheck::MakeReadyParamCheck()
{
  AddInputParameter(displayParam1, "DisplayInt1", "TRUE");
  AddInputParameter(int1, "MyInt1", "-1");
  AddOutputParameter(displayParam2, "DisplayFloat");
  AddInputParameter(float1, "MyFloat");
  AddOutputParameter(outInt, "MyOutInt");
  AddInputParameter(floatM, "MyFloatM");
  AddInputParameter(pins, "MyPins");
  AddInputParameter(intDisplayedIfPins, "IntIfPins");

  AddOutputParameter(outIntFromParamCheck, "OutIntFromParamCheck");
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

    ++outIntFromInitialize;
    break;
  }

  case TM_PARAMETER_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(ParamCheck());

    ++outIntFromParamCheck;

    break;

  case TM_RTV_CHANGE:
    actionReturn = TM_HAS_VALUE;
    SetValue(RTParamCheck());
    break;

  case TM_EXECUTE:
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



IntS MyOnLoadAddFunc(IntS int1, IntS int2)
{
  return int1 + int2;
}



