/*
 * Copyright (c) 2000 StepTech Inc.		All Rights Reserved
 * Rev	Date		ENG		COMMENT........................
 *	0	08/02/01	JC(STI)	Initial Release
 */
/* ----64 x 64 (3 AWG & 3 DIG)-------(All DIG)-------(All AWG)----
 * J1: slot1:  SBA DUT data bus, 
 *              Analog Bus.
 *     slot2:  OVI 1  (1->8)
 *     slot3:  OVI 3 (17->24)
 * ---------------------------------------------------------------
 * J2: slot4:  OVI 5 (33->40)
 *     slot5:  OVI 7 (49->56)
 *     slot6:  DIG 1  (1,2)			DIG 1  (1,2)	AWG 6 (11,12)
 * ---------------------------------------------------------------
 * J3: slot7:  DIG 3  (5,6)			DIG 3  (5,6)	AWG 4  (7,8)
 *     slot8:  AWG 2  (3,4)			DIG 5  (9,10)	AWG 2  (3,4)
 *     slot9:  DDP 3 (33->48)
 * ---------------------------------------------------------------
 * J11 slot10: DDP 1  (1->16)
 *     slot11: DDQ
 *     slot12: DDP 2 (17->32)
 * ---------------------------------------------------------------
 * J4  slot13: DDP 4 (49->64)
 *     slot14: DIG 2  (3,4)			DIG 2  (3,4)	AWG 5  (9,10)
 *     slot15: AWG 3  (5,6)			DIG 4  (7,8)	AWG 3  (5,6)
 * ---------------------------------------------------------------
 * J5  slot16: AWG 1  (1,2)			DIG 6 (11,12)	AWG 1  (1,2)
 *     slot17: OVI 8 (57->64)
 *     slot18: OVI 6 (41->48)
 * ---------------------------------------------------------------
 * J6  slot19: OVI 4 (25->32)
 *     slot20: OVI 2  (9->16)
 *     slot21: USER
 * ---------------------------------------------------------------
 * J10: Switched +15V, -15V, +5V, 
 *       Left & Right Bricks, 
 *       RFD inputs
*/

#include "StdAfx.h"
#include "MSVSDefs.h"
#ifdef WIN32
#include "TestExecApi.h"
#endif
/*
#include "CheckerDutSite.h"
#include "Ovi/Ovi.h"
#include "sba/Sba.h"
#include "ovi/OviIDriver.h"
#include "sba/SbaIDriver.h"
#include "meterman/MeterMan.h"
#include "sba/SbaStepBusIo.h"
*/

UNIX_STATIC UINT slot, g_firstBoardSlot = 0;
UNIX_STATIC int g_passFlag = 1;

UNIX_STATIC UINT masterVI = 2;
static int g_meterInitialized;
/* static int g_passFlag=1; */
static bool status=false;

#define METER_BOX 22

#ifndef WIN32

#include "../../Source/IDrivers/Rf/Rf.h"
#include "../../Source/IDrivers/Dsp/Dsp.h"
#include "../../Source/IDrivers/Dsp/Dig.h"
#include "../../Source/IDrivers/Dsp/Awg.h"
#include "../../Source/IDrivers/Ddp/Ddp.h"
#include "../../Source/IDrivers/Sba/Sba.h"
#include "../../Source/IDrivers/Ovi/Ovi.h"
#include "../../Source/IDrivers/MeterMan/MeterMan.h"

#include "../../Source/IDrivers/Rf/RfIDriver.h"
#include "../../Source/IDrivers/Dsp/DspIDriver.h"
#include "../../Source/IDrivers/Dsp/DigIDriver.h"
#include "../../Source/IDrivers/Dsp/AwgIDriver.h"
#include "../../Source/IDrivers/Dsq/DsqIDriver.h"
#include "../../Source/IDrivers/Ovi/OviIDriver.h"
#include "../../Source/IDrivers/Sba/SbaIDriver.h"
#include "../../Source/IDrivers/MeterMan/MeterManIDriver.h"

#include "../../Source/IDrivers/Multipliers.h"

#include "TraceMessage.h"
#include "DLog.h"
#include "TestExec.h"

UNIX_STATIC FILE		*Cal_Log_File;

//UNIX_STATIC Ddp*        ddp      = NULL;    // Dynamic Digital API object
//UNIX_STATIC Dpc*        dpc      = NULL;    // Dynamic Digital Pin Card object
//UNIX_STATIC Dsq*        dsq      = NULL;    // Dynamic Digital Pin Card object
UNIX_STATIC Sba*        sba      = NULL;  
UNIX_STATIC Ovi*        ovi      = NULL;
UNIX_STATIC MeterMan*	meterMan   = NULL;
UNIX_STATIC Rf*        rf      = NULL;
UNIX_STATIC Awg*        awg      = NULL;
UNIX_STATIC Dig*        dig      = NULL;
UNIX_STATIC Dsp*        dsp      = NULL;

UNIX_STATIC StiTesterApi* tester = NULL;

