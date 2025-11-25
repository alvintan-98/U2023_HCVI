/*

 * Copyright (c) 2000 StepTech Inc.

 * All Rights Reserved

 */

#ifdef WIN32

#include "resource.h"

#else

DRIVER_API UINT DpcCalibration(int slot, VERIFY_TYPE type, unsigned long * abort_flag);

#endif

// December 2003 Added Data Display to PMU Measure I CM Calibration
// August 2003 Commod Mode Gain & Offset added to PMU Measure I
// October 24, 2002, New data display logic
// August 15, 2001, Clean Up and modified per driver change - Input Value Limited
#define DPC_DC_CALIBRATION_VER		"R11.3.3-01"
#define DPCCAL_AUTONUM              -10000

