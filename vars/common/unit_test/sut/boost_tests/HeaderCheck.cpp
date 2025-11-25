BOOST_AUTO_TEST_SUITE(HeaderTest)

BOOST_AUTO_TEST_CASE( Test1 )
{
    UTL::hdr_handle hdr_h {};
    utl_StdHdr hdr(hdr_h);
    BOOST_REQUIRE(sizeof(hdr.EO) <= sizeof(hdr.HD));
    BOOST_REQUIRE(sizeof(hdr.LO) <= sizeof(hdr.HD));
    BOOST_REQUIRE(sizeof(hdr.RD) <= sizeof(hdr.HD));
    BOOST_REQUIRE(sizeof(hdr.EO) == sizeof(hdr.LO));
}

BOOST_AUTO_TEST_CASE( Test2 )
{
#ifdef __x86_64__
    uintptr_t deadbeef = 0xDEADBEEFDEADBEEF;
#else
    uintptr_t deadbeef = 0xDEADBEEF;
#endif
    // Initialize to 0
    UTL::hdr_handle hdr_h {};
    utl_StdHdr hdr(hdr_h);

    BOOST_REQUIRE_EQUAL(hdr.RD._vp._Ptr, static_cast<utl_BasicVar*>(0));
    BOOST_REQUIRE_EQUAL(hdr.RD.IsObj, false);
    BOOST_REQUIRE_EQUAL(hdr.RD.MType, UTL_MAGIC_VOID);

    BOOST_REQUIRE_EQUAL(hdr.LO.Ptr, static_cast<utl_BasicObj*>(0));
    BOOST_REQUIRE_EQUAL(hdr.LO.IsObj, false);
    BOOST_REQUIRE_EQUAL(hdr.LO.MType, UTL_MAGIC_VOID);

    BOOST_REQUIRE_EQUAL(hdr.EO.PtrIndex, 0);
    BOOST_REQUIRE_EQUAL(hdr.EO.IsObj, false);
    BOOST_REQUIRE_EQUAL(hdr.EO.MType, UTL_MAGIC_VOID);

    hdr.RD._vp._Ptr = reinterpret_cast<utl_BasicVar*>(deadbeef);

    BOOST_REQUIRE_EQUAL(hdr.RD._vp._Ptr, reinterpret_cast<utl_BasicVar*>(deadbeef));
    BOOST_REQUIRE_EQUAL(hdr.RD.IsObj, false);
    BOOST_REQUIRE_EQUAL(hdr.RD.MType, UTL_MAGIC_VOID);

    BOOST_REQUIRE_EQUAL(hdr.LO.Ptr, reinterpret_cast<utl_BasicObj*>(deadbeef));
    BOOST_REQUIRE_EQUAL(hdr.LO.IsObj, false);
    BOOST_REQUIRE_EQUAL(hdr.LO.MType, UTL_MAGIC_VOID);

    BOOST_REQUIRE_EQUAL(hdr.EO.PtrIndex, deadbeef);
    BOOST_REQUIRE_EQUAL(hdr.EO.IsObj, false);
    BOOST_REQUIRE_EQUAL(hdr.EO.MType, UTL_MAGIC_VOID);
}

BOOST_AUTO_TEST_SUITE_END()
