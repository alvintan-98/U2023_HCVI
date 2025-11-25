////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation 2017
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxSutMacros.h"
#include "UTL_ModelSupport.h"

//-----------------------------------------------------------------------------
TEST(Test)
{
    CHECK(UTLRuntimeSupport::TestAndCheckoutLicense("SCAN"));
    CHECK(!UTLRuntimeSupport::TestAndCheckoutLicense("Test1",10));
}

SIMPLE_RUN_ALL()
