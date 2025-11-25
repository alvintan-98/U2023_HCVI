/*
 * PLR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(PLR)

BOOST_AUTO_TEST_CASE(PLR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "PLR_Basic.std" : "");

    PLR_struct wRec;

    _u2 GRP_CNT = 5;
    _kxu2 GRP_INDX = boost::assign::list_of(3)(2)(4)(5)(1);
    _kxu2 GRP_MODE = boost::assign::list_of(30)(0)(10)(22)(23);
    _kxu1 GRP_RADX = boost::assign::list_of(0)(2)(8)(10)(16);
    _kxcn PGM_CHAR = boost::assign::list_of("pgmchar1")("pgmchar2")("pgmchar3")("pgmchar4")("pgmchar5");
    _kxcn RTN_CHAR = boost::assign::list_of("rtnchar1")("rtnchar2")("rtnchar3")("rtnchar4")("rtnchar5");
    _kxcn PGM_CHAL = boost::assign::list_of("pgmchal1")("pgmchal2")("pgmchal3")("pgmchal4")("pgmchal5");
    _kxcn RTN_CHAL = boost::assign::list_of("rtnchal5")("rtnchal2")("rtnchal3")("rtnchal4")("rtnchal5");

    wRec.GRP_CNT = GRP_CNT;
    wRec.GRP_INDX = GRP_INDX;
    wRec.GRP_MODE = GRP_MODE;
    wRec.GRP_RADX = GRP_RADX;
    wRec.PGM_CHAR = PGM_CHAR;
    wRec.RTN_CHAR = RTN_CHAR;
    wRec.PGM_CHAL = PGM_CHAL;
    wRec.RTN_CHAL = RTN_CHAL;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    PLR_struct & rRec = rec_ptr->Get<PLR_struct>();

    BOOST_REQUIRE(GRP_CNT == rRec.GRP_CNT);
    BOOST_REQUIRE(GRP_INDX == rRec.GRP_INDX);
    BOOST_REQUIRE(GRP_MODE == rRec.GRP_MODE);
    BOOST_REQUIRE(GRP_RADX == rRec.GRP_RADX);
    BOOST_REQUIRE(PGM_CHAR == rRec.PGM_CHAR);
    BOOST_REQUIRE(RTN_CHAR == rRec.RTN_CHAR);
    BOOST_REQUIRE(PGM_CHAL == rRec.PGM_CHAL);
    BOOST_REQUIRE(RTN_CHAL == rRec.RTN_CHAL);

}

BOOST_AUTO_TEST_SUITE_END()
