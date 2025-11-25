/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

#define METER_BOX 22

#define VI16BCAL_AUTONUM -10000
#undef  AUTONUM
#define AUTONUM -10000

extern bool g_loadboard_and_power_ok;
extern bool g_passFlag;

extern bool      InitializeCalB                  (UINT slot);
extern CCV_STATE CalBCMR                         (UINT slot);
extern CCV_STATE CalBForceVoltage                (UINT slot);
extern CCV_STATE CalBMeasureVoltage              (UINT slot);
extern CCV_STATE CalBForceCurrent                (UINT slot);
extern CCV_STATE CalBMeasureCurrent              (UINT slot);
extern CCV_STATE CleanupCalB                     (UINT slot);
extern CCV_STATE CalMeasureDifferentialVoltage   (UINT slot);



