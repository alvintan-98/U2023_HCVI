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
#include "Device.hxx" // for TR_FindSymbol
#include "UTLDriverManager.h"
#include "UTLDriver.h"
#include "UTLPropertyManager.h"
#include "UTL_ModelInterface.h"

const char *UNA_FILE("XSWFCaptureHUT.una");
const char *adapterboardName("D96GX_QuadSites_PerInstrument_Adapterboard");
const char *utsoName("XSWFCaptureLIB.utso");

bool PreSetup()
{
    bool status = CompilePatterns(UNA_FILE);
    return status;
}

bool PostSetup(void)
{
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol(adapterboardName, EV_LOADBOARD));

    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP(utsoName, UNA_FILE, PreSetup, PostSetup);
