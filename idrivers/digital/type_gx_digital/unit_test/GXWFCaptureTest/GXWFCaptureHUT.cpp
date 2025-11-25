////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Davit Baghdasaryan
// Module:      GXWFCaptureEUT.cpp
//
// Description:
//	Software unit test for testing GX Waveform Capture algorithms.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>
#include "symtab.hxx"
#include "set"
#include "iosfwd"
#include "expr.hxx"
#include "stage_dependencies.h"
#include "UTLDriverManager.h"

#define UNO_FILE "GXWFCaptureHUT.una"

bool PreSetup()
{
    bool status = CompilePatterns("GXWFCaptureHUT.una");
    return status;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNO_FILE, "GXWFCaptureLIB.utso", PreSetup);
