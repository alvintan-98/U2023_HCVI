/*
 * DTR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(DTR)

BOOST_AUTO_TEST_CASE(DTR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "DTR_Basic.std" : "");

    DTR_struct wRec1;
    DTR_struct wRec2;

    _cn TEXT_DAT1 = "Test text";
    _cn TEXT_DAT2 = std::string(1024,'a');

    wRec1.TEXT_DAT = TEXT_DAT1;
    wRec2.TEXT_DAT = TEXT_DAT2;

    wr.Write(wRec1);
    wr.Write(wRec2);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr1 = wr.NextRecord();
    record_ptr_type rec_ptr2 = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    DTR_struct & rRec1 = rec_ptr1->Get<DTR_struct>();
    DTR_struct & rRec2 = rec_ptr2->Get<DTR_struct>();

    BOOST_REQUIRE(TEXT_DAT1 == rRec1.TEXT_DAT);
    BOOST_REQUIRE(TEXT_DAT2.substr(0,255) == rRec2.TEXT_DAT);
}

BOOST_AUTO_TEST_SUITE_END()
