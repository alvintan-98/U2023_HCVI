/*
 * PMR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PMR)

BOOST_AUTO_TEST_CASE(PMR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PMR_Basic.std" : "");

    PMR_struct wRec;

    _u2 PMR_INDX = 2;
    _u2 CHAN_TYP = 5;
    _cn CHAN_NAM = "Channel text";
    _cn PHY_NAM = "Phy text";
    _cn LOG_NAM = "Log text";
    _u1 HEAD_NUM = 32;
    _u1 SITE_NUM = 24;

    wRec.PMR_INDX = PMR_INDX;
    wRec.CHAN_TYP = CHAN_TYP;
    wRec.CHAN_NAM = CHAN_NAM;
    wRec.PHY_NAM = PHY_NAM;
    wRec.LOG_NAM = LOG_NAM;
    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_NUM = SITE_NUM;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PMR_struct & rRec = rec_ptr->Get<PMR_struct>();

    BOOST_REQUIRE(PMR_INDX == rRec.PMR_INDX);
    BOOST_REQUIRE(CHAN_TYP == rRec.CHAN_TYP);
    BOOST_REQUIRE(CHAN_NAM == rRec.CHAN_NAM);
    BOOST_REQUIRE(PHY_NAM == rRec.PHY_NAM);
    BOOST_REQUIRE(LOG_NAM == rRec.LOG_NAM);
    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);

}

BOOST_AUTO_TEST_SUITE_END()
