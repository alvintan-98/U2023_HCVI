////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PDWFCaptureEUT.cpp
//
// Description:
//	Software unit test for testing PD Waveform Capture algorithms.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>
#include "symtab.hxx"
#include "set"
#include "iosfwd"
#include "expr.hxx"
#include "stage_dependencies.h"
#include "UTLDriverManager.h"

#define UNO_FILE "PDWFCaptureHUT.una"

bool PreSetup()
{
    bool status = CompilePatterns("PDWFCaptureHUT.una");
    return status;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNO_FILE, "PDWFCaptureLIB.utso", PreSetup);