static void TraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID = MESSAGE_TYPE_DEBUG);
static void TraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID )
{
    StiTraceForEnvision ( message, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
}

static void WaitmSec(UINT mSec)
{
	sba->WaitmSec(mSec);
}

//---------------------------------------------
#endif

#include "dutSiteChecker.h"

static void InitializeMeter (void)	/* // External DVM */
{
	if (meterMan->BoxInit(METER_BOX)==STISTATUS_OK) 
		g_meterInitialized = 1;
	else
		g_meterInitialized = 0;
}

static int HP_Measure_V (double *value)	/* // DC Voltage on External HP34401A */
{
	*value =meterMan->MeasureVoltageDC34401A(METER_BOX,100,0.001);
	return g_meterInitialized;
}

static int HP_Measure_I (double *value, VI_RANGES I_Rng)	/* // DC Current on External HP34401A */
{
	*value = 0.0;

    switch (I_Rng) 
    {
    case OVI_RANGE_500UA:
    case OVI_RANGE_50UA:
	case OVI_RANGE_5UA:
    	/* 10mA Rng High Res 6.5 */
		*value = meterMan->MeasureCurrentDC34401A(METER_BOX,0.01,1e-8);
	    break;
    case OVI_RANGE_5MA:
    	/* 10mA Rng Mid Res 5.5 */
		*value = meterMan->MeasureCurrentDC34401A(METER_BOX,0.01,1e-7);
	    break;
    case OVI_RANGE_50MA:
		/* 100mA Rng Mid Res 5.5 */
		*value = meterMan->MeasureCurrentDC34401A(METER_BOX,0.1,1e-6);
	    break;
    case OVI_RANGE_1A:
    	/* 1A Rng Mid Res 5.5 */
		*value = meterMan->MeasureCurrentDC34401A(METER_BOX,1.0,1e-5);
	    break;
    }
	return g_meterInitialized;
}


static void ConnectVCalRelayToMeter (UINT slot, UINT pin)	/* // FORCEH_CAL to V input of external meter */
{
    sba->SetBusRelays(0xFFE6);
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	WaitmSec(1);
}

static void ConnectICalRelayToMeter (UINT slot, UINT pin)	/* // FORCEH_CAL to I input of external meter */
{
    sba->SetBusRelays(0xFFE5);
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	WaitmSec(1);
}

static void OpenCalRelay (UINT slot, UINT pin)	/* // FORCEH_CAL line */
{
    ovi->SetRelays(slot, pin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    sba->SetBusRelays(0xFFFF);
	WaitmSec(1);
}


static void setAWGMarkers (UINT slot, UINT state)	/* // set all marhers low/ high */
{
	if (awg->IsAwg(slot))
	{
		double freq = 100 KHz;
		awg->SelectClock(slot, AWG_DUAL_CHAN, DSP_CLOCK_A);   /* AWG_DUAL_CHAN */
		awg->SetClock   (slot, AWG_DUAL_CHAN, DSP_CLOCK_A, freq);
		
		if (state)
		{
			dsp->SetMarker  ( slot, 1, 0, 32, DSP_MARKER_1);
			dsp->SetMarker  ( slot, 1, 0, 32, DSP_MARKER_2);
			dsp->SetMarker  ( slot, 2, 0, 32, DSP_MARKER_1);
			dsp->SetMarker  ( slot, 2, 0, 32, DSP_MARKER_2);
		}
		else
		{
			dsp->ClearMarker( slot, 1, 0, 32, DSP_MARKER_1);
			dsp->ClearMarker( slot, 1, 0, 32, DSP_MARKER_2);
			dsp->ClearMarker( slot, 2, 0, 32, DSP_MARKER_1);
			dsp->ClearMarker( slot, 2, 0, 32, DSP_MARKER_2);
		}


		/* Marker Active High */
		awg->EnableMarker(slot, 1, DSP_MARKER_1);
		awg->EnableMarker(slot, 1, DSP_MARKER_2);
		awg->EnableMarker(slot, 2, DSP_MARKER_1);
		awg->EnableMarker(slot, 2, DSP_MARKER_2);
		awg->Start       (slot, AWG_DUAL_CHAN, 0, 32, AWG_TRIGGER_CPU);
		WaitmSec(4);
		
		/* this does not place the drivers into high impedance mode yet */
		awg->DisableMarker(slot, 1, DSP_MARKER_1);
		awg->DisableMarker(slot, 1, DSP_MARKER_2);
		awg->DisableMarker(slot, 2, DSP_MARKER_1);
		awg->DisableMarker(slot, 2, DSP_MARKER_2);
		
		awg->Stop(slot, 1);
		awg->Stop(slot, 2);
	}
}



static int slotToConnector (UINT slot)	/* // get corresponding connector */
{
	int connector = 0;
	
    switch (slot) 
    {
	case 1:	case 2:	case 3:
		connector = 1;
		break;
	case 4:	case 5:	case 6:
		connector = 2;
		break;
	case 7:	case 8:	case 9:
		connector = 3;
		break;
	case 10: case 11: case 12:
		connector = 11;
		break;
	case 13: case 14: case 15:
		connector = 4;
		break;
	case 16: case 17: case 18:
		connector = 5;
		break;
	case 19: case 20: case 21:
		connector = 6;
		break;
    }
	return connector;
}




static bool displayBoardInfo (void)	/* // Read and Dlog DUT Board EEPROMs */
{
	char	companyStr[9];
	char	serialStr[512];
	char	pnStr[512];
	char	bvStr[2];
	char	brStr[2];
	char	timest[20];
	char	measureStr[20]	= "974-0223";
	bool	dutPresent = false;
	char	installStr[512] = "Install INTERCONNECT Loadboard:  ";
    char	tname[64];
	
	StiFlashHeader	DutHeader;
	
	slot = 0;
	sprintf(tname,"SBA_EEPROM");
	tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "SBA");
		
	sba->ReadEEPromHeader(slot, DutHeader);
	sprintf(companyStr,"%s", DutHeader.GetCompany());
	sprintf(serialStr,"%s",  DutHeader.GetSerialNumber());
	sprintf(pnStr,"%s-00",   DutHeader.GetPartNumber());
	sprintf(bvStr,"%s",      DutHeader.GetBoardVersion());
	sprintf(brStr,"%s",      DutHeader.GetBoardRevision());
	sprintf(timest,"%s",     DutHeader.GetTimeStamp());
	
	tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
	tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
	tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
	tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
	tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
	tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);
	
	/* Show status of tester supplies */
    double	level;
	const char *PW_STR[11] = 
	{
	 "POWER_SUPPLY_3P3V", "POWER_SUPPLY_P5V",  "POWER_SUPPLY_M5V",
     "POWER_SUPPLY_M20V", "POWER_SUPPLY_P20V", "POWER_SUPPLY_M15V",
     "POWER_SUPPLY_P15V", "POWER_SUPPLY_P12V", "POWER_SUPPLY_SV",
	 "POWER_SUPPLY_ABI",  "POWER_SUPPLY_SPARE"
	};

	double LL = 0.95;
	double UL = 1.05;

	double lLimit[11] = {3.3*LL, 5.0*LL, -5.0*UL, -20.0*UL, 20.0*LL, -15.0*UL, 15.0*LL, 12*LL, 0.0, 0.0, 0.0};
	double uLimit[11] = {3.3*UL, 5.0*UL, -5.0*LL, -20.0*LL, 20.0*UL, -15.0*LL, 15.0*UL, 12*UL, 0.0, 0.0, 0.0};

	for (UINT i=0; i<POWER_SUPPLY_SV; i++)
    {
        level = sba->PowerSupplyLevel((POWER_SUPPLY) i);
		tester->DLog(AUTONUM, PW_STR[i], level, lLimit[i], uLimit[i], U_V, "SBA measure");
    }


	
	sprintf(tname,"--CONNECTOR J1  Slot--");
	tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "SBA");
	sba->ReadEEPromHeader  (0, DutHeader, INV_EEPROM_DUT_MAIN);
	
	if (NULL!=strstr(measureStr, DutHeader.GetPartNumber()))
		dutPresent = true;
	else 
	{	/* NO INTERCONNECT Loadboard detected */
		g_passFlag = false;
		tester->DLog(AUTONUM, installStr, 0.0, 1.0, 1.0, U_NULL, measureStr);
		return false;
	}
		
	sprintf(companyStr,"%s", DutHeader.GetCompany());
	sprintf(serialStr,"%s",  DutHeader.GetSerialNumber());
	sprintf(pnStr,"%s-00",   DutHeader.GetPartNumber());
	sprintf(bvStr,"%s",      DutHeader.GetBoardVersion());
	sprintf(brStr,"%s",      DutHeader.GetBoardRevision());
	sprintf(timest,"%s",     DutHeader.GetTimeStamp());
	
   	tester->DLog(AUTONUM, "INV_EEPROM_DUT_MAIN", 0.0, NOLIMIT, NOLIMIT, U_HEX16, "INV_EEPROM_DUT_MAIN");
   	tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
   	tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
   	tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
   	tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
   	tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
   	tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);
	
	
	sba->ReadEEPromHeader  (0, DutHeader,INV_EEPROM_DUT_AUX);
	sprintf(companyStr,"%s",   DutHeader.GetCompany());
	sprintf(serialStr,"%s",    DutHeader.GetSerialNumber());
	sprintf(pnStr,"%s-00",     DutHeader.GetPartNumber());
	sprintf(bvStr,"%s",        DutHeader.GetBoardVersion());
	sprintf(brStr,"%s",        DutHeader.GetBoardRevision());
	sprintf(timest,"%s",       DutHeader.GetTimeStamp());
	
	tester->DLog(AUTONUM, "INV_EEPROM_DUT_AUX", 0.0, NOLIMIT, NOLIMIT, U_HEX16, "INV_EEPROM_DUT_AUX");
   	tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
   	tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
   	tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
   	tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
   	tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
   	tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);
	
	return true;
}



static void writeBoardInfo (void)	/* // Write to DUT Board EEPROMs */
{
	StiFlashHeader	DutHeader;

	DutHeader.SetCompany      ("StepTech, Inc");
	DutHeader.SetSerialNumber ("01");
	DutHeader.SetPartNumber   ("974-0223-00");
	DutHeader.SetBoardVersion ("1");
	DutHeader.SetBoardRevision("1");
	DutHeader.SetTimeStamp    ("July 4, 2001");
	sba->WriteEEPromHeader  (0, DutHeader,INV_EEPROM_DUT_MAIN);

	DutHeader.SetCompany      ("StepTech, Inc");
	DutHeader.SetSerialNumber ("02");
	DutHeader.SetPartNumber   ("974-0223");
	DutHeader.SetBoardVersion ("4");
	DutHeader.SetBoardRevision("4");
	DutHeader.SetTimeStamp    ("July 5, 2001");
	sba->WriteEEPromHeader  (0, DutHeader,INV_EEPROM_DUT_AUX);
}



