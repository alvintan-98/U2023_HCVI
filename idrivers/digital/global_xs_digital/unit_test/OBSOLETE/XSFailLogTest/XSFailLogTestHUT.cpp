////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      XSFailLogTestHUT.cpp
// Created:     March 3, 2011
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    return CompilePatterns("XSFailLogTestHUT.una", "FX");  // compile the patterns for the X-Series tester.
}

LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "XSFailLogTestHUT.una", PreSetupPattern);
