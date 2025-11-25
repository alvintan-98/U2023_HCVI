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

#include <unit_test/LtxEutMacros.h>
#include "TestProg.hxx"
#include "UTL_ModelInterface.h"


bool PreSetup()
{
    bool status = CompilePatterns("GXWFCaptureEUT.uno");
    return status;
}

bool PostSetup(void)
{
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("D96GX_QuadSites_PerInstrument_Adapterboard", EV_LOADBOARD));

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GXWFCaptureLIB.utso", "GXWFCaptureEUT.uno", PreSetup, PostSetup);
