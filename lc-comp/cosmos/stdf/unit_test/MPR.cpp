/*
 * MPR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(MPR)

BOOST_AUTO_TEST_CASE(MPR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "MPR_Basic.std" : "");

    MPR_struct wRec;

    _u4 TEST_NUM = 42;
    _u1 HEAD_NUM = 24;
    _u1 SITE_NUM = 12;
    _b1 TEST_FLG = 6;
    _b1 PARM_FLG = 4;
    _u2 RTN_ICNT = 3;
    _u2 RSLT_CNT = 5;

    _kxn1 RTN_STAT(2);
    RTN_STAT[0].first = 3;
    RTN_STAT[0].second = 5;
    RTN_STAT[1].first = 6;
    RTN_STAT[1].second = 4;

    _kxr4 RTN_RSLT = boost::assign::list_of(1.0)(2.0)(3.0)(4.0)(5.0);

    _cn TEST_TXT = "Test text";
    _cn ALARM_ID = "Alarm id";
    _cbitset OPT_FLAG;
    _i1 RES_SCAL = 1;
    _i1 LLM_SCAL = 2;
    _i1 HLM_SCAL = 3;
    _r4 LO_LIMIT = -10;
    _r4 HI_LIMIT = 15;
    _r4 START_IN = 5;
    _r4 INCR_IN = 8;
    _kxu2 RTN_INDX = boost::assign::list_of(5)(6)(7);
    _cn UNITS = "V";
    _cn UNITS_IN = "A";
    _cn C_RESFMT = "Res fmt";
    _cn C_LLMFMT = "Llm fmt";
    _cn C_HLMFMT = "Hlm fmt";
    _r4 LO_SPEC = -25;
    _r4 HI_SPEC = 25;

    wRec.TEST_NUM = TEST_NUM;
    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.TEST_FLG = TEST_FLG;
    wRec.PARM_FLG = PARM_FLG;
    wRec.RTN_ICNT = RTN_ICNT;
    wRec.RSLT_CNT = RSLT_CNT;
    wRec.RTN_STAT = RTN_STAT;
    wRec.RTN_RSLT = RTN_RSLT;
    wRec.TEST_TXT = TEST_TXT;
    wRec.ALARM_ID = ALARM_ID;
    wRec.OPT_FLAG = OPT_FLAG;
    wRec.RES_SCAL = RES_SCAL;
    wRec.LLM_SCAL = LLM_SCAL;
    wRec.HLM_SCAL = HLM_SCAL;
    wRec.LO_LIMIT = LO_LIMIT;
    wRec.HI_LIMIT = HI_LIMIT;
    wRec.START_IN = START_IN;
    wRec.INCR_IN = INCR_IN;
    wRec.RTN_INDX = RTN_INDX;
    wRec.UNITS = UNITS;
    wRec.UNITS_IN = UNITS_IN;
    wRec.C_RESFMT = C_RESFMT;
    wRec.C_LLMFMT = C_LLMFMT;
    wRec.C_HLMFMT = C_HLMFMT;
    wRec.LO_SPEC = LO_SPEC;
    wRec.HI_SPEC = HI_SPEC;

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

    // Second MPR record should be smaller.
    BOOST_REQUIRE(rec2len < rec1len);

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    record_ptr_type rec_ptr2 = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    MPR_struct & rRec = rec_ptr->Get<MPR_struct>();
    MPR_struct & rRec2 = rec_ptr2->Get<MPR_struct>();

    BOOST_REQUIRE(TEST_NUM == rRec.TEST_NUM);
    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(TEST_FLG == rRec.TEST_FLG);
    BOOST_REQUIRE(PARM_FLG == rRec.PARM_FLG);
    BOOST_REQUIRE(RTN_ICNT == rRec.RTN_ICNT);
    BOOST_REQUIRE(RSLT_CNT == rRec.RSLT_CNT);
    BOOST_REQUIRE(RTN_STAT == rRec.RTN_STAT);
    BOOST_REQUIRE(RTN_RSLT == rRec.RTN_RSLT);
    BOOST_REQUIRE(TEST_TXT == rRec.TEST_TXT);
    BOOST_REQUIRE(ALARM_ID == rRec.ALARM_ID);
    BOOST_REQUIRE(OPT_FLAG == rRec.OPT_FLAG);
    BOOST_REQUIRE(RES_SCAL == rRec.RES_SCAL);
    BOOST_REQUIRE(LLM_SCAL == rRec.LLM_SCAL);
    BOOST_REQUIRE(HLM_SCAL == rRec.HLM_SCAL);
    BOOST_REQUIRE(LO_LIMIT == rRec.LO_LIMIT);
    BOOST_REQUIRE(HI_LIMIT == rRec.HI_LIMIT);
    BOOST_REQUIRE(START_IN == rRec.START_IN);
    BOOST_REQUIRE(INCR_IN == rRec.INCR_IN);
    BOOST_REQUIRE(RTN_INDX == rRec.RTN_INDX);
    BOOST_REQUIRE(UNITS == rRec.UNITS);
    BOOST_REQUIRE(UNITS_IN == rRec.UNITS_IN);
    BOOST_REQUIRE(C_RESFMT == rRec.C_RESFMT);
    BOOST_REQUIRE(C_LLMFMT == rRec.C_LLMFMT);
    BOOST_REQUIRE(C_HLMFMT == rRec.C_HLMFMT);
    BOOST_REQUIRE(LO_SPEC == rRec.LO_SPEC);
    BOOST_REQUIRE(HI_SPEC == rRec.HI_SPEC);

    BOOST_REQUIRE(TEST_NUM == rRec2.TEST_NUM);
    BOOST_REQUIRE(HEAD_NUM == rRec2.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec2.SITE_NUM);
    BOOST_REQUIRE(TEST_FLG == rRec2.TEST_FLG);
    BOOST_REQUIRE(PARM_FLG == rRec2.PARM_FLG);
    BOOST_REQUIRE(RTN_ICNT == rRec2.RTN_ICNT);
    BOOST_REQUIRE(RSLT_CNT == rRec2.RSLT_CNT);
    BOOST_REQUIRE(RTN_STAT == rRec2.RTN_STAT);
    BOOST_REQUIRE(RTN_RSLT == rRec2.RTN_RSLT);
    BOOST_REQUIRE(TEST_TXT == rRec2.TEST_TXT);
    BOOST_REQUIRE(ALARM_ID == rRec2.ALARM_ID);
    BOOST_REQUIRE(OPT_FLAG == rRec2.OPT_FLAG);
    BOOST_REQUIRE(RES_SCAL == rRec2.RES_SCAL);
    BOOST_REQUIRE(LLM_SCAL == rRec2.LLM_SCAL);
    BOOST_REQUIRE(HLM_SCAL == rRec2.HLM_SCAL);
    BOOST_REQUIRE(LO_LIMIT == rRec2.LO_LIMIT);
    BOOST_REQUIRE(HI_LIMIT == rRec2.HI_LIMIT);
    BOOST_REQUIRE(START_IN == rRec2.START_IN);
    BOOST_REQUIRE(INCR_IN == rRec2.INCR_IN);
    BOOST_REQUIRE(RTN_INDX == rRec2.RTN_INDX);
    BOOST_REQUIRE(UNITS == rRec2.UNITS);
    BOOST_REQUIRE(UNITS_IN == rRec2.UNITS_IN);
    BOOST_REQUIRE(C_RESFMT == rRec2.C_RESFMT);
    BOOST_REQUIRE(C_LLMFMT == rRec2.C_LLMFMT);
    BOOST_REQUIRE(C_HLMFMT == rRec2.C_HLMFMT);
    BOOST_REQUIRE(LO_SPEC == rRec2.LO_SPEC);
    BOOST_REQUIRE(HI_SPEC == rRec2.HI_SPEC);
}

BOOST_AUTO_TEST_SUITE_END()
