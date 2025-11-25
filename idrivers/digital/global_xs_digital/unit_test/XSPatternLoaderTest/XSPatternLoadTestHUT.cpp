// ***************************************************************************** 
// File:     XSPatternLoaderTestHUT.cpp
// Header:   
// Created: 6/12/2015 Gary Tellgren
// ***************************************************************************** 

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("XSPatternLoadTestHUT.una","FX");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSPatternLoadTestHUT.una", PreSetupPattern);
