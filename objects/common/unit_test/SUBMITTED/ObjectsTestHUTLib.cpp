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

//==============================================================================
