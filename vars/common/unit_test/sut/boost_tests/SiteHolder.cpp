#include "SiteHolder.h"

class Data
{
public:
    Data() : value(0)
    {

    }
    ~Data()
    {

    }
    Data & operator=(int v)
    {
        value = v;
        return *this;
    }
    bool operator==(int v) const
    {
        return value == v;
    }

    operator int() const
    {
        return value;
    }
private:

    int value;
};

template class UTL::SV::Sites::SiteHolder<Data>;
typedef UTL::SV::Sites::SiteHolder<Data> data_holder;

BOOST_AUTO_TEST_SUITE(SiteHolderTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    data_holder d1;
    const data_holder & const_d1 = d1;

    for(UTL::SITE site : GetLoadedSites())
    {
        BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(site));
        BOOST_REQUIRE_EQUAL(false, const_d1.SiteHasPointer(site));
    }

    BOOST_REQUIRE_EQUAL(GetLoadedSites().size(), d1.GetData().size());

    d1(SITE_1) = 5;
    BOOST_REQUIRE_EQUAL(5, d1(SITE_1));
    BOOST_REQUIRE_EQUAL(5, static_cast<int>(d1(SITE_1)));
    BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(SITE_1));
    BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_2));
    BOOST_REQUIRE_EQUAL(5, const_d1(SITE_1));
    BOOST_REQUIRE_EQUAL(true, const_d1.SiteHasPointer(SITE_1));
    BOOST_REQUIRE_EQUAL(false, const_d1.SiteHasPointer(SITE_2));

    d1.ClearSite(SITE_1);

    for(UTL::SITE site : GetLoadedSites())
    {
        BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(site));
        BOOST_REQUIRE_EQUAL(false, const_d1.SiteHasPointer(site));
    }

    data_holder::ptr_type ptr = boost::make_shared<Data>();
    *ptr = 42;

    d1.SetSite(SITE_2, ptr);
    BOOST_REQUIRE_EQUAL(42, d1(SITE_2));
    BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_1));
    BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(SITE_2));
    BOOST_REQUIRE_EQUAL(42, const_d1(SITE_2));
    BOOST_REQUIRE_EQUAL(false, const_d1.SiteHasPointer(SITE_1));
    BOOST_REQUIRE_EQUAL(true, const_d1.SiteHasPointer(SITE_2));

    BOOST_REQUIRE_THROW(d1(SITE_3), std::runtime_error);
    BOOST_REQUIRE_THROW(const_d1(SITE_3), std::runtime_error);
    BOOST_REQUIRE_THROW(d1.SetSite(SITE_3, ptr), std::runtime_error);
    BOOST_REQUIRE_THROW(d1.SiteHasPointer(SITE_3), std::runtime_error);
}

BOOST_AUTO_TEST_CASE(LoadedSitesChange)
{
    data_holder d1;
    {
        UT_LoadedSitesContext ctx(list_of(SITE_1)(SITE_2)(SITE_3));
        d1(SITE_1) = 1;
        d1(SITE_2) = 2;
        d1(SITE_3) = 3;
        for(UTL::SITE site : GetLoadedSites())
        {
            BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(site));
        }

        {
            UT_LoadedSitesContext ctx2(list_of(SITE_1)(SITE_2)(SITE_5)(SITE_6));

            BOOST_REQUIRE_THROW(d1.SiteHasPointer(SITE_3), std::runtime_error);

            BOOST_REQUIRE_EQUAL(1, d1(SITE_1));
            BOOST_REQUIRE_EQUAL(2, d1(SITE_2));

            BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_5));
            BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_6));

            BOOST_REQUIRE_EQUAL(4, d1.GetData().size());

            d1(SITE_5) = 5;
            d1(SITE_6) = 6;

            BOOST_REQUIRE_EQUAL(5, d1(SITE_5));
            BOOST_REQUIRE_EQUAL(6, d1(SITE_6));

            { // Sites: 2, 6
                UT_LoadedSitesContext ctx2(list_of(SITE_2)(SITE_6));

                BOOST_REQUIRE_EQUAL(2, d1.GetData().size());
                BOOST_REQUIRE_EQUAL(2, d1(SITE_2));
                BOOST_REQUIRE_EQUAL(6, d1(SITE_6));

                BOOST_REQUIRE_THROW(d1(SITE_1), std::runtime_error);
                BOOST_REQUIRE_THROW(d1(SITE_3), std::runtime_error);
                BOOST_REQUIRE_THROW(d1(SITE_4), std::runtime_error);
                BOOST_REQUIRE_THROW(d1(SITE_5), std::runtime_error);
            }
            // Sites: 1, 2, 5, 6 (Data in 2, 6)
            BOOST_REQUIRE_EQUAL(2, d1(SITE_2));
            BOOST_REQUIRE_EQUAL(4, d1.GetData().size());

            BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_1));
            BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(SITE_2));
            BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_5));
            BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(SITE_6));
        }
        // Sites: 1, 2, 3 (Data in 2)
        BOOST_REQUIRE_EQUAL(3, d1.GetData().size());

        BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_1));
        BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(SITE_2));
        BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_3));
    }
    // Sites: 1, 2 (Data in 2)
    BOOST_REQUIRE_EQUAL(2, d1(SITE_2));
    BOOST_REQUIRE_EQUAL(2, d1.GetData().size());

    BOOST_REQUIRE_EQUAL(false, d1.SiteHasPointer(SITE_1));
    BOOST_REQUIRE_EQUAL(true, d1.SiteHasPointer(SITE_2));
    BOOST_REQUIRE_THROW(d1.SiteHasPointer(SITE_3), std::runtime_error);
    BOOST_REQUIRE_THROW(d1.SiteHasPointer(SITE_5), std::runtime_error);
    BOOST_REQUIRE_THROW(d1.SiteHasPointer(SITE_6), std::runtime_error);
}


BOOST_AUTO_TEST_SUITE_END()

