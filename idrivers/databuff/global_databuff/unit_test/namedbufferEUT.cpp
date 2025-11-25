//-----------------------------------------------------------------------------
// namedbufferEUT.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"
#include "TestProg.hxx"
#include "dev/UTLDriver.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------

bool PreSetup(void)
{
    return true;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("namedbufferLIB.utso",  "namedbufferEUT.uno", PreSetup, PostSetup);
