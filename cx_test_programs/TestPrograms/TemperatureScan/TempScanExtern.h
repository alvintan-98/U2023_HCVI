/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// Functions

extern UINT CheckTempScan (int slot);
extern "C" TESTAPP_API void CheckTempScan_Initialize();
extern "C" TESTAPP_API void CheckTempScan_Finish();

// Data

typedef struct {
	int		slot;
	double	temperature;
} BoardTemperature;

extern   BoardTemperature	temperatureAWG[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureAWGHR[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDIG[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDIGHR[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDIGHS[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDPC[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDSP[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDSPHR[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureDSQ[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureHVDP[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureOVI[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperaturePPVI[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureRF16[OEM_TOTAL_SLOTS];
extern   BoardTemperature	temperatureSBA[OEM_TOTAL_SLOTS];

extern   BoardTemperature	SbaSlot1Temperature;

extern	double	t_low_limit, t_mid_limit, t_high_limit;

extern	UINT	g_testStatus;