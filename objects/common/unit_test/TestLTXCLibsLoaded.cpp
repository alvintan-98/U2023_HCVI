// diana, 10/2013
// In SPR150136, the unit test framework was updated to load in all the LTXC provided
// Application/Datalog Libraries.  Added this test to make sure that is working

#include <unit_test/LtxSutMacros.h>
#include <symtab.hxx>

TEST(SystemEnumsLib)
{
  Expr tmResult;
  tmResult.Change("TM_RESULT:TM_PASS");
  CHECK_EQUAL(tmResult.GetValue(NATURAL_FORMAT), "TM_RESULT:TM_PASS");
}

TEST(CoreMethodsLib)
{
  UTL_TMFamily *ftest = (UTL_TMFamily *)TR_FindSymbol("LTXC::FuncTest", EV_MID_TM_FAMILY);
  CHECK(ftest);
}

TEST(DatalogMethodsLib)
{
  UTL_DatalogMethod *datalog = (UTL_DatalogMethod*)TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
  CHECK(datalog);
}


SIMPLE_RUN_ALL()
