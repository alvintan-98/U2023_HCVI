// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2003 StepTech Inc.
// |
// | Test Program Name:			Ddp AC Verification Program for Dynamic Digital Subsystem
// |							Pin Card and Sequencer Card
// |
// | Software Module Name :		TDS510A.cpp
// |	Called by:				OTA_Tests.cpp
// |							Ddp_Drive_Edge_Placement.cpp
// |
// | Software Modules Used:		meterMan
// |							
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card  (974-0218-00)
// |
// | Author:		John Gilday
// |
// | Description:	This module contains functions which locate, reset, initialize,
// |				and take measurments using the Tektronix TDS510A Oscilloscope
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_May-2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"
#include "TDS510A.h"


// Function:
//	InitTds510a()

// Description:
//	Checks for the presence of the TDS510A's ID. Restores the scope's factory defaults.
	
//	Inputs:
//	GPIB_Address			GPIB Address for the scope = 27

int InitTds510a(int GPIB_Address)
{
	char	strCommand[42],
			strTds510aID[42] = "TEKTRONIX,TDS 510A,0,CF:91.1CT FV:v1.0e\n\0",
			strMessage[34] = "Scope not present at GPIB addr 27";
	enum	TRACE_MESSAGE_TYPE TypeID = MESSAGE_TYPE_ERROR;
	int		intStatus = STISTATUS_OK;

	//Check that the GPIB Address is within GPIB device limits
	if ((GPIB_Address < 0) || (GPIB_Address > 31))
	{
		PromptBox("INTADDRGPIB is set outside the limits for a GPIB device -> 0 to 31.",PB_OK);
	} // if GPIB_Address
	
	//Check that GPIB_Address = 27
	if (GPIB_Address != 27)
	{
		PromptBox("INTADDRGPIB is not set to the usual address of 27",PB_OK);
	} // if GPIB_Address	

	gpib->SetTimeOut(GPIB_Address,5);

	//Initialize the TDS510A Scope
	//If the scope fails to initialize, this function will terminate.
	intStatus=meterMan->BoxInit(GPIB_Address);
	if (intStatus != STISTATUS_OK) {
		TraceMessage ("BoxInit on TDS510A Failed.",TypeID,"TDS510A Scope Initialization");
		tester->SetFailed();
		tester->DLog(0,"BoxInit on TDS510A Failed. ABORTING","ABORTING");
		return TEST_ABORTED;
	} // if intStatus

	//If the scope fails to ID, this function will terminate.
	meterMan->Write(GPIB_Address, "*IDN?");
	meterMan->Read(GPIB_Address, strCommand , 42);
	intStatus = strcmp(strCommand,strTds510aID);
	if (intStatus != STISTATUS_OK) {
		TraceMessage (strMessage,TypeID,"TDS510A Scope Initialization");
		tester->SetFailed();
		tester->DLog(0,"TDS510A ID error. ABORTING","Check-> GPIB addr=27, cable to Scope, re-start TestProgram");
		return TEST_ABORTED;
	} // if intStatus

	//Clear the Scope's sidebar menu and apply Tektronix's default setttings.
	meterMan->Write(GPIB_Address, "clearmenu");
	//Stop Acquisition
	meterMan->Write(GPIB_Address, "acquire:state off");

	return TEST_PASSED;

} //InitTds510a

// Function:
//	ConfigTds510aForDelayMeas()

// Description:
//	Configures the TDS510A to make a channel 1 to channel 2 delay measurement.	
	
//	Inputs:
//	GPIB_Address			GPIB Address for the scope = 27.
//	dblVil					The Voltage Input Low driven by the Pin Card's Pin Electronics.
//	dblVih					The Voltage Input High driven by the Pin Card's Pin Electronics.
//	dblTimeBase				Scope's horizontal time base.

