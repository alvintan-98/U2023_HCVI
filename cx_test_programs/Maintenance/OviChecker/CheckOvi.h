/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "memory.h"

extern BOOL isCCV;
extern bool g_passFlag;

extern bool InitializeChecker   (UINT slot);
extern bool TestEEProm          (UINT slot);
extern bool TestThermometer     (UINT slot);
extern bool TestFPGA            (UINT slot);
extern bool TestDiagRegisters   (UINT slot);
extern bool TestCBits           (UINT slot);
extern bool TestForceVMeasV     (UINT slot);
extern bool TestModulation      (UINT slot);
extern bool TestADCSampling     (UINT slot);  
extern bool Test10VRef          (UINT slot);
extern bool TestForceIMeasClampV(UINT slot);
extern bool TestForceVMeasZeroI (UINT slot);
extern bool TestChanneltoChannel(UINT slot);
extern bool TestSyncBus         (UINT slot);
extern bool TestAlarms          (UINT slot);
extern bool TestDifferentialMeasure (UINT slot);
extern void CleanupChecker      (UINT slot);
extern bool CheckAnalogRelays   (UINT slot);

#undef  AUTONUM
#define AUTONUM        -10000
#define OVICHK_AUTONUM -10000

