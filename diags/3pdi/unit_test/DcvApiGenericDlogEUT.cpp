//-----------------------------------------------------------------------------
// DcvApiGenericDlogEUT.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxEutMacros.h"

bool PreSetup()
{
	return true;
}

bool PostSetup()
{
	return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("DcvApiGenericDlogLIB.utso", "DcvApiGenericDlogEUT.uno", PreSetup, PostSetup);
