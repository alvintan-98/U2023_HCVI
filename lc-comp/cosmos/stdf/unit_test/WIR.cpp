/*
 * WIR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(WIR)

BOOST_AUTO_TEST_CASE(WIR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "WIR_Basic.std" : "");

    WIR_struct wRec;

    _u1 HEAD_NUM = 34;
    _u1 SITE_GRP = 8;
    _u4 START_T = 12345;
    _cn WAFER_ID = "Wafer text";

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_GRP = SITE_GRP;
    wRec.START_T = START_T;
    wRec.WAFER_ID = WAFER_ID;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    WIR_struct & rRec = rec_ptr->Get<WIR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_GRP == rRec.SITE_GRP);
    BOOST_REQUIRE(START_T == rRec.START_T);
    BOOST_REQUIRE(WAFER_ID == rRec.WAFER_ID);

}

BOOST_AUTO_TEST_SUITE_END()
