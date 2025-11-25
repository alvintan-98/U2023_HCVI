/*
 * PGR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PGR)

BOOST_AUTO_TEST_CASE(PGR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PGR_Basic.std" : "");

    PGR_struct wRec;

    _u2 GRP_INDX = 24123;
    _cn GRP_NAM = "Group name";
    _u2 INDX_CNT = 5;
    _kxu2 PMR_INDX = boost::assign::list_of(20)(30)(15)(25)(10);

    wRec.GRP_INDX = GRP_INDX;
    wRec.GRP_NAM = GRP_NAM;
    wRec.INDX_CNT = INDX_CNT;
    wRec.PMR_INDX = PMR_INDX;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PGR_struct & rRec = rec_ptr->Get<PGR_struct>();

    BOOST_REQUIRE(GRP_INDX == rRec.GRP_INDX);
    BOOST_REQUIRE(GRP_NAM == rRec.GRP_NAM);
    BOOST_REQUIRE(INDX_CNT == rRec.INDX_CNT);
    BOOST_REQUIRE(PMR_INDX == rRec.PMR_INDX);

}

BOOST_AUTO_TEST_SUITE_END()
