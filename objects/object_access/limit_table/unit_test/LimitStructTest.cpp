////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "UTL_LimitTable.h"
#include "dlfcn.h"
#include "BaseObjSupport.h"
#include "BasicVarInterface.h"
#include "Unison.h"

namespace {
  Object Object200("Name_200");
}

//-----------------------------------------------------------------------------
TEST(Get)
{
  LimitStruct limit(10);
  CHECK(limit.Valid());
  CHECK_EQUAL(10,            limit.GetTestNumber());
  CHECK_EQUAL("A",           limit.GetUnits());
  CHECK_EQUAL("DlogText 10", limit.GetDlogText());
  CHECK_EQUAL("BadDUT",      limit.GetBin(0).GetName());
  CHECK_EQUAL("BadDUT",      limit.GetBin(0).GetName());
  CHECK_EQUAL("Name_10",     limit.GetName());
  CHECK_EQUAL(NO_INCREMENT,  limit.GetIncrement());
  CHECK_EQUAL(false,         limit.GetFlag(ARRAY_END));
  CHECK_EQUAL(false,         limit.GetFlag(SKIPPING_ENABLE));
  CHECK_EQUAL(false,         limit.GetFlag(SAMPLING_ENABLE));
  CHECK_EQUAL(UTL_VOID,      limit.GetSamplingStartAfter());
  CHECK_EQUAL(UTL_VOID,      limit.GetSamplingInterval());
  CHECK_EQUAL(true,          limit.Activated());

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("-1, -1",    low.GetText());

  BasicVar high = limit.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,    high.GetType());
  CHECK_EQUAL(SV_SCALAR_M, high.GetConfig());
  CHECK_EQUAL("2, 2",      high.GetText());

  BasicVar sim = limit.GetSimulateValue();
  CHECK(sim.Valid());
  CHECK_EQUAL(SV_FLOAT,    sim.GetType());
  CHECK_EQUAL(SV_SCALAR_M, sim.GetConfig());
  CHECK_EQUAL("1, 1",      sim.GetText());

  TMResultM result = limit.GetResult();
  CHECK(result.Valid());
  CHECK_EQUAL("TM_RESULT::TM_NOTEST, TM_RESULT::TM_NOTEST", result.GetText());
}

