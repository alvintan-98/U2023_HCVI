// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"

bool PreSetupPattern()
{
    return true;
}


LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "matrixHvviHUT.una", "matrixHvviLIB.utso", PreSetupPattern);
