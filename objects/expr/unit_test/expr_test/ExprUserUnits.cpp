//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
#include <unit_test/LtxSutMacros.h>
#include <TestProg.hxx>

//-----------------------------------------------------------------------------
TEST(Unit)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  prog->AddUserDefinedUnit("VHz");
  prog->AddUserDefinedUnit("MOO");
  prog->AddUserDefinedUnit("Foo");

  Expr *expr = new(BASE_SHMINFO) Expr;
  expr->Change("5VHz");
  CHECK_EQUAL("5VHz",  expr->GetValue(USER_FORMAT));
  CHECK_EQUAL("5",     expr->GetValue(NATURAL_FORMAT));

  expr->Change("5MOO");
  CHECK_EQUAL("5MOO",  expr->GetValue(USER_FORMAT));
  CHECK_EQUAL("5",     expr->GetValue(NATURAL_FORMAT));

  expr->Change("2.0000000000000000e+01Foo");
  CHECK_EQUAL("20Foo", expr->GetValue(USER_FORMAT));
  CHECK_EQUAL("20",    expr->GetValue(NATURAL_FORMAT));
}

//-----------------------------------------------------------------------------
TEST(Propagate)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *exprA = prog->CreateGlobalExpr(BASE_SHMINFO, "A");  // evTP.A
  Expr *exprB = prog->CreateGlobalExpr(BASE_SHMINFO, "B");
  Expr *exprC = prog->CreateGlobalExpr(BASE_SHMINFO, "C");

  const char *val = "5MOO";
  exprA->Change(val);
  exprC->Change("evTP.B");
  exprB->Change("evTP.A");

  CHECK_EQUAL(val, exprA->GetValue(USER_FORMAT));
  CHECK_EQUAL(val, exprB->GetValue(USER_FORMAT));
  CHECK_EQUAL(val, exprC->GetValue(USER_FORMAT));

  CHECK_EQUAL(val,      exprA->GetString());
  CHECK_EQUAL("evTP.A", exprB->GetString());
  CHECK_EQUAL("evTP.B", exprC->GetString());

  // override system unit 'V'
  prog->AddUserDefinedUnit("V", 0.001);
  exprB->Change("10V");
  CHECK_EQUAL("10V",                                    exprB->GetValue(USER_FORMAT));
  CHECK_EQUAL("0.01",                                   exprB->GetValue(NATURAL_FORMAT));

  prog->AddUserDefinedUnit("FOO", 100);
  exprB->Change("10FOO");
  CHECK_EQUAL("10FOO",                                  exprB->GetValue(USER_FORMAT));
  CHECK_EQUAL("1000",                                   exprB->GetValue(NATURAL_FORMAT));
}

//-----------------------------------------------------------------------------
TEST(OverrideSystemUnits)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  Expr *expr = new(BASE_SHMINFO) Expr;
  expr->Change("3mV");
  CHECK_EQUAL("3mV", expr->GetValue(USER_FORMAT));
  CHECK_EQUAL(0.003, expr->GetValue());

  // override system unit 'mV': this should trigger reparse of all expressions
  prog->AddUserDefinedUnit("mV", 1000);

  CHECK_EQUAL("3mV", expr->GetValue(USER_FORMAT));
  CHECK_EQUAL(3000,  expr->GetValue());

  expr->Change("3mV + 1"); // SCALAR + SCALAR
  CHECK_EQUAL("3001", expr->GetValue(USER_FORMAT));
  CHECK_EQUAL(3001,   expr->GetValue());

  expr->Change("3mV + 10V");   // SCALAR + SCALAR
  CHECK_EQUAL("3000.01", expr->GetValue(USER_FORMAT));

  expr->Change("3mV - 1mV");   // SCALAR - SCALAR
  CHECK_EQUAL("2000", expr->GetValue(USER_FORMAT));

  expr->Change("2mA * 3mV");   // A * SCALAR
  CHECK_EQUAL("6A", expr->GetValue(USER_FORMAT));

  expr->Change("20dB / 2MOO"); // dB / SCALAR
  CHECK_EQUAL("10dB", expr->GetValue(USER_FORMAT));

  expr->Change("3MOO / 20dB"); // SCALAR / dB
  CHECK_EQUAL("0.15/dB", expr->GetValue(USER_FORMAT));

  expr->Change("3mV / 20A");   // SCALAR / A
  CHECK_EQUAL("150s/Q", expr->GetValue(USER_FORMAT));

  // override system unit 's/Q'
  // this shows the seemingly same USER_FORMAT can return different values due to the
  // current implementation supporting the user unit only when a single token is used.
  // in the 1st case the unit is not considered as an user unit because it's generated
  // by a complex expression "3mV / 20A". the 2nd case is treated as an user unit
  // applying the scale because it's a single token "150s/Q".
  prog->AddUserDefinedUnit("s/Q", 0.1);
  CHECK_EQUAL("150s/Q", expr->GetValue(USER_FORMAT));
  CHECK_EQUAL(150,      expr->GetValue());
  expr->Change("150s/Q");
  CHECK_EQUAL("150s/Q", expr->GetValue(USER_FORMAT));
  CHECK_EQUAL(15,       expr->GetValue());

  // parse errors for mismatching units
  expr->Change("5V + 1A");  // SCALAR + A
  expr->Change("1uV - 5V"); // V - SCALAR
}

//-----------------------------------------------------------------------------
TEST(Slash)
{
  EV_TestProg *prog = EV_GetTestProgPtr(0);
  prog->AddUserDefinedUnit("cDE/F");
  Expr *expr = new(BASE_SHMINFO) Expr;

  // check accepted as a user unit
  expr->Change("5cDE/F");
  CHECK_EQUAL("5cDE/F", expr->GetValue(USER_FORMAT));

  // to check if a space is added before '/' when it's not defined unit
  // the expects error messages show added space
  expr->Change("3dB/VTT");  // "3dB /VTT"
  expr->Change("5cDE/FTT"); // "5cDE /FTT"
}

//-----------------------------------------------------------------------------
SIMPLE_RUN_ALL()
