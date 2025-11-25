#include <string.h>
#include <Unison.h>
#include <TMFamily.h>

TMResultM FirstFunc()
{
    FloatM f1(1.0);
    return TMResultM(TM_PASS);
}

TMResultM SecondFunc()
{
    FloatM f2(2.0);
    return TMResultM(TM_PASS);
}

class FirstMethod : public TMFamily 
{
public:
    FirstMethod() { SetNumPhases(3); }
    virtual ~FirstMethod() {}

    TM_RETURN DoAction(TM_ACTION action) { return TM_HAS_VALUE; }
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }
};
TMFAMILY_CLASS(FirstMethod)

class SecondMethod : public TMFamily 
{
public:
    SecondMethod() { SetNumPhases(3); }
    virtual ~SecondMethod() {}

    TM_RETURN DoAction(TM_ACTION action) { return TM_HAS_VALUE; }
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }
};
TMFAMILY_CLASS(SecondMethod)

class ThirdMethod : public TMFamily 
{
public:
    ThirdMethod() { SetNumPhases(3); }
    virtual ~ThirdMethod() {}

    TM_RETURN DoAction(TM_ACTION action) { return TM_HAS_VALUE; }
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }
};
TMFAMILY_CLASS(ThirdMethod)

class TranslateMethod : public TMFamily 
{
public:
    TranslateMethod() { AddInputParameter(Param1, "Param1"); }
    virtual ~TranslateMethod() {}

    TM_RETURN DoAction(TM_ACTION action) { return TM_HAS_VALUE; }
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }

    virtual StringS TranslateMethodArguments(const StringS &blockStr) const
    {
        bool    translated = false;
        StringS newStr     = blockStr;
        IntS pos = newStr.Find("Param2");
        if (pos >= 0) {
          newStr.Replace(pos, strlen("Param2"), "Param1");
          translated = true;
        }
        return (translated ? newStr : UTL_VOID);
    }

private:
    FloatS Param1;
};
TMFAMILY_CLASS(TranslateMethod)


//////////////////////////////////////////////////////////////////////////////////////

class Method0 : public TMFamily 
{
public:
    Method0() {
      AddInputParameter(val, "Val");
    }
    virtual ~Method0() {}

    TM_RETURN DoAction(TM_ACTION action) { return TM_HAS_VALUE; }
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }

private:
  FloatS val;
};
TMFAMILY_CLASS(Method0)

class Method1 : public TMFamily 
{
public:
    Method1() {
      AddInputParameter(fVal, "FVal");
      AddInputParameter(bVal, "BVal");
    }
    virtual ~Method1() {}

    TM_RETURN DoAction(TM_ACTION action) { return TM_HAS_VALUE; }
    const EnumM<TM_RESULT> Execute()     { return EnumM<TM_RESULT>(TM_PASS); }
    const BoolM            ParamCheck()  { return BoolM(true); }

private:
  FloatS fVal;
  BoolS  bVal;
};
TMFAMILY_CLASS(Method1)


BoolS EntryExitFunc(StringS Name)
{
  return true;
}


//////////////////////////////////////////////////////////////////////////////////////

class DianaMethod1 : public TMFamily {
public:
  DianaMethod1();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS float1;
  BoolS bool1;
  StringS string1;
  ArrayOfFloatS floatArrayOf;
  IntS1D intArray;
  IntS outInt;
};

TMFAMILY_CLASS(DianaMethod1)

DianaMethod1::DianaMethod1()
{
  AddInputParameter(float1, "Float1");
  AddInputParameter(bool1, "Bool1");
  AddInputParameter(string1, "String1");
  AddInputParameter(floatArrayOf, "FloatArrayOf");
  AddInputParameter(intArray, "IntArray");
  AddOutputParameter(outInt, "OutInt");
}

TM_RETURN DianaMethod1::DoAction(TM_ACTION action)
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
      //actionReturn = TM_HAS_VALUE_AND_RESULT;
      actionReturn = TM_HAS_RESULT;
      outInt = intArray.GetSize();
      //SetValue(floatArrayOf.GetSize());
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



/////////////////////////////////////////////////////////////////////////////////////
class DianaMethod2 : public TMFamily {
public:
  DianaMethod2();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS float1;
  ArrayOfFloatS floatArrayOf1;
  ArrayOfFloatS floatArrayOf2;
  IntS int1;
};