//-----------------------------------------------------------------------------
TEST(Set)
{
  LimitStruct limit = 10;
  CHECK(limit.Valid());

  // changing test number leaves limit, created using 10, with no object
  limit.SetTestNumber(11);
  CHECK(!limit.Valid());

  limit = 11; // get 11
  CHECK(limit.Valid());
  CHECK_EQUAL(11, limit.GetTestNumber());

  limit.SetUnits("mA");
  CHECK_EQUAL("mA", limit.GetUnits());

  limit.SetDlogText("New dlog");
  CHECK_EQUAL("New dlog", limit.GetDlogText());

  limit.SetBin(0, "Bin_101");
  CHECK_EQUAL("Bin_101", limit.GetBin(0).GetName());

  Bin bin("Bin_4");
  limit.SetFailBin(bin);
  CHECK_EQUAL("Bin_4", limit.GetBin(0).GetName());

  BaseSymbol *symb = TR_FindSymbol("Name_10");      // current name
  limit.SetName("NewName");
  CHECK_EQUAL("NewName", limit.GetName());
  CHECK_EQUAL(symb,      TR_FindSymbol("NewName")); // check symbol is renamed

  limit.SetIncrement(INC_BY_TESTNUMBER);
  CHECK_EQUAL(INC_BY_TESTNUMBER,  limit.GetIncrement());
  limit.SetIncrement(INC_BY_LIMITSTRUCT);
  CHECK_EQUAL(INC_BY_LIMITSTRUCT, limit.GetIncrement());

  limit.SetFlag(ARRAY_END, true);
  CHECK_EQUAL(true, limit.GetFlag(ARRAY_END));

  limit.SetFlag(SKIPPING_ENABLE, true);
  CHECK_EQUAL(true, limit.GetFlag(SKIPPING_ENABLE));

  limit.SetFlag(SAMPLING_ENABLE, true);
  CHECK_EQUAL(true, limit.GetFlag(SAMPLING_ENABLE));

  limit.SetSamplingStartAfter(100);
  CHECK_EQUAL(100, limit.GetSamplingStartAfter());

  limit.SetSamplingStartAfter(10);
  CHECK_EQUAL(10, limit.GetSamplingStartAfter());

  // to make inactive
  EV_CURTP->SetSkippingEnable(true);
  FlowControlInfo ctrlInfo;
  ctrlInfo.SkippingEnable = true;
  LimitTable("LimitTable_1").SetFlowControlInfo(ctrlInfo);
  // skipping must be enabled with both flags on the limit struct, in addition
  // to the global flag.
  CHECK_EQUAL(true, limit.Activated());
  UTL_LimitTable * tablePtr = static_cast<UTL_LimitTable*>(EV_CURTP->GetActiveLimitTable());
  UTL_LimitStruct * structPtr = tablePtr->GetLimit(limit.GetName());
  structPtr->SetSkipping(true);
  structPtr->ResetCounter();
  CHECK_EQUAL(false, limit.Activated());

  limit.SetLowLimit(FloatM(-1.0));
  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,         low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,      low.GetConfig());
  CHECK_EQUAL("-0.001, -0.001", low.GetText());

  limit.SetHighLimit(FloatM(2.0));
  BasicVar high = limit.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,       high.GetType());
  CHECK_EQUAL(SV_SCALAR_M,    high.GetConfig());
  CHECK_EQUAL("0.002, 0.002", high.GetText());

  limit.SetSimulateValue(FloatM(1.0));
  BasicVar sim = limit.GetSimulateValue();
  CHECK(sim.Valid());
  CHECK_EQUAL(SV_FLOAT,       sim.GetType());
  CHECK_EQUAL(SV_SCALAR_M,    sim.GetConfig());
  CHECK_EQUAL("0.001, 0.001", sim.GetText());

  limit.SetQALowLimit(FloatM(0.0));
  limit.SetQAHighLimit(FloatM(0.0));
  limit.SetQABin("Bin_4");
  CHECK_EQUAL(0.0,          limit.GetQALowLimit().GetFloatM());
  CHECK_EQUAL(0.0,          limit.GetQAHighLimit().GetFloatM());
  CHECK_EQUAL(Bin("Bin_4"), limit.GetQABin());

  // make a copy and compare
  LimitStruct limit1 = limit;
  CHECK_EQUAL(limit.GetTestNumber(),          limit1.GetTestNumber());
  CHECK_EQUAL(limit.GetName(),                limit1.GetName());
  CHECK_EQUAL(limit.GetUnits(),               limit1.GetUnits());
  CHECK_EQUAL(limit.GetDlogText(),            limit1.GetDlogText());
  CHECK_EQUAL(limit.GetLowLimit(0),           limit1.GetLowLimit(0));
  CHECK_EQUAL(limit.GetHighLimit(0),          limit1.GetHighLimit(0));
  CHECK_EQUAL(limit.GetBin(0),                limit1.GetBin(0));
  CHECK_EQUAL(limit.GetQALowLimit(),          limit1.GetQALowLimit());
  CHECK_EQUAL(limit.GetQAHighLimit(),         limit1.GetQAHighLimit());
  CHECK_EQUAL(limit.GetQABin(),               limit1.GetQABin());
  CHECK_EQUAL(limit.GetSimulateValue(),       limit1.GetSimulateValue());
  CHECK_EQUAL(limit.GetFlag(ARRAY_END),       limit1.GetFlag(ARRAY_END));
  CHECK_EQUAL(limit.GetFlag(SKIPPING_ENABLE), limit1.GetFlag(SKIPPING_ENABLE));
  CHECK_EQUAL(limit.GetFlag(SAMPLING_ENABLE), limit1.GetFlag(SAMPLING_ENABLE));
  CHECK_EQUAL(limit.GetSamplingStartAfter(),  limit1.GetSamplingStartAfter());
  CHECK_EQUAL(limit.GetSamplingInterval(),    limit1.GetSamplingInterval());
}

//-----------------------------------------------------------------------------
TEST(Clear)
{
  LimitStruct limit(11);
  CHECK(limit.Valid());

  limit.SetUnits(UTL_VOID);
  CHECK(!limit.GetUnits().Valid());

  limit.SetDlogText(UTL_VOID);
  CHECK(!limit.GetDlogText().Valid());

  limit.SetFailBin(UTL_VOID);
  CHECK(!limit.GetBin(0).Valid());

  limit.SetName(UTL_VOID);
  CHECK(!limit.GetName().Valid());

  limit.SetLowLimit(UTL_VOID);
  CHECK(!limit.GetLowLimit(0).Valid());

  limit.SetHighLimit(UTL_VOID);
  CHECK(!limit.GetHighLimit(0).Valid());

  limit.SetSimulateValue(UTL_VOID);
  CHECK(!limit.GetSimulateValue().Valid());

  limit.SetSamplingStartAfter(UTL_VOID);
  CHECK(!limit.GetSamplingStartAfter().Valid());

  limit.SetSamplingInterval(UTL_VOID);
  CHECK(!limit.GetSamplingInterval().Valid());
}

