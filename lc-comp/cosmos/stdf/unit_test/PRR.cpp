/*
 * PRR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PRR)

BOOST_AUTO_TEST_CASE(PRR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PRR_Basic.std" : "");

    PRR_struct wRec;

    _u1 HEAD_NUM = 20;
    _u1 SITE_NUM = 10;
    _b1 PART_FLG = 3;
    _u2 NUM_TEST = 2;
    _u2 HARD_BIN = 3;
    _u2 SOFT_BIN = 4;
    _i2 X_COORD = -12;
    _i2 Y_COORD = 15;
    _u4 TEST_T = 40;
    _cn PART_ID = "Part id";
    _cn PART_TXT = "Part text";
    _bn PART_FIX = boost::assign::list_of(1)(2)(3)(4);

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;
    wRec.PART_FLG = PART_FLG;
    wRec.NUM_TEST = NUM_TEST;
    wRec.HARD_BIN = HARD_BIN;
    wRec.SOFT_BIN = SOFT_BIN;
    wRec.X_COORD = X_COORD;
    wRec.Y_COORD = Y_COORD;
    wRec.TEST_T = TEST_T;
    wRec.PART_ID = PART_ID;
    wRec.PART_TXT = PART_TXT;
    wRec.PART_FIX = PART_FIX;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PRR_struct & rRec = rec_ptr->Get<PRR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(PART_FLG == rRec.PART_FLG);
    BOOST_REQUIRE(NUM_TEST == rRec.NUM_TEST);
    BOOST_REQUIRE(HARD_BIN == rRec.HARD_BIN);
    BOOST_REQUIRE(SOFT_BIN == rRec.SOFT_BIN);
    BOOST_REQUIRE(X_COORD == rRec.X_COORD);
    BOOST_REQUIRE(Y_COORD == rRec.Y_COORD);
    BOOST_REQUIRE(TEST_T == rRec.TEST_T);
    BOOST_REQUIRE(PART_ID == rRec.PART_ID);
    BOOST_REQUIRE(PART_TXT == rRec.PART_TXT);
    BOOST_REQUIRE(PART_FIX == rRec.PART_FIX);

}

BOOST_AUTO_TEST_SUITE_END()
