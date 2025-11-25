/*
 * PIR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PIR)

BOOST_AUTO_TEST_CASE(PIR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PIR_Basic.std" : "");

    PIR_struct wRec;

    _u1 HEAD_NUM = 32;
    _u1 SITE_NUM = 24;

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PIR_struct & rRec = rec_ptr->Get<PIR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);

}

BOOST_AUTO_TEST_SUITE_END()
