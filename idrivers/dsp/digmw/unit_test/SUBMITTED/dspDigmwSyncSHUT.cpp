// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("dspDigmwSyncSHUT.una");
}


LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "dspDigmwSyncSHUT.una", "dspDigmwSyncSLIB.utso", PreSetupPattern);