//-----------------------------------------------------------------------------
TEST(Copy)
{
  LimitStruct limit1 = 100;
  CHECK(limit1.Valid());

  LimitStruct limit2(limit1);
  CHECK(limit2.Valid());
  CHECK_EQUAL(100, limit2.GetTestNumber());

  limit1 = "Name_20";
  CHECK(limit1.Valid());
  CHECK_EQUAL("Name_20", limit1.GetName());

  limit2 = limit1;
  CHECK(limit2.Valid());
  CHECK_EQUAL("Name_20", limit2.GetName());
}

//-----------------------------------------------------------------------------
TEST(SetFloat)
{
  LimitStruct limit = "Name_200";
  CHECK(limit.Valid());

  // all values are scaled by units

  // set IntM
  IntM var(11);
  var[SITE_2] = 12;
  limit.SetLowLimit(var);
  BasicVar low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,       low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,    low.GetConfig());
  CHECK_EQUAL("0.011, 0.012", low.GetText());

  // set IntM1D
  IntM1D var2(4, 12);
  var2.SetValue(1, 13);
  var2.SetValue(2, 14);
  var2.SetValue(3, 15);
  limit.SetLowLimit(var2);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,     low.GetType());
  CHECK_EQUAL(SV_ARRAY_M1D, low.GetConfig());
  CHECK_EQUAL("S1D[4] = 0.012,0.013,0.014,0.015, S1D[4] = 0.012,0.013,0.014,0.015",
                            low.GetText());

  // set FloatM
  FloatM fvar(1.1);
  fvar[SITE_2] = 2.1;
  limit.SetLowLimit(fvar);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,         low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,      low.GetConfig());
  CHECK_EQUAL("0.0011, 0.0021", low.GetText());

  // set FloatM1D
  FloatM1D fvar2(3, 3.1);
  fvar2[SITE_2] = 4.1;
  limit.SetLowLimit(fvar2);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,     low.GetType());
  CHECK_EQUAL(SV_ARRAY_M1D, low.GetConfig());
  CHECK_EQUAL("S1D[3] = 0.0031,0.0031,0.0031, S1D[3] = 0.0041,0.0041,0.0041",
                            low.GetText());
}

//-----------------------------------------------------------------------------
TEST(SetBool)
{
  LimitStruct limit(101);
  CHECK(limit.Valid());

  BoolM var(true);
  var[SITE_2] = false;
  limit.SetLowLimit(var);

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_BOOL,     low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("1, 0",      low.GetText());
}

//-----------------------------------------------------------------------------
TEST(SetTMResult)
{
  LimitStruct limit(101);
  CHECK(limit.Valid());

  TMResultM var(TM_PASS);
  var[SITE_2] = TM_FAIL;
  limit.SetLowLimit(var);

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_ENUM,                                  low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,                              low.GetConfig());
  CHECK_EQUAL("TM_RESULT::TM_PASS, TM_RESULT::TM_FAIL", low.GetText());
}

//-----------------------------------------------------------------------------
TEST(CallConstructors)
{
  const char    *name = "Name_100";
  const StringS  s1(name);

  LimitStruct o1;
  LimitStruct o2(name);
  LimitStruct o3(s1);
  Object      obj(name);

  o1 = o2;

  CHECK(o1.Valid());
  CHECK(o2.Valid());
  CHECK(o3.Valid());

  CHECK_EQUAL(o1, o2);
  o1 = obj;
  CHECK_EQUAL(o1, obj);

  LimitStruct o6(UTL_VOID);
  CHECK(!o6.Valid());
}

//-----------------------------------------------------------------------------
TEST(Object)
{
  Object obj(OBJ_LIMIT_STRUCT);
  obj = "Name_100";
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, obj.GetType());
  CHECK_EQUAL("Name_100",       obj.GetName());

  Object obj1("@200"); // test number base symbol name
  CHECK(obj1.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, obj1.GetType());
  CHECK_EQUAL("@200",           obj1.GetName());

  // global variable
  CHECK(Object200.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, Object200.GetType());
  CHECK_EQUAL("Name_200",       Object200.GetName());

  Object obj2(Object200);
  CHECK(obj2.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, obj2.GetType());
  CHECK_EQUAL("Name_200",       obj2.GetName());

  LimitStruct limit200 = Object200;
  CHECK(limit200.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, limit200.GetType());
  CHECK_EQUAL("Name_200",       limit200.GetName());

  obj2 = obj;
  CHECK(obj2.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, obj2.GetType());
  CHECK_EQUAL("Name_100",       obj2.GetName());

  LimitStruct limit(20);
  obj2 = limit;
  CHECK(obj2.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, obj2.GetType());
  CHECK_EQUAL("@20",            obj2.GetName());

  Object obj3(limit);
  CHECK(obj3.Valid());
  CHECK_EQUAL(OBJ_LIMIT_STRUCT, obj3.GetType());
  CHECK_EQUAL("@20",            obj3.GetName());

  CHECK_EQUAL(obj2, obj3);
}

