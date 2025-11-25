/*
 * EPS STDF test
 */

#include "Test.h"

BOOST_AUTO_TEST_SUITE(Diff)

BOOST_AUTO_TEST_CASE(Diff_Basic)
{
    GDR_struct r1, r2;
    std::stringstream strm;
    r1.Diff(r2, strm);
    BOOST_REQUIRE(strm.str().empty());
    r1.FLD_CNT = 15;
    r1.GEN_DATA.push_back(_cn{"Hello, world"});
    r1.GEN_DATA.push_back(_u4{42});
    r1.GEN_DATA.push_back(_i4{-42});
    r1.GEN_DATA.push_back(_dn{8, 0b10101101});
    r1.GEN_DATA.push_back(_bn{0, 1, 2});
    r1.GEN_DATA.push_back(_n1{static_cast<char>(0xFA)});
    r1.GEN_DATA.push_back(_r4{4.2});
    r1.GEN_DATA.push_back(_r8{4.2});
    r1.GEN_DATA.push_back(_i1{1});
    r1.GEN_DATA.push_back(_u1{1});
    r1.GEN_DATA.push_back(_i1{1});
    r1.GEN_DATA.push_back(_i1{1});
    r1.GEN_DATA.push_back(_i1{1});
    r1.GEN_DATA.push_back(_i1{1});
    r1.Diff(r2, strm);
    BOOST_REQUIRE_EQUAL(strm.str(),
R"(Records do not match:
  GDR.FLD_CNT:  15 != 0
  GDR.GEN_DATA: {"Hello, world", 42, -42, dn(10101101), {0, 1, 2}, n1(10,15), 4.2, 4.2, 1, 1, + 4 more elements} != {}
)");

    r2 = r1;
    strm.str("");
    r1.Diff(r2, strm);
    BOOST_REQUIRE(strm.str().empty());
}

BOOST_AUTO_TEST_SUITE_END()
