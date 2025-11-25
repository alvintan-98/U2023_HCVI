// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

// If there are patterns to compile for this HUT then include this
bool PreSetupPattern()
{
  return CompilePatterns("<uniqueName>HUT.una");
}

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"

// If there are patterns to compile for this HUT then execute the HUT like this
LOAD_RUN_APPLICATION_WITH_PRE_SETUP("<uniqueName>.una",PreSetupPattern) 

// But if there are no patterns for this HUT then execute the HUT like this
LOAD_RUN_APPLICATION("<uniqueName>.una")
