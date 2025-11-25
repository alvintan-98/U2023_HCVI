////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPD96MultiTimeDomainTestHUT.cpp
//
// Description:
//	Hardware unit test for testing MP and D96 MultiTimeDomain operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("MPD96MultiTimeDomainTest.una", "MP");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "MPD96MultiTimeDomainTest.una", "MPD96MultiTimeDomainTestLIB.utso", PreSetupPattern);
