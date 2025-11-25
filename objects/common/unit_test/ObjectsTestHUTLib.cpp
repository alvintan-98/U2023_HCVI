////////////////////////////////////////////////////////////////////////////////
//
// Author:      Sean Hunter
// Module:      ObjectsTestHUTLib.cpp
// Created:     Sep 10, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              09/10/10       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdlib.h>
#include <string>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stgcore/licensing/client/Licensing.h"
#include <unit_test/LtxUtso.h>
#include <Unison.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

TEST(ObjectsTest)
{
    StringS tsName = getenv("LTX_TESTER");
    CHECK_EQUAL(tsName,TestProg.GetLotInfo("TesterName"));
    CHECK_EQUAL(tsName,TestProg.GetLotInfo("TsName"));
}

// LICENSE TEST ****************************************************************

TEST(LicenseTest)
{
    using namespace stgcore::Licensing;

    if (NumberOfKeysCheckedOut("Development"))
        throw std::runtime_error("This test needs to be ran in production mode on a machine connected to a tester.");

    CHECK(!TestAndCheckoutHW("Test1", 2));
    CHECK(TestAndCheckoutHW("SCAN", 1));

    CHECK(NumberOfKeysCheckedOut("SCAN") == 1);
    CHECK(NumberOfKeysCheckedOut("Production") == 1);
    CHECK(NumberOfKeysCheckedOut("Development") == 0);
}

//==============================================================================