int ConfigTds510aForDelayMeas(int GPIB_Address, double dblVil, double dblVih, double dblTimeBase)
{
	char	strCommand[80],
			strTrigger[50],
			strVert1[50],
			strVert2[50],
			strLoRef[50],
			strMidRef[50],
			strMid2Ref[50],
			strHiRef[50],
			strTimeBase[50],
			strPosition2[50];
	double	dblTrigger = 1.6,
			dblVert1 = 0.75,						//T0_CLK Channel 1 Probe
			dblVert2 = ((dblVih - dblVil) / 5),	//Digital Pin Channel 2 Probe
			dblLoRef = (dblVih - dblVil) * 0.10,
			dblMidRef = 1.6,
			dblMid2Ref = (dblVih - dblVil) * 0.50,
			dblHiRef = (dblVih - dblVil) * 0.90,
			dblPosition2 = dblVil - 3.0;

	// Check that Vil and Vih are within limits.
	if ((dblVil < -2.0) || (dblVil > 7.0))
	{
		tester->SetFailed();
		tester->DLog(0, "Vil limits = -2V to 7V. ABORTING", "ABORTING");
		return TEST_ABORTED;
	} // if dblVil	
	if ((dblVih < -1.5) || (dblVih > 7.0))
	{
		tester->SetFailed();
		tester->DLog(0, "Vih limits = -1.5V to 7V. ABORTING", "ABORTING");
		return TEST_ABORTED;
	} // if dblVih	
	// Check that TimeBase is within limits.
	if ((dblTimeBase < 500e-12) || (dblTimeBase > 10.0))
	{
		tester->SetFailed();
		tester->DLog(0, "TimeBase limits = 500pS to 10S. ABORTING", "ABORTING");
		return TEST_ABORTED;
	} // if dblTimeBase		

	// Set up single-sequence acquisition
	meterMan->Write(GPIB_Address, "acquire:stopafter sequence");

	// Set up the trigger
	meterMan->Write(GPIB_Address, "trigger:main:edge:slope rise");
	// Set trigger level to Vih / 2
	sprintf(strTrigger,"%f",dblTrigger);
	strcpy(strCommand, "trigger:main:level ");
	strcat (strCommand, strTrigger);
	meterMan->Write(GPIB_Address, strCommand);
	strcpy(strCommand, "horizontal:trigger:position 7");
	meterMan->Write(GPIB_Address, strCommand);

	// Set up the Scope Channels
	meterMan->Write(GPIB_Address, "select:ch2 on");
	if (tester->GetModeVarBool (PASSIVE_OR_FET_PROBES)) {
		meterMan->Write(GPIB_Address, "ch1:impedance meg");
		meterMan->Write(GPIB_Address, "ch2:impedance meg");
	}
	else {
		meterMan->Write(GPIB_Address, "ch1:impedance fif");
		meterMan->Write(GPIB_Address, "ch2:impedance fif");
	}
	meterMan->Write(GPIB_Address, "ch1:position -3.0");
	sprintf(strPosition2,"%f",dblPosition2);
	strcpy(strCommand, "ch2:position ");
	strcat (strCommand, strPosition2);
	meterMan->Write(GPIB_Address, strCommand);
	// Set scope's volts/division to a value = Vih / 5.
	sprintf(strVert1,"%f",dblVert1);
	strcpy(strCommand, "ch1:volts ");
	strcat (strCommand, strVert1);
	meterMan->Write(GPIB_Address, strCommand);
	sprintf(strVert2,"%f",dblVert2);
	strcpy(strCommand, "ch2:volts ");
	strcat (strCommand, strVert2);
	meterMan->Write(GPIB_Address, strCommand);
	meterMan->Write(GPIB_Address, "display:trigbar long");
	meterMan->Write(GPIB_Address, "display:trigt off");

	// Set up threshold levels
	meterMan->Write(GPIB_Address, "measurement:reflevel:method absolute");
	// Need to define the low, mid, mid2, and high levels
	sprintf(strLoRef,"%f",dblLoRef);
	strcpy(strCommand, "measurement:reflevel:absolute:low ");
	strcat (strCommand, strLoRef);
	meterMan->Write(GPIB_Address, strCommand);

	sprintf(strMidRef,"%f",dblMidRef);
	strcpy(strCommand, "measurement:reflevel:absolute:mid ");
	strcat (strCommand, strMidRef);
	meterMan->Write(GPIB_Address, strCommand);

	sprintf(strMid2Ref,"%f",dblMid2Ref);
	strcpy(strCommand, "measurement:reflevel:absolute:mid2 ");
	strcat (strCommand, strMid2Ref);
	meterMan->Write(GPIB_Address, strCommand);

	sprintf(strHiRef,"%f",dblHiRef);
	strcpy(strCommand, "measurement:reflevel:absolute:high ");
	strcat (strCommand, strHiRef);
	meterMan->Write(GPIB_Address, strCommand);

	// Set up the timebase
	meterMan->Write(GPIB_Address, "horizontal:recordlength 500");
	meterMan->Write(GPIB_Address, "horizontal:fittoscreen on");

	// Set up nS/div
	sprintf(strTimeBase,"%e",dblTimeBase);
	strcpy(strCommand, "horizontal:main:scale ");
	strcat (strCommand, strTimeBase);
	meterMan->Write(GPIB_Address, strCommand);

	// Set up the measurement parameters
	// to measure relative delay between ch1 and ch2
	meterMan->Write(GPIB_Address, "measurement:immed:type delay");
	meterMan->Write(GPIB_Address, "measurement:immed:source1 ch1");
	meterMan->Write(GPIB_Address, "measurement:immed:source2 ch2");
	meterMan->Write(GPIB_Address, "measurement:immed:delay:direction forwards");
	meterMan->Write(GPIB_Address, "measurement:immed:delay:edge1 rise");
	meterMan->Write(GPIB_Address, "measurement:immed:delay:edge2 rise");

	// Set Acquire Mode
	meterMan->Write(GPIB_Address, "acquire:mode average");
	meterMan->Write(GPIB_Address, "acquire:numavg 8");

	// Enable the status registers
	meterMan->Write(GPIB_Address, "DESE 1");
	meterMan->Write(GPIB_Address, "*ESE 1");
	meterMan->Write(GPIB_Address, "*SRE 0");

	// Wait for completion of all previous commands
	meterMan->Write(GPIB_Address, "*wai");

	return TEST_PASSED;

} // ConfigTds510aForDelayMeas


