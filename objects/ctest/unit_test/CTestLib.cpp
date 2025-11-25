#include <Unison.h>
#include <TMFamily.h>
#include <cstdio>
#include <cstring>
#include <cstdio>

class SimpleTest : public TMFamily 
{
public:
    SimpleTest();
    SimpleTest(FloatS float1) : MyFloat1(float1) {}
    virtual ~SimpleTest() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const BoolM             ParamCheck();

private:
   FloatS  MyFloat1;
   FloatS  MyFloat2;
};

TMFAMILY_CLASS(SimpleTest)

TM_RETURN SimpleTest::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
    case TM_INITIALIZE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;

     case TM_EXECUTE:
       printf("SimpleTest::DoAction called to execute\n");
       printf("MyFloat1 = %f\n", (float)MyFloat1);       
       actionReturn = TM_HAS_RESULT;
       SetResult(Execute());
       break;

     case TM_EXECUTE_PHASE1:
       printf("SimpleTest::DoAction called to execute phase 1\n");
       printf("MyFloat1 = %f\n", (float)MyFloat1);       
       break;

     case TM_EXECUTE_PHASE3:
       printf("SimpleTest::DoAction called to execute phase 3\n");
       actionReturn = TM_HAS_VALUE_AND_RESULT;
       SetResult(Execute());
       printf("Output value MyFloat2 = %f\n", (float)MyFloat2);   
       SetValue(IntS(42));       
       break;

     case TM_PARAMETER_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(ParamCheck());
      break;

     case TM_RTV_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
  }
    
  return actionReturn;
}

const EnumM<TM_RESULT> SimpleTest::Execute()
{
  MyFloat2 = MyFloat1 * 10;

  RunTime.Breakpoint("DianasBP", "Diana's Breakpoint");

  if (MyFloat2 > 1000)
    return EnumM<TM_RESULT>(TM_FAIL);
  else
    return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM SimpleTest::ParamCheck()
{
  if (MyFloat1 < 0)
    return BoolM(false);
  return BoolM(true);
}

SimpleTest::SimpleTest()
{
  AddInputParameter(MyFloat1, "MyFloat1");
  AddOutputParameter(MyFloat2, "MyFloat2");

  SetNumPhases(3);
}

TMResultM SimpleTest_func(FloatM float1)
{
  return TM_PASS;
}

BoolS EntryExitFunc(StringS str, IntS inVal, IntS &outVal)
{
  outVal = inVal + 1;
  printf("     EntryExitFunc called with str = %s, inVal = %d, outVal = %d\n",
         (const char*)str, (int)inVal, (int)outVal);
  return true;
}


class SimpleTest2 : public TMFamily 
{
public:
    SimpleTest2();
    SimpleTest2(FloatS float1) : MyFloat1(float1) {}
    virtual ~SimpleTest2() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const BoolM             ParamCheck();

private:
   FloatS  MyFloat1;
   FloatS  MyFloat2;
};

TMFAMILY_CLASS(SimpleTest2)

TM_RETURN SimpleTest2::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
    case TM_INITIALIZE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;

     case TM_EXECUTE:
       printf("SimpleTest2::DoAction called to execute\n");
       printf("MyFloat1 = %f\n", (float)MyFloat1);       
       actionReturn = TM_HAS_RESULT;
       SetResult(Execute());
       break;

     case TM_EXECUTE_PHASE1:
       printf("SimpleTest2::DoAction called to execute phase 1\n");
       printf("MyFloat1 = %f\n", (float)MyFloat1);       
       break;

     case TM_EXECUTE_PHASE3:
       printf("SimpleTest2::DoAction called to execute phase 3\n");
       actionReturn = TM_HAS_VALUE_AND_RESULT;
       SetResult(Execute());
       printf("Output value MyFloat2 = %f\n", (float)MyFloat2);   
       SetValue(IntS(42));       
       break;

     case TM_PARAMETER_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(ParamCheck());
      break;

     case TM_RTV_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
  }
    
  return actionReturn;
}

const EnumM<TM_RESULT> SimpleTest2::Execute()
{
  MyFloat2 = MyFloat1 * 100;
  return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM SimpleTest2::ParamCheck()
{
  return BoolM(true);
}

SimpleTest2::SimpleTest2()
{
  AddInputParameter(MyFloat1, "MyFloat1");
  AddOutputParameter(MyFloat2, "MyFloat2");

  SetNumPhases(3);
}


class DlogTest : public TMFamily 
{
public:
    DlogTest();
    DlogTest(FloatS float1) : MyFloat1(float1) {}
    virtual ~DlogTest() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute()    { return TM_PASS; }
    const BoolM             ParamCheck() { return true; }

private:
   FloatS  MyFloat1;
};

TMFAMILY_CLASS(DlogTest)

TM_RETURN DlogTest::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
    case TM_INITIALIZE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;

     case TM_EXECUTE:
       actionReturn = TM_HAS_RESULT;
       SetResult(Execute());
       break;

     case TM_EXECUTE_PHASE1:
       std::cerr << "Execute DlogTest Phase1" << std::endl;
       DLOG.Value(MyFloat1, 0.0, 3.0, "V", "DlogTest Phase1");
       SetResult(TM_PASS);
       break;

     case TM_EXECUTE_PHASE3:
       std::cerr << "Execute DlogTest Phase3" << std::endl;
       actionReturn = TM_HAS_VALUE_AND_RESULT;
       DLOG.Value(MyFloat1, 1.0, 4.0, "V", "DlogTest Phase3");
       SetResult(TM_PASS);
       break;

     case TM_PARAMETER_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(ParamCheck());
      break;

     case TM_RTV_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
  }
    
  return actionReturn;
}

