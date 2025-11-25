/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

#define METER_BOX 22

#define VI16CAL_AUTONUM -10000
#undef  AUTONUM
#define AUTONUM -10000

extern bool g_loadboard_and_power_ok;
extern bool g_passFlag;

extern bool InitializeCal                (UINT slot);
extern CCV_STATE CalForceVoltage         (UINT slot);
extern CCV_STATE CalMeasureVoltage       (UINT slot);
extern CCV_STATE CalForceCurrent         (UINT slot);
extern CCV_STATE CalMeasureCurrent       (UINT slot);
extern CCV_STATE CleanupCal              (UINT slot);



