/*
 * MRR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(MRR)

BOOST_AUTO_TEST_CASE(MRR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "MRR_Basic.std" : "");

    MRR_struct wRec;

    _u4 FINISH_T = 585858;
    _c1 DISP_COD = 'a';
    _cn USR_DESC = "User desc";
    _cn EXC_DESC = "Exec desc";

    wRec.FINISH_T = FINISH_T;
    wRec.DISP_COD = DISP_COD;
    wRec.USR_DESC = USR_DESC;
    wRec.EXC_DESC = EXC_DESC;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    MRR_struct & rRec = rec_ptr->Get<MRR_struct>();

    BOOST_REQUIRE(FINISH_T == rRec.FINISH_T);
    BOOST_REQUIRE(DISP_COD == rRec.DISP_COD);
    BOOST_REQUIRE(USR_DESC == rRec.USR_DESC);
    BOOST_REQUIRE(EXC_DESC == rRec.EXC_DESC);

}

BOOST_AUTO_TEST_SUITE_END()
