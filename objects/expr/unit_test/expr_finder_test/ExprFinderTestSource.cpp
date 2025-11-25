//
// Copyright (C) LTX Corporation 2012
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprFinderTestSource.cpp
// Created: Jul 17, 2012
// Description:
//

#include <Unison.h>
#include <TMFamily.h>

#include <iostream>

using namespace std;

class MyFinderTestMethod : public TMFamily {
public:

  MyFinderTestMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:

  StringS useCalibrationFinder;
  StringS calFinderValueOut;

  StringS useSpecFinder;

  StringS usePatternFinder;

  StringS noFinderSpecified;
};

TMFAMILY_CLASS(MyFinderTestMethod);

MyFinderTestMethod::MyFinderTestMethod()
{
  AddInputParameter(useCalibrationFinder, "useCalibrationFinder");
  SetParameterAttribute("useCalibrationFinder", "use-finders", "Calibration");

  AddOutputParameter(calFinderValueOut, "calFinderValueOut");

  AddInputParameter(useSpecFinder, "useSpecFinder");
  SetParameterAttribute("useSpecFinder", "use-finders", "Spec");

  AddInputParameter(usePatternFinder, "usePatternFinder");
  SetParameterAttribute("usePatternFinder", "use-finders", "Pattern");

  AddInputParameter(noFinderSpecified, "noFinderSpecified");
}

TM_RETURN MyFinderTestMethod::DoAction(TM_ACTION action)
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
      cout << "Got calFinder: " << useCalibrationFinder << endl;

      calFinderValueOut = useCalibrationFinder;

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

// to get TM_RESULT defined
EnumS<TM_RESULT> ResultFunc()
{
  return TM_PASS;
}


void MyFinderFunc(StringS myString, StringS myString2)
{
#pragma UTL SetFunctionAttribute use-finders myString = Pattern, Calibration

#pragma UTL SetFunctionAttribute use-finders myString2 = PatternBurst

}

void MyFinderFuncBadPragmeSyntax(StringS myString, StringS myString2)
{
  //FIXME -- eventually test all the syntax errors, uncomment these and add an err file
  // missing use-finders
  //#pragma LTXC_SetFunctionAttribute myString = Pattern, Calibration

  // use-finders is in the wrong place
  //#pragma LTXC_SetFunctionAttribute myString use-finders = Pattern, Calibration
}

void MyPatBurstFinderFunc(StringS myString)
{

#pragma UTL SetFunctionAttribute use-finders myString = PatternBurst

}

void MySyncRefFinderFunc(StringS myString)
{

#pragma UTL SetFunctionAttribute use-finders myString = SyncReference

}

void MyHideMeFunction(StringS myString)
{

  #pragma UTL SetFunctionAttribute hide-function

}