//-----------------------------------------------------------------------------
TEST(ExprConversion)
{
  // convert Expr to LimitStruct

  Expr expr("@100");
  CHECK_EQUAL("@100", expr.DisplayCell(ev_ShowExpr));
  CHECK_EQUAL("100",  expr.DisplayCell(ev_ShowValue));

  LimitStruct limit;
  BasicVar &var = (BasicVar &)limit;
  ExprToBasicVar(expr, var, NULL, true);
  CHECK_EQUAL(100, limit.GetTestNumber());

  Expr expr1("&Name_100");
  CHECK_EQUAL("&Name_100", expr1.DisplayCell(ev_ShowExpr));
  CHECK_EQUAL("Name_100",  expr1.DisplayCell(ev_ShowValue));

  LimitStruct limit1;
  BasicVar &var1 = (BasicVar &)limit1;
  ExprToBasicVar(expr1, var1, NULL, true);
  CHECK_EQUAL(100, limit1.GetTestNumber());

  // convert LimitStruct to output Expr

  ExprType eType;
  eType.SetType(EXPR_OBJECT_REF);
  eType.SetObjectGroupType(EV_LIMIT_STRUCT);

  Expr expr2;
  expr2.SetOutputExpr();
  expr2.Change("#");
  expr2.JamType(eType);
  expr2.FixType(eType);

  BasicVarToOutputExpr(var, expr2);
  CHECK_EQUAL("100",      expr2.DisplayCell(ev_ShowValue));

  BasicVarToOutputExpr(var1, expr2);
  CHECK_EQUAL("Name_100", expr2.DisplayCell(ev_ShowValue));
}

//-----------------------------------------------------------------------------

void DoLimitSetTest(LimitStruct & tmp)
{
  IMPORT_UT_CONTEXT();
  CHECK_EQUAL(1, tmp.GetNumberOfLimitSets());
  CHECK_EQUAL(1, tmp.GetLowLimit(0).GetIntM());
  CHECK_EQUAL(3, tmp.GetHighLimit(0).GetIntM());

  tmp.SetLowLimit(0, IntM(2));
  CHECK_EQUAL(2, tmp.GetLowLimit(0).GetIntM());
  
  tmp.SetHighLimit(0, IntM(4));
  CHECK_EQUAL(4, tmp.GetHighLimit(0).GetIntM());
  
  tmp.SetLowLimit(1, IntM(5));
  CHECK_EQUAL(2, tmp.GetLowLimit(0).GetIntM());
  CHECK_EQUAL(5, tmp.GetLowLimit(1).GetIntM());
  
  CHECK_EQUAL(2, tmp.GetNumberOfLimitSets());
  
  tmp.SetHighLimit(1, IntM(6));
  CHECK_EQUAL(4, tmp.GetHighLimit(0).GetIntM());
  CHECK_EQUAL(6, tmp.GetHighLimit(1).GetIntM());
  
  CHECK_EQUAL(2, tmp.GetNumberOfLimitSets());

  tmp.SetHighLimit(2, IntM(7));
  CHECK_EQUAL(3, tmp.GetNumberOfLimitSets());
  
  tmp.SetBin(3, Bin("BadDUT"));
  CHECK_EQUAL(4, tmp.GetNumberOfLimitSets());

  // 3 expected errors here:
  tmp.SetLowLimit(5, IntM(10));
  tmp.SetHighLimit(5, IntM(20));
  tmp.SetBin(5, Bin("BadDUT"));
  
  CHECK_EQUAL(4, tmp.GetNumberOfLimitSets());
  
  CHECK_EQUAL(UTL_VOID, tmp.GetQABin());
  CHECK_EQUAL(UTL_VOID, tmp.GetQAHighLimit());
  CHECK_EQUAL(UTL_VOID, tmp.GetQALowLimit());

  tmp.SetQABin(Bin("BadDUT"));
  CHECK_EQUAL(Bin("BadDUT"), tmp.GetQABin());

  tmp.SetQALowLimit(UnsignedM(20));
  CHECK_EQUAL(20, tmp.GetQALowLimit().GetUnsignedM());

  tmp.SetQAHighLimit(UnsignedM(25));
  CHECK_EQUAL(25, tmp.GetQAHighLimit().GetUnsignedM());
}

