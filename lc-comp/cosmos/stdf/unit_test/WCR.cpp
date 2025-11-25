/*
 * WCR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(WCR)

BOOST_AUTO_TEST_CASE(WCR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "WCR_Basic.std" : "");

    WCR_struct wRec;

    _r4 WAFR_SIZ = 4.2;
    _r4 DIE_HT = 2.4;
    _r4 DIE_WID = 5.8;
    _u1 WF_UNITS = 1;
    _c1 WF_FLAT = 'U';
    _i2 CENTER_X = -600;
    _i2 CENTER_Y = 500;
    _c1 POS_X = 'R';
    _c1 POS_Y = 'D';

    wRec.WAFR_SIZ = WAFR_SIZ;
    wRec.DIE_HT = DIE_HT;
    wRec.DIE_WID = DIE_WID;
    wRec.WF_UNITS = WF_UNITS;
    wRec.WF_FLAT = WF_FLAT;
    wRec.CENTER_X = CENTER_X;
    wRec.CENTER_Y = CENTER_Y;
    wRec.POS_X = POS_X;
    wRec.POS_Y = POS_Y;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    WCR_struct & rRec = rec_ptr->Get<WCR_struct>();

    BOOST_REQUIRE(WAFR_SIZ == rRec.WAFR_SIZ);
    BOOST_REQUIRE(DIE_HT == rRec.DIE_HT);
    BOOST_REQUIRE(DIE_WID == rRec.DIE_WID);
    BOOST_REQUIRE(WF_UNITS == rRec.WF_UNITS);
    BOOST_REQUIRE(WF_FLAT == rRec.WF_FLAT);
    BOOST_REQUIRE(CENTER_X == rRec.CENTER_X);
    BOOST_REQUIRE(CENTER_Y == rRec.CENTER_Y);
    BOOST_REQUIRE(POS_X == rRec.POS_X);
    BOOST_REQUIRE(POS_Y == rRec.POS_Y);

}

BOOST_AUTO_TEST_SUITE_END()
