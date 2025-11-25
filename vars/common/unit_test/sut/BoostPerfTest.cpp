#include <unit_test/BoostTestSut.h>

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include <iostream>
#include <vector>
#include <string>

#include "UnitTestSupport.h"
#include <boost/algorithm/string/erase.hpp>
#include <boost/assign/list_of.hpp>
#include <boost/typeof/typeof.hpp>
using namespace UTL;
using UTL_SV_Helpers::ClearScalarValue;
using namespace boost::assign;
using namespace LTXC::UnitTest;

bool Setup()
{
    extern bool LoadDrivers(const std::vector<std::string> & vec);
    if (!LoadDrivers(std::vector<std::string> ()))
        return false;
    SetLoadedSites(list_of(UTL::SITE_1)(UTL::SITE_2));
    SetActiveSites(list_of(UTL::SITE_1)(UTL::SITE_2));
    return true;
}
RUN_TESTS_WITH_SETUP(&Setup,NULL);

#ifndef DEBUG

BOOST_AUTO_TEST_CASE_TEMPLATE( All1D, T, s1d_test_types )
{
    size_t loops = 200;
    size_t size = 10000000;
    T s1d(size);
    std::cout << __PRETTY_FUNCTION__ << '\n';
    {
        Timer tm("s1d = 1", size * loops);
        for(size_t it = 0; it < loops; ++it)
        {
            s1d = 1;
        }
    }
    {
        Timer tm("s1d += 1", size * loops);
        for(size_t it = 0; it < loops; ++it)
        {
            s1d += 1;
        }
    }
    {
        Timer tm("s1d -= 1", size * loops);
        for(size_t it = 0; it < loops; ++it)
        {
            s1d -= 1;
        }
    }
    {
        Timer tm("s1d *= 1", size * loops);
        for(size_t it = 0; it < loops; ++it)
        {
            s1d *= 1;
        }
    }
    {
        Timer tm("s1d /= 1", size * loops);
        for(size_t it = 0; it < loops; ++it)
        {
            s1d /= 1;
        }
    }
    // {
    //     Timer tm("s1d %= 1", size * loops);
    //     for(size_t it = 0; it < loops; ++it)
    //     {
    //         s1d %= 1;
    //     }
    // }
    // {
    //     Timer tm("s1d <<= 1", size * loops);
    //     for(size_t it = 0; it < loops; ++it)
    //     {
    //         s1d <<= 1;
    //     }
    // }
    // {
    //     Timer tm("s1d >>= 1", size * loops);
    //     for(size_t it = 0; it < loops; ++it)
    //     {
    //         s1d >>= 1;
    //     }
    // }
    // {
    //     Timer tm("s1d &= 1", size * loops);
    //     for(size_t it = 0; it < loops; ++it)
    //     {
    //         s1d &= 1;
    //     }
    // }
    // {
    //     Timer tm("s1d |= 1", size * loops);
    //     for(size_t it = 0; it < loops; ++it)
    //     {
    //         s1d |= 1;
    //     }
    // }
    // {
    //     Timer tm("s1d ^= 1", size * loops);
    //     for(size_t it = 0; it < loops; ++it)
    //     {
    //         s1d ^= 1;
    //     }
    // }
}

#else

BOOST_AUTO_TEST_CASE(IgnoreDebug)
{
}

#endif
