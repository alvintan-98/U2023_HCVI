/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "CheckFanChecker.h"
#include "FanChecker.h"

#ifndef WIN32
#include <time.h>
#endif

#define ALLPINS						"Allpins"
#define GETREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
#define SETREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));

// GLOBALs
  BoardTemperature	temperatureDPC[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureSBA[OEM_TOTAL_SLOTS];
  BoardTemperature	SbaSlot1Temperature;
	
  CCV_STATE		g_testStatus = CCV_FAILED;

// Utilities

//BOOL TestDLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment, BOOL display = FALSE);
//double Calculate_Low_Temp ( void );
//double Calculate_High_Temp ( void );

// Main Test

CCV_STATE CheckTempScan (int slot)
{
	int		l_slot;
	int		testId;
	BOOL		l_status;
	
	double	DPCMinusSBATemperatureMAX = tester->GetModeVarFloat("DPCMinusSBATemperatureMAX");
	double	DPCMinusSBATemperatureMIN = tester->GetModeVarFloat("DPCMinusSBATemperatureMIN");	
	
	double	DPCAbsoluteMAX = tester->GetModeVarFloat("DPCAbsoluteMAX");	
	double	DPCAbsoluteMIN = tester->GetModeVarFloat("DPCAbsoluteMIN");	
	
	double  SBAAbsoluteMAX = tester->GetModeVarFloat("SBAAbsoluteMAX");
	double  SBAAbsoluteMIN = tester->GetModeVarFloat("SBAAbsoluteMIN");
	
	int DieTemperatureSlot = tester->GetModeVarInt("DieTemperatureSlot");
	int BenchMode = tester->GetModeVarBool("BenchMode");
	
	double  thisDiff, clogFactor, clogPercent, ambient;
	BoardTemperature  maxDiff;
        int digitalCardsFound =0;

	maxDiff.temperature = 0; maxDiff.slot = 0;

	if (BenchMode) TakeDieTemperatures (DieTemperatureSlot, 0); // used with die temperature board

	ambient = sba->ReadTemperature(1);
	// Find the hottest pin card in reference to SBA (ambient)
        for (l_slot = 0; l_slot < OEM_TOTAL_SLOTS; l_slot++)
	{	
		if ((dpc != NULL) && dpc->IsDpc(l_slot)) 
		{	
			temperatureDPC[l_slot].temperature = ddp->ReadTemperature(l_slot);
			temperatureDPC[l_slot].slot = l_slot;
			thisDiff = 	(temperatureDPC[l_slot].temperature - ambient);
			maxDiff.slot = l_slot;
                        digitalCardsFound++;
			if (thisDiff > maxDiff.temperature)
			{	maxDiff.temperature = thisDiff;
				maxDiff.slot = l_slot;
			}
		}
	}
	
	// Percentage Clogged, This is based on the hottest DPC with respect to the SBA
	// Consider the Max temperature difference spec as 100% clogged
	// Peg the lower end at 0% clogged and it is based on MIN temperature difference spec
	clogFactor = 100 / fabs(DPCMinusSBATemperatureMAX - DPCMinusSBATemperatureMIN);
	clogPercent = (clogFactor * (maxDiff.temperature - DPCMinusSBATemperatureMIN)); 
	if (clogPercent <0) clogPercent =0;

	l_status = TRUE;
        tester->DLogTestTitle("Digital Pin Card (DPC) Diff from Ambient");
        for (l_slot = 0, testId =0; l_slot < OEM_TOTAL_SLOTS; l_slot++, testId++)
	{	
		if ((dpc != NULL) && dpc->IsDpc(l_slot)) 
		{
			l_status &= tester->DLog (testId, "DPC Diff from Ambient", 
				(temperatureDPC[l_slot].temperature - ambient), 
				DPCMinusSBATemperatureMIN, 
				DPCMinusSBATemperatureMAX,
				U_deg_C, "", l_slot, 0);
		}	
	}	
                                                                                        
        tester->DLogTestTitle("Filter Clogged");
        testId=0;
        if (digitalCardsFound) {
			for (l_slot = 0; l_slot < OEM_TOTAL_SLOTS ; l_slot++)
			{	
				if ((dpc != NULL) && dpc->IsDpc(l_slot)) 
					l_status &= tester->DLog(testId,"Filter Clogged", clogPercent, 0.0, 100.0, U_PERCENT, "", l_slot, 0);	
			}			
        } else {
                tester->DLogTestMessage(1, "No Digital Cards Found, therefore Filter Clogged Test Skipped");
        }

	// now check for absolute DPC temperature
	tester->DLogTestTitle("Digital Pin Card (DPC) Absolute");
        for (l_slot = 0, testId =0; l_slot < OEM_TOTAL_SLOTS ; l_slot++, testId++)
	{	
		if ((dpc != NULL) && dpc->IsDpc(l_slot)) 
		{
			l_status &= tester->DLog (testId, "DPC Absolute", 
				temperatureDPC[l_slot].temperature, 
				DPCAbsoluteMIN, DPCAbsoluteMAX, 
				U_deg_C, "", l_slot, 0);	  
		}
	}
	
        // Datalog ambient
        tester->DLogTestTitle("SSBA Ambient Temperature");
        testId=0;
	l_status &= tester->DLog(testId, "Ambient temperature", ambient, SBAAbsoluteMIN, SBAAbsoluteMAX, U_deg_C, "", 1, 0);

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

void TakeDieTemperatures (int slot, char *message)
{
	// This is for charachterization only 
	// The code here relies on a special DPC in order to take
	// Die Temperatures
	unsigned short pmucontrolword, 	savecontext_pmucontrolword;
	double boardTemp;
	double result[128];	
	double junctionTemp[4];
	int mux_chan;
	static bool ftt = true;

	char buff[1024];
	char timeBuff[256];

#ifdef WIN32
	char tmpbuf [256];
	_strtime( tmpbuf );
    sprintf( timeBuff ,"%s", tmpbuf );
#else
        time_t ltime;

        time ( &ltime);
        sprintf (timeBuff, "%s", ctime(&ltime));
#endif
	
	FILE *DieTempFile=NULL;
	DieTempFile =fopen ("c:\\ FanCheckcalibratedDirt.txt", "a+");
	double	sbaTemp = sba->ReadTemperature(1);

	if (ftt==true)
	{ ftt= false;
		fprintf (DieTempFile, "Time\tDie0\tDie1\tDie2\tDie3\tDieSlot\tSbaTemp\t");	
		for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		{	if ((dpc != NULL) && dpc->IsDpc(i)) 
			fprintf (DieTempFile, "DPCSlot%i-SBA\tDPCSlot%iAbsolute\t",i,i);	
		}
		fprintf (DieTempFile, "\n");	
	}

	fprintf (DieTempFile, "%s",timeBuff);
	savecontext_pmucontrolword = GETREG(dpc, slot, DPC_PMU_CONTROL);   // Save PMU_CONTROL_REG content
	pmucontrolword = savecontext_pmucontrolword;
	for (mux_chan=0; mux_chan <=3; mux_chan++)
	{
		pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
		pmucontrolword = pmucontrolword | ((mux_chan+1) << 6);	// Set them to what we want
		SETREG (dpc, slot, DPC_PMU_CONTROL, pmucontrolword);
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);		// puts us in necessary mode
		WaitmSec(10);											// Wait for PMU to settle
		ddp->PMUMeasure("1", result);
	//	junctionTemp[mux_chan] = ( (result[0]) / 5.0 - 0.7752) / (-0.0018);	 // straight off the data sheet for calculating die temperature from diode string
		junctionTemp[mux_chan] = ( (result[0]) / 5.0 - 0.7648) / (-0.001795);	 // straight off the data sheet for calculating die temperature from diode string
	} // for mux_chan
	
	tester->DLog(AUTONUM, "Chan 0 DieTemp",  junctionTemp[0], 0.0, 200.0, U_deg_C, timeBuff, slot, 1);
	tester->DLog(AUTONUM, "Chan 1 DieTemp",  junctionTemp[1], 0.0, 200.0, U_deg_C, timeBuff, slot, 2);
	tester->DLog(AUTONUM, "Chan 2 DieTemp",  junctionTemp[2], 0.0, 200.0, U_deg_C, timeBuff, slot, 3);
	tester->DLog(AUTONUM, "Chan 3 DieTemp",  junctionTemp[3], 0.0, 200.0, U_deg_C, timeBuff, slot, 4);

	fprintf (DieTempFile, "\t%e\t%e\t%e\t%e",junctionTemp[0],junctionTemp[1],junctionTemp[2],junctionTemp[3]);
	fprintf (DieTempFile, "\t%i" ,  slot);
	fprintf (DieTempFile, "\t%e" ,  sbaTemp);

	pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
	pmucontrolword = ( pmucontrolword | (0x7 << 6));	// Set them to what we want
	SETREG (dpc, slot, DPC_PMU_CONTROL, pmucontrolword);
	boardTemp =	ddp->ReadTemperature(slot);

	char fbuff[128];
	sprintf (fbuff, "Board Temperature Slot%i", slot);
	tester->DLog(AUTONUM, fbuff, boardTemp, 0.0, 200.0, U_deg_C, "", slot, 0);

	
	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
		if ((dpc != NULL) && dpc->IsDpc(i)) 
		{
			temperatureDPC[i].temperature = ddp->ReadTemperature(i);
			temperatureDPC[i].slot = i;
			sprintf (buff, "DPC Slot # %d, T %fl", temperatureDPC[i].slot, temperatureDPC[i].temperature);
		
			fprintf (DieTempFile, "\t%e", temperatureDPC[i].temperature- sbaTemp);
			fprintf (DieTempFile, "\t%e", temperatureDPC[i].temperature);
			
			tester->DLogTestMessage(1, "%s - %s", buff , timeBuff);	
		}
	}

	if (message == NULL) 
		fprintf (DieTempFile, "\tno message");
	else
		fprintf (DieTempFile, "\t%s", message);
	
	fprintf(DieTempFile, "\n");
	fclose(DieTempFile);
}