int ReConfigTds510aForDelayMeas(int GPIB_Address, double dblVil, double dblVih, int intRecordLength, double dblTimeBase)
{
	char	strPosition2[50],
			strCommand[80],
			strVert2[50],
			strMid2Ref[50],
			strRecordLength[50],
			strTimeBase[50];
	double	dblPosition2 = dblVil - 3.0,
			dblVert2 = ((dblVih - dblVil) / 5),
			dblMid2Ref = (dblVih - dblVil) * 0.50;

	// Check that Vil and Vih are within limits.
	if ((dblVil < -2.0) || (dblVil > 7.0))
	{
		tester->SetFailed();
		tester->DLog(0, "Vil limits = -2V to 7V. ABORTING", "ABORTING");
		return TEST_ABORTED;
	} // if dblVil	
	if ((dblVih < -1.5) || (dblVih > 7.0))
	{
		tester->SetFailed();
		tester->DLog(0, "Vih limits = -1.5V to 7V. ABORTING", "ABORTING");
		return TEST_ABORTED;
	} // if dblVih	
	// Check that TimeBase is within limits.
	if ((dblTimeBase < 500e-12) || (dblTimeBase > 10.0))
	{
		tester->SetFailed();
		tester->DLog(0, "TimeBase limits = 500pS to 10S. ABORTING", "ABORTING");
		return TEST_ABORTED;
	} // if dblTimeBase		

	// Set ch 2 reference location
	sprintf(strPosition2,"%f",dblPosition2);
	strcpy(strCommand, "ch2:position ");
	strcat (strCommand, strPosition2);
	meterMan->Write(GPIB_Address, strCommand);

	// Set ch 2 volts/division
	sprintf(strVert2,"%f",dblVert2);
	strcpy(strCommand, "ch2:volts ");
	strcat (strCommand, strVert2);
	meterMan->Write(GPIB_Address, strCommand);

	// Set ch 2 mid2 threshold level
	sprintf(strMid2Ref,"%f",dblMid2Ref);
	strcpy(strCommand, "measurement:reflevel:absolute:mid2 ");
	strcat (strCommand, strMid2Ref);
	meterMan->Write(GPIB_Address, strCommand);

	// Set the Record Length
	sprintf(strRecordLength,"%i",intRecordLength);
	strcpy(strCommand, "horizontal:recordlength ");
	strcat (strCommand, strRecordLength);
	meterMan->Write(GPIB_Address, strCommand);

	// Set ch2 nS/division
	sprintf(strTimeBase,"%e",dblTimeBase);
	strcpy(strCommand, "horizontal:main:scale ");
	strcat (strCommand, strTimeBase);
	meterMan->Write(GPIB_Address, strCommand);


	return TEST_PASSED;

} // ReConfigTds510aForDelayMeas

