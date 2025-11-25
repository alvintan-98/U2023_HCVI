/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

#define CMR1					"CMR1"
#define CMR2					"CMR2"
#define HVVICK_AUTONUM -10000

extern bool g_passFlag;

// checker
extern CCV_STATE InitializeHvviChecker   (UINT slot, SYS_TYPE system);
extern bool      CleanupHvviChecker      (UINT slot);
extern bool      TestEEProm              (UINT slot);
extern bool      TestFPGA                (UINT slot);
extern bool      TestThermometer         (UINT slot);
extern bool      TestDiagRegisters       (UINT slot);
extern bool      Test_ForceV_MeasV       (UINT slot);
extern bool      Test_Differential_MeasV (UINT slot);
extern bool      Test_ForceV_Meas_ZeroI  (UINT slot);
extern bool      Test_ForceI_MeasClampV  (UINT slot);
extern bool      Test_Modulation         (UINT slot);
extern bool      Test_Chan_to_Chan       (UINT slot);
extern bool      TestClampAlarms         (UINT slot);
extern bool      TestGateAlarms          (UINT slot);
extern bool      TestSyncBus             (UINT slot);
extern bool      TestPowerRails          (UINT slot);
extern bool      TestPowerMetering       (UINT slot);
extern bool      TestTransientDetect     (UINT slot);
extern bool      RelayStatus             (UINT slot);
