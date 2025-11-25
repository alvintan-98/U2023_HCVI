//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UserFuncSource.cpp
// Created: Apr 3, 2009
// Description:
//
//


#include <MethodInterface.h>
#include <Unison.h>

using namespace std;

FloatS FloatFunc(FloatS f1, FloatS f2)
{
  FloatS sum = f1 + f2;

  cout << "FloatFunc(" << f1 << ", " << f2 << ") returning " << sum << endl;

  return sum;
}

BoolS BoolFunc(BoolS b1, BoolS b2)
{
  BoolS anded = b1 & b2;

  cout << "BoolFunc(" << b1 << ", " << b2 << ") returning " << anded << endl;

  return anded;
}

StringS StringFunc(StringS s1, StringS s2)
{
  StringS concated = s1 + s2;

  cout << "StringFunc(" << s1 << ", " << s2 << ") returning " << concated << endl;

  return concated;
}

PinM PinMFunc(PinM p1)
{
  cout << "PinMFunc(" << p1 << ")" << endl;
  return p1;
}

PinML PinMLFunc(PinML p1)
{
  cout << "PinMLFunc(" << p1 << ")" << endl;
  return p1;
}

enum COLOR { RED, GREEN, BLUE };
IntS EnumInFunc(EnumS<COLOR> e1)
{
  IntS intVal = (int)e1;
  cout << "EnumInFunc(" << e1 << ") returning " << intVal << endl;

  return intVal;
}

EnumS<COLOR> EnumOutFunc(StringS s1)
{
  EnumS<COLOR> enumVal;
  if (s1 == "RED")
    enumVal = RED;
  if (s1 == "GREEN")
    enumVal = GREEN;
  if (s1 == "BLUE")
    enumVal = BLUE;

  cout << "EnumOutFunc(" << s1 << ") returning " << enumVal << endl;

  return enumVal;
}

IntS IntFunc(IntS i1, IntS i2)
{
  IntS sum = i1 + i2;

  cout << "IntFunc(" << i1 << ", " << i2 << ") returning " << sum << endl;

  return sum;
}

UnsignedS UFunc(UnsignedS u1, UnsignedS u2)
{
  UnsignedS sum = u1 + u2;

  cout << "UFunc(" << u1 << ", " << u2 << ") returning " << sum << endl;

  return sum;
}


IntS IArrFunc(IntS1D iarr, IntS index)
{
  //IntS1D outArr = iarr / (int) ival;

  int idx = (int) index;
  IntS val = iarr[index];
  int ival = (int) val;
  cout << "IArrFunc val at index " << idx << " is " << ival << endl;

  return val;
}


IntS1D IArrFunc2(IntS1D iarr, IntS ival)
{
  IntS1D outArr = iarr / (int) ival;

  return outArr;
}

EnumS<COLOR> ColorArrFunc1(EnumS1D<COLOR> colorArr, IntS index)
{
  return colorArr[(int)index];
}


EnumS1D<COLOR> ColorArrFunc2(EnumS<COLOR> color, IntS size)
{
  EnumS1D<COLOR> colorArr((int)size);
  colorArr = color;
  cout << "ColorArrFunc2 received color " << color << " array is " << colorArr << endl;
  return colorArr;
}


IntSL IntSLFunc(IntSL iarr)
{
  IntSL outArr = iarr;

  return outArr;
}


// Get object return its name
StringS ObjFunc(Axis a1)
{
  const StringS name = a1.GetName();

  cout << "ObjFunc(" << a1 << ") returning " << name << endl;

  return name;
}


// Get name return object
Axis FindAxisUF(StringS name)
{
  cout << "FindAxisUF(" << name<< ") creating axis..." << endl;

  Axis myAxis = Axis::Find(name);

  cout << "returning myAxis, has name " << myAxis.GetName() << endl;

  return myAxis;
}


FloatS CheckSite(FloatS f1)
{
  cout << "CheckSite(" << f1 << ") with site " << ActiveSites;
  int siteCount = 0;
  SiteIter it = ActiveSites.Begin();
  for(; !it.End(); ++it, ++siteCount)
  {
      f1 += (int)(*it);
  }
  if (siteCount == 1)
  {
      cout << " returning FloatS + SITE: " << f1 << endl;
      return f1;
  }
  else
  {
      cout << " returning 0, site data is wrong" << endl;
      return 0;
  }
}




StringS CheckSiteRecursive()
{
  cout << "CheckSiteRecursive() with site " << ActiveSites << endl;

  Expression checkSiteExpr = Expression::Find("evTP.CheckSite");

  BasicVar val = checkSiteExpr.GetValue();

  return val.GetText();
  //return val.GetFloatS();
}



StringS GetNameFromObjectS(ObjectS objS)
{
  StringS name("Object not valid");
  if (objS.Valid()) {
    UTL::Object obj = (UTL::Object)objS;
    if (obj.Valid())
      name = obj.GetName();
  }
  return name;
}


ObjectS GetObjectSFromName(StringS name)
{
  return ObjectS(name);
}


StringS GetNameFromObject(Object obj)
{
  StringS name("Object not valid");
  if (obj.Valid()) {
    name = obj.GetName();
  }
  return name;
}


Object GetObjectFromName(StringS name)
{
  Object obj = Object::Find(name);

  return obj;
}


StringS GetNameFromPatSetup(PatternSetup patSetup)
{
  StringS name("PatternSetup not valid");
  if (patSetup.Valid()) {
    name = patSetup.GetName();
  }
  return name;
}


PatternSetup GetPatSetupFromName(StringS name)
{
  return PatternSetup(name);
}


StringS MyBasicVarFunc(BasicVar inBV)
{
  cout << "MyBasicVarFunc inBV = " << inBV 
       << " returning '" << inBV.GetText() << "'" << endl;
  return inBV.GetText();
}


namespace DianaNS {
  FloatS MyAddFunc(FloatS arg1, FloatS arg2) {
    return arg1 + arg2;
  }
};


// In these next two functions I am calling driver API that is not permitted to be
// run from user functions. Make sure I get the error message.
IntS BadFunc1(IntS val)
{
  DIGITAL.Connect("P01", DIGITAL_DCL_TO_DUT);

  return val;
}

IntS BadFunc2(IntS val)
{
  VI.Connect("P01", VI_TO_DUT, VI_MODE_LOCAL);

  return val;
}

