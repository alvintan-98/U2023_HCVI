/*
 * TSR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(TSR)

BOOST_AUTO_TEST_CASE(TSR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "TSR_Basic.std" : "");

    TSR_struct wRec;

    _u1 HEAD_NUM = 200;
    _u1 SITE_NUM = 33;
    _c1 TEST_TYP = 'P';
    _u4 TEST_NUM = 12345;
    _u4 EXEC_CNT = 30;
    _u4 FAIL_CNT = 20;
    _u4 ALRM_CNT = 10;
    _cn TEST_NAM = "Test name";
    _cn SEQ_NAME = "Sequence name";
    _cn TEST_LBL = "Test label";
    _cbitset OPT_FLAG;
    OPT_FLAG.set(3);
    OPT_FLAG.set(6);
    OPT_FLAG.set(7);
    _r4 TEST_TIM = 15.2;
    _r4 TEST_MIN = 10;
    _r4 TEST_MAX = 20;
    _r4 TST_SUMS = 11.2;
    _r4 TST_SQRS = 12.5;

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.TEST_TYP = TEST_TYP;
    wRec.TEST_NUM = TEST_NUM;
    wRec.EXEC_CNT = EXEC_CNT;
    wRec.FAIL_CNT = FAIL_CNT;
    wRec.ALRM_CNT = ALRM_CNT;
    wRec.TEST_NAM = TEST_NAM;
    wRec.SEQ_NAME = SEQ_NAME;
    wRec.TEST_LBL = TEST_LBL;
    wRec.OPT_FLAG = OPT_FLAG;
    wRec.TEST_TIM = TEST_TIM;
    wRec.TEST_MIN = TEST_MIN;
    wRec.TEST_MAX = TEST_MAX;
    wRec.TST_SUMS = TST_SUMS;
    wRec.TST_SQRS = TST_SQRS;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    TSR_struct & rRec = rec_ptr->Get<TSR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(TEST_TYP == rRec.TEST_TYP);
    BOOST_REQUIRE(TEST_NUM == rRec.TEST_NUM);
    BOOST_REQUIRE(EXEC_CNT == rRec.EXEC_CNT);
    BOOST_REQUIRE(FAIL_CNT == rRec.FAIL_CNT);
    BOOST_REQUIRE(ALRM_CNT == rRec.ALRM_CNT);
    BOOST_REQUIRE(TEST_NAM == rRec.TEST_NAM);
    BOOST_REQUIRE(SEQ_NAME == rRec.SEQ_NAME);
    BOOST_REQUIRE(TEST_LBL == rRec.TEST_LBL);
    BOOST_REQUIRE(OPT_FLAG == rRec.OPT_FLAG);
    BOOST_REQUIRE(TEST_TIM == rRec.TEST_TIM);
    BOOST_REQUIRE(TEST_MIN == rRec.TEST_MIN);
    BOOST_REQUIRE(TEST_MAX == rRec.TEST_MAX);
    BOOST_REQUIRE(TST_SUMS == rRec.TST_SUMS);
    BOOST_REQUIRE(TST_SQRS == rRec.TST_SQRS);

}

BOOST_AUTO_TEST_SUITE_END()
