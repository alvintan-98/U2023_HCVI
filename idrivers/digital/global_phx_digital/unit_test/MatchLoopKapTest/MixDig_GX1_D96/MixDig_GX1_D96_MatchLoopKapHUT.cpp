////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Module:      MixDig_GX1_D96_MatchLoopKapHUT.cpp (MixDig_GX1_D96)
//
// Description:
//      Hardware unit test for testing Match, Loop, KAP operation.
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("MixDig_GX1_D96_MatchLoopKapHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("MixDig_GX1_D96_MatchLoopKapHUT.una", "MixDig_GX1_D96_MatchLoopKapHUTLIB.utso", PreSetupPattern);
