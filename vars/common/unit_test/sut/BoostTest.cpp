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

#include "boost_tests/HeaderCheck.cpp"
#include "boost_tests/SiteHolder.cpp"
#include "boost_tests/Bugs.cpp"
#include "boost_tests/Comparison.cpp"
#include "boost_tests/Operators.cpp"
#include "boost_tests/Assignment.cpp"
#include "boost_tests/Index.cpp"
#include "boost_tests/Methods1.cpp"
#include "boost_tests/Resize.cpp"
#include "boost_tests/Slice.cpp"
#include "boost_tests/Globals.cpp"
#include "boost_tests/ArrayOf.cpp"
#include "boost_tests/UTL_VOID.cpp"
#include "boost_tests/GetText.cpp"
#include "boost_tests/ScalarTest.cpp"

//#include "boost_tests/ScalarTest.cpp"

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
