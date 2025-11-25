//
// TestSerdesLevelsSupportEUT.cpp
//
/***
#include <PSeq.hxx>
#include <RunTimeData.hxx>
#include <Device.hxx>
#include <PinGroupExpr.hxx>
#include <rtus_stubs.h>
***/
#include <unit_test/LtxEutMacros.h>
/***
#include <Unison.h>
#include <BaseObjSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <dev/UTLDriverManager.h>
***/
#include "UTLCommonDigitalSupport.h"
#include "vector"

bool PreSetup(void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
    return true;
}


bool PostSetup(void)
{
    // Intentionally left blank
    // Useful for debugging to put break-point before test program loading
//    UTLCreateHWConstraintsExpr (); //???
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("TestSerdesLevelsSupportLIB.utso",
                                             "TestSerdesLevelsSupportEUT.uno",
                                              PreSetup, PostSetup);
