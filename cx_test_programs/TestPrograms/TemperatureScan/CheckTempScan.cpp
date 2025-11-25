/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "TemperatureScan.h"
#include "TempScanExtern.h"

// GLOBALs

  BoardTemperature	temperatureAWG[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureAWGHR[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDIG[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDIGHR[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDIGHS[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDPC[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDSP[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDSPHR[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureDSQ[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureHVDP[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureOVI[OEM_TOTAL_SLOTS];
  BoardTemperature	temperaturePPVI[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureRF16[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureSBA[OEM_TOTAL_SLOTS];

  BoardTemperature	SbaSlot1Temperature;

  double	t_low_limit, t_mid_limit, t_high_limit;

  UINT		g_testStatus = CCV_FAILED;

// Utilities

BOOL TestDLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment, BOOL display = FALSE);
double Calculate_Low_Temp ( void );
double Calculate_High_Temp ( void );

// Main Test

UINT CheckTempScan (int slot)
{
  char		buff[128];
  int		i;
  BOOL		l_status;
  double	temperature_lowest = 0.0, temperature_highest = 0.0;

	// Code Strats HERE

	l_status = TRUE;
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
		if (sba->IsSba(i)) {
			temperatureSBA[i].temperature = sba->ReadTemperature(i);
			temperatureSBA[i].slot = i;
			if (i==1) {
				SbaSlot1Temperature.temperature = temperatureSBA[i].temperature;
				SbaSlot1Temperature.slot = i;
			}
			sprintf (buff, "Slot # %d, T %fl", temperatureSBA[i].slot, temperatureSBA[i].temperature);
			l_status = TestDLog (0, "    SBA", temperatureSBA[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((awg != NULL) && awg->IsAwg(i)) {
			temperatureAWG[i].temperature = awg->ReadTemperature(i);
			temperatureAWG[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureAWG[i].slot, temperatureAWG[i].temperature);
			l_status &= TestDLog (0, "    AWG", temperatureAWG[i].temperature, t_low_limit, t_high_limit, U_deg_C,buff, TRUE);
		}
		else if ((awghr != NULL) && awghr->IsAwg(i)) {
			temperatureAWG[i].temperature = awghr->ReadTemperature(i);
			temperatureAWG[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureAWGHR[i].slot, temperatureAWGHR[i].temperature);
			l_status &= TestDLog (0, "    AWGHR", temperatureAWGHR[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dig != NULL) && dig->IsDig(i)) {
			temperatureDIG[i].temperature = dig->ReadTemperature(i);
			temperatureDIG[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDIG[i].slot, temperatureDIG[i].temperature);
			l_status &= TestDLog (0, "    DIG", temperatureDIG[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dighr != NULL) && dighr->IsDig(i)) {
			temperatureDIG[i].temperature = dighr->ReadTemperature(i);
			temperatureDIG[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDIGHR[i].slot, temperatureDIGHR[i].temperature);
			l_status &= TestDLog (0, "    DIGHR", temperatureDIGHR[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dpc != NULL) && dpc->IsDpc(i)) {
			temperatureDPC[i].temperature = ddp->ReadTemperature(i);
			temperatureDPC[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDPC[i].slot, temperatureDPC[i].temperature);
			l_status &= TestDLog (0, "    DPC", temperatureDPC[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dsp != NULL) && dsp->IsDsp(i)) {
			temperatureDSP[i].temperature = dsp->ReadTemperature(i);
			temperatureDSP[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDSP[i].slot, temperatureDSP[i].temperature);
			l_status &= TestDLog (0, "    DSP", temperatureDSP[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dsphr != NULL) && dsphr->IsDspHR(i)) {
			temperatureDSPHR[i].temperature = dsphr->ReadTemperature(i);
			temperatureDSPHR[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDSPHR[i].slot, temperatureDSPHR[i].temperature);
			l_status &= TestDLog (0, "    DSPHR", temperatureDSPHR[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dsq != NULL) && dsq->IsDsq(i)) {
			temperatureDSQ[i].temperature = ddp->ReadTemperature(i);
			temperatureDSQ[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDSQ[i].slot, temperatureDSQ[i].temperature);
			l_status &= TestDLog (0, "    DSQ", temperatureDSQ[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((hvdp != NULL) && hvdp->IsHvdp(i)) {
			temperatureHVDP[i].temperature = ddp->ReadTemperature(i);
			temperatureHVDP[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureHVDP[i].slot, temperatureHVDP[i].temperature);
			l_status &= TestDLog (0, "    HVDP", temperatureHVDP[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((ovi != NULL) && ovi->IsOvi(i)) {
			temperatureOVI[i].temperature = ovi->ReadTemperature(i);
			temperatureOVI[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureOVI[i].slot, temperatureOVI[i].temperature);
			l_status &= TestDLog (0, "    OVI", temperatureOVI[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((ppvi != NULL) && ppvi->IsPpvi(i)) {
			temperaturePPVI[i].temperature = ppvi->ReadTemperature(i);
			temperaturePPVI[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperaturePPVI[i].slot, temperaturePPVI[i].temperature);
			l_status &= TestDLog (0, "    PPVI", temperaturePPVI[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dighs != NULL) && dighs->IsDigHs(i)) {
			temperatureDIGHS[i].temperature = dighs->ReadTemperature(i);
			temperatureDIGHS[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDIGHS[i].slot, temperatureDIGHS[i].temperature);
			l_status &= TestDLog (0, "    PPVI", temperatureDIGHS[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
		else if ((dighr != NULL) && dighr->IsDig(i)) {
			temperatureDIGHR[i].temperature = dighr->ReadTemperature(i);
			temperatureDIGHR[i].slot = i;
			sprintf (buff, "Slot # %d, T %fl", temperatureDIGHR[i].slot, temperatureDIGHR[i].temperature);
			l_status &= TestDLog (0, "    PPVI", temperatureDIGHR[i].temperature, t_low_limit, t_high_limit, U_deg_C, buff, TRUE);
		}
	}
	temperature_lowest = Calculate_Low_Temp ();
	temperature_highest = Calculate_High_Temp ();
	l_status &= TestDLog (0, "    Temperature Differential", (temperature_highest - temperature_lowest), 0.0, t_high_limit, U_deg_C, "", TRUE);
	if (l_status) {
		g_testStatus = CCV_PASSED;
		return CCV_PASSED;
	}
	else {
		g_testStatus = CCV_FAILED;
		return CCV_FAILED;
	}
}

// Utilities

BOOL TestDLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment, BOOL display)
{
  BOOL status = TRUE;

	if (display)
		status = tester->DLog (AUTONUM, testName, value,  units, comment);
	else if (tester->GetModeVarBool ("VerboseMode"))
		status = tester->DLog (AUTONUM, testName, value,  units, comment);
	else {
		if ((value > max) || (value < min)) {
			status = FALSE;
			tester->DLogMode(DLOG_MODE_IMMEDIATE);
			tester->DLog (AUTONUM, testName, value,  units, comment);
		}
	}
	return status;
}

double Calculate_Low_Temp ( void )
{
  int		i;
  double	TempValue = 100.0;

	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
		if (temperatureAWG[i].slot != 0) {
			if (temperatureAWG[i].temperature <= TempValue)
				TempValue = temperatureAWG[i].temperature;
		}
		if (temperatureAWGHR[i].slot != 0) {
			if (temperatureAWGHR[i].temperature <= TempValue)
				TempValue = temperatureAWGHR[i].temperature;
		}
		if (temperatureDIG[i].slot != 0) {
			if (temperatureDIG[i].temperature <= TempValue)
				TempValue = temperatureDIG[i].temperature;
		}
		if (temperatureDIGHR[i].slot != 0) {
			if (temperatureDIGHR[i].temperature <= TempValue)
				TempValue = temperatureDIGHR[i].temperature;
		}
		if (temperatureDIGHS[i].slot != 0) {
			if (temperatureDIGHS[i].temperature <= TempValue)
				TempValue = temperatureDIGHS[i].temperature;
		}
		if (temperatureDPC[i].slot != 0) {
			if (temperatureDPC[i].temperature <= TempValue)
				TempValue = temperatureDPC[i].temperature;
		}
		if (temperatureDSP[i].slot != 0) {
			if (temperatureDSP[i].temperature <= TempValue)
				TempValue = temperatureDSP[i].temperature;
		}
		if (temperatureDSPHR[i].slot != 0) {
			if (temperatureDSPHR[i].temperature <= TempValue)
				TempValue = temperatureDSPHR[i].temperature;
		}
		if (temperatureDSQ[i].slot != 0) {
			if (temperatureDSQ[i].temperature <= TempValue)
				TempValue = temperatureDSQ[i].temperature;
		}
		if (temperatureHVDP[i].slot != 0) {
			if (temperatureHVDP[i].temperature <= TempValue)
				TempValue = temperatureHVDP[i].temperature;
		}
		if (temperatureOVI[i].slot != 0) {
			if (temperatureOVI[i].temperature <= TempValue)
				TempValue = temperatureOVI[i].temperature;
		}
		if (temperaturePPVI[i].slot != 0) {
			if (temperaturePPVI[i].temperature <= TempValue)
				TempValue = temperaturePPVI[i].temperature;
		}
		if (temperatureRF16[i].slot != 0) {
			if (temperatureRF16[i].temperature <= TempValue)
				TempValue = temperatureRF16[i].temperature;
		}
		if (temperatureSBA[i].slot != 0) {
			if (temperatureSBA[i].temperature <= TempValue)
				TempValue = temperatureSBA[i].temperature;
		}
	}
	return TempValue;
}

double Calculate_High_Temp ( void )
{
  int		i;
  double	TempValue = 0.0;

	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
		if (temperatureAWG[i].slot != 0) {
			if (temperatureAWG[i].temperature >= TempValue)
				TempValue = temperatureAWG[i].temperature;
		}
		if (temperatureAWGHR[i].slot != 0) {
			if (temperatureAWGHR[i].temperature >= TempValue)
				TempValue = temperatureAWGHR[i].temperature;
		}
		if (temperatureDIG[i].slot != 0) {
			if (temperatureDIG[i].temperature >= TempValue)
				TempValue = temperatureDIG[i].temperature;
		}
		if (temperatureDIGHR[i].slot != 0) {
			if (temperatureDIGHR[i].temperature >= TempValue)
				TempValue = temperatureDIGHR[i].temperature;
		}
		if (temperatureDIGHS[i].slot != 0) {
			if (temperatureDIGHS[i].temperature >= TempValue)
				TempValue = temperatureDIGHS[i].temperature;
		}
		if (temperatureDPC[i].slot != 0) {
			if (temperatureDPC[i].temperature >= TempValue)
				TempValue = temperatureDPC[i].temperature;
		}
		if (temperatureDSP[i].slot != 0) {
			if (temperatureDSP[i].temperature >= TempValue)
				TempValue = temperatureDSP[i].temperature;
		}
		if (temperatureDSPHR[i].slot != 0) {
			if (temperatureDSPHR[i].temperature >= TempValue)
				TempValue = temperatureDSPHR[i].temperature;
		}
		if (temperatureDSQ[i].slot != 0) {
			if (temperatureDSQ[i].temperature >= TempValue)
				TempValue = temperatureDSQ[i].temperature;
		}
		if (temperatureHVDP[i].slot != 0) {
			if (temperatureHVDP[i].temperature >= TempValue)
				TempValue = temperatureHVDP[i].temperature;
		}
		if (temperatureOVI[i].slot != 0) {
			if (temperatureOVI[i].temperature >= TempValue)
				TempValue = temperatureOVI[i].temperature;
		}
		if (temperaturePPVI[i].slot != 0) {
			if (temperaturePPVI[i].temperature >= TempValue)
				TempValue = temperaturePPVI[i].temperature;
		}
		if (temperatureRF16[i].slot != 0) {
			if (temperatureRF16[i].temperature >= TempValue)
				TempValue = temperatureRF16[i].temperature;
		}
		if (temperatureSBA[i].slot != 0) {
			if (temperatureSBA[i].temperature >= TempValue)
				TempValue = temperatureSBA[i].temperature;
		}
	}
	return TempValue;
}

