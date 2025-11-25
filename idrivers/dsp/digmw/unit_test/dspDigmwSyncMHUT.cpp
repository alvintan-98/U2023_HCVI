// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("dspDigmwSyncMHUT.una","D96");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "dspDigmwSyncMHUT.una", PreSetupPattern);
