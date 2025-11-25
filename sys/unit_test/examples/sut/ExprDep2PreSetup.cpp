//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ExprDep2PreSetup.cpp
// Created: Sep 04, 2007
// Description:
//   Same as ExprDependents2.cpp with the addition of a PreSetup function
//

// header file for the unit test framework
#include <unit_test/LtxSutMacros.h>

// header files for the object being tested

// header file for support object used in the tests
#include "EVO_Spec.hxx"
#include "EVO_Parameter.hxx"
#include "EVO_Mask.hxx"


TEST(ExprDependentsUsingSpecObject)
{
    EVO_Spec *spec = (EVO_Spec *)TR_FindSymbol("expr_spec",EV_SPEC);
    EVO_Parameter *param0 = (EVO_Parameter *)TR_FindSymbol("Param0",EV_PARAM);
    EVO_Parameter *param1 = (EVO_Parameter *)TR_FindSymbol("Param1",EV_PARAM);
    EVO_Parameter *param2 = (EVO_Parameter *)TR_FindSymbol("Param2",EV_PARAM);
    CHECK(spec != NULL);
    CHECK(param0 != NULL);
    CHECK(param1 != NULL);
    CHECK(param2 != NULL);

    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 1.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 2.0);

    /* Change Param0, Param1 should always be 2X */
    param0 -> GetExpr(0) -> Change ("3V");
    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 3.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 6.0);

    param0 -> GetExpr(0) -> Change ("10V");
    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 10.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 20.0);

    param0 -> GetExpr(0) -> Change ("-2V");
    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == -2.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == -4.0);

    param0 -> GetExpr(0) -> Change ("1V");
    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 1.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 2.0);

    /* 5xParam1, and Param1 is 2xParam0, so Param2 is 10xParam0 */
    param2 -> AllocExpr(0) -> Change ("5 * Param1");
    param2 -> SetMask(0);

    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 1.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 2.0);
    CHECK (param2 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 10.0);

    /* Change Param0, Param1 should be 2X and Param2 should be 10X */
    param0 -> GetExpr(0) -> Change ("2V");
    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 2.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 4.0);
    CHECK (param2 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 20.0);

    spec -> GetParameter(0) -> GetExpr(0) -> Change ("3V");
    CHECK (param0 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 3.0);
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 6.0);
    CHECK (param2 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 30.0);

    spec->Destruct();
};


TEST(AdapterBoard)
{
  // I'm merely testing loading of multiple evo files
  // So just make sure at least one of the adapter boards is there
  Loadboard *ab = (Loadboard *)TR_FindSymbol("HF_Site_1_CPS", EV_LOADBOARD);
  CHECK(ab != NULL);
}


bool MySetupFunction()
{
  printf("This is my setup function. This should print BEFORE 'Loading...'\n");

  return true;
}


const char *myObjectFiles[] = { "ExprSpec.uno", "AdapterBoard.uno", NULL };

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP(myObjectFiles, MySetupFunction);

