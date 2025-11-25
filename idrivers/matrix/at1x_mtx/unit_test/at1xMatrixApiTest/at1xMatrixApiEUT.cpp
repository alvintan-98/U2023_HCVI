#include "unit_test/LtxEutMacros.h"
#include "UTLCommonDigitalSupport.h"
#include "vector"
#include <dlfcn.h>

#include <iostream>

using namespace std;

#define UNA_FILE "at1xMatrixApiEUT.una"

///////////////////////////////////////////////////////////////////////////////
bool PreSetup(void)
{
    return true;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("at1xMatrixApiLIB.utso", UNA_FILE, PreSetup, PostSetup);
