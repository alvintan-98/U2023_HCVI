////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen 
// Module:      GXBurstTestHUT.cpp
//
// Description:
//	Hardware unit test for testing GX PatternBurst operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "core/testerbus/manager/TesterBusIf.h"
#include "dev/UnisonDriver.h"
#include "TestProg.hxx"
#include "dev/UTLDriver.h"

#include <unit_test/LtxHutMacros.h>

bool PreSetup(void)
{
  return CompilePatterns("GXBurstTestHUT.una", "GX");
}



LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP( "GXBurstTestHUT.una", "GXBurstTestHUTLIB.utso", PreSetup);