TEST(LocalLimitSets)
{
  LimitStruct set1(2424, IntM(1), IntM(3), "A", "BadDUT");
  DoLimitSetTest(set1);

  // enable downgrading for the non local limit below
  UTL_LimitTable *tbl = static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_1")); CHECK(tbl);
  LimitTableFileHeader *hdr = tbl->GetFileHeader(); CHECK(hdr);
  hdr->SetDowngradingEnable(true);

  // this is not a local limit struct
  LimitStruct set2(30);
  DoLimitSetTest(set2);
}

//-----------------------------------------------------------------------------
TEST(Negative1)
{
  // no object when limit is constructed with a name and the name is changed
  // do it here before loading cvs file
  LimitStruct limit2("Name_20");
  limit2.SetName("NewName");
  limit2.GetTestNumber();
}

//-----------------------------------------------------------------------------
TEST(FloatMConstructor)
{
  // limit is a local copy
  LimitStruct limit(3000, FloatM(-0.3), FloatM(0.3), "A", "BadDUT");
  CHECK(limit.Valid());
  CHECK(!utl_ObjectBackDoor::GetBaseSymbol(limit));

  CHECK_EQUAL(3000,     limit.GetTestNumber());
  CHECK_EQUAL("A",      limit.GetUnits());
  CHECK_EQUAL("BadDUT", limit.GetBin(0).GetName());

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,     low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,  low.GetConfig());
  CHECK_EQUAL("-0.3, -0.3", low.GetText());

  BasicVar high = limit.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,    high.GetType());
  CHECK_EQUAL(SV_SCALAR_M, high.GetConfig());
  CHECK_EQUAL("0.3, 0.3",  high.GetText());

  // set by default limit
  CHECK_EQUAL(NO_INCREMENT,         limit.GetIncrement());
  CHECK_EQUAL(false,                limit.GetFlag(ARRAY_END));
  CHECK_EQUAL("",                   limit.GetDlogText());
  CHECK_EQUAL("",                   limit.GetName());
  CHECK_EQUAL(TMResultM(TM_NOTEST), limit.GetResult());
  CHECK(!limit.GetSimulateValue().Valid());
  CHECK_EQUAL(false,                limit.GetFlag(SKIPPING_ENABLE));
  CHECK_EQUAL(false,                limit.GetFlag(SAMPLING_ENABLE));
  CHECK_EQUAL(UTL_VOID,             limit.GetSamplingStartAfter());
  CHECK_EQUAL(UTL_VOID,             limit.GetSamplingInterval());
  CHECK_EQUAL(UTL_VOID,             limit.GetQALowLimit());
  CHECK_EQUAL(UTL_VOID,             limit.GetQAHighLimit());
  CHECK_EQUAL(UTL_VOID,             limit.GetQABin());

  // copy of local copy
  LimitStruct limit1 = limit;
  limit1.SetTestNumber(100);
  CHECK_EQUAL(100, limit1.GetTestNumber());
  CHECK(!utl_ObjectBackDoor::GetBaseSymbol(limit1));

  limit1.SetUnits("mA");
  CHECK_EQUAL("mA", limit1.GetUnits());

  limit1.SetDlogText("New dlog");
  CHECK_EQUAL("New dlog", limit1.GetDlogText());

  Bin bin("Bin_4");
  limit1.SetFailBin(bin);
  CHECK_EQUAL("Bin_4", limit1.GetBin(0).GetName());

  limit1.SetName("NewName");
  CHECK_EQUAL("NewName", limit1.GetName());

  limit1.SetIncrement(INC_BY_TESTNUMBER);
  CHECK_EQUAL(INC_BY_TESTNUMBER, limit1.GetIncrement());

  limit1.SetFlag(ARRAY_END, true);
  CHECK_EQUAL(true, limit1.GetFlag(ARRAY_END));

  limit1.SetLowLimit(FloatM(-1.0));
  low = limit1.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,         low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,      low.GetConfig());
  CHECK_EQUAL("-0.001, -0.001", low.GetText());

  limit1.SetHighLimit(FloatM(2.0));
  high = limit1.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,       high.GetType());
  CHECK_EQUAL(SV_SCALAR_M,    high.GetConfig());
  CHECK_EQUAL("0.002, 0.002", high.GetText());

  limit1.SetSimulateValue(FloatM(1.0));
  BasicVar sim = limit1.GetSimulateValue();
  CHECK(sim.Valid());
  CHECK_EQUAL(SV_FLOAT,       sim.GetType());
  CHECK_EQUAL(SV_SCALAR_M,    sim.GetConfig());
  CHECK_EQUAL("0.001, 0.001", sim.GetText());

  limit1.SetQALowLimit(FloatM(0.0));
  limit1.SetQAHighLimit(FloatM(1.0));
  limit1.SetQABin("Bin_4");

  limit1.SetSamplingStartAfter(100);
  CHECK_EQUAL(100, limit1.GetSamplingStartAfter());

  limit1.SetSamplingInterval(10);
  CHECK_EQUAL(10, limit1.GetSamplingInterval());

  // make and compare local copy
  LimitStruct limit2 = limit1;
  CHECK_EQUAL(limit1.GetTestNumber(),          limit2.GetTestNumber());
  CHECK_EQUAL(limit1.GetName(),                limit2.GetName());
  CHECK_EQUAL(limit1.GetUnits(),               limit2.GetUnits());
  CHECK_EQUAL(limit1.GetDlogText(),            limit2.GetDlogText());
  CHECK_EQUAL(limit1.GetLowLimit(0),           limit2.GetLowLimit(0));
  CHECK_EQUAL(limit1.GetHighLimit(0),          limit2.GetHighLimit(0));
  CHECK_EQUAL(limit1.GetBin(0),                limit2.GetBin(0));
  CHECK_EQUAL(limit1.GetQALowLimit(),          limit2.GetQALowLimit());
  CHECK_EQUAL(limit1.GetQAHighLimit(),         limit2.GetQAHighLimit());
  CHECK_EQUAL(limit1.GetQABin(),               limit2.GetQABin());
  CHECK_EQUAL(limit1.GetSimulateValue(),       limit2.GetSimulateValue());
  CHECK_EQUAL(limit1.GetFlag(ARRAY_END),       limit2.GetFlag(ARRAY_END));
  CHECK_EQUAL(false,                           limit2.GetFlag(SKIPPING_ENABLE));
  CHECK_EQUAL(false,                           limit2.GetFlag(SAMPLING_ENABLE));
  CHECK_EQUAL(limit1.GetSamplingStartAfter(),  limit2.GetSamplingStartAfter());
  CHECK_EQUAL(limit1.GetSamplingInterval(),    limit2.GetSamplingInterval());

  // negative: enable not supported for the local limit struct
  limit1.SetFlag(SKIPPING_ENABLE, true);
  limit1.SetFlag(SAMPLING_ENABLE, true);
}

