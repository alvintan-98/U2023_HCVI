/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

extern bool g_passFlag;
extern bool g_loadboard_and_power_ok;

extern bool      InitializeCalVerify      (UINT slot);
extern CCV_STATE VerifyForceVoltage       (UINT slot);
extern CCV_STATE VerifyMeasureVoltage     (UINT slot);
extern CCV_STATE VerifyForceCurrent       (UINT slot);
extern CCV_STATE VerifySmallForceCurrent  (UINT slot);
extern CCV_STATE VerifyMeasureCurrent     (UINT slot);
extern CCV_STATE VerifySmallMeasureCurrent(UINT slot);
extern CCV_STATE VerifyDifferentialMeasure(UINT slot);
extern CCV_STATE VerifyCalTemperature     (UINT slot);
extern CCV_STATE VerifyVoltageClamps      (UINT slot);
extern CCV_STATE VerifyCurrentClamps      (UINT slot);
extern void      CleanupCalVerify         (UINT slot);

#define METER_BOX 22
#define VI16VRF_AUTONUM -10000
#undef  AUTONUM
#define AUTONUM -10000


