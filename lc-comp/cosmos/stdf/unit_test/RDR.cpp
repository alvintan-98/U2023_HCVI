/*
 * RDR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(RDR)

BOOST_AUTO_TEST_CASE(RDR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "RDR_Basic.std" : "");

    RDR_struct wRec;

    _u2 NUM_BINS = 3;
    _kxu2 RTST_BIN = boost::assign::list_of(10)(30)(40);

    wRec.NUM_BINS = NUM_BINS;
    wRec.RTST_BIN = RTST_BIN;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    RDR_struct & rRec = rec_ptr->Get<RDR_struct>();

    BOOST_REQUIRE(NUM_BINS == rRec.NUM_BINS);
    BOOST_REQUIRE(RTST_BIN == rRec.RTST_BIN);

}

BOOST_AUTO_TEST_SUITE_END()
