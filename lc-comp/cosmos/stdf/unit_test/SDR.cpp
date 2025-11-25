/*
 * SDR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(SDR)

BOOST_AUTO_TEST_CASE(SDR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "SDR_Basic.std" : "");

    SDR_struct wRec;

    _u1 HEAD_NUM = 5;
    _u1 SITE_GRP = 0;
    _u1 SITE_CNT = 3;
    _kxu1 SITE_NUM = boost::assign::list_of(3)(4)(5);
    _cn HAND_TYP = "Hand type";
    _cn HAND_ID = "Hand id";
    _cn CARD_TYP = "Card type";
    _cn CARD_ID = "Card id";
    _cn LOAD_TYP = "Load type";
    _cn LOAD_ID = "Load id";
    _cn DIB_TYP = "Dib type";
    _cn DIB_ID = "Dib id";
    _cn CABL_TYP = "Cabl type";
    _cn CABL_ID = "Cabl id";
    _cn CONT_TYP = "Cont type";
    _cn CONT_ID = "Cont id";
    _cn LASR_TYP = "Lasr type";
    _cn LASR_ID = "Lasr id";
    _cn EXTR_TYP = "Extr type";
    _cn EXTR_ID = "Extr id";

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_GRP = SITE_GRP;
    wRec.SITE_CNT = SITE_CNT;
    wRec.SITE_NUM = SITE_NUM;
    wRec.HAND_TYP = HAND_TYP;
    wRec.HAND_ID = HAND_ID;
    wRec.CARD_TYP = CARD_TYP;
    wRec.CARD_ID = CARD_ID;
    wRec.LOAD_TYP = LOAD_TYP;
    wRec.LOAD_ID = LOAD_ID;
    wRec.DIB_TYP = DIB_TYP;
    wRec.DIB_ID = DIB_ID;
    wRec.CABL_TYP = CABL_TYP;
    wRec.CABL_ID = CABL_ID;
    wRec.CONT_TYP = CONT_TYP;
    wRec.CONT_ID = CONT_ID;
    wRec.LASR_TYP = LASR_TYP;
    wRec.LASR_ID = LASR_ID;
    wRec.EXTR_TYP = EXTR_TYP;
    wRec.EXTR_ID = EXTR_ID;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    SDR_struct & rRec = rec_ptr->Get<SDR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_GRP == rRec.SITE_GRP);
    BOOST_REQUIRE(SITE_CNT == rRec.SITE_CNT);
    BOOST_REQUIRE(SITE_NUM == rRec.SITE_NUM);
    BOOST_REQUIRE(HAND_TYP == rRec.HAND_TYP);
    BOOST_REQUIRE(HAND_ID == rRec.HAND_ID);
    BOOST_REQUIRE(CARD_TYP == rRec.CARD_TYP);
    BOOST_REQUIRE(CARD_ID == rRec.CARD_ID);
    BOOST_REQUIRE(LOAD_TYP == rRec.LOAD_TYP);
    BOOST_REQUIRE(LOAD_ID == rRec.LOAD_ID);
    BOOST_REQUIRE(DIB_TYP == rRec.DIB_TYP);
    BOOST_REQUIRE(DIB_ID == rRec.DIB_ID);
    BOOST_REQUIRE(CABL_TYP == rRec.CABL_TYP);
    BOOST_REQUIRE(CABL_ID == rRec.CABL_ID);
    BOOST_REQUIRE(CONT_TYP == rRec.CONT_TYP);
    BOOST_REQUIRE(CONT_ID == rRec.CONT_ID);
    BOOST_REQUIRE(LASR_TYP == rRec.LASR_TYP);
    BOOST_REQUIRE(LASR_ID == rRec.LASR_ID);
    BOOST_REQUIRE(EXTR_TYP == rRec.EXTR_TYP);
    BOOST_REQUIRE(EXTR_ID == rRec.EXTR_ID);

}

BOOST_AUTO_TEST_SUITE_END()