//-----------------------------------------------------------------------------
TEST(CreateConstructors)
{
  // all limits here are local copies

  LimitStruct limit1(3001, IntM(-1), IntM(3), "A", "BadDUT");
  CHECK(limit1.Valid());
  CHECK_EQUAL(3001,           limit1.GetTestNumber());
  CHECK_EQUAL("A",            limit1.GetUnits());
  CHECK_EQUAL("BadDUT",       limit1.GetBin(0).GetName());
  CHECK_EQUAL("-1, -1",       limit1.GetLowLimit(0).GetText());
  CHECK_EQUAL("3, 3",         limit1.GetHighLimit(0).GetText());

  LimitStruct limit2(3002, UnsignedM(1), UnsignedM(3), "mA", "BadDUT");
  CHECK(limit2.Valid());
  CHECK_EQUAL(3002,           limit2.GetTestNumber());
  CHECK_EQUAL("mA",           limit2.GetUnits());
  CHECK_EQUAL("BadDUT",       limit2.GetBin(0).GetName());
  CHECK_EQUAL("0.001, 0.001", limit2.GetLowLimit(0).GetText());
  CHECK_EQUAL("0.003, 0.003", limit2.GetHighLimit(0).GetText());

  FloatM1D flow(3, 0.1);
  FloatM1D fhigh(3, 0.5);
  LimitStruct limit3(3003, flow, fhigh, "A", "BadDUT");
  CHECK(limit3.Valid());
  CHECK_EQUAL(3003,     limit3.GetTestNumber());
  CHECK_EQUAL("A",      limit3.GetUnits());
  CHECK_EQUAL("BadDUT", limit3.GetBin(0).GetName());
  CHECK_EQUAL("S1D[3] = 0.1,0.1,0.1, S1D[3] = 0.1,0.1,0.1", limit3.GetLowLimit(0).GetText());
  CHECK_EQUAL("S1D[3] = 0.5,0.5,0.5, S1D[3] = 0.5,0.5,0.5", limit3.GetHighLimit(0).GetText());

  IntM1D ilow(3, 1);
  IntM1D ihigh(3, 5);
  LimitStruct limit4(3004, ilow, ihigh, "A", "BadDUT");
  CHECK(limit4.Valid());
  CHECK_EQUAL(3004,     limit4.GetTestNumber());
  CHECK_EQUAL("A",      limit4.GetUnits());
  CHECK_EQUAL("BadDUT", limit4.GetBin(0).GetName());
  CHECK_EQUAL("S1D[3] = 1,1,1, S1D[3] = 1,1,1", limit4.GetLowLimit(0).GetText());
  CHECK_EQUAL("S1D[3] = 5,5,5, S1D[3] = 5,5,5", limit4.GetHighLimit(0).GetText());

  UnsignedM1D ulow(3, 2);
  UnsignedM1D uhigh(3, 4);
  LimitStruct limit5(3005, ulow, uhigh, "mA", "BadDUT");
  CHECK(limit5.Valid());
  CHECK_EQUAL(3005,     limit5.GetTestNumber());
  CHECK_EQUAL("mA",     limit5.GetUnits());
  CHECK_EQUAL("BadDUT", limit5.GetBin(0).GetName());
  CHECK_EQUAL("S1D[3] = 0.002,0.002,0.002, S1D[3] = 0.002,0.002,0.002", limit5.GetLowLimit(0).GetText());
  CHECK_EQUAL("S1D[3] = 0.004,0.004,0.004, S1D[3] = 0.004,0.004,0.004", limit5.GetHighLimit(0).GetText());

  LimitStruct limit6(3006, BoolM(false), BoolM(true), "nA", "BadDUT");
  CHECK(limit6.Valid());
  CHECK_EQUAL(3006,     limit6.GetTestNumber());
  CHECK_EQUAL("nA",     limit6.GetUnits());
  CHECK_EQUAL("BadDUT", limit6.GetBin(0).GetName());
  CHECK_EQUAL("0, 0",   limit6.GetLowLimit(0).GetText());
  CHECK_EQUAL("1, 1",   limit6.GetHighLimit(0).GetText());

  LimitStruct limit7(3007, TMResultM(TM_FAIL), TMResultM(TM_PASS), UTL_VOID, "BadDUT");
  CHECK(limit7.Valid());
  CHECK_EQUAL(3007,     limit7.GetTestNumber());
  CHECK_EQUAL(UTL_VOID, limit7.GetUnits());
  CHECK_EQUAL("BadDUT", limit7.GetBin(0).GetName());
  CHECK_EQUAL("TM_RESULT::TM_FAIL, TM_RESULT::TM_FAIL", limit7.GetLowLimit(0).GetText());
  CHECK_EQUAL("TM_RESULT::TM_PASS, TM_RESULT::TM_PASS", limit7.GetHighLimit(0).GetText());
}