TMFAMILY_CLASS(DianaMethod2)

DianaMethod2::DianaMethod2()
{
  AddInputParameter(float1, "Float1");
  AddInputParameter(floatArrayOf1, "FloatArrayOf1");
  AddInputParameter(floatArrayOf2, "FloatArrayOf2");
  AddInputParameter(int1, "Int1");
}

TM_RETURN DianaMethod2::DoAction(TM_ACTION action)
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

/////////////////////////////////////////////////////////////////////////////////////
// This is identical to DianaMethod2 except it adds one additional arg
class DianaMethod2A : public TMFamily {
public:
  DianaMethod2A();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS float1;
  FloatS float2;
  ArrayOfFloatS floatArrayOf1;
  ArrayOfFloatS floatArrayOf2;
  IntS int1;
};

TMFAMILY_CLASS(DianaMethod2A)

DianaMethod2A::DianaMethod2A()
{
  AddInputParameter(float1, "Float1");
  AddInputParameter(float2, "Float2");
  AddInputParameter(floatArrayOf1, "FloatArrayOf1");
  AddInputParameter(floatArrayOf2, "FloatArrayOf2");
  AddInputParameter(int1, "Int1");
}

TM_RETURN DianaMethod2A::DoAction(TM_ACTION action)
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

///////////////////////////////////////////////////////////////////////////////////

// This is exactly the same as DianaMethod2 so I can verify expr reuse
class DianaMethod3 : public TMFamily {
public:
  DianaMethod3();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS float1;
  ArrayOfFloatS floatArrayOf1;
  ArrayOfFloatS floatArrayOf2;
  IntS int1;
};

TMFAMILY_CLASS(DianaMethod3)

DianaMethod3::DianaMethod3()
{
  AddInputParameter(float1, "Float1");
  AddInputParameter(floatArrayOf1, "FloatArrayOf1");
  AddInputParameter(floatArrayOf2, "FloatArrayOf2");
  AddInputParameter(int1, "Int1");
}

TM_RETURN DianaMethod3::DoAction(TM_ACTION action)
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




// This is the same as DianaMethod2/DianaMethod3 expet the first arg has a different name
// for more verification of expr reuse
class DianaMethod4 : public TMFamily {
public:
  DianaMethod4();
  virtual TM_RETURN DoAction(TM_ACTION action);

private:
  FloatS anotherFloat;
  ArrayOfFloatS floatArrayOf1;
  ArrayOfFloatS floatArrayOf2;
  IntS int1;
};

TMFAMILY_CLASS(DianaMethod4)

DianaMethod4::DianaMethod4()
{
  AddInputParameter(anotherFloat, "anotherFloat", "4.2");
  AddInputParameter(floatArrayOf1, "FloatArrayOf1");
  AddInputParameter(floatArrayOf2, "FloatArrayOf2");
  AddInputParameter(int1, "Int1");
}

TM_RETURN DianaMethod4::DoAction(TM_ACTION action)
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

TMResultM MyFunc(IntS FuncNum)
{
    std::cout << "TestGroup_" << FuncNum << ": EnabledSites = " << EnabledSites << " ActiveSites = " << ActiveSites << " SuspendedSites = " << SuspendedSites << std::endl;
    return TM_PASS;
}

TMResultM MyFunc2()
{
    std::cout << "TestGroup_12" << ": EnabledSites = " << EnabledSites << " ActiveSites = " << ActiveSites << " SuspendedSites = " << SuspendedSites << std::endl;
    PinML pins(UTL_VOID);
    IntM low(0);
    IntM high(2);
    IntM val(1);
    val[SITE_2] = 3;
    return DLOG.Value(pins, val, low, high);
}

TMResultM MySuspend(IntS SusNum)
{
    std::cout << "Suspend " << SusNum << ": EnabledSites = " << EnabledSites << " ActiveSites = " << ActiveSites << " SuspendedSites = " << SuspendedSites << std::endl;
    return TM_PASS;
}

EnumM<TM_RESULT> resultsProcessingFunction(FloatS myFloat, IntS myInt)
{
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

EnumM<TM_RESULT> resultsProcessingFunction2(IntS myInt, FloatS myFloat)
{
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