DlogTest::DlogTest()
{
  AddInputParameter(MyFloat1, "MyFloat1");
  SetNumPhases(3);
}


class DlogTest2 : public TMFamily 
{
public:
    DlogTest2();
    DlogTest2(FloatS float1) : MyFloat2(float1) {}
    virtual ~DlogTest2() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute()    { return TM_PASS; }
    const BoolM             ParamCheck() { return true; }

private:
   FloatS  MyFloat2;
};

TMFAMILY_CLASS(DlogTest2)

TM_RETURN DlogTest2::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
    case TM_INITIALIZE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;

     case TM_EXECUTE:
       actionReturn = TM_HAS_RESULT;
       SetResult(Execute());
       break;

     case TM_EXECUTE_PHASE1:
       std::cerr << "Execute DlogTest2 Phase1" << std::endl;
       DLOG.Value(MyFloat2, 0.0, 2.0, "V", "DlogTest2 Phase1");
       SetResult(TM_PASS);
       break;

     case TM_EXECUTE_PHASE3:
       std::cerr << "Execute DlogTest2 Phase3" << std::endl;
       actionReturn = TM_HAS_VALUE_AND_RESULT;
       DLOG.Value(MyFloat2, 1.0, 3.0, "V", "DlogTest2 Phase3");
       SetResult(TM_PASS);
       break;

     case TM_PARAMETER_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(ParamCheck());
      break;

     case TM_RTV_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
  }
    
  return actionReturn;
}

DlogTest2::DlogTest2()
{
  AddInputParameter(MyFloat2, "MyFloat2");
  SetNumPhases(3);
}

BoolS EntryExitDlog(StringS str)
{
  std::cerr << "Execute " << str << std::endl;
  DLOG.Text("DLOG: " + str);
  return true;
}


TMResultM BPfunc1(FloatM floatIn, FloatM &floatOut)
{
  Expression floatInExpr("BPTest1.Block1.floatIn");
  
  floatOut = floatInExpr.GetFloatValue();
  if (floatOut == 10)
    return TM_PASS;
  else
    return TM_FAIL;  
}

TMResultM BPfunc2(FloatM floatIn, FloatM &floatOut)
{
  Expression floatInExpr("BPTest2.Block1.floatIn");

  RunTime.Breakpoint("DianasBP", "Diana's Breakpoint");

  floatOut = floatInExpr.GetFloatValue();
  if (floatOut == 21)
    return TM_PASS;
  else
    return TM_FAIL;  
}

TMResultM BPfunc3(FloatM floatIn, FloatM &floatOut)
{
  Expression floatInExpr("BPTest2.Block1.floatIn");

  floatOut = floatInExpr.GetFloatValue();
  if (floatOut == 33)
    return TM_PASS;
  else
    return TM_FAIL;
}


//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------

class BadPhases : public TMFamily 
{
public:
    BadPhases();
    BadPhases(FloatS float1) : MyFloat1(float1) {}
    virtual ~BadPhases() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT>  Execute();
    const BoolM             ParamCheck();

private:
   FloatS  MyFloat1;
   FloatS  MyFloat2;
};

TMFAMILY_CLASS(BadPhases)

TM_RETURN BadPhases::DoAction(TM_ACTION action)
{
  TM_RETURN actionReturn = TM_NO_RETURN;

  switch (action) {
    case TM_INITIALIZE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;

     case TM_EXECUTE:
       printf("BadPhases::DoAction called to execute\n");
       printf("MyFloat1 = %f\n", (float)MyFloat1);       
       actionReturn = TM_HAS_RESULT;
       SetResult(Execute());
       break;

     case TM_EXECUTE_PHASE1:
       printf("BadPhases::DoAction called to execute phase 1\n");
       printf("MyFloat1 = %f\n", (float)MyFloat1);       
       break;

     case TM_EXECUTE_PHASE3:
       printf("BadPhases::DoAction called to execute phase 3\n");
       actionReturn = TM_HAS_VALUE_AND_RESULT;
       SetResult(Execute());
       printf("Output value MyFloat2 = %f\n", (float)MyFloat2);   
       SetValue(IntS(42));       
       break;

     case TM_PARAMETER_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(ParamCheck());
      break;

     case TM_RTV_CHANGE:
      actionReturn = TM_HAS_VALUE;
      SetValue(BoolM(true));
      break;
  }
    
  return actionReturn;
}

const EnumM<TM_RESULT> BadPhases::Execute()
{
  MyFloat2 = MyFloat1 * 100;
  return EnumM<TM_RESULT>(TM_PASS);
}

const BoolM BadPhases::ParamCheck()
{
  return BoolM(true);
}

BadPhases::BadPhases()
{
  AddInputParameter(MyFloat1, "MyFloat1");
  AddOutputParameter(MyFloat2, "MyFloat2");

  SetNumPhases(2);
}