//-----------------------------------------------------------------------------
TEST(FloatWithGuardBand)
{
  // delete 101 to prevent an unsupported type error in setting csv file
  static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_1"))->DeleteLimit(1, 1);

  // load csv file for remaining tests
  LimitTable limitTable("LimitTable_1");
  CHECK(limitTable.SetFileName("limit.csv"));
  CHECK(limitTable.LoadLimitFile());
  CHECK_EQUAL(4, limitTable.GetNumberOfLimits());

  // array

  LimitStruct limit(20);
  CHECK(limit.Valid());
  CHECK_EQUAL(20,            limit.GetTestNumber());
  CHECK_EQUAL("A",           limit.GetUnits());
  CHECK_EQUAL("IccLeak",     limit.GetDlogText());
  CHECK_EQUAL("Bin_4",       limit.GetBin(0).GetName());

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,     low.GetType());
  CHECK_EQUAL(SV_ARRAY_M1D, low.GetConfig());

  // values added with guardband 0.01
  CHECK_EQUAL("S1D[3] = -2.99,-3.99,-4.99, S1D[3] = -2.99,-3.99,-4.99", low.GetText());

  BasicVar high = limit.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,     high.GetType());
  CHECK_EQUAL(SV_ARRAY_M1D, high.GetConfig());

  // values subtracted with guardband 0.02
  CHECK_EQUAL("S1D[3] = 8.48,8.58,8.68, S1D[3] = 8.48,8.58,8.68", high.GetText());

  // single value

  LimitStruct limit2(21);
  CHECK(limit2.Valid());
  low = limit2.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,         low.GetType());
  CHECK_EQUAL(SV_SCALAR_M,      low.GetConfig());
  CHECK_EQUAL("0.0001, 0.0001", low.GetText());  // values added with guardband 0.1

  high = limit2.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,         high.GetType());
  CHECK_EQUAL(SV_SCALAR_M,      high.GetConfig());
  CHECK_EQUAL("0.7998, 0.7998", high.GetText()); // values subtracted with guardband 0.2
}

