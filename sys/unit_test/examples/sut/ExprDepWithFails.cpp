/***************************************************************************
 *  Description: Unit test example that tests expression dependents by 
 *               using expressions in parameter objects that it creates
 *               by loading in the Spec and it Params via an evo file.
 *  Created: Diana Snitily, 3/14/07
 *
 ***************************************************************************/

// header file for the unit test framework
#include <unit_test/LtxSutMacros.h>

// header files for the object being tested
#include <expr.hxx>

// header file for support object used in the tests
#include <Spec.hxx>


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

    // add a failure using CHECK and CHECK_EQUAL for comparison
    CHECK (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue () == 3.0);
    CHECK_EQUAL (param1 -> GetExpr(EVO_Parameter::SELECTED) -> GetValue (), 3.0);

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



bool MyPreSetupFunction()
{
  printf("This is my pre-setup function. This should print BEFORE 'Loading...'\n");

  return true;
}

bool MyPostSetupFunction()
{
  printf("This is my post-setup function. This should print AFTER 'Loading...'\n");

  return true;
}



LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ExprSpec.uno", MyPreSetupFunction,
                                             MyPostSetupFunction);

