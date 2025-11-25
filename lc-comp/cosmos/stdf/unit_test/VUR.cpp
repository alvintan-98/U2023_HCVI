/*
 * VUR STDF test
 */

#include "Test.h"

const char *str1 = "Hello";
const char *str2 = "there";
const char *str3 = "people";

BOOST_AUTO_TEST_SUITE(VUR)

BOOST_AUTO_TEST_CASE(VUR_Basic)
{
    WriterReader wr(TEST_DEBUG_STDF ? "VUR_Basic.std" : "");

    VUR_struct wRec;

    _kxcn arr1(3);
    arr1[0] = str1;
    arr1[1] = str2;
    arr1[2] = str3;

    wRec.UPD_CNT = 3;
    wRec.UPD_NAM = arr1;

    wr.Write(wRec);
    wr.Flush();

    BOOST_REQUIRE(!wr.eof());
    record_ptr_type rec_ptr = wr.NextRecord();
    BOOST_REQUIRE(wr.eof());

    VUR_struct & rRec = rec_ptr->Get<VUR_struct>();

    BOOST_REQUIRE(3 == rRec.UPD_CNT);
    BOOST_REQUIRE(3 == rRec.UPD_CNT);
    BOOST_REQUIRE(3 == rRec.UPD_NAM.size());
    BOOST_REQUIRE(str1 == rRec.UPD_NAM[0]);
    BOOST_REQUIRE(str1 == rRec.UPD_NAM[0]);
    BOOST_REQUIRE(str2 == rRec.UPD_NAM[1]);
    BOOST_REQUIRE(str2 == rRec.UPD_NAM[1]);
    BOOST_REQUIRE(str3 == rRec.UPD_NAM[2]);
    BOOST_REQUIRE(str3 == rRec.UPD_NAM[2]);
}

BOOST_AUTO_TEST_SUITE_END()
