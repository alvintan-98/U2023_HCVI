#include "unit_test/BoostTestSut.h"
#include "Unison.h"
BOOST_AUTO_TEST_SUITE(DatalofScale)

BOOST_AUTO_TEST_CASE(DatalogScaleTest)
{
    LimitTable AllLimits = TestProg.GetActiveLimitTable();
    LimitStruct TestLimit = AllLimits.FindLimit("LimitEntry");
    BOOST_TEST(TestLimit.Valid());
    TMResultM Result = TM_NOTEST;
    FloatM1D meas (2,0);
    ArrayOfBasicVar dlog(2);
    dlog[0] = meas;
    dlog[1] = MATH.Sum(meas);
    Result = DLOG.ArrayLS( dlog, TestLimit );
    BOOST_TEST(Result == TM_PASS);
}

BOOST_AUTO_TEST_SUITE_END()

RUN_TESTS_UNO("Prog.una")
