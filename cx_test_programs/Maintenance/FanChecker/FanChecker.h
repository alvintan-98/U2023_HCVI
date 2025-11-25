/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "resource.h"
#include "GOemTester.h"

#define FANCHECKER_VERSION	"1.0"
#define PATTERNNAME_FANCHECKER "Fanchecker.do"
// Functions


extern CCV_STATE CheckTempScan (int slot);
extern "C" TESTAPP_API CCV_STATE CheckTempScan_Initialize();
extern "C" TESTAPP_API CCV_STATE CheckTempScan_Finish();


// Data

typedef struct {
	int		slot;
	double	temperature;
} BoardTemperature;

extern   BoardTemperature	temperatureDPC[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureSBA[OEM_TOTAL_SLOTS];
extern   BoardTemperature	SbaSlot1Temperature;

extern void TakeDieTemperatures (int slot, char *message);
extern	double	t_low_limit, t_mid_limit, t_high_limit;

extern	CCV_STATE	g_testStatus;
