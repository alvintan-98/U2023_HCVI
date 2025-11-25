
/***************************************************************************
 *  Description: Unit test example that tests expression dependents.
 *               This is the same basic content as ExprDependents1
 *               But I broke it up into two tests, added a suite, 
 *               and added a fixture.
 *  Created: Diana Snitily, 5/29/07
 *
 ***************************************************************************/

// header file for the unit test framework
#include <unit_test/LtxSutMacros.h>

// header files for the object being tested
#include <expr.hxx>


struct ExprTestData {

  enum WhichFunction {
    NO_FUNC, ADD_DEP, REM_DEP, MARK_DEP, UPDATE_DEP
  };
  WhichFunction which;
  Expr *exprArg;
  ExprStatusType statusArg;

  ExprTestData() : which(NO_FUNC), exprArg(NULL) {}

  void AddDep(Expr *testExpr, Expr *argExpr)
  { which = ADD_DEP; exprArg = argExpr; testExpr->Test(); }

  void RemDep(Expr *testExpr, Expr *argExpr)
  { which = REM_DEP; exprArg = argExpr; testExpr->Test(); }

  void MarkDep(Expr *testExpr, ExprStatusType stat)
  { which = MARK_DEP; statusArg = stat; testExpr->Test(); }

  void UpdateDep(Expr *testExpr)
  { which = UPDATE_DEP; testExpr->Test(); }
};
static ExprTestData exprTestData;

// this is one way to get around the private problem
// maybe not the best but works for now
void Expr::Test() 
{
  switch(exprTestData.which) {
  case ExprTestData::ADD_DEP:
    if (exprTestData.exprArg != NULL) 
      AddDependent(*exprTestData.exprArg);
    break;
  case ExprTestData::REM_DEP:
    if (exprTestData.exprArg != NULL) 
      RemoveDependent(*exprTestData.exprArg);
    break;
  case ExprTestData::MARK_DEP:
    MarkDependents(exprTestData.statusArg);
    break;
  case ExprTestData::UPDATE_DEP:
    UpdateDependents();
    break;
  default:
    break;
  }

}


struct ExprForMyTests 
{
  // this data needs to be public if you want the tests to be able to access it directly
  Expr *ep1;
  Expr *ep2;
  Expr *ep3;

  ExprForMyTests() {
    ep1 = new(BASE_SHMINFO) Expr ();
    ep2 = new(BASE_SHMINFO) Expr ();
    ep3 = new(BASE_SHMINFO) Expr ();
  }
  ~ExprForMyTests() {
    delete ep1;
    delete ep2;
    delete ep3;
  }
};



SUITE(ExprDependentsTests) {

  TEST_FIXTURE(ExprForMyTests, ExprDependentsDirectly)
  {
    /* This TEST tests the dependents methods by calling them directly. */

    ep1 -> Change ("11");
    ep2 -> Change ("12");

    CHECK (ep1 -> GetStatusFlag() == 0);
    CHECK (ep2 -> GetStatusFlag() == 0);
    CHECK ((ep3 -> GetStatusFlag() & NEEDS_EVAL + NEEDS_PARSE) == (NEEDS_EVAL + NEEDS_PARSE) );

    /* make ep2 is a dependent of ep1 */
    exprTestData.AddDep(ep1, ep2);

    CHECK (ep1 -> GetStatusFlag() == 0);
    CHECK (ep2 -> GetStatusFlag() == 0);

    exprTestData.MarkDep(ep1, NEEDS_EVAL);/* Should mark ep2 */
    CHECK (ep2 -> GetStatusFlag() == NEEDS_EVAL);
    CHECK (ep1 -> GetStatusFlag() == 0);

    exprTestData.UpdateDep(ep1);/* Should re-evaluate ep2 */
    CHECK (ep1 -> GetStatusFlag() == 0);
    CHECK (ep2 -> GetStatusFlag() == 0);

    exprTestData.RemDep(ep1, ep2);

    CHECK (ep2 -> GetStatusFlag() == 0);
    exprTestData.MarkDep(ep1, NEEDS_EVAL);/* Should not mark ep2 */
    CHECK (ep2 -> GetStatusFlag() == 0);



    /* make ep2 a dependent on ep3 */
    exprTestData.AddDep(ep3, ep2);

    /* make ep1 a dependent on ep2 (and indirectly on ep3) */
    exprTestData.AddDep(ep2, ep1);

 
    ep3 -> Change ("1000");	       /* Should mark ep2 and ep1 then update them */
    CHECK (ep1 -> GetStatusFlag() == 0);
    CHECK (ep2 -> GetStatusFlag() == 0);
    CHECK (ep3 -> GetStatusFlag() == 0);

    exprTestData.MarkDep(ep3, NEEDS_EVAL);/* Should mark ep2 and ep1 */
    CHECK (ep1 -> GetStatusFlag() == NEEDS_EVAL);
    CHECK (ep2 -> GetStatusFlag() == NEEDS_EVAL);
    CHECK (ep3 -> GetStatusFlag() == 0);

    exprTestData.UpdateDep(ep3);  /* Should re-evaluate ep2 and ep1 */
    CHECK (ep1 -> GetStatusFlag() == 0);
    CHECK (ep2 -> GetStatusFlag() == 0);
    CHECK (ep3 -> GetStatusFlag() == 0);
    exprTestData.RemDep(ep3, ep2);
    exprTestData.RemDep(ep2, ep1);

  } // end ExprDependentsDirectly


  TEST_FIXTURE(ExprForMyTests, ExprCircularDependents)
  {
    ep1 -> Change ("11");
    ep2 -> Change ("12");
    ep3 -> Change ("1000");

    /* Circular dependency */
    exprTestData.AddDep(ep1, ep2);
    exprTestData.AddDep(ep2, ep3);
    exprTestData.AddDep(ep3, ep1);
    CHECK (ep1 -> GetStatusFlag() == 0);
    CHECK (ep2 -> GetStatusFlag() == 0);
    CHECK (ep3 -> GetStatusFlag() == 0);
    exprTestData.MarkDep(ep3, NEEDS_EVAL);/* Should mark ep2 and ep1 but not go into an infinite loop */
    CHECK (ep1 -> GetStatusFlag() == NEEDS_EVAL);
    CHECK (ep2 -> GetStatusFlag() == NEEDS_EVAL);
    CHECK (ep3 -> GetStatusFlag() == NEEDS_EVAL);


    exprTestData.RemDep(ep1, ep2);
    exprTestData.RemDep(ep2, ep3);
    exprTestData.RemDep(ep3, ep1);
  } // end ExprCircularDependents


} // end Suite


bool MySetupFunction()
{
  printf("This is my setup function...\n");

  return true;
}



SIMPLE_RUN_ALL_WITH_SETUP(MySetupFunction);