static void TestOvi (UINT slot)	/* // Check OVI connections to the FUSION DUT site */
{	/* Test OVI slots 3,4,5,17,18,19,20. OVI slot 2 is done seperately */
    char	tname[40], comment[40];
	int		testPin, testStart= 1, samples = 1;
	double	iTest, vClamp, result[24], resultM[24], voltageF;
    int		passFlag=1;		/* 1=pass, 0=fail */
	char	companyStr[40];
	char	serialStr[512];
	char	pnStr[512];
	char	bvStr[2];
	char	brStr[2];
	char	timest[20];

	STEPREG			dataR, dataW;
	StiFlashHeader	DutHeader;
	const char		*CCV_STATE_STR[4] = {"NOT_RUN","PASSED","FAILED","NO_CCV"};
	CCV_STATE		calState;						

	sprintf(tname,"--CONNECTOR J%d,  Slot--", slotToConnector(slot));

	if (ovi->IsOvi(slot))
	{
		tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "OVI Present");

		ovi->ReadEEPromHeader(slot, DutHeader);
		sprintf(companyStr,"%s", DutHeader.GetCompany());
		sprintf(serialStr,"%s",  DutHeader.GetSerialNumber());
		sprintf(pnStr,"%s-00",   DutHeader.GetPartNumber());
		sprintf(bvStr,"%s",      DutHeader.GetBoardVersion());
		sprintf(brStr,"%s",      DutHeader.GetBoardRevision());
		sprintf(timest,"%s",     DutHeader.GetTimeStamp());

   		tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
   		tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
   		tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
   		tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
   		tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
   		tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);

		StiViBoard& oviBoard = (StiViBoard&) *ovi->GetBoard(slot);	/* dlog calibration state */
		calState = oviBoard.GetCalibrated();
		sprintf(tname,  "OVI Slot %d Calibration State:", slot);
		sprintf(comment,"%s", CCV_STATE_STR[calState]);
		tester->DLog(AUTONUM,tname,comment);

		ovi->BoardInit( slot);
		ovi->GateOff  ( slot);
		
		ovi->BoardInit(masterVI);
		ovi->GateOff  (masterVI);
		ovi->GateOn   (masterVI, 1);	/* restore previous setup to channel 1 */
		/* Setup to measure voltage with masterVI on the Calibration bus */
		/* use OVI_2 Ch1 on FORCEH_CAL line to measure voltage with test channel gated off */
		ovi->SetRelays(masterVI, 1,	OVI_RELAY_OPEN, OVI_RELAY_FORCE);
		ovi->SetRelays(masterVI, 1,	OVI_RELAY_OPEN, OVI_RELAY_SENSE);
		ovi->SetRelays(masterVI, 1,	OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);	/* FORCEH_CAL & FORCEL_CAL */
		ovi->SetCurrent(masterVI, 1, -1 uA, 10.0, -10.0, OVI_RANGE_5MA);
		ovi->MeasureSetup(masterVI, 1, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->Connect(masterVI, 1, OVI_LOCAL);

		testStart= 1;
		if (slot == 2) 
		{
			testStart=7;	/* test channels 7 & 8 only if at slot 2 */
			for (UINT myChan=1; myChan<7; myChan++)
				ovi->SetCBits(2, myChan, OVI_RELAY_CLOSE);
		}

		for (testPin=testStart; testPin<=OVI_PINS; testPin++)
		{
			iTest = -1.0 mA;	vClamp = 10.0 V;
			
			/* Channel OPEN */
			ovi->GateOn    (slot, testPin);
			ovi->SetRelays (slot, testPin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);	/* Force line to FORCEH_CAL */
			ovi->SetCurrent(slot, testPin, iTest, vClamp, -vClamp, OVI_RANGE_5MA);	/* -1mA */
			WaitmSec(4);
			resultM[testPin] = ovi->MeasureVoltage(masterVI, 1);					/* Force */
			result [testPin] = ovi->MeasureVoltage(slot, testPin);					/* Sense */
			sprintf(tname,"OVI Slot %d Chan %d",slot, testPin);
			sprintf(comment,"Force, channel OPEN");
			passFlag &= tester->DLog(AUTONUM, tname, resultM[testPin], -10.3, -9.2, U_V, comment);
			sprintf(comment,"Sense, channel OPEN");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  -10.3, -9.2, U_V, comment);
			

			/* force -1 mA */
			ovi->Connect   (slot, testPin, OVI_REMOTE);								/* close output relays */
			ovi->SetCurrent(slot, testPin, iTest, vClamp, -vClamp, OVI_RANGE_5MA);	/* -1mA */
			WaitmSec(4);
			resultM[testPin] = ovi->MeasureVoltage(masterVI, 1);
			result [testPin] = ovi->MeasureVoltage(slot, testPin);
			
			sprintf(tname,"OVI Slot %d Chan %d",slot, testPin);
			sprintf(comment,"Force @ %5.1f mA", iTest*1e3);
			passFlag &= tester->DLog(AUTONUM, tname, resultM[testPin], -3.0, -2.0, U_V, comment);
			sprintf(comment,"Sense");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  -2.3, -1.7, U_V, comment);
			if (result[testPin] - resultM[testPin] < 0.2)
				passFlag = false;
			

			/* force +1 mA */
			iTest = 1.0 mA;	vClamp = 10.0 V;
			ovi->SetCurrent(slot, testPin, iTest, vClamp, -vClamp, OVI_RANGE_5MA);		/* +1mA */
			WaitmSec(4);
			resultM[testPin] = ovi->MeasureVoltage(masterVI, 1);
			result [testPin] = ovi->MeasureVoltage(slot, testPin);
			
			sprintf(comment,"Force @ %5.1f mA", iTest*1e3);
			passFlag &= tester->DLog(AUTONUM, tname, resultM[testPin], 3.1, 3.7, U_V, comment);
			sprintf(comment,"Sense");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  2.6, 3.2, U_V, comment);
			if (resultM[testPin] - result[testPin] < 0.2)
				passFlag = false;

			
			/* Now enable cbit */
			ovi->SetCBits(slot, testPin, OVI_RELAY_CLOSE);
			WaitmSec(4);
			resultM[testPin] = ovi->MeasureVoltage(masterVI, 1);
			result [testPin] = ovi->MeasureVoltage(slot, testPin);
			
			sprintf(comment,"Force, CBIT on");
			passFlag &= tester->DLog(AUTONUM, tname, resultM[testPin], 2.2, 2.8, U_V, comment);
			sprintf(comment,"Sense, CBIT on");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  1.7, 2.3, U_V, comment);
			if (resultM[testPin] - result[testPin] < 0.2)
				passFlag = false;
			
			ovi->SetCBits  (slot, testPin, OVI_RELAY_OPEN);
			

			/* Check Ground Sense */
			voltageF = -2.0 V;
			ovi->SetVoltage(slot, testPin, voltageF, +100.0 mA, -100.0 mA);
			ovi->ReadRegister(slot, 0x4A, &dataR);
			dataW = dataR | 0x8000;				
			ovi->WriteRegister(slot, 0x4A, dataW);	/* use remote (DUT site) GS */	
			WaitmSec(4);
			resultM [testPin] = ovi->MeasureVoltage(slot, testPin);

			dataW = dataR & 0x7FFF;
			ovi->WriteRegister(slot, 0x4A, dataW);	/* Use local ground sense for all eight channels */
			WaitmSec(4);
			result [testPin] = ovi->MeasureVoltage(slot, testPin);
			result[testPin] -= resultM[testPin];
			sprintf(comment,"Force delta, local GND Sense");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin], 0.15, 0.35, U_V, comment);

			dataW = dataR | 0x8000;				
			ovi->WriteRegister(slot, 0x4A, dataW);	/* back to remote (DUT site) GS */	

			ovi->SetRelays (slot, testPin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);	/* Force line to FORCEH_CAL */
			ovi->Disconnect(slot, testPin);											/* close output relays */
			ovi->GateOff   (slot, testPin);
		}
		
	}
	else
		tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "Not an OVI");

	
	if (passFlag)
		TraceMessage ("OVI passed");

	g_passFlag &= passFlag;
	
}	/* end of TestOvi */