//Function:
//	AcquireTds510aDelayMeas()

//Description:
//	Function measures the time delay between signal inputs applied
//	to Channels 1 and 2 of the TDS510A scope
	
//	Inputs:
//	GPIB_Address				GPIB Address for the scope = 27
//	EdgeDir						Rising or falling edge to measured by the scope
//
//	Outputs:
//	dblMeasDelay				Channel 1 to Channel 2 time delay

int AcquireTds510aDelayMeas(int GPIB_Address, EDGE_TRANSITION edge, double delay_start, double delay_end, double *dblMeasDelay)
{

	bool	intStrCmp = 0;
	char	strCommand[120],
			strAcquiring[20],
			strRiseFall[5];
	int		intAcquiring,
			timeout;

	// Initialize dblMeasDelay
	*dblMeasDelay = ERROR_VAL;

	if ((edge == startRise) || (edge == endRise))
		strcpy(strRiseFall, "RISE");
	if ((edge == startFall) || (edge == endFall))
		strcpy(strRiseFall, "FALL");
	strcpy(strCommand, "measurement:immed:delay:edge2 ");
	strcat (strCommand, strRiseFall);
	meterMan->Write(GPIB_Address, strCommand);

	//Wait for completion of all previous commands
	meterMan->Write(GPIB_Address, "*wai");

	//Start acquisition of waveform data
	intAcquiring = 0;
	meterMan->Write(GPIB_Address, "*esr?");
	meterMan->Write(GPIB_Address, "acquire:state on");

	//Wait until the acquisition sequence has Stopped before taking the measurement
	meterMan->Write(GPIB_Address, "*opc");

	timeout = 0;
	while (intAcquiring == 0)
	{
		// Poll the SBR(Status Byte Register) to determine if an event has occurred.
		gpib->PollStatusRegister(GPIB_Address,strAcquiring);
		// If bit 5, the Event Status Bit(ESB), of the SBR has been set, read the Standard Event Status Register(SESR)
		if (strAcquiring[0] & 0x20)
		{
			meterMan->Write(GPIB_Address, "*esr?");
			// The Operation Complete(OPC), bit 0, is parsed from the SESR
			meterMan->Read(GPIB_Address, strAcquiring, 1);
		}
		intAcquiring = atoi(strAcquiring);
		timeout++;
		tester->WaitmSec(10);
		if (timeout > 15000) {
		  // Trigger not detected
			meterMan->Write(GPIB_Address, "trigger:state?");
			meterMan->Read(GPIB_Address, strAcquiring, 3);
			if (!strcmp(strAcquiring,"REA")) {
				tester->SetFailed ();
				tester->DLog(0, "TDS510A Channel 1 has no trigger input - ABORTING", "ABORTING");
				return TEST_ABORTED;
			}
		  // DPC Channel not detected
			tester->SetFailed ();
			tester->DLog(0, "TDS510A timed out during acquisition - ABORTING", "ABORTING");
			return TEST_ABORTED;
		}
	}

//	tester->DLog (0, "timeout", timeout, 0, 1000, U_NULL, "");

	//Take relative delay measurement on acquired data
	meterMan->Write(GPIB_Address, "measurement:immed:value?");
	meterMan->Read(GPIB_Address, strCommand , 78);
	if (1 != sscanf(strCommand,"%lf",dblMeasDelay))
		*dblMeasDelay = ERROR_VAL;
	*dblMeasDelay = *dblMeasDelay - delay_start;
	//Check if edge is either endRise or endFall.
	if ((edge == endRise) || (edge == endFall))
		*dblMeasDelay = (*dblMeasDelay - (delay_end- delay_start));

	if ((*dblMeasDelay < DRV_LO_LIMIT_RAW) || (*dblMeasDelay > DRV_HI_LIMIT_RAW)) {
			strcpy(strCommand, "TDS510A Measurement Error -> Signal was not found");
			tester->PromptBox(strCommand, PB_OK);
			return TEST_FAILED;
	}

	return TEST_PASSED;

} // AcquireTds510aDelayMeas
