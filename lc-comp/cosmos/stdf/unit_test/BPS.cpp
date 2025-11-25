/*
 * BPS STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(BPS)

BOOST_AUTO_TEST_CASE(BPS_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "BPS_Basic.std" : "");

    BPS_struct wRec;

    _cn SEQ_NAME = "";

    wRec.SEQ_NAME = SEQ_NAME;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    BPS_struct & rRec = rec_ptr->Get<BPS_struct>();

    BOOST_REQUIRE(SEQ_NAME == rRec.SEQ_NAME);

}

BOOST_AUTO_TEST_SUITE_END()
