////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "Axis.hxx"
#include "UTL_ShmooAlgorithm.h"
#include "Unison.h"

//-----------------------------------------------------------------------------
TEST(Get)
{
  Shmoo shmoo1("Shmoo1"); CHECK(shmoo1.Valid());
  Shmoo shmoo = shmoo1;   CHECK(shmoo.Valid());

  CHECK_EQUAL("Title 1",                      shmoo.GetTitle());
  CHECK_EQUAL("Comment string",               shmoo.GetComment());

  CHECK_EQUAL(2,                              shmoo.GetNumberOfAxes());
  CHECK_EQUAL("Axis1",                        shmoo.GetAxis(0));
  CHECK_EQUAL("Axis2",                        shmoo.GetAxis(1));

// Load of these fields is currently disabled until we can edit them
// from the tool.
//   CHECK_EQUAL(SHMOO_TESTGROUP,                shmoo.GetExecType());
//   CHECK_EQUAL("Continuity.AllPinsContinuity", shmoo.GetTestGroup());
  CHECK_EQUAL(true,                           shmoo.GetShmooByPin());
  CHECK_EQUAL("SCAN",                         shmoo.GetAlgorithm());
  CHECK_EQUAL("ASCII_STDOUT",                 shmoo.GetFormatter());

  StringS1D formatters = Shmoo::GetAvailableFormatters();
  CHECK_EQUAL(2,                              formatters.GetSize());
  CHECK_EQUAL("ASCII_STDOUT",                 formatters[0]);
  CHECK_EQUAL("ASCII_FILE",                   formatters[1]);

  StringS1D algorithms = Shmoo::GetAvailableAlgorithms();
  CHECK_EQUAL(9,                                algorithms.GetSize());
  CHECK_EQUAL(ShmooAlgorithmName::Scan,         algorithms[0]);
  CHECK_EQUAL(ShmooAlgorithmName::Linear,       algorithms[1]);
  CHECK_EQUAL(ShmooAlgorithmName::Binary,       algorithms[2]);
  CHECK_EQUAL(ShmooAlgorithmName::BinLin,       algorithms[3]);
  CHECK_EQUAL(ShmooAlgorithmName::LinLin,       algorithms[4]);
  CHECK_EQUAL(ShmooAlgorithmName::SerialLinear, algorithms[5]);
  CHECK_EQUAL(ShmooAlgorithmName::SerialBinary, algorithms[6]);
  CHECK_EQUAL(ShmooAlgorithmName::SerialBinLin, algorithms[7]);
  CHECK_EQUAL(ShmooAlgorithmName::SerialLinLin, algorithms[8]);
}

//-----------------------------------------------------------------------------
TEST(Set)
{
  Shmoo shmoo("Shmoo1"); CHECK(shmoo.Valid());

  shmoo.SetTitle("New Title 1");
  CHECK_EQUAL("New Title 1",  shmoo.GetTitle());

  shmoo.SetComment("New Comment");
  CHECK_EQUAL("New Comment",  shmoo.GetComment());

  shmoo.SetAxis(0, "Axis2"); // change axis
  CHECK_EQUAL("Axis2",        shmoo.GetAxis(0));
  shmoo.SetAxis(0, "Axis1"); // change back for transition test

  shmoo.SetExecType(SHMOO_CALLBACK);
  CHECK_EQUAL(SHMOO_CALLBACK, shmoo.GetExecType());

  shmoo.SetTestGroup("Continuity");
  CHECK_EQUAL("Continuity",   shmoo.GetTestGroup());

  shmoo.SetShmooByPin(false);
  CHECK_EQUAL(false,          shmoo.GetShmooByPin());

  shmoo.SetAlgorithm("Algorithm2");
  CHECK_EQUAL("Algorithm2",   shmoo.GetAlgorithm());

  shmoo.SetFormatter("Formatter2");
  CHECK_EQUAL("Formatter2",   shmoo.GetFormatter());

  ShmooData &data = const_cast<ShmooData &>(shmoo.GetData());
  data.Setup(shmoo);
  CHECK_EQUAL(UTL::ActiveSites, data.GetSitesList());
  CHECK_EQUAL(2, data.GetNumberOfAxes());

  shmoo.Restore();
}