static void TestAWG (UINT slot)	/* // Check AWG connections to the FUSION DUT site */
{
    char	tname[64], comment[64];
	int		samples = 1;
 	double	result, resultM, freq = 1 MHz;
	float	offset = 0.0;
	float	FSR=2.0;
	UINT	chan=1, masterVIp = 2, masterVIn = 3;
    int		passFlag=1;		/* 1=pass, 0=fail */
	float	level=0.0;

	ULONG start = 0, numPoints = 128;

	StiFlashHeader	DutHeader;
	char	companyStr[40];
	char	serialStr[512];
	char	pnStr[512];
	char	bvStr[2];
	char	brStr[2];
	char	timest[20];
		
	const char *CCV_STATE_STR[4] = {"NOT_RUN","PASSED","FAILED","NO_CCV"};
	CCV_STATE	calState;						

/* Set DC output for each channel to be 1.0 volts */
/* CH1_P	CH1_N	CH2_P	CH2_N	MEASURE	*/
/*   0        0       0       0        V	*/
/*   1        0       0       0        V	*/
/*   0        1       0       0        V	*/
/*   0        0       1       0        V	*/
/*   0        0       0       1        V	*/
/* Set PCLK sine output for 1MHz, measure DC average voltage */


/* DSP_SINGLE_ENDED_POS */
/* DSP_SINGLE_ENDED_NEG */
/* DSP_DIFFERENTIAL     */
/* DSP_AUX_J1 */
/* DSP_AUX_J2 */
/* DSP_ABUS_SINGLE_ENDED_POS */

	switch (slot)
	{
	case 6:	case 7:	case 8: 
		masterVIp = 5;
		masterVIn = 6;
		break;
	}

	sprintf(tname,"--CONNECTOR J%d,  Slot--", slotToConnector(slot));

	if (awg->IsAwg(slot))
	{
		tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "AWG Present");

		awg->ReadEEPromHeader(slot, DutHeader);
		sprintf(companyStr,"%s", DutHeader.GetCompany());
		sprintf(serialStr,"%s",  DutHeader.GetSerialNumber());
		sprintf(pnStr,"%s-00",   DutHeader.GetPartNumber());
		sprintf(bvStr,"%s",      DutHeader.GetBoardVersion());
		sprintf(brStr,"%s",      DutHeader.GetBoardRevision());
		sprintf(timest,"%s",     DutHeader.GetTimeStamp());

   		tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
   		tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
   		tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
   		tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
   		tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
   		tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);

		StiAwgBoard& awgBoard = (StiAwgBoard&) *awg->GetBoard(slot);	/* dlog calibration state */
		calState = awgBoard.GetCalibrated();
		sprintf(tname,  "AWG %d Calibration State:", slot);
		sprintf(comment,"%s", CCV_STATE_STR[calState]);
		tester->DLog(AUTONUM,tname,comment);

		/* Setup masterVI to measure voltages */
		awg->BoardInit(slot);

		
	/* AWG CH1 and CH2 differential outputs */

		/* Setup to measure voltage with masterVI on the Calibration bus */
		/* use OVI_2 Ch1 on FORCEH_CAL line to measure voltage with test channel gated off */
		ovi->BoardInit   (masterVI);
		ovi->GateOn      (masterVI, 1);
		ovi->SetRelays   (masterVI, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);	/* FORCEH_CAL & FORCEL_CAL */
		ovi->SetCurrent  (masterVI, 1, 1 mA, 5.0 V, -5.0 V, OVI_RANGE_5MA);		/* 1 mA load, Rs=1k */
		ovi->MeasureSetup(masterVI, 1, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->Connect     (masterVI, 1, OVI_REMOTE);
				
		for (chan=1; chan<3; chan++)
		{
			level=(float)1.8;
			awg->SetDCOutput(slot, chan, level, AWG_RANGE_2V, FSR, offset, AWG_IMPED_HIGH, DSP_SINGLE_ENDED_POS);
			awg->Connect    (slot, chan, DSP_SINGLE_ENDED_POS, AWG_FILTER_2MHZ);
			WaitmSec(4);
			resultM = ovi->MeasureVoltage(masterVI, 1);
			awg->Disconnect (slot, chan);
			WaitmSec(2);
			sprintf(comment," ");
			sprintf(tname,"AWG %d Chan %d POS",slot, chan);
			passFlag &= tester->DLog(AUTONUM, tname, resultM - 1.0 V, 1.5, 2.2, U_V, comment);
			
			awg->Connect    (slot, chan, DSP_SINGLE_ENDED_NEG, AWG_FILTER_2MHZ);
			WaitmSec(4);
			resultM = ovi->MeasureVoltage(masterVI, 1);
			awg->Disconnect (slot, chan);
			sprintf(tname,"AWG %d Chan %d NEG",slot, chan);
			passFlag &= tester->DLog(AUTONUM, tname, resultM - 1.0 V, -2.2, -1.5, U_V, comment);
			WaitmSec(2);
		}
		
		ovi->GateOff     (masterVI, 1);


	/* Now do the single PCLK */
		ovi->GateOn      (masterVI, 4);
		ovi->SetRelays   (masterVI, 4,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);	/* FORCEH_CAL & FORCEL_CAL */
		ovi->SetCurrent  (masterVI, 4, -1 uA, 10.0, -10.0, OVI_RANGE_5MA);
		ovi->MeasureSetup(masterVI, 4, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->Connect     (masterVI, 4, OVI_REMOTE);

		chan = 1;
		awg->SetPClock(slot, chan, freq, DSP_PCLOCK_SQUARE);
		WaitmSec(4);
		
		resultM = ovi->MeasureVoltage(masterVI, 4);
		awg->SetPClock(slot, chan, freq, DSP_PCLOCK_OFF);
		sprintf(comment," ");
		sprintf(tname,"AWG %d Pclk",slot);
		passFlag &= tester->DLog(AUTONUM, tname, resultM, 0.5, 1.5, U_V, comment);

		ovi->GateOff     (masterVI, 4);
		

		
	/* Now do Marker POS bits; chan 1 (1,2) chan 2 (1,2) */

		double iHigh =  40.0 mA;
		double iLow  =  0.0 V;


		ovi->GateOn      (masterVI, masterVIp);
		ovi->SetRelays   (masterVI, masterVIp,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->SetCurrent  (masterVI, masterVIp, iHigh, 6.0, -0.1, OVI_RANGE_50MA);
		ovi->MeasureSetup(masterVI, masterVIp, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->Connect     (masterVI, masterVIp, OVI_REMOTE);

		ovi->GateOn      (masterVI, masterVIn);
		ovi->SetRelays   (masterVI, masterVIn,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->SetVoltage  (masterVI, masterVIn, iLow, 500 mA, -500 mA);
		ovi->MeasureSetup(masterVI, masterVIn, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->Connect     (masterVI, masterVIn, OVI_REMOTE);


		freq = 100 KHz;
		awg->SelectClock(slot, 1, DSP_CLOCK_A);
		awg->SetClock   (slot, 1, DSP_CLOCK_A, freq);
		
		awg->SelectClock(slot, 2, DSP_CLOCK_A);
		awg->SetClock   (slot, 2, DSP_CLOCK_A, freq);
		
		dsp->SetMarker  ( slot, 1, start, numPoints, DSP_MARKER_1);
		dsp->SetMarker  ( slot, 1, start, numPoints, DSP_MARKER_2);
		dsp->SetMarker  ( slot, 2, start, numPoints, DSP_MARKER_1);
		dsp->SetMarker  ( slot, 2, start, numPoints, DSP_MARKER_2);
		
		/* Marker Active High */
		awg->Start      (slot, 1, start, numPoints/2, AWG_TRIGGER_SW);
		awg->Start      (slot, 2, start, numPoints/2, AWG_TRIGGER_SW);
		awg->EnableMarker(slot, 1, DSP_MARKER_1);
		awg->EnableMarker(slot, 1, DSP_MARKER_2);
		awg->EnableMarker(slot, 2, DSP_MARKER_1);
		awg->EnableMarker(slot, 2, DSP_MARKER_2);
		awg->Trigger(slot, 1);	/* start the awg running */
		awg->Trigger(slot, 2);	/* start the awg running */
		WaitmSec(4);
		
		resultM = ovi->MeasureVoltage(masterVI, masterVIp);
		sprintf(comment,"All set High");
		sprintf(tname,"AWG %d chan X POS Marker", slot);
		passFlag &= tester->DLog(AUTONUM, tname, resultM, 3.3, 6.5, U_V, comment);
		
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_1);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIp);
		sprintf(comment,"MRK1 set Low");
		sprintf(tname,"AWG %d chan 1 POS Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		
		dsp->SetMarker  ( slot, 1, start, numPoints, DSP_MARKER_1);
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_2);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIp);
		sprintf(comment,"MRK2 set Low");
		sprintf(tname,"AWG %d chan 1 POS Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		
		dsp->SetMarker  ( slot, 1, start, numPoints, DSP_MARKER_2);
		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_1);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIp);
		sprintf(comment,"MRK1 set Low");
		sprintf(tname,"AWG %d chan 2 POS Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		
		dsp->SetMarker  ( slot, 2, start, numPoints, DSP_MARKER_1);
		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_2);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIp);
		sprintf(comment,"MRK2 set Low");
		sprintf(tname,"AWG %d chan 2 POS Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		

		/* Now do the NEG side */
		ovi->SetVoltage (masterVI, masterVIp, iLow, 500 mA, -500 mA);
		ovi->SetCurrent (masterVI, masterVIn, iHigh, 6.0, -0.1, OVI_RANGE_50MA);

		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_1);
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_2);
		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_1);
		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_2);
		WaitmSec(2);
		resultM = ovi->MeasureVoltage(masterVI, masterVIn);
		sprintf(comment,"All set Low");
		sprintf(tname,"AWG %d chan X NEG Marker", slot);
		passFlag &= tester->DLog(AUTONUM, tname, resultM, 3.3, 6.5, U_V, comment);
		

		dsp->SetMarker  ( slot, 1, start, numPoints, DSP_MARKER_1);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIn);
		sprintf(comment,"MRK1 set High");
		sprintf(tname,"AWG %d chan 1 NEG Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_1);
		dsp->SetMarker  ( slot, 1, start, numPoints, DSP_MARKER_2);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIn);
		sprintf(comment,"MRK2 set High");
		sprintf(tname,"AWG %d chan 1 NEG Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_2);
		dsp->SetMarker  ( slot, 2, start, numPoints, DSP_MARKER_1);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIn);
		sprintf(comment,"MRK1 set High");
		sprintf(tname,"AWG %d chan 2 NEG Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);

		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_1);
		dsp->SetMarker  ( slot, 2, start, numPoints, DSP_MARKER_2);
		WaitmSec(1);
		result = ovi->MeasureVoltage(masterVI, masterVIn);
		sprintf(comment,"MRK1 set High");
		sprintf(tname,"AWG %d chan 2 NEG Marker swing", slot);
		passFlag &= tester->DLog(AUTONUM, tname, result-resultM, -2.2, -0.2, U_V, comment);
		WaitmSec(4);
		
		
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_1);
		dsp->ClearMarker( slot, 1, start, numPoints, DSP_MARKER_2);
		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_1);
		dsp->ClearMarker( slot, 2, start, numPoints, DSP_MARKER_2);

		awg->DisableMarker(slot, 1, DSP_MARKER_1);
		awg->DisableMarker(slot, 1, DSP_MARKER_2);
		awg->DisableMarker(slot, 2, DSP_MARKER_1);
		awg->DisableMarker(slot, 2, DSP_MARKER_2);
		
		awg->Stop(slot, 1);
		awg->Stop(slot, 2);
		
		
		ovi->GateOff     (masterVI, masterVIp);
		ovi->GateOff     (masterVI, masterVIn);

		
	}
	else
		tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "Not an AWG");
	

	if (passFlag)
		TraceMessage ("AWG passed");

	g_passFlag &= passFlag;
}	/* end of TestAWG */





