//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MidTestSource2.cpp
// Created: Jan 13, 2009
// Description:
//
//


#include <Unison.h>
#include <TMFamily.h>

#include <cstring>
#include <cstdio>

using namespace std;

FloatS GetF1DElem(FloatS1D floatArr, IntS index)
{
  double d = (double)floatArr[index];

  printf("1d arr units = %s, value at index %d = %g\n", 
         (const char*)floatArr.GetUnits(), (int)index, d);

  return floatArr[index];
}


FloatS1D GetF2DElem(FloatS2D floatArr, IntS index)
{
  // this stuff is here just so I can look at it easier when I debug it...
  int i = (int)index;
  FloatS1D farr = floatArr[index];
  double d = (double)farr[0];

  printf("2D arr units = %s, 1d arr units = %s\n", (const char*)floatArr.GetUnits(),
         (const char*)farr.GetUnits());
  return floatArr[index];
}


IntS GetI1DElem(IntS1D intArr, IntS index)
{
  return intArr[index];
}


FloatM GetFM1DElem(FloatM1D floatArr, IntS index)
{
  return floatArr[index];
}


IntS2D GetIM2DSite(IntM2D intArr, IntS site)
{
  int siteInt = (int)site;
  SITE s = (SITE)siteInt;

  // must use operator that takes a SITE
  IntS2D s2d = intArr[s];
  printf("s2d at index %d has size %d\n", siteInt, s2d.GetSize());

  return intArr[s];
}

/*enum COLOR { RED,  BLUE };


void enumFunc(EnumS<COLOR> color)
{
}*/


BasicVar BasicVarForDbvTest(BasicVar inBV, BasicVar &outBV)
{
  outBV = inBV;

  cout << "inBV = " << inBV << " outBV = " << outBV << endl;

  return inBV;
}


FloatS FloatFuncForDbvTest(FloatS inF, FloatS &outF)
{
  outF = inF;

  cout << "FloatFuncForDbvTest: inF = " << inF << " outF = " << outF << endl;

  return inF;
}


FloatS UserFuncForDbvTest(FloatS inF)
{
  FloatS outF = inF;

  cout << "UserFuncForDbvTest: inF = " << inF << " outF = " << outF << endl;

  return outF;
}



IntS ArrayOfIntS2DFunc(ArrayOfIntS2D arrIn, ArrayOfIntS2D &arrOut)
{
  IntS size = arrIn.GetSize();
  cout << "Inside ArrayOfIntS2DElem: arrIn has " << size << " rows" << endl;

  arrOut = arrIn;

  if (size > 0)
    cout << "first ArrayOfIntS2D is " << arrIn[0] << endl;

  return size;
}

IntS ArrayOfIntM2DFunc(ArrayOfIntM2D arrIn, ArrayOfIntM2D &arrOut)
{
  IntS size = arrIn.GetSize();
  cout << "Inside ArrayOfIntM2DElem: arrIn has " << size << " rows" << endl;

  arrOut = arrIn;

  if (size > 0)
    cout << "first ArrayOfIntM2D is " << arrIn[0] << endl;

  return size;
}


IntSL GetArrayOfIntSLElem(ArrayOfIntSL arrIn, IntS index)
{
  return arrIn[index];
}


IntS ArrayOfIntMLOutput(ArrayOfIntML arrIn, ArrayOfIntML &arrOut)
{
  static int count = 1;
  arrOut = arrIn;
  return count++;
}

IntS ArrayOfIntSLOutput(ArrayOfIntSL arrIn, ArrayOfIntSL &arrOut)
{
  static int count = 1;
  arrOut = arrIn;
  return count++;
}

BoolS ArrayOfUnsignedSFunc(ArrayOfUnsignedS arrIn, ArrayOfUnsignedS &arrOut)
{
  arrOut = arrIn;
  cout <<"U ArrayOf in = " << arrIn << endl;
  cout <<"U ArrayOf out = " << arrOut << endl;

  return arrIn.Valid();
}


BoolS ArrayOfEnumSFunc(ArrayOfEnumS<TM_RESULT> arrIn, ArrayOfEnumS<TM_RESULT> &arrOut)
{
  arrOut = arrIn;
  cout <<"Enum ArrayOf in = " << arrIn << endl;
  cout <<"Enum ArrayOf out = " << arrOut << endl;

  return arrIn.Valid();
}


// this is to generate enum mid data for TM_RESULT
void TmResultTest(EnumS<TM_RESULT> myParam)
{
}


class MyArrOfEnumMethod : public TMFamily {
public:
  MyArrOfEnumMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:

  ArrayOfEnumS<TM_RESULT> enumArrOfIn;  // input
  ArrayOfEnumS<TM_RESULT> enumArrOfOut; // output
};


TMFAMILY_CLASS(MyArrOfEnumMethod)

MyArrOfEnumMethod::MyArrOfEnumMethod()
{
  AddInputParameter(enumArrOfIn, "enumArrOfIn");
  AddOutputParameter(enumArrOfOut, "enumArrOfOut");

}


TM_RETURN MyArrOfEnumMethod::DoAction(TM_ACTION action)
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
      cout << "MyArrOfEnumMethod enumArrOfIn = " << enumArrOfIn << endl;
      enumArrOfOut = enumArrOfIn;
      cout << "MyArrOfEnumMethod enumArrOfOut = " << enumArrOfOut << endl;

      actionReturn = TM_HAS_RESULT;
      SetResult(enumArrOfIn[1]);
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

