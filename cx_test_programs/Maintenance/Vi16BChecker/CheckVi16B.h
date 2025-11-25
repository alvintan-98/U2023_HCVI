
// Copyright (c) 2005 LTX Inc.
// All Rights Reserved

// #include "GOemTester.h"
#pragma once
#include "MSVSDefs.h"

extern bool g_passFlag;

extern void InitializeChecker    (UINT slot);
extern bool TestBEEProm          (UINT slot);
extern bool TestBThermometer     (UINT slot);
extern bool TestBFPGA            (UINT slot);
extern bool TestBReadbackRegs	 (UINT slot);
extern bool TestBDiagRegisters   (UINT slot);
extern bool TestBForceVMeasV     (UINT slot);
extern bool TestBADCSampling     (UINT slot);  
extern bool TestB10VRef          (UINT slot);
extern bool TestBForceIMeasClampV(UINT slot);
extern bool TestBForceVMeasZeroI (UINT slot);
extern bool TestBChanneltoChannel(UINT slot);
extern bool TestBSyncBus         (UINT slot);
extern bool TestBAlarms          (UINT slot);
extern bool TestBDifferentialMeasure (UINT slot);
extern bool TestBAnalogRelays    (UINT slot);
extern void CleanupCheckerB      (UINT slot);

#define VI16BCHK_AUTONUM -10000 // Obsolete
#undef  AUTONUM
#define AUTONUM -10000

