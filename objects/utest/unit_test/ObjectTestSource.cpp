//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ObjectTestSource.cpp
// Created: Aug 13, 2009
// Description:
//

#include <Unison.h>
#include <TMFamily.h>

using namespace std;

//////////////////////////////////////////////////////////////////////////////////
//
//  Functions
//
EnumM<TM_RESULT> AxisFunction(Axis axisObj)
{
  EnumM<TM_RESULT> ret;
  if (axisObj.Valid())
    ret = TM_PASS;
  else
    ret = TM_FAIL;
  return ret;
}


Bin ReturnBinFromName(StringS binName)
{
  return Bin::Find(binName);
}


BoolS GetBinFromName(StringS binName, Bin &binObj)
{
  BoolS stat = false;
  binObj = Bin::Find(binName);

  if (binObj.Valid()) {
    stat = true;
  }

  return stat;
}


StringS GetAxisName(Axis axisObj)
{
  StringS name("Axis not valid");
  if (axisObj.Valid()) {
    name = axisObj.GetName();
  }
  return name;
}


StringS GetNameFromObject(Object obj)
{
  StringS name("Object not valid");
  if (obj.Valid()) {
    name = obj.GetName();
  }
  return name;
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

StringM GetNamesFromObjectM(ObjectM objM)
{
  StringM names("Object not valid");
  if (objM.Valid()) {
    ObjectS objS = objM[SITE_1];
    UTL::Object obj = (UTL::Object)objS;
    names[SITE_1] = obj.GetName();

    objS = objM[SITE_2];
    obj = (UTL::Object)objS;
    names[SITE_2] = obj.GetName();

    objS = objM[SITE_3];
    obj = (UTL::Object)objS;
    names[SITE_3] = obj.GetName();

    objS = objM[SITE_4];
    obj = (UTL::Object)objS;
    names[SITE_4] = obj.GetName();

    objS = objM[SITE_5];
    obj = (UTL::Object)objS;
    names[SITE_5] = obj.GetName();

  }
  return names;
}

ObjectS GetObjectSFromName(StringS name)
{
  return ObjectS(name);
}

void GetObjectSFromName2(StringS name, ObjectS &obj)
{
  obj = name;
}


Object GetObjectFromName(StringS name)
{
  Object obj = Object::Find(name);

  return obj;
}

void GetObjectFromName2(StringS name, Object &obj)
{
  obj = Object::Find(name);
}

ObjectM GetObjectMFromNames(StringM names)
{
  ObjectM obj;

  obj[SITE_1] = names[SITE_1];
  obj[SITE_2] = names[SITE_2];
  obj[SITE_3] = names[SITE_3];
  obj[SITE_4] = names[SITE_4];
  obj[SITE_5] = names[SITE_5];

  cout << "GetObjectMFromNames, names: " << names << " ObjectM: " << obj << endl;
  return obj;
}

void GetObjectMFromNames2(StringM names, ObjectM &objOut)
{
  ObjectM obj;
  obj[SITE_1] = names[SITE_1];
  obj[SITE_2] = names[SITE_2];
  obj[SITE_3] = names[SITE_3];
  obj[SITE_4] = names[SITE_4];
  obj[SITE_5] = names[SITE_5];

  objOut = obj;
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


// place holders to see if the compiler recognizes them
BasicVar MyBasicVarFunc(BasicVar varIn, BasicVar &varOut)
{
  cout << "In MyBasicVarFunc, varIn = " << varIn << endl;
  varOut = varIn;
  return varIn;
}

BoolS MyArrayOfObjectSFunc(ArrayOfObjectS objSin, ArrayOfObjectS &objSout)
{
  objSout = objSin;
  return objSin.Valid();
}

BoolS MyArrayOfObjectMFunc(ArrayOfObjectM objMin, ArrayOfObjectM &objMout)
{
  objMout = objMin;
  return objMin.Valid();
}



//////////////////////////////////////////////////////////////////////////////////////
//
//   Methods
//

// This class provides the ability to test both specific ObjectAccessors as well as
// both Object and ObjectS as input and output args. It also returns an ObjectS as a
// Value. 
class MyObjectMethod : public TMFamily {
public:
  MyObjectMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  StringS binName; // input
  Bin binObj;     // output
  
  Axis axisObj; // input
  StringS axisName; // output

  StringS patSetup1Name;  // input
  PatternSetup patSetup1; // output

  PatternSetup patSetup2; // input
  StringS patSetup2Name;  // output

  StringS objSName1;  // input
  ObjectS objectS1;  // output

  ObjectS objectS2;   // input
  StringS objSName2;  // output

  StringS objName1;  // input
  Object object1;  // output

  Object object2;  // input
  StringS objName2;  // output

  ArrayOfObjectS objArrOfIn;  // input
  ArrayOfObjectS objArrOfOut; // output
};


TMFAMILY_CLASS(MyObjectMethod)

MyObjectMethod::MyObjectMethod()
{
  AddInputParameter(binName, "binName");
  AddOutputParameter(binObj, "binObj");
  AddInputParameter(axisObj, "axisObj");
  AddOutputParameter(axisName, "axisName");
  AddInputParameter(patSetup1Name, "patSetup1Name");
  AddOutputParameter(patSetup1, "patSetup1");
  AddInputParameter(patSetup2, "patSetup2");
  AddOutputParameter(patSetup2Name, "patSetup2Name");
  AddInputParameter(objSName1, "objSName1");
  AddOutputParameter(objectS1, "objectS1");
  AddInputParameter(objectS2, "objectS2");
  AddOutputParameter(objSName2, "objSName2");
  AddInputParameter(objName1, "objName1");
  AddOutputParameter(object1, "object1");
  AddInputParameter(object2, "object2");
  AddOutputParameter(objName2, "objName2");
  AddInputParameter(objArrOfIn, "objArrOfIn");
  AddOutputParameter(objArrOfOut, "objArrOfOut");

}


TM_RETURN MyObjectMethod::DoAction(TM_ACTION action)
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
      BoolS binStat = GetBinFromName(binName, binObj);
      axisName = GetNameFromObject(axisObj);
      patSetup1 = GetPatSetupFromName(patSetup1Name);
      patSetup2Name = GetNameFromPatSetup(patSetup2);
      objectS1 = GetObjectSFromName(objSName1);
      objSName2 = GetNameFromObjectS(objectS2);
      object1 = GetObjectFromName(objName1);
      objName2 = GetNameFromObject(object2);

      cout << "MyObjectMethod objArrOfIn = " << objArrOfIn << endl;
      objArrOfOut = objArrOfIn;

      actionReturn = TM_HAS_VALUE;
      SetValue(ObjectS(binObj));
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



class MyBasicVarMethod : public TMFamily {
public:
  MyBasicVarMethod();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  BasicVar inBV;
  BasicVar outBV;
};

TMFAMILY_CLASS(MyBasicVarMethod);

MyBasicVarMethod::MyBasicVarMethod()
{
  AddInputParameter(inBV, "inBV");
  AddOutputParameter(outBV, "outBV");
}


TM_RETURN MyBasicVarMethod::DoAction(TM_ACTION action)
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
      cout << "MyBasicVarMethod inBV = " << inBV << endl;
      outBV = inBV;
      actionReturn = TM_HAS_RESULT;
      SetResult(TM_PASS);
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


class ParamCheckFailTest : public TMFamily {
public:
  ParamCheckFailTest();

  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  IntS   intVal;
  FloatS floatVal;
  BoolS  boolVal;
  Object objVal;
  ArrayOfIntS arrOfVal;
};

TMFAMILY_CLASS(ParamCheckFailTest);

ParamCheckFailTest::ParamCheckFailTest()
{
  AddInputParameter(boolVal,  "boolVal");
  AddInputParameter(intVal,   "intVal");
  AddInputParameter(floatVal, "floatVal");
  AddInputParameter(objVal, "objVal");
  AddInputParameter(arrOfVal, "arrOfVal");
}


TM_RETURN ParamCheckFailTest::DoAction(TM_ACTION action)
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
      cout << "ParamCheckFailTest Execute intVal = " << intVal << endl;
      actionReturn = TM_HAS_RESULT;
      SetResult(TM_PASS);
      break;
    }
  case TM_PARAMETER_CHANGE:
    {
      bool paramFail = false;
      actionReturn = TM_HAS_VALUE;
      if (intVal >= 100) {
        ERR.ReportError(ERR_INVALID_PARAMETER, "ParamCheckFailTest Error", intVal, NO_SITES, UTL_VOID);
        paramFail = true;
      }
      if (objVal == UTL_VOID  ||  objVal.GetType() != OBJ_PARAM) {
        ERR.ReportError(ERR_INVALID_PARAMETER, "ParamCheckFailTest Error For Object", objVal, NO_SITES, UTL_VOID);
        paramFail = true;
      }
      if (paramFail) {
        SetValue(BoolM(false));
      }
      else
        SetValue(BoolM(true));

      if (arrOfVal.GetSize() > 4)
        ERR.ReportError(ERR_INVALID_PARAMETER, "ParamCheckFailTest Error For ArrayOf", arrOfVal, NO_SITES, UTL_VOID);
      else {
        // make sure all of the values are 5
        for (int i = 0; i < arrOfVal.GetSize(); i++)
          if (arrOfVal[i] != 5)
            ERR.ReportError(ERR_INVALID_PARAMETER, "ParamCheckFailTest Error For ArrayOf", arrOfVal, i, NO_SITES, UTL_VOID);
      }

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
