////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Module:      MTD_MP1_GX1D96_MatchLoopKapHUT.cpp (MTD_MP1_GX1D96)
//
// Description:
//      Hardware unit test for testing MTD Loop, Match, KAP in operation.
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("MTD_MP1_GX1D96_MatchLoopKapHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("MTD_MP1_GX1D96_MatchLoopKapHUT.una", "MTD_MP1_GX1D96_MatchLoopKapHUTLIB.utso", PreSetupPattern);
