/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

extern bool g_loadboard_and_power_ok;
extern bool g_passFlag;

extern bool      InitializeCalVerifyB        (UINT slot);
extern CCV_STATE VerifyBForceVoltage         (UINT slot);
extern CCV_STATE VerifyBMeasureVoltage       (UINT slot);
extern CCV_STATE VerifyBForceCurrent         (UINT slot);
extern CCV_STATE VerifyBSmallForceCurrent    (UINT slot);
extern CCV_STATE VerifyBMeasureCurrent       (UINT slot);
extern CCV_STATE VerifyBSmallMeasureCurrent  (UINT slot);
extern CCV_STATE VerifyBDifferentialMeasure  (UINT slot);
extern CCV_STATE VerifyBCalTemperature       (UINT slot);
extern CCV_STATE VerifyBVoltageClamps        (UINT slot);
extern CCV_STATE VerifyBCurrentClamps        (UINT slot);
extern void      CleanupCalVerifyB           (UINT slot);

#define METER_BOX 22
#define VI16BVRF_AUTONUM -10000
#undef  AUTONUM
#define AUTONUM -10000