//-----------------------------------------------------------------------------
TEST(SetInteger)
{
  LimitStruct limit(20001);
  CHECK(limit.Valid());

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("-4, -4",    low.GetText());

  BasicVar high = limit.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,    high.GetType());
  CHECK_EQUAL(SV_SCALAR_M, high.GetConfig());
  CHECK_EQUAL("4, 4",      high.GetText());

  // set single value IntM
  IntM var(-5);
  limit.SetLowLimit(var);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("-5, -5",    low.GetText());

  // set multi value IntM
  var[SITE_2] = -6;
  limit.SetLowLimit(var);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("-5, -6",    low.GetText());
}

//-----------------------------------------------------------------------------
TEST(SetUnsigned)
{
  LimitStruct limit(20002);
  CHECK(limit.Valid());

  BasicVar low = limit.GetLowLimit(0);
  CHECK(low.Valid());
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("1, 1",      low.GetText());

  BasicVar high = limit.GetHighLimit(0);
  CHECK(high.Valid());
  CHECK_EQUAL(SV_FLOAT,    high.GetType());
  CHECK_EQUAL(SV_SCALAR_M, high.GetConfig());
  CHECK_EQUAL("3, 3",      high.GetText());

  // set single value UnsignedM
  UnsignedM var(0);
  limit.SetLowLimit(var);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("0, 0",      low.GetText());

  // set multi value UnsignedM
  var[SITE_2] = 1;
  limit.SetLowLimit(var);
  low = limit.GetLowLimit(0);
  CHECK_EQUAL(SV_FLOAT,    low.GetType());
  CHECK_EQUAL(SV_SCALAR_M, low.GetConfig());
  CHECK_EQUAL("0, 1",      low.GetText());
}

//-----------------------------------------------------------------------------
TEST(Negative2)
{
  // no object
  LimitStruct tmp;
  tmp.SetUnits(0);

  // invalid parameters
  LimitStruct limit(20002);
  limit.SetTestNumber(0);
  limit.SetLowLimit(IntS(1));
  limit.SetHighLimit(IntS(1));
  limit.SetIncrement(UTL_VOID);
  limit.SetFlag(UTL_VOID, true);

  LimitStruct(500);          // invalid parameter TestNum
  LimitStruct("TempStruct"); // invalid parameter Name

  // invalid active sites
  RunTime.SetActiveSites(SITE_2);
  limit.SetLowLimit(UnsignedM1D(1));

  // no object when limit struct 20002(grp=2,index=1) is deleted
  static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_1"))->DeleteLimit(2, 1);
  limit.GetTestNumber();

  // invalid interval
  limit.SetSamplingInterval(0);
}

//-----------------------------------------------------------------------------
// Test to make sure it's not legal to have different types for Dlog
TEST(Negative3)
{
  LimitStruct tmp(4242, FloatM(-0.3), FloatM(0.3), "A", "BadDUT");
  tmp.SetLowLimit(0, FloatM(2));
  tmp.SetHighLimit(0, UnsignedM(10));

  UTL_DLOG::ValueLS(FloatM(4), tmp);
  
  tmp.SetHighLimit(0, FloatM1D(10));
  
  UTL_DLOG::ValueLS(FloatM(4), tmp);
}

//-----------------------------------------------------------------------------
// SPR 173249 
// Test to make sure urlrt will not crash when 2 limts are not defined in the limit table 
TEST(UndefinedLimtTest)
{
  LimitTable activeLimTable = TestProg.GetActiveLimitTable();
  LimitStruct ls;
  ls = activeLimTable.FindLimit("UndefinedLimt1");
  ls = activeLimTable.FindLimit("UndefinedLimt2");
}

//-----------------------------------------------------------------------------
bool init()
{
  // set active limit table for LimitStruct to use
  UTL_LimitTable *limitTable =
           static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_1", EV_LIMIT_TABLE));
  if (!limitTable) {
    std::cout << "Cannot find 'LimitTable_1'" << std::endl;
    return false;
  }
  if (!EV_CURTP->SetActiveLimitTable(limitTable)) {
    std::cout << "Cannot set Active LimitTable to 'LimitTable_1'" << std::endl;
    return false;
  }

  // init test results to TM_NOTEST
  void initializeTestLimitResults();
  initializeTestLimitResults();

  return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("limit.uno", init);