//-----------------------------------------------------------------------------
TEST(Transition)
{
  Shmoo shmoo("Shmoo1"); CHECK(shmoo.Valid());
  ShmooData &data = const_cast<ShmooData &>(shmoo.GetData());

  // to setup ExprVariance Function which is done in Shmoo Execute
  BaseSymbol *axis = TR_FindSymbol("Axis1"); CHECK(axis);
  static_cast<EVO_Axis *>(axis)->Setup();

  // add a transition
  int x = 2;
  data.AddTransition(UTL::SITE_1, x);
  data.AddTransition(UTL::SITE_2, x);
  data.AddTransition(UTL::SITE_3, x);

  // build expected values
  UTL::UnsignedM num(1);      num[UTL::SITE_4]   = 0;
  UTL::UnsignedM coord(x);    coord[UTL::SITE_4] = 0;
  UTL::FloatM    value("3V"); value[UTL::SITE_4] = UTL::FloatS("1V");

  // to check transition coord & value
  CHECK_EQUAL(num,   shmoo.GetNumberOfTransitions());
  CHECK_EQUAL(coord, shmoo.GetTransitionCoordinate());
  CHECK_EQUAL(value, shmoo.GetTransitionValue());

  // cleanup ShmooData
  shmoo.Cleanup();
  CHECK_EQUAL(0, data.GetNumberOfAxes());
}

//-----------------------------------------------------------------------------
TEST(Constructors)
{
  const char   *name = "Shmoo1";
  const StringS sname(name);

  Shmoo  o1;
  Shmoo  o2(name);
  Shmoo  o3(sname);
  Object obj(name);
  o1 = o2;

  CHECK(o1.Valid());
  CHECK(o2.Valid());
  CHECK(o3.Valid());

  CHECK_EQUAL(o1, o2);
  o1 = obj;
  CHECK_EQUAL(o1, obj);

  Shmoo o4(Shmoo::Find(name));
  Shmoo o5(Shmoo::Find(sname));

  CHECK_EQUAL(o4, o2);
  CHECK_EQUAL(o5, o2);

  Shmoo o6(UTL_VOID);
  CHECK(!o6.Valid());

  Shmoo o7 = Shmoo::Create("NewShmoo");
  CHECK(o7.Valid());
  Shmoo o8(Shmoo::Create(StringS("NewShmoo2")));
  CHECK(o8.Valid());

  // check the default is returned when not defined
  CHECK_EQUAL(ShmooAlgorithmName::Scan, o7.GetAlgorithm());
  CHECK_EQUAL("ASCII_STDOUT",           o7.GetFormatter());
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  Object obj;
  Shmoo  shmoo;

  Shmoo s1(obj); // pass in object is local
  shmoo = obj;   // object is local

  // object not found & no object
  shmoo.SetTitle("title");
  CHECK_EQUAL(UTL_VOID, shmoo.GetAxis(0));
  CHECK_EQUAL(UTL_VOID, shmoo.GetTransitionValue());
  CHECK_EQUAL(UTL_VOID, shmoo.GetTransitionCoordinate());
  CHECK_EQUAL(UTL_VOID, shmoo.GetNumberOfTransitions());

  shmoo = Shmoo::Find("Shmoo1"); CHECK(shmoo.Valid());
  shmoo.SetAxis(3, Axis());                // invalid parameter AxisObj
  CHECK_EQUAL(UTL_VOID, shmoo.GetAxis(3)); // invalid parameter Index
  shmoo.SetExecType(UTL_VOID);             // invalid parameter Mode

  // to prevent valgrind memory leakage
  BaseSymbol *symb = TR_FindSymbol("Shmoo1"); symb->Destruct();
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("shmootest.uno")
