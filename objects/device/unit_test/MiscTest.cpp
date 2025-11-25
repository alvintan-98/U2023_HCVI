////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "Device.hxx"
#include "object_load.hxx"

//-----------------------------------------------------------------------------
TEST(ASCII)
{
    Loadboard *lbd = static_cast<Loadboard *>(TR_FindSymbol("Loadboard1", EV_LOADBOARD));
    CHECK(lbd);

    // remove the previous file
    unlink("save.uno");

    // save to a file
    ObjectProcess::StandAloneSaving("save.uno", lbd);

    // compare the saved file ignoring the first line
    CHECK(system("diff -I Unison: Misc.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("Misc.uno")
