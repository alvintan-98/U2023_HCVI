/*
 * HBR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(HBR)

BOOST_AUTO_TEST_CASE(HBR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "HBR_Basic.std" : "");

    HBR_struct wRec;

    _u1 HEAD_NUM = 100;
    _u1 SITE_NUM = 60;
    _u2 HBIN_NUM = 12345;
    _u4 HBIN_CNT = 654321;
    _c1 HBIN_PF = 1;
    _cn HBIN_NAM = "Hbin text";

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.HBIN_NUM = HBIN_NUM;
    wRec.HBIN_CNT = HBIN_CNT;
    wRec.HBIN_PF = HBIN_PF;
    wRec.HBIN_NAM = HBIN_NAM;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    HBR_struct & rRec = rec_ptr->Get<HBR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(HBIN_NUM == rRec.HBIN_NUM);
    BOOST_REQUIRE(HBIN_CNT == rRec.HBIN_CNT);
    BOOST_REQUIRE(HBIN_PF == rRec.HBIN_PF);
    BOOST_REQUIRE(HBIN_NAM == rRec.HBIN_NAM);

}

BOOST_AUTO_TEST_SUITE_END()
