// ***************************************************************************** 
// File:     XSTimingResolverTestHUT.cpp
// Header:   
// Created:  7/16/2011 Henk Zantman
// ***************************************************************************** 

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
  return CompilePatterns("XSWFCompilerTestHUT.una","FX");
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSWFCompilerTestHUT.una", PreSetupPattern);
