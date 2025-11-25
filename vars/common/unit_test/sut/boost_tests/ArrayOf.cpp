BOOST_AUTO_TEST_SUITE(ArrayOfTest)

int CountNum(bool cond, const BoolS1D &b1)
{
    int ret = 0;
    for (RBoolS1DIter it1 = b1.Begin(); !it1.End(); ++it1)
        if ((*it1) == cond)
            ret++;
    return ret;
}

int CountNum(bool cond, const BoolM1D &b1)
{   
    int ret = 0;
    SiteIter si1;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (RBoolS1DIter it1 = b1[*si1].Begin(); !it1.End(); ++it1)
            if ((*it1) == cond)
                ret++;
    return ret;
}

BOOST_AUTO_TEST_CASE_TEMPLATE( S3D, T, all_test_types )
{
    const UTL::SV_TYPE TYPE = traits::type<T>::value;
    const UTL::SV_CONFIG CFG = traits::config<T>::value;
    typedef typename traits::primitive<TYPE>::type type;
    typedef typename traits::sv<TYPE,CFG>::arrayof_type arrayof_type;
    typedef typename traits::sv<TYPE,CFG>::arrayof_riter_type arrayof_riter_type;
    typedef typename traits::sv<TYPE,CFG>::arrayof_rwiter_type arrayof_rwiter_type;

    const int ARR_SZ1 = 8;
    const int ARR_SZ2 = (ARR_SZ1 * 2);

    arrayof_type v1;
    BOOST_REQUIRE(v1.GetSize() == 0); 
    arrayof_type v2(ARR_SZ1);
    BOOST_REQUIRE(v2.GetSize() == ARR_SZ1);
    
    for (int ii = 0; ii < ARR_SZ1; ii++ )
        v2[ii] = (GenerateData<T>::val(2,2,2) = (type)ii);

    for (int ii = 0; ii < ARR_SZ1; ii++ )
        BOOST_REQUIRE(v2[ii] == ii);

    T is1(GenerateData<T>::val(2,2,2) = 32);
    v2 = is1;
    arrayof_type v4(ARR_SZ1, is1);

    for (int ii = 0; ii < ARR_SZ1; ii++ )
        BOOST_REQUIRE(v2[ii] == is1);

    arrayof_type v3(ARR_SZ1, (GenerateData<T>::val(2,2,2) = 34));

    for (int ii = 0; ii < ARR_SZ1; ii++ )
        BOOST_REQUIRE(v3[ii] == 34);

    is1 = 34;
    v2 = is1;

    BOOST_REQUIRE(v2 == v3);
    BOOST_REQUIRE(v3 == is1);

    BOOST_REQUIRE((v4 == v2) == false);
    BOOST_REQUIRE((v4 == is1) == false);
    BOOST_REQUIRE(v4 != v2);
    BOOST_REQUIRE(v4 != is1);

    v1.Resize(ARR_SZ2);
    BOOST_REQUIRE(v1.GetSize() == ARR_SZ2);
    v1 = (GenerateData<T>::val(2,2,2) = 1);
    v2 = (GenerateData<T>::val(2,2,2) = 10);
    v3 = (GenerateData<T>::val(2,2,2) = 11);
    v4 = (GenerateData<T>::val(2,2,2) = 12);
    arrayof_type v6(ARR_SZ1, (GenerateData<T>::val(2,2,2) = 11));
    BOOST_REQUIRE((v6 == (GenerateData<T>::val(2,2,2) = 10)) == false);
    BOOST_REQUIRE((v6 == (GenerateData<T>::val(2,2,2) = 11)) == true);
    BOOST_REQUIRE((v6 == (GenerateData<T>::val(2,2,2) = 12)) == false);
    BOOST_REQUIRE((v6 != (GenerateData<T>::val(2,2,2) = 10)) == true);
    BOOST_REQUIRE((v6 != (GenerateData<T>::val(2,2,2) = 11)) == false);
    BOOST_REQUIRE((v6 != (GenerateData<T>::val(2,2,2) = 12)) == true);
    BOOST_REQUIRE((v6 == v2) == false);
    BOOST_REQUIRE((v6 == v3) == true);
    BOOST_REQUIRE((v6 == v4) == false);
    BOOST_REQUIRE((v6 != v2) == true);
    BOOST_REQUIRE((v6 != v3) == false);
    BOOST_REQUIRE((v6 != v4) == true);
    v1 = (GenerateData<T>::val(2,2,2) = 11);
    BOOST_REQUIRE((v6 == v1) == false);

    v1.Resize(ARR_SZ1);

    arrayof_type v7 = v3;
    BOOST_REQUIRE(v7 == v3);
    BOOST_REQUIRE(v7 == (GenerateData<T>::val(2,2,2) = 11));
    v3 = (GenerateData<T>::val(2,2,2) = 9);
    BOOST_REQUIRE(v7 == (GenerateData<T>::val(2,2,2) = 11));
    BOOST_REQUIRE(v3 == (GenerateData<T>::val(2,2,2) = 9));
    v1 = v6;
    BOOST_REQUIRE(v1 == v6);
    BOOST_REQUIRE(v1 == (GenerateData<T>::val(2,2,2) = 11));

    v1.Resize(ARR_SZ2, (GenerateData<T>::val(2,2,2) = 0));

    for (int ii = 0; ii < ARR_SZ2; ii++ )
        v1[ii] = (GenerateData<T>::val(2,2,2) = ii);

    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    BOOST_REQUIRE(v2.GetSize() == ARR_SZ1);

    for (int ii = 0; ii < ARR_SZ1; ii++ )
        BOOST_REQUIRE(v2[ii] == (GenerateData<T>::val(2,2,2) = ii + sstart));

    const arrayof_type v8 = v1;
    arrayof_riter_type ri1;
    type cnt = 0;
    for ( ri1 = v8.Begin(); !ri1.End(); ++ri1 )
        BOOST_REQUIRE(*ri1 == (GenerateData<T>::val(2,2,2) = cnt++));
    cnt = ARR_SZ2 - 1;
    for ( ri1 = v8.RBegin(); !ri1.REnd(); --ri1 )
        BOOST_REQUIRE(*ri1 == (GenerateData<T>::val(2,2,2) = cnt--));
    cnt = 0;
    for ( ri1 = v8.Begin(); !ri1.End(); ri1 += 4 )
    {
        BOOST_REQUIRE(*ri1 == (GenerateData<T>::val(2,2,2) = cnt));
        cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for ( ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4 )
    {
        BOOST_REQUIRE(*ri1 == (GenerateData<T>::val(2,2,2) = cnt));
        cnt -= 4;
    }

    v4.Resize(ARR_SZ2);
    cnt = 234;
    arrayof_rwiter_type wi1;

    for ( wi1 = v4.Begin(); !wi1.End(); ++wi1 )
        *wi1 = (GenerateData<T>::val(2,2,2) = cnt++);

    for (int ii = 0; ii < ARR_SZ2; ii++ )
        BOOST_REQUIRE(v4[ii] == (GenerateData<T>::val(2,2,2) = 234 + ii));

    for (int ii = 0; ii < ARR_SZ2; ii++ )
        BOOST_REQUIRE(v8[ii] == (GenerateData<T>::val(2,2,2) = ii));

    arrayof_type v9(16);
    cnt = 1;
    for ( wi1 = v9.Begin(); !wi1.End(); ++wi1 )
    {
        *wi1 = (GenerateData<T>::val(2,2,2) = cnt); 
        cnt *= 2;
    }
 
    cnt = 0;
    for ( wi1 = v9.Begin(); !wi1.End(); ++wi1 )
    {
        cnt += (*wi1).GetScalarValue();
        for ( arrayof_rwiter_type wi2 = wi1; !wi2.End(); ++wi2 )
            cnt += (*wi2).GetScalarValue();
    }
    BOOST_REQUIRE(cnt == 1048576);

    cnt = 0;
    for ( wi1 = v9.Begin(); !wi1.End(); ++wi1 )
    {
        cnt += (*wi1).GetScalarValue();
        for ( arrayof_rwiter_type wi2 = wi1; !wi2.End(); --wi2 )
            cnt += (*wi2).GetScalarValue();
    }
    BOOST_REQUIRE(cnt == 196589);

    v3 = (GenerateData<T>::val(2,2,2) = 20);
    BOOST_REQUIRE(v2.AnyEqual((GenerateData<T>::val(2,2,2) = sstart + 2)) == true);
    BOOST_REQUIRE(v3.AnyEqual((GenerateData<T>::val(2,2,2) = 6)) == false);
    BOOST_REQUIRE(v2.AnyEqual(arrayof_type(ARR_SZ1, (GenerateData<T>::val(2,2,2) = sstart + 2))) == true);
    BOOST_REQUIRE(v3.AnyEqual(arrayof_type(ARR_SZ1, (GenerateData<T>::val(2,2,2) = 6))) == false);
    BOOST_REQUIRE(v2.AllNotEqual((GenerateData<T>::val(2,2,2) = 142)) == true);
    BOOST_REQUIRE(v3.AllNotEqual((GenerateData<T>::val(2,2,2) = 20)) == false);
    BOOST_REQUIRE(v2.AllNotEqual(arrayof_type(ARR_SZ1, (GenerateData<T>::val(2,2,2) = 142))) == true);
    BOOST_REQUIRE(v3.AllNotEqual(arrayof_type(ARR_SZ1, (GenerateData<T>::val(2,2,2) = 20))) == false);

    v4.Resize(ARR_SZ1);
    v4 = (GenerateData<T>::val(2,2,2) = ARR_SZ1);
    BOOST_REQUIRE(CountNum(true, v2.Equal((GenerateData<T>::val(2,2,2) = ARR_SZ1))) == 1);
    BOOST_REQUIRE(CountNum(true, v2.Equal(v4)) == 1);
    BOOST_REQUIRE(CountNum(true, v2.NotEqual((GenerateData<T>::val(2,2,2) = ARR_SZ1))) == (ARR_SZ1 - 1));
    BOOST_REQUIRE(CountNum(true, v2.NotEqual(v4)) == (ARR_SZ1 - 1));

 
    v1 = UTL_VOID;
    BOOST_REQUIRE(v1 == UTL_VOID);
    BOOST_REQUIRE((v1 != UTL_VOID) == false);
    BOOST_REQUIRE(v2 != UTL_VOID);
    BOOST_REQUIRE(v1.Valid() == false);
    BOOST_REQUIRE((v1 == v2) == false);
    BOOST_REQUIRE((v1 != v2) == true);
    BOOST_REQUIRE((v1 != v2) != (v1 == v2));
    arrayof_type vv = UTL_VOID;
    BOOST_REQUIRE(vv == UTL_VOID);
    BOOST_REQUIRE(vv == v1);
    v2 = UTL_VOID;

    v1.Resize(10, (GenerateData<T>::val(2,2,2) = 20));
    BOOST_REQUIRE(v1 == (GenerateData<T>::val(2,2,2) = 20));
    v2.Resize(10, (GenerateData<T>::val(2,2,2) = 30));
    BOOST_REQUIRE(v2 == (GenerateData<T>::val(2,2,2) = 30));
}

BOOST_AUTO_TEST_CASE(ResizeLose_SPR189445)
{
    UT_LoadedSitesContext lctx(list_of(SITE_1)(SITE_2));
    UT_SitesContext actx(list_of(SITE_1)(SITE_2));

    {
        ArrayOfIntM iarr1(1, 1);
        ArrayOfIntM iarr2(1, 1);
        ArrayOfEnumM<TM_RESULT> earr1(1, static_cast<TM_RESULT>(1));
        ArrayOfEnumM<TM_RESULT> earr2(1, static_cast<TM_RESULT>(1));
        IntM1D m1d1(1, 1);
        IntM1D m1d2(1, 1);
        IntM im(2);

        {
            UT_SitesContext actx(UTL::SITE_2);
            iarr1.Resize(1, im, SV_CONTENT_LOSE);
            iarr2.Resize(2, im, SV_CONTENT_LOSE);
            earr1.Resize(1, static_cast<TM_RESULT>(2), SV_CONTENT_LOSE);
            earr2.Resize(2, static_cast<TM_RESULT>(2), SV_CONTENT_LOSE);
            m1d1.Resize(1, 2, SV_CONTENT_LOSE);
            m1d2.Resize(2, 2, SV_CONTENT_LOSE);
        }

        BOOST_REQUIRE(iarr1.GetSize() == 1);
        BOOST_REQUIRE(iarr2.GetSize() == 2);
        BOOST_REQUIRE(earr1.GetSize() == 1);
        BOOST_REQUIRE(earr2.GetSize() == 2);
        BOOST_REQUIRE(m1d1.GetSize() == 1);
        BOOST_REQUIRE(m1d2.GetSize() == 2);

        BOOST_TEST(earr1[0][SITE_1] == static_cast<TM_RESULT>(2));
        BOOST_TEST(earr1[0][SITE_2] == static_cast<TM_RESULT>(2));
        BOOST_TEST(iarr1[0][SITE_1] == 2);
        BOOST_TEST(iarr1[0][SITE_2] == 2);
        BOOST_TEST(m1d1[SITE_1][0] == 2);
        BOOST_TEST(m1d1[SITE_2][0] == 2);

        BOOST_TEST(earr2[0][SITE_1] == static_cast<TM_RESULT>(2));
        BOOST_TEST(earr2[0][SITE_2] == static_cast<TM_RESULT>(2));
        BOOST_TEST(iarr2[0][SITE_1] == 2);
        BOOST_TEST(iarr2[0][SITE_2] == 2);
        BOOST_TEST(m1d2[SITE_1][0] == 2);
        BOOST_TEST(m1d2[SITE_2][0] == 2);
        BOOST_TEST(earr2[1][SITE_1] == static_cast<TM_RESULT>(2));
        BOOST_TEST(earr2[1][SITE_2] == static_cast<TM_RESULT>(2));
        BOOST_TEST(iarr2[1][SITE_1] == 2);
        BOOST_TEST(iarr2[1][SITE_2] == 2);
        BOOST_TEST(m1d2[SITE_1][1] == 2);
        BOOST_TEST(m1d2[SITE_2][1] == 2);
    }

    {
        SetActiveSites(list_of(SITE_1));

        ArrayOfIntM iarr1(1, 1);
        ArrayOfEnumM<TM_RESULT> earr1(1, static_cast<TM_RESULT>(1));
        IntM1D m1d1(1, 1);

        BOOST_REQUIRE(iarr1.GetSize() == 1);
        BOOST_REQUIRE(earr1.GetSize() == 1);
        BOOST_REQUIRE(m1d1.GetSize() == 1);

        BOOST_TEST(earr1[0][SITE_1] == static_cast<TM_RESULT>(1));
        BOOST_TEST(earr1[0][SITE_2] == static_cast<TM_RESULT>(1));
        BOOST_TEST(iarr1[0][SITE_1] == 1);
        BOOST_TEST(iarr1[0][SITE_2] == 1);
        BOOST_TEST(m1d1[SITE_1][0] == 1);
        BOOST_TEST(m1d1[SITE_2][0] == 1);

        SetActiveSites(list_of(SITE_1)(SITE_2));

        BOOST_TEST(earr1[0][SITE_1] == static_cast<TM_RESULT>(1));
        BOOST_TEST(earr1[0][SITE_2] == static_cast<TM_RESULT>(1));
        BOOST_TEST(iarr1[0][SITE_1] == 1);
        BOOST_TEST(iarr1[0][SITE_2] == 1);
        BOOST_TEST(m1d1[SITE_1][0] == 1);
        BOOST_TEST(m1d1[SITE_2][0] == 1);
    }
}


BOOST_AUTO_TEST_SUITE_END()
