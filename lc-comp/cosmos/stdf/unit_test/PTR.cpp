/*
 * PTR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PTR)

BOOST_AUTO_TEST_CASE(PTR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PTR_Basic.std" : "");

    PTR_struct wRec;

    _u4 TEST_NUM = 32;
    _u1 HEAD_NUM = 12;
    _u1 SITE_NUM = 46;
    _b1 TEST_FLG = 5;
    _b1 PARM_FLG = 8;
    _r4 RESULT = 123;
    _cn TEST_TXT = "Test text";
    _cn ALARM_ID = "Alarm id";
    _cbitset OPT_FLAG;
    OPT_FLAG.set(1);
    _i1 RES_SCAL = 3;
    _i1 LLM_SCAL = 2;
    _i1 HLM_SCAL = 1;
    _r4 LO_LIMIT = 10;
    _r4 HI_LIMIT = 100;
    _cn UNITS = "S";
    _cn C_RESFMT = "Ref fmt";
    _cn C_LLMFMT = "Llm fmt";
    _cn C_HLMFMT = "Hlm fmt";
    _r4 LO_SPEC = 15;
    _r4 HI_SPEC = 30;

    wRec.TEST_NUM = TEST_NUM;
    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.TEST_FLG = TEST_FLG;
    wRec.PARM_FLG = PARM_FLG;
    wRec.RESULT = RESULT;
    wRec.TEST_TXT = TEST_TXT;
    wRec.ALARM_ID = ALARM_ID;
    wRec.OPT_FLAG = OPT_FLAG;
    wRec.RES_SCAL = RES_SCAL;
    wRec.LLM_SCAL = LLM_SCAL;
    wRec.HLM_SCAL = HLM_SCAL;
    wRec.LO_LIMIT = LO_LIMIT;
    wRec.HI_LIMIT = HI_LIMIT;
    wRec.UNITS = UNITS;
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

    // Second PTR record should be smaller.
    BOOST_REQUIRE(rec2len < rec1len);

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    record_ptr_type rec_ptr2 = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PTR_struct & rRec = rec_ptr->Get<PTR_struct>();
    PTR_struct & rRec2 = rec_ptr2->Get<PTR_struct>();

    BOOST_REQUIRE(TEST_NUM == rRec.TEST_NUM);
    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(TEST_FLG == rRec.TEST_FLG);
    BOOST_REQUIRE(PARM_FLG == rRec.PARM_FLG);
    BOOST_REQUIRE(RESULT == rRec.RESULT);
    BOOST_REQUIRE(TEST_TXT == rRec.TEST_TXT);
    BOOST_REQUIRE(ALARM_ID == rRec.ALARM_ID);
    BOOST_REQUIRE(OPT_FLAG == rRec.OPT_FLAG);
    BOOST_REQUIRE(RES_SCAL == rRec.RES_SCAL);
    BOOST_REQUIRE(LLM_SCAL == rRec.LLM_SCAL);
    BOOST_REQUIRE(HLM_SCAL == rRec.HLM_SCAL);
    BOOST_REQUIRE(LO_LIMIT == rRec.LO_LIMIT);
    BOOST_REQUIRE(HI_LIMIT == rRec.HI_LIMIT);
    BOOST_REQUIRE(UNITS == rRec.UNITS);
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
    BOOST_REQUIRE(RESULT == rRec2.RESULT);
    BOOST_REQUIRE(TEST_TXT == rRec2.TEST_TXT);
    BOOST_REQUIRE(ALARM_ID == rRec2.ALARM_ID);
    BOOST_REQUIRE(OPT_FLAG == rRec2.OPT_FLAG);
    BOOST_REQUIRE(RES_SCAL == rRec2.RES_SCAL);
    BOOST_REQUIRE(LLM_SCAL == rRec2.LLM_SCAL);
    BOOST_REQUIRE(HLM_SCAL == rRec2.HLM_SCAL);
    BOOST_REQUIRE(LO_LIMIT == rRec2.LO_LIMIT);
    BOOST_REQUIRE(HI_LIMIT == rRec2.HI_LIMIT);
    BOOST_REQUIRE(UNITS == rRec2.UNITS);
    BOOST_REQUIRE(C_RESFMT == rRec2.C_RESFMT);
    BOOST_REQUIRE(C_LLMFMT == rRec2.C_LLMFMT);
    BOOST_REQUIRE(C_HLMFMT == rRec2.C_HLMFMT);
    BOOST_REQUIRE(LO_SPEC == rRec2.LO_SPEC);
    BOOST_REQUIRE(HI_SPEC == rRec2.HI_SPEC);

}

BOOST_AUTO_TEST_SUITE_END()
