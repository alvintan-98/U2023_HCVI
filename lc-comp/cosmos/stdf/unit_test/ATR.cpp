/*
 * ATR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(ATR)

BOOST_AUTO_TEST_CASE(ATR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "ATR_Basic.std" : "");

    ATR_struct wRec;

    _u4 MOD_TIM = 12345;
    _cn CMD_LINE = "Command line";

    wRec.MOD_TIM = MOD_TIM;
    wRec.CMD_LINE = CMD_LINE;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    ATR_struct & rRec = rec_ptr->Get<ATR_struct>();

    BOOST_REQUIRE(MOD_TIM == rRec.MOD_TIM);
    BOOST_REQUIRE(CMD_LINE == rRec.CMD_LINE);

}

BOOST_AUTO_TEST_SUITE_END()
