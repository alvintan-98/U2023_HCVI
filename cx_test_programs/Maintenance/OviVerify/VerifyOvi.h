/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "memory.h"

extern bool g_passFlag;

extern bool InitializeCalVerify       (UINT slot);
extern bool VerifyForceVoltage        (UINT slot);
extern bool VerifyMeasureVoltage      (UINT slot);
extern bool VerifyForceCurrent        (UINT slot);
extern bool VerifySmallForceCurrent   (UINT slot);
extern bool VerifyMeasureCurrent      (UINT slot);
extern bool VerifySmallMeasureCurrent (UINT slot);
extern bool VerifyDifferentialMeasure (UINT slot);
extern bool VerifyVoltageClamps       (UINT slot);
extern bool VerifyCurrentClamps       (UINT slot);
extern bool VerifyCalTemperature      (UINT slot);

extern void CleanupCalVerify          (UINT slot);
extern void VerifyForceVoltage2		  (UINT slot, unsigned int port);

#define METER_BOX 22
#define OVI_AUTONUM -10000

