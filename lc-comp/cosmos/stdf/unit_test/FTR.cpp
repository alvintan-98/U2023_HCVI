/*
 * FTR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(FTR)

BOOST_AUTO_TEST_CASE(FTR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "FTR_Basic.std" : "");

    FTR_struct wRec;

    _u4 TEST_NUM = 25;
    _u1 HEAD_NUM = 130;
    _u1 SITE_NUM = 64;
    _b1 TEST_FLG = 0;
    _cbitset OPT_FLAG;
    OPT_FLAG.set(6);
    OPT_FLAG.set(7);
    _u4 CYCL_CNT = 5;
    _u4 REL_VADR = 1;
    _u4 REPT_CNT = 2;
    _u4 NUM_FAIL = 3;
    _i4 XFAIL_AD = 4;
    _i4 YFAIL_AD = 5;
    _i2 VECT_OFF = 6;
    _u2 RTN_ICNT = 3;
    _u2 PGM_ICNT = 5;
    _kxu2 RTN_INDX = boost::assign::list_of(4)(5)(6);
    std::vector<_n1> rtn_stat_vec(2), pgm_stat_vec(3);
    rtn_stat_vec[0].first = 5;
    rtn_stat_vec[0].second = 4;
    rtn_stat_vec[1].first = 3;
    rtn_stat_vec[1].second = 0;

    pgm_stat_vec[0].first = 7;
    pgm_stat_vec[0].second = 5;
    pgm_stat_vec[1].first = 6;
    pgm_stat_vec[1].second = 4;
    pgm_stat_vec[2].first = 3;
    pgm_stat_vec[2].second = 0;

    _kxn1 RTN_STAT = rtn_stat_vec;
    _kxu2 PGM_INDX = boost::assign::list_of(1)(2)(3)(4)(5);
    _kxn1 PGM_STAT = pgm_stat_vec;

    _dn FAIL_PIN(10);
    FAIL_PIN.set(3);
    FAIL_PIN.set(5);
    FAIL_PIN.set(7);
    FAIL_PIN.set(9);

    _cn VECT_NAM = "Vector name";
    _cn TIME_SET = "Time set";
    _cn OP_CODE = "Op code";
    _cn TEST_TXT = "Test text";
    _cn ALARM_ID = "Alarm id";
    _cn PROG_TXT = "Prog text";
    _cn RSLT_TXT = "Result text";
    _u1 PATG_NUM = 125;

    _dn SPIN_MAP(6);
    SPIN_MAP.set(2);
    SPIN_MAP.set(5);

    wRec.TEST_NUM = TEST_NUM;
    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.TEST_FLG = TEST_FLG;
    wRec.OPT_FLAG = OPT_FLAG;
    wRec.CYCL_CNT = CYCL_CNT;
    wRec.REL_VADR = REL_VADR;
    wRec.REPT_CNT = REPT_CNT;
    wRec.NUM_FAIL = NUM_FAIL;
    wRec.XFAIL_AD = XFAIL_AD;
    wRec.YFAIL_AD = YFAIL_AD;
    wRec.VECT_OFF = VECT_OFF;
    wRec.RTN_ICNT = RTN_ICNT;
    wRec.PGM_ICNT = PGM_ICNT;
    wRec.RTN_INDX = RTN_INDX;
    wRec.RTN_STAT = RTN_STAT;
    wRec.PGM_INDX = PGM_INDX;
    wRec.PGM_STAT = PGM_STAT;
    wRec.FAIL_PIN = FAIL_PIN;
    wRec.VECT_NAM = VECT_NAM;
    wRec.TIME_SET = TIME_SET;
    wRec.OP_CODE = OP_CODE;
    wRec.TEST_TXT = TEST_TXT;
    wRec.ALARM_ID = ALARM_ID;
    wRec.PROG_TXT = PROG_TXT;
    wRec.RSLT_TXT = RSLT_TXT;
    wRec.PATG_NUM = PATG_NUM;
    wRec.SPIN_MAP = SPIN_MAP;

    FTR_struct wRec2 = wRec;
    wRec2.TEST_NUM = TEST_NUM+1;
    wRec2.PATG_NUM = 255;
    wRec2.SPIN_MAP.resize(0);

    wr.Flush();
    size_t len1 = wr.stream().str().size();
    wr.Write(wRec);
    wr.Flush();
    size_t len2 = wr.stream().str().size();
    wr.Write(wRec);
    wr.Flush();
    size_t len3 = wr.stream().str().size();

    size_t rec1len = len2 - len1;
    size_t rec2len = len3 - len2;

    wr.Write(wRec2);
    wr.Flush();
    size_t len4 = wr.stream().str().size();
    wr.Write(wRec2);
    wr.Flush();
    size_t len5 = wr.stream().str().size();

    size_t rec3len = len4 - len3;
    size_t rec4len = len5 - len4;

    BOOST_REQUIRE(rec3len < rec1len);

    BOOST_REQUIRE_EQUAL(rec4len, rec3len);
    BOOST_REQUIRE_EQUAL(rec2len, rec1len);

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    record_ptr_type rec_ptr2 = wr.NextRecord();
    record_ptr_type rec_ptr3 = wr.NextRecord();
    record_ptr_type rec_ptr4 = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    FTR_struct & rRec = rec_ptr->Get<FTR_struct>();
    FTR_struct & rRec2 = rec_ptr2->Get<FTR_struct>();

    // PATG_NUM testers:
    FTR_struct & rRec3 = rec_ptr3->Get<FTR_struct>();
    FTR_struct & rRec4 = rec_ptr4->Get<FTR_struct>();

    BOOST_REQUIRE(TEST_NUM == rRec.TEST_NUM);
    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(TEST_FLG == rRec.TEST_FLG);
    BOOST_REQUIRE(OPT_FLAG == rRec.OPT_FLAG);
    BOOST_REQUIRE(CYCL_CNT == rRec.CYCL_CNT);
    BOOST_REQUIRE(REL_VADR == rRec.REL_VADR);
    BOOST_REQUIRE(REPT_CNT == rRec.REPT_CNT);
    BOOST_REQUIRE(NUM_FAIL == rRec.NUM_FAIL);
    BOOST_REQUIRE(XFAIL_AD == rRec.XFAIL_AD);
    BOOST_REQUIRE(YFAIL_AD == rRec.YFAIL_AD);
    BOOST_REQUIRE(VECT_OFF == rRec.VECT_OFF);
    BOOST_REQUIRE(RTN_ICNT == rRec.RTN_ICNT);
    BOOST_REQUIRE(PGM_ICNT == rRec.PGM_ICNT);
    BOOST_REQUIRE(RTN_INDX == rRec.RTN_INDX);
    BOOST_REQUIRE(RTN_STAT == rRec.RTN_STAT);
    BOOST_REQUIRE(PGM_INDX == rRec.PGM_INDX);
    BOOST_REQUIRE(PGM_STAT == rRec.PGM_STAT);
    BOOST_REQUIRE(FAIL_PIN == rRec.FAIL_PIN);
    BOOST_REQUIRE(VECT_NAM == rRec.VECT_NAM);
    BOOST_REQUIRE(TIME_SET == rRec.TIME_SET);
    BOOST_REQUIRE(OP_CODE == rRec.OP_CODE);
    BOOST_REQUIRE(TEST_TXT == rRec.TEST_TXT);
    BOOST_REQUIRE(ALARM_ID == rRec.ALARM_ID);
    BOOST_REQUIRE(PROG_TXT == rRec.PROG_TXT);
    BOOST_REQUIRE(RSLT_TXT == rRec.RSLT_TXT);
    BOOST_REQUIRE(PATG_NUM == rRec.PATG_NUM);
    BOOST_REQUIRE(SPIN_MAP == rRec.SPIN_MAP);


    BOOST_REQUIRE(TEST_NUM == rRec2.TEST_NUM);
    BOOST_REQUIRE(HEAD_NUM == rRec2.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec2.SITE_NUM);
    BOOST_REQUIRE(TEST_FLG == rRec2.TEST_FLG);
    BOOST_REQUIRE(OPT_FLAG == rRec2.OPT_FLAG);
    BOOST_REQUIRE(CYCL_CNT == rRec2.CYCL_CNT);
    BOOST_REQUIRE(REL_VADR == rRec2.REL_VADR);
    BOOST_REQUIRE(REPT_CNT == rRec2.REPT_CNT);
    BOOST_REQUIRE(NUM_FAIL == rRec2.NUM_FAIL);
    BOOST_REQUIRE(XFAIL_AD == rRec2.XFAIL_AD);
    BOOST_REQUIRE(YFAIL_AD == rRec2.YFAIL_AD);
    BOOST_REQUIRE(VECT_OFF == rRec2.VECT_OFF);
    BOOST_REQUIRE(RTN_ICNT == rRec2.RTN_ICNT);
    BOOST_REQUIRE(PGM_ICNT == rRec2.PGM_ICNT);
    BOOST_REQUIRE(RTN_INDX == rRec2.RTN_INDX);
    BOOST_REQUIRE(RTN_STAT == rRec2.RTN_STAT);
    BOOST_REQUIRE(PGM_INDX == rRec2.PGM_INDX);
    BOOST_REQUIRE(PGM_STAT == rRec2.PGM_STAT);
    BOOST_REQUIRE(FAIL_PIN == rRec2.FAIL_PIN);
    BOOST_REQUIRE(VECT_NAM == rRec2.VECT_NAM);
    BOOST_REQUIRE(TIME_SET == rRec2.TIME_SET);
    BOOST_REQUIRE(OP_CODE == rRec2.OP_CODE);
    BOOST_REQUIRE(TEST_TXT == rRec2.TEST_TXT);
    BOOST_REQUIRE(ALARM_ID == rRec2.ALARM_ID);
    BOOST_REQUIRE(PROG_TXT == rRec2.PROG_TXT);
    BOOST_REQUIRE(RSLT_TXT == rRec2.RSLT_TXT);
    BOOST_REQUIRE(PATG_NUM == rRec2.PATG_NUM);
    BOOST_REQUIRE(SPIN_MAP == rRec2.SPIN_MAP);

    BOOST_REQUIRE(rRec3.PATG_NUM == 255);
    BOOST_REQUIRE(rRec4.PATG_NUM == 255);

}

BOOST_AUTO_TEST_SUITE_END()
