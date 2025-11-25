/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "TestExecApi.h"

#define FANCHECKER_VERSION	"1.0"
#define PATTERNNAME_FANCHECKER "Fanchecker.do"
// Functions


extern CCV_STATE CheckTempScan (int slot);
extern "C" TESTAPP_API CCV_STATE CheckTempScan_Initialize();
extern "C" TESTAPP_API CCV_STATE CheckTempScan_Finish();

extern	bool isInstrCompatible(int InstSlot);

// Data

typedef struct {
	int		slot;
	double	temperature;
} BoardTemperature;

extern   BoardTemperature	temperatureDPC[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureSBA[OEM_TOTAL_SLOTS];
extern   BoardTemperature	SbaSlot1Temperature;
extern   BoardTemperature	temperaturePECFX[OEM_TOTAL_SLOTS];

extern	double	t_low_limit, t_mid_limit, t_high_limit;

extern  EV_Pgid allSelectedPins;
