
// Copyright (c) 2005 LTX Inc.
// All Rights Reserved

#include "GOemTester.h"

extern bool g_passFlag;

extern CCV_STATE InitializeChecker   (UINT slot);
extern CCV_STATE TestEEProm          (UINT slot);
extern CCV_STATE TestThermometer     (UINT slot);
extern CCV_STATE TestFPGA            (UINT slot);
extern CCV_STATE TestDiagRegisters   (UINT slot);
extern CCV_STATE TestForceVMeasV     (UINT slot);
extern CCV_STATE TestADCSampling     (UINT slot);  
extern CCV_STATE Test10VRef          (UINT slot);
extern CCV_STATE TestForceIMeasClampV(UINT slot);
extern CCV_STATE TestForceVMeasZeroI (UINT slot);
extern CCV_STATE TestChanneltoChannel(UINT slot);
extern CCV_STATE TestSyncBus         (UINT slot);
extern CCV_STATE TestAlarms          (UINT slot);
extern CCV_STATE TestDifferentialMeasure (UINT slot);
extern CCV_STATE TestAnalogRelays    (UINT slot);
extern void      CleanupChecker      (UINT slot);

#define VI16CK_AUTONUM -10000   // Obsolete
#undef  AUTONUM
#define AUTONUM -10000

