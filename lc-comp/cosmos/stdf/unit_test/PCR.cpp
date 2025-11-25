/*
 * PCR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PCR)

BOOST_AUTO_TEST_CASE(PCR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PCR_Basic.std" : "");

    PCR_struct wRec;

    _u1 HEAD_NUM = 3;
    _u1 SITE_NUM = 19;
    _u4 PART_CNT = 11;
    _u4 RTST_CNT = 1;
    _u4 ABRT_CNT = 5;
    _u4 GOOD_CNT = 4;
    _u4 FUNC_CNT = 1;

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.PART_CNT = PART_CNT;
    wRec.RTST_CNT = RTST_CNT;
    wRec.ABRT_CNT = ABRT_CNT;
    wRec.GOOD_CNT = GOOD_CNT;
    wRec.FUNC_CNT = FUNC_CNT;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PCR_struct & rRec = rec_ptr->Get<PCR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(PART_CNT == rRec.PART_CNT);
    BOOST_REQUIRE(RTST_CNT == rRec.RTST_CNT);
    BOOST_REQUIRE(ABRT_CNT == rRec.ABRT_CNT);
    BOOST_REQUIRE(GOOD_CNT == rRec.GOOD_CNT);
    BOOST_REQUIRE(FUNC_CNT == rRec.FUNC_CNT);

}

BOOST_AUTO_TEST_SUITE_END()
