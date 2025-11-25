/*
 * EPS STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(EPS)

BOOST_AUTO_TEST_CASE(EPS_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "EPS_Basic.std" : "");

    EPS_struct wRec;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    rec_ptr->Get<EPS_struct>();
}

BOOST_AUTO_TEST_SUITE_END()
