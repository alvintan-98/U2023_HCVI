////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Module:      MTD_GX1_GX1_GX1_MatchLoopKapHUT.cpp
//
// Description:
//      Hardware unit test for testing Match, Loop, KAP operation.
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("MTD_GX1_GX1_GX1_MatchLoopKapHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("MTD_GX1_GX1_GX1_MatchLoopKapHUT.una", "MTD_GX1_GX1_GX1_MatchLoopKapHUTLIB.utso", PreSetupPattern);
