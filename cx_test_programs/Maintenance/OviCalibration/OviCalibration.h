/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "MSVSDefs.h"

#define METER_BOX 22
#define OVICAL_AUTONUM -10000

extern bool passFlagStatus(UINT slotNum);

extern bool InitializeCal           (UINT slot);
extern bool CalForceVoltage         (UINT slot);
extern bool CalMeasureVoltage       (UINT slot);
extern bool CalForceCurrent         (UINT slot);
extern bool CalMeasureCurrent       (UINT slot);
extern void CleanupCal              (UINT slot);

