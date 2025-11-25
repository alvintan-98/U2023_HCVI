////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPPatSequencerTestHUT.cpp
//
// Description:
//      Hardware unit test for testing MP Pattern Sequencer operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPPatSequencerTestHUT.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPPatSequencerTestHUT.una", "MPPatSequencerTestLIB.utso", PreSetupPattern);