static void TestDIG (UINT slot)	/* // Check DIG connections to the FUSION DUT site */
{
    char	tname[64], comment[64];
	int		samples = 1;
 	double	result=0.0, freq = 1 MHz;
	double	Vhigh, Vlow;
	float	offset = 0.0;
	float	FSR=2.0;
	UINT	chan=1, masterVIp = 2, masterVIn = 3;
    int		passFlag=1;		/* 1=pass, 0=fail */
	float	level=0.0;

	const int	NUMPOINTS = 32;
	ULONG	start = 0;
	USHORT	mrk1Arry[NUMPOINTS], mrk2Arry[NUMPOINTS];		
	float	chan1Arry[NUMPOINTS], chan2Arry[NUMPOINTS];
	bool	lowerDeck=false;	/* using slots 14,15,16 */

	StiFlashHeader	DutHeader;
	char	companyStr[40];
	char	serialStr[512];
	char	pnStr[512];
	char	bvStr[2];
	char	brStr[2];
	char	timest[20];

	const char *CCV_STATE_STR[4] = {"NOT_RUN","PASSED","FAILED","NO_CCV"};
	CCV_STATE	calState;						

/* Set DC output for each channel to be 1.0 volts */
/* CH1_P	CH1_N	CH2_P	CH2_N	MEASURE	*/
/*   0        0       0       0        V	*/
/*   1        0       0       0        V	*/
/*   0        1       0       0        V	*/
/*   0        0       1       0        V	*/
/*   0        0       0       1        V	*/
/* Set PCLK sine output for 1MHz, measure DC average voltage */


/* DSP_SINGLE_ENDED_POS */
/* DSP_SINGLE_ENDED_NEG */
/* DSP_DIFFERENTIAL     */
/* DSP_AUX_J1 */
/* DSP_AUX_J2 */
/* DSP_ABUS_SINGLE_ENDED_POS */

	switch (slot)
	{
	case 6: case 7:	case 8:
		masterVIp = 5;
		masterVIn = 6;
		lowerDeck = true;
		break;
	}

	sprintf(tname,"--CONNECTOR J%d,  Slot--", slotToConnector(slot));

	if (dig->IsDig(slot))
	{
		tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "DIG Present");

		dig->ReadEEPromHeader(slot, DutHeader);
		sprintf(companyStr,"%s", DutHeader.GetCompany());
		sprintf(serialStr,"%s",  DutHeader.GetSerialNumber());
		sprintf(pnStr,"%s-00",   DutHeader.GetPartNumber());
		sprintf(bvStr,"%s",      DutHeader.GetBoardVersion());
		sprintf(brStr,"%s",      DutHeader.GetBoardRevision());
		sprintf(timest,"%s",     DutHeader.GetTimeStamp());

   		tester->DLog(AUTONUM, "Company Name ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, companyStr);
   		tester->DLog(AUTONUM, "Serial Number", 0.0, NOLIMIT, NOLIMIT, U_HEX16, serialStr);
   		tester->DLog(AUTONUM, "Part Number  ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, pnStr);
   		tester->DLog(AUTONUM, "Board Version", 0.0, NOLIMIT, NOLIMIT, U_HEX16, bvStr);
   		tester->DLog(AUTONUM, "Board Revision", 0.0, NOLIMIT, NOLIMIT, U_HEX16, brStr);
   		tester->DLog(AUTONUM, "Time Stamp   ", 0.0, NOLIMIT, NOLIMIT, U_HEX16, timest);

		StiDigBoard& digBoard = (StiDigBoard&) *dig->GetBoard(slot);	/* dlog calibration state */
		calState = digBoard.GetCalibrated();
		sprintf(tname,  "DIG %d Calibration State:", slot);
		sprintf(comment,"%s", CCV_STATE_STR[calState]);
		tester->DLog(AUTONUM,tname,comment);

		/* Setup masterVI to measure voltages */
		ovi->BoardInit(masterVI);
		ovi->GateOff  (masterVI);
		ovi->GateOn   (masterVI, 1);		/* restore previous setup to channel 1 */
		/* Setup to measure voltage with masterVI */
		ovi->SetRelays(masterVI, 1,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->Connect  (masterVI, 1, OVI_REMOTE);	
		
		dig->BoardInit  (slot);

		/* Chan 1 & 2 POS inputs */
		dig->Connect   (slot, 1, 
						DSP_SINGLE_ENDED_POS, DIG_FILTER_7MHZ, 
						DIG_RANGE_4V, DIG_DC_COUPLED, DIG_IMPED_HIGH);

		dig->Connect   (slot, 2, 
						DSP_SINGLE_ENDED_POS, DIG_FILTER_7MHZ, 
						DIG_RANGE_4V, DIG_DC_COUPLED, DIG_IMPED_HIGH);


		Vhigh = 2.0 V;
		ovi->SetVoltage (masterVI, 1, Vhigh, 5 mA, -5 mA);
		WaitmSec(4);

		dig->SelectClock(slot, 1, DSP_CLOCK_A);
		dig->SelectClock(slot, 2, DSP_CLOCK_A);
		dig->SetClock   (slot, 1, DSP_CLOCK_A, freq);
		dig->SetClock   (slot, 2, DSP_CLOCK_A, freq);

		dig->Start      (slot, DIG_DUAL_CHAN, start, NUMPOINTS, DIG_TRIGGER_CPU); 
		dig->Wait       (slot, DIG_DUAL_CHAN, 0.005f);
		dig->Stop       (slot, DIG_DUAL_CHAN);

		dig->ReadWaveform (slot, 1, start, NUMPOINTS, chan1Arry);		
		dig->ReadWaveform (slot, 2, start, NUMPOINTS, chan2Arry);		

		result = chan1Arry[0];
		sprintf(comment," ");
		sprintf(tname,"DIG %d Chan 1 POS",slot);
		passFlag &= tester->DLog(AUTONUM, tname, result, 0.5, 0.9, U_V, comment);
		
		result = chan2Arry[0];
		sprintf(comment," ");
		sprintf(tname,"DIG %d Chan 2 POS",slot);
		passFlag &= tester->DLog(AUTONUM, tname, result, 0.5, 0.9, U_V, comment);

		dig->Disconnect   (slot, 1);
		dig->Disconnect   (slot, 2);

		
	/* Now do NEG inputs */
		dig->Connect   (slot, 1, 
						DSP_SINGLE_ENDED_NEG, DIG_FILTER_7MHZ, 
						DIG_RANGE_4V, DIG_DC_COUPLED, DIG_IMPED_HIGH);

		dig->Connect   (slot, 2, 
						DSP_SINGLE_ENDED_NEG, DIG_FILTER_7MHZ, 
						DIG_RANGE_4V, DIG_DC_COUPLED, DIG_IMPED_HIGH);


		Vhigh = 2.0 V;
		ovi->SetVoltage (masterVI, 1, Vhigh, 5 mA, -5 mA);
		WaitmSec(4);

		dig->Start      (slot, DIG_DUAL_CHAN, start, NUMPOINTS, DIG_TRIGGER_CPU); 
		dig->Wait       (slot, DIG_DUAL_CHAN, 0.005f);
		dig->Stop       (slot, DIG_DUAL_CHAN);
		
		dig->ReadWaveform (slot, 1, start, NUMPOINTS, chan1Arry);		
		dig->ReadWaveform (slot, 2, start, NUMPOINTS, chan2Arry);		

		result = chan1Arry[2];
		sprintf(comment," ");
		sprintf(tname,"DIG %d Chan 1 NEG",slot);
		passFlag &= tester->DLog(AUTONUM, tname, result, -0.6, -0.2, U_V, comment);
		
		result = chan2Arry[2];
		sprintf(comment," ");
		sprintf(tname,"DIG %d Chan 2 NEG",slot);
		passFlag &= tester->DLog(AUTONUM, tname, result, -0.6, -0.2, U_V, comment);
		
		dig->Disconnect   (slot, 1);
		dig->Disconnect   (slot, 2);

		ovi->GateOff     (masterVI, 1);
		ovi->SetRelays   (masterVI, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->Connect     (masterVI, 1, OVI_LOCAL);


	/* Now do the single PCLK */
		ovi->GateOn      (masterVI, 4);
		ovi->SetRelays   (masterVI, 4,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);	/* FORCEH_CAL & FORCEL_CAL */
		ovi->SetCurrent  (masterVI, 4, -1 uA, 10.0, -10.0, OVI_RANGE_5MA);
		ovi->MeasureSetup(masterVI, 4, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->Connect     (masterVI, 4, OVI_REMOTE);

		chan = 1;
		dig->SetPClock(slot, chan, freq, DSP_PCLOCK_SQUARE);
		WaitmSec(4);
		
		result = ovi->MeasureVoltage(masterVI, 4);
		dig->SetPClock(slot, chan, freq, DSP_PCLOCK_OFF);
		sprintf(comment," ");
		sprintf(tname,"DIG %d Pclk",slot);
		passFlag &= tester->DLog(AUTONUM, tname, result, 0.5, 1.5, U_V, comment);

		ovi->GateOff     (masterVI, 4);
		

		
	/* Now do Marker POS bits; chan 1 (1,2) chan 2 (1,2) */
	/* Markers High */
		

/* Set all AWG markers (connected to this DIG) 
   low since they can not be placed into high impedance state as of this time
*/

		int digNum = 0;
		
		if /*using*/(lowerDeck)
		{
			setAWGMarkers(6, 1);	/* slot, low/ high. Also disable them */
			setAWGMarkers(7, 1);
			setAWGMarkers(8, 1);
		}
		else
		{
			setAWGMarkers(14, 1);
			setAWGMarkers(15, 1);
			setAWGMarkers(16, 1); 
		}

		
		/* use masterVI to drive the differential inputs. Requires 200mV  */
		Vhigh = 50.0 mA;
		Vlow  = 0.0 V;
		ovi->GateOn      (masterVI, masterVIp);
		ovi->SetRelays   (masterVI, masterVIp,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->SetCurrent  (masterVI, masterVIp, Vhigh, 6.0, -2.0, OVI_RANGE_50MA);
		ovi->Connect     (masterVI, masterVIp, OVI_REMOTE);

		ovi->GateOn      (masterVI, masterVIn);
		ovi->SetRelays   (masterVI, masterVIn,	OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->SetVoltage  (masterVI, masterVIn, Vlow, 500 mA, -500 mA);
		ovi->Connect     (masterVI, masterVIn, OVI_REMOTE);

		freq = 100 KHz;
		dig->SelectClock(slot, DIG_DUAL_CHAN, DSP_CLOCK_A);
		dig->SelectClock(slot, DIG_DUAL_CHAN, DSP_CLOCK_A);
		
		dig->EnableMarker(slot, 1, DSP_MARKER_BOTH);
		dig->EnableMarker(slot, 2, DSP_MARKER_BOTH);

		WaitmSec(4);
		dig->Start       (slot, DIG_DUAL_CHAN, start, NUMPOINTS, DIG_TRIGGER_CPU);

		WaitmSec(4);
		dig->Stop        (slot, DIG_DUAL_CHAN);



		/* read and check marker data */
		dig->ReadMarker( slot, 1, start, NUMPOINTS, DSP_MARKER_BOTH, mrk1Arry, mrk2Arry);
		sprintf(comment,"MRK1 set high");
		sprintf(tname,"DIG %d Chan 1",slot);
		passFlag &= tester->DLog(AUTONUM, tname, mrk1Arry[0], 1, 1, U_INT, comment);
		sprintf(comment,"MRK2 set high");
		passFlag &= tester->DLog(AUTONUM, tname, mrk2Arry[0], 1, 1, U_INT, comment);
		
		dig->ReadMarker( slot, 2, start, NUMPOINTS, DSP_MARKER_BOTH, mrk1Arry, mrk2Arry);
		sprintf(comment,"MRK1 set high");
		sprintf(tname,"DIG %d Chan 2",slot);
		passFlag &= tester->DLog(AUTONUM, tname, mrk1Arry[0], 1, 1, U_INT, comment);
		sprintf(comment,"MRK2 set high");
		passFlag &= tester->DLog(AUTONUM, tname, mrk2Arry[0], 1, 1, U_INT, comment);
		

		
/* Markers Low */
		if /*using*/(lowerDeck)
		{
			setAWGMarkers(6, 0);	/* slot, low/ high */
			setAWGMarkers(7, 0);
			setAWGMarkers(8, 0);
		}
		else
		{
			setAWGMarkers(14, 0);
			setAWGMarkers(15, 0);
			setAWGMarkers(16, 0);
		}

		/* use masterVI to drive the inputs  */
		ovi->SetVoltage  (masterVI, masterVIp, Vlow,  500 mA, -500 mA);
		ovi->SetCurrent  (masterVI, masterVIn, Vhigh, 6.0, -2.0, OVI_RANGE_50MA);

		WaitmSec(4);
		dig->Start       (slot, DIG_DUAL_CHAN, start, NUMPOINTS, DIG_TRIGGER_CPU);
		WaitmSec(4);
		dig->Stop        (slot, DIG_DUAL_CHAN);

		/* read and check marker data */
		dig->ReadMarker( slot, 1, start, NUMPOINTS, DSP_MARKER_BOTH, mrk1Arry, mrk2Arry);
		sprintf(comment,"MRK1 set low");
		sprintf(tname,"DIG %d Chan 1",slot);
		passFlag &= tester->DLog(AUTONUM, tname, mrk1Arry[0], 0, 0, U_INT, comment);
		sprintf(comment,"MRK2 set low");
		passFlag &= tester->DLog(AUTONUM, tname, mrk2Arry[0], 0, 0, U_INT, comment);
		
		dig->ReadMarker( slot, 2, start, NUMPOINTS, DSP_MARKER_BOTH, mrk1Arry, mrk2Arry);
		sprintf(comment,"MRK1 set low");
		sprintf(tname,"DIG %d Chan 2",slot);
		passFlag &= tester->DLog(AUTONUM, tname, mrk1Arry[0], 0, 0, U_INT, comment);
		sprintf(comment,"MRK2 set low");
		passFlag &= tester->DLog(AUTONUM, tname, mrk2Arry[0], 0, 0, U_INT, comment);
		
		
		dig->DisableMarker(slot, 1, DSP_MARKER_BOTH);
		dig->DisableMarker(slot, 2, DSP_MARKER_BOTH);

		ovi->GateOff     (masterVI, masterVIp);
		ovi->GateOff     (masterVI, masterVIn);
		ovi->Connect     (masterVI, masterVIp, OVI_LOCAL);
		ovi->Connect     (masterVI, masterVIn, OVI_LOCAL);
	}
	else
		tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "Not a DIG");
	

	if (passFlag)
		TraceMessage ("DIG passed");

	g_passFlag &= passFlag;

}	/* end of TestDIG */




static void TestSBA (UINT slot)	/* // Read and Write registers from the FUSION CX DUT bus */
{
	STEPREG	dataR;			/* #define_trace STEPREG unsigned short */
    int		passFlag=1;		/* 1=pass, 0=fail */
	UINT	myChan;
    char	tname[64];

/* offset W/R
    0	  R		OVI 2 cbits 1-6
	1	  R		V15_CHECK1,2,3,4,5
	2	  R		V-15_CHECK1,2,3,4,5
	3	  R		V5_CHECK1,2,3,4
	4	  R		VSPARE_CHECK1,2,3,4,5
	5	  R/W	unused testpoints, 8 bits
	6
	7
	8
	9
	a     R/W	unused testpoints, 8 bits
*/

	slot = 0;
	sba->WriteDutBusRegister(0x5, 0xAA);
	sba->WriteDutBusRegister(0xA, 0x55);

	sba->ReadDutBusRegister (0x5, &dataR);	/* some cbits active (low) */
	dataR &= 0xAA;
   	passFlag &= tester->DLog(AUTONUM, "DUT bus", dataR, 0xAA, 0xAA, U_HEX16, "W/R register 0x5");

	sba->ReadDutBusRegister (0xA, &dataR);	/* some cbits active (low) */
	dataR &= 0x55;
   	passFlag &= tester->DLog(AUTONUM, "DUT bus", dataR, 0x55, 0x55, U_HEX16, "W/R register 0xA");


	/* OVI slot 2 cbits, drive cbit clamp voltage high with ch 7&8 */
	double	iTest = 2 mA;
	ovi->BoardInit (2);
	ovi->GateOn    (2, 7);
	ovi->Connect   (2, 7, OVI_REMOTE);
	ovi->SetCurrent(2, 7, iTest, 6.0 V, -6.0 V, OVI_RANGE_5MA);		/* 1mA */
	ovi->GateOn    (2, 8);
	ovi->Connect   (2, 8, OVI_REMOTE);
	ovi->SetCurrent(2, 8, iTest, 6.0 V, -6.0 V, OVI_RANGE_5MA);		/* 1mA */

	for (myChan=1; myChan<9; myChan++)
	ovi->SetCBits(2, myChan, OVI_RELAY_OPEN);
	sba->ReadDutBusRegister (0x0, &dataR);	/* all cbits inactive (high) */
	dataR &= 0x3F;							/* mask upper 8 bits */
   	passFlag &= tester->DLog(AUTONUM, "OVI 2 cbits 1-6 inactive", dataR, 0x3F, 0x3F, U_HEX16, "CPLD");
    

	for (myChan=1; myChan<7; myChan=myChan+2)
		ovi->SetCBits(2, myChan, OVI_RELAY_CLOSE);
	sba->ReadDutBusRegister (0x0, &dataR);	/* some cbits active (low) */
	dataR &= 0x3F;
   	passFlag &= tester->DLog(AUTONUM, "OVI 2 cbits 1,3,5 active", dataR, 0x2A, 0x2A, U_HEX16, "CPLD");
    

	for (myChan=1; myChan<7; myChan++)
		ovi->SetCBits(2, myChan, OVI_RELAY_OPEN);
	for (myChan=2; myChan<9; myChan=myChan+2)
		ovi->SetCBits(2, myChan, OVI_RELAY_CLOSE);
	sba->ReadDutBusRegister (0x0, &dataR);	/* some cbits active (low) */
	dataR &= 0x3F;
   	passFlag &= tester->DLog(AUTONUM, "OVI 2 cbits 2,4,6 active", dataR, 0x15, 0x15, U_HEX16, "CPLD");
    


	/* Check analog supplies +15, -15, +5 */
	sprintf(tname,"--CONNECTOR J10 Slot--");
	tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "SBA");

	sba->ReadDutBusRegister (0x1, &dataR);	/* V15 */
	dataR &= 0x1F;
   	passFlag &= tester->DLog(AUTONUM, "V15 connections", dataR, 0x1F, 0x1F, U_HEX16, "CPLD");
    
    sba->ReadDutBusRegister (0x2, &dataR);	/* V-15 */
	dataR = ~dataR;
	dataR &= 0x1F;
   	passFlag &= tester->DLog(AUTONUM, "V-15 connections", dataR, 0x1F, 0x1F, U_HEX16, "CPLD");
    
    sba->ReadDutBusRegister (0x3, &dataR);	/* V5 */
	dataR &= 0xF;
   	passFlag &= tester->DLog(AUTONUM, "V5 connections", dataR, 0xF, 0xF, U_HEX16, "CPLD");
    
    sba->ReadDutBusRegister (0x1, &dataR);	/* VSPARE */
	dataR &= 0x1F;
   	passFlag &= tester->DLog(AUTONUM, "VSPARE connections", dataR, 0x0, 0x1F, U_HEX16, "CPLD");
    

	if (passFlag)
		TraceMessage ("CPLD passed");

	g_passFlag &= passFlag;
}	/* end of TestSBA */




static void TestAnalogBus (UINT slot)	/* // Check ANALOG BUS connections to the FUSION DUT site */
{
	int		samples = 1;
 	double	result, sampleRate = 1 MHz, Vin;
	float	maxLevel = 2.0 V, chan1Arry[1024], chan2Arry[1024];
	STEPREG	data;
	const int	NUMPOINTS = 1024;

	/* ANALOG_1 can connect to (OVI slot 2 F1) and (CH1_N or CH3_N) and (CH2_P or CH4_P) */
	/* ANALOG_2 can connect to (OVI slot 2 S1) and (CH1_P or CH3_P) and (CH2_N or CH4_N) */
	/* ANALOG_3 can connect to REMOTE_GS24 */
	/* ANALOG_4 can connect to REMOTE_GS13 */

	/* 1. Connect OVI slot 2 (F1) to FORCEH_CAL
	/* 2. Connect FORCEH_CAL to ANALOG_1 on SBA slot 6
	/* 3. RFD_CHAN1_N is hardwired to ANALOG_1 on the INTERCONNECT LOADBOARD (0209)
	/* 4. Connect RFD_CHAN1_N.
	*/
	
	Vin = 1.0 V;
	ovi->BoardInit(masterVI);
	ovi->GateOff  (masterVI);
	ovi->GateOn   (masterVI, 1);
	/* Setup to force voltage with masterVI */
	ovi->SetRelays (masterVI, 1,	OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetVoltage(masterVI, 1, Vin, 100 mA, -100 mA);	
	ovi->Connect   (masterVI, 1, OVI_REMOTE);

	dig->BoardInit (slot);
	data	= ~0xD;
	sba->WriteRegister(slot, 0x46, 0xFF);	/* DUT Relay Register:             all open */
	sba->WriteRegister(slot, 0x48, data);	/* Calibration Bus Relay Register: CH_A+, CH_A- to FORCEH_CAL */
	sba->WriteRegister(slot, 0x47, data);	/* Analog Bus Relay Register:      CH_A+, CH_A- to ANALOG_3, ANALOG_4 */


	/* Now setup Module Support Board which is the IF front end to DIG slot 6 */
	/* make a direct DC connection from DUT site to DIG slot 6 */
	rf->DigConnect     (RFD_CHAN1, RFD_DIRECT, RFD_NO_FILTER, RFD_LOCALGS, sampleRate);
	rf->DigConnect     (RFD_CHAN2, RFD_DIRECT, RFD_NO_FILTER, RFD_LOCALGS, sampleRate);
	rf->DigMeasureSetup(RFD_TIME, 19, 1024, RFD_INT_TRIG);
	memset(chan1Arry,0,(sizeof(float)*NUMPOINTS));
	memset(chan2Arry,0,(sizeof(float)*NUMPOINTS));
	WaitmSec(4);
	rf->DigStart     (RFD_DUAL_CHAN);
	rf->DigReadArray (RFD_DUAL_CHAN, chan1Arry, chan2Arry);

	/* check data */
	result = 0.0;

	rf->DigConnect     (RFD_CHAN1, RFD_DIRECT, RFD_NO_FILTER, RFD_DUTGS, sampleRate);
	rf->DigConnect     (RFD_CHAN2, RFD_DIRECT, RFD_NO_FILTER, RFD_DUTGS, sampleRate);
	rf->DigMeasureSetup(RFD_TIME, 19, 1024, RFD_INT_TRIG);
	memset(chan1Arry,0,(sizeof(float)*NUMPOINTS));
	memset(chan2Arry,0,(sizeof(float)*NUMPOINTS));
	WaitmSec(4);
	rf->DigStart     (RFD_DUAL_CHAN);
	rf->DigReadArray (RFD_DUAL_CHAN, chan1Arry, chan2Arry);

	rf->DigDisconnect(RFD_CHAN1);
	rf->DigDisconnect(RFD_CHAN2);


	/* check data */
	result = 0.0;
	


	

	rf->DigConnect     (RFD_CHAN3, RFD_DIRECT, RFD_NO_FILTER, RFD_LOCALGS, sampleRate);
	rf->DigConnect     (RFD_CHAN4, RFD_DIRECT, RFD_NO_FILTER, RFD_LOCALGS, sampleRate);
	rf->DigMeasureSetup(RFD_TIME, 19, 1024, RFD_INT_TRIG);
	memset(chan1Arry,0,(sizeof(float)*NUMPOINTS));
	memset(chan2Arry,0,(sizeof(float)*NUMPOINTS));
	WaitmSec(4);
	rf->DigStart     (RFD_DUAL_CHAN);
	rf->DigReadArray (RFD_DUAL_CHAN, chan1Arry, chan2Arry);

	/* check data */
	result = 0.0;

	rf->DigConnect     (RFD_CHAN3, RFD_DIRECT, RFD_NO_FILTER, RFD_DUTGS, sampleRate);
	rf->DigConnect     (RFD_CHAN4, RFD_DIRECT, RFD_NO_FILTER, RFD_DUTGS, sampleRate);
	rf->DigMeasureSetup(RFD_TIME, 19, 1024, RFD_INT_TRIG);
	memset(chan1Arry,0,(sizeof(float)*NUMPOINTS));
	memset(chan2Arry,0,(sizeof(float)*NUMPOINTS));
	WaitmSec(4);
	rf->DigStart     (RFD_DUAL_CHAN);
	rf->DigReadArray (RFD_DUAL_CHAN, chan1Arry, chan2Arry);

	rf->DigDisconnect(RFD_CHAN3);
	rf->DigDisconnect(RFD_CHAN4);


	result = 0.0;
}	/* end of TestAnalogBus */





BOOL CheckDutSite(void)
{
	BOOL	dutPower = false;
    char	tname[64];
	TraceMessage ("DUT Site Checker in progress.");
	g_passFlag = TRUE;

	/* This checker program uses OVI in slot 2 as the master V/I and is assumed to always be present */
	/* It is to be used with the FUSION INTERCONNECT LOAD BOARD (0209) */
	/* Channel 1 used to test DIG and AWG channels */
	/* Channel 2 used to test AWG positive marker bit outputs */
	/* Channel 3 used to test AWG negative marker bit outputs */
	/* Channel 4 used to test DIG and AWG P-CLK outputs */
	/* Channel 5 used to test DIG positive marker bit inputs */
	/* Channel 6 used to test DIG negative marker bit inputs */
	/* Channel 7 unused */
	/* Channel 8 unused */

	/* Do not back drive the +5V and get a false reading on the DUT_+5V status bit */
	sba->WriteDutBusRegister(0x0, 0x0);			/* //set DUT addr and data lines low */
	ovi->WriteRegister(masterVI, 0x04B, 0xFF);	/* force all CBITS active low */
	WaitmSec(10);
	dutPower=tester->IsDutSiteOff();
	if ( tester->IsDutSiteOff() )	/* Check for DUT power ON */
	{
		g_passFlag = false;
		TraceMessage ("DUT Site Power is Not On");
		tester->DLog(AUTONUM, "Dut Site Power OFF", 0.0, 0x2A, 0x2A, U_HEX16, " ");
		return false;
	}
	
	if (!ovi->IsOvi(2))		/* Check for masterVI in slot 2 */
	{
		g_passFlag = false;
		TraceMessage ("OVI in slot 2 is not present");
		tester->DLog(AUTONUM, "OVI slot 2", 0.0, 0x2A, 0x2A, U_HEX16, "NOT PRESENT");
		return false;
	}
	
	status = displayBoardInfo();	/* verify that the INTERCONNECT LOADBOARD is installed */
	if (!status)
		return false;

	ovi->AllBoardInit();	/* initialize all OVI boards currently installed */
	awg->AllBoardInit();	/* initialize all AWG boards currently installed */
	dig->AllBoardInit();	/* initialize all DIG boards currently installed */

    ovi->ConnectLocalGroundSense(masterVI, VI_RELAY_CLOSE);
	TestSBA (slot);			/* slot 1 */

	ovi->BoardInit(masterVI);	/* opens all relays */
	ovi->GateOn(masterVI);		/* restore previous setup to all 8 channels */

	for (slot=2; slot<6; slot++)	/* always used for OVI */
		TestOvi (slot);
	
	for (slot=6; slot<9; slot++)	/* Slots 6,7,8 may contain DIG or AWG */
	{
		if (awg->IsAwg(slot)) TestAWG (slot);
		else
			if (dig->IsDig(slot)) TestDIG (slot);
			else
			{
				sprintf(tname,"--CONNECTOR J%d,  Slot--", slotToConnector(slot));
				tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "Not an AWG or DIG");
			}
	}

	/* slots 9,10 are for DDP
	   slot 11 is for DDQ
	   slots 12,13 are for DDP
	*/
	
	for (slot=14; slot<17; slot++)	/* Slots 14,15,16 may contain DIG or AWG */
	{
		if (awg->IsAwg(slot)) TestAWG (slot);
		else
			if (dig->IsDig(slot)) TestDIG (slot);
			else
			{
				sprintf(tname,"--CONNECTOR J%d,  Slot--", slotToConnector(slot));
				tester->DLog(AUTONUM, tname, (double)slot, 0.0, (double)ACTUAL_TESTHEAD_SLOTS, U_INT, "Not an AWG or DIG");
			}
	}

	for (slot=17; slot<21; slot++)	/* always used for OVI */
		TestOvi (slot);
	

	/* Slot 21 --CONNECTOR J6, reserved for USER */

/*	TestAnalogBus (6);	/* --CONNECTOR J1, Requires DSP board in slot 6 */

	
	/* cleanup */
    ovi->ConnectLocalGroundSense(masterVI, VI_RELAY_OPEN);
	ovi->AllBoardInit();	/* initialize all OVI boards currently installed */
	awg->AllBoardInit();	/* initialize all AWG boards currently installed */
	dig->AllBoardInit();	/* initialize all DIG boards currently installed */


	if (g_passFlag)
	{
		TraceMessage ("dutSiteChecker Passes");
		return TRUE;
	}
	else
	{
		TraceMessage ("dutSiteChecker Fails");
		return FALSE;
	}
}

#ifndef WIN32
DRIVER_API int DutSiteCheck(int slot, VERIFY_TYPE type,unsigned long * abort_flag)
{
	sba = new Sba;
	ovi = new Ovi;
	meterMan= new MeterMan;
	rf = new Rf;     
	awg = new Awg;      
	dig = new Dig;      
	dsp = new Dsp;
	BOOL result = CheckDutSite();
	delete sba;
	delete ovi;
	delete meterMan;
	delete rf;
	delete awg;
	delete dig;
	delete dsp;

	return result;
}

#endif
