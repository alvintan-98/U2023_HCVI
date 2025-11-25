/*
 * WRR STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(WRR)

BOOST_AUTO_TEST_CASE(WRR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "WRR_Basic.std" : "");

    WRR_struct wRec;

    _u1 HEAD_NUM = 80;
    _u1 SITE_GRP = 7;
    _u4 FINISH_T = 5321;
    _u4 PART_CNT = 20;
    _u4 RTST_CNT = 10;
    _u4 ABRT_CNT = 5;
    _u4 GOOD_CNT = 5;
    _u4 FUNC_CNT = 10;
    _cn WAFER_ID = "Wafer text";
    _cn FABWF_ID = "Fabwf text";
    _cn FRAME_ID = "Frame text";
    _cn MASK_ID = "Mask text";
    _cn USR_DESC = "User desc";
    _cn EXC_DESC = "Exec desc";

    wRec.HEAD_NUM = HEAD_NUM;
    wRec.SITE_GRP = SITE_GRP;
    wRec.FINISH_T = FINISH_T;
    wRec.PART_CNT = PART_CNT;
    wRec.RTST_CNT = RTST_CNT;
    wRec.ABRT_CNT = ABRT_CNT;
    wRec.GOOD_CNT = GOOD_CNT;
    wRec.FUNC_CNT = FUNC_CNT;
    wRec.WAFER_ID = WAFER_ID;
    wRec.FABWF_ID = FABWF_ID;
    wRec.FRAME_ID = FRAME_ID;
    wRec.MASK_ID = MASK_ID;
    wRec.USR_DESC = USR_DESC;
    wRec.EXC_DESC = EXC_DESC;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    WRR_struct & rRec = rec_ptr->Get<WRR_struct>();

    BOOST_REQUIRE(HEAD_NUM == rRec.HEAD_NUM);
    BOOST_REQUIRE(SITE_GRP == rRec.SITE_GRP);
    BOOST_REQUIRE(FINISH_T == rRec.FINISH_T);
    BOOST_REQUIRE(PART_CNT == rRec.PART_CNT);
    BOOST_REQUIRE(RTST_CNT == rRec.RTST_CNT);
    BOOST_REQUIRE(ABRT_CNT == rRec.ABRT_CNT);
    BOOST_REQUIRE(GOOD_CNT == rRec.GOOD_CNT);
    BOOST_REQUIRE(FUNC_CNT == rRec.FUNC_CNT);
    BOOST_REQUIRE(WAFER_ID == rRec.WAFER_ID);
    BOOST_REQUIRE(FABWF_ID == rRec.FABWF_ID);
    BOOST_REQUIRE(FRAME_ID == rRec.FRAME_ID);
    BOOST_REQUIRE(MASK_ID == rRec.MASK_ID);
    BOOST_REQUIRE(USR_DESC == rRec.USR_DESC);
    BOOST_REQUIRE(EXC_DESC == rRec.EXC_DESC);

}

BOOST_AUTO_TEST_SUITE_END()
