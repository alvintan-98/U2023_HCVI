// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Rf16PinCXr.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void DigipotCalibration() 
{    
	// Start writing your test function here.


	#define OVI_SLOT			2
	CCV_STATE		oviCalState=CCV_NOT_RUN;
	unsigned short pot1Data,pot2Data;
	//unsigned short	pot1, pot2;
	unsigned short	pot3, pot4;

	double			result3v, result3vlast;
	int				tNum1;
	float level = -30.0;  //about 0 dB cal'ed
	double freq = 1e9;

	float expectAtten = 20;
	float lowLimit,highLimit;
///	char tStr[100];

	float ampVoltage = 2.8;

	#define POT1 0
	#define POT2 1
	#define REG0 0
	#define REG1 1

	double result;
	int DIGIPOT_INDEX = 608;
	unsigned short pot1[2],pot2[2];

	#define LO_ATTENLIMIT 12
	#define HI_ATTENLIMIT 18

	UINT freqNum;

	char            tStr[80];
//	RF16_PORT mPort,sPort;
	UINT slot;
	unsigned short pot00,pot10,pot01,pot11,pot02,pot12;
	float 			rfMeas,rfMeas2,srcLevel,atten;

	float	freqArray[]={1e9,2e9,3e9,4e9,5e9,6e9};
	char*	freqStr[]={"1000MHz","2000MHz","3000MHz","4000MHz","5000MHz","6000MHz"};
	int i;
	#define AMP_ATTEN 16

	RF16_PORT		sPort, mPort;

	sPort = RF16_PORT4;
	mPort = RF16_PORT3;
	
	//srcLevel = +10;
	srcLevel = -10;
	//double freq;
	double oviMeasure = 0.0;
	const char*		version;

// Code below was moved here from DC TESTS

	// **************  Source ( Triquint ) Amp Bias Current Cal ****************

	//	rf16->Source(RF16_PORT4, -100.0, 100e6);										// turn RF Off

	version = tester->GetGParmString("Version");									// get I2C Test Parameter from TestScape

	tNum1 = 200;
	PowerUp();
	if (abortTest)																	// Power up failure
		return;
	tester->WaitmSec(10);
	rf16->IsolatePort(RF16_PORT2);													// Term Input
	rf16->IsolatePort(RF16_PORT4);													// Term Input

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);

	pot3 = 30;
	pot4 = 30;

	Rf16SetPots(MSB_TEST_SLOT, pinPortA, pot3, pot4);								// sets WCR and Stores in Reg

	//	ovi->SetMeasure(SLOT2, VI_CHAN3, VI_MODE_VOLTAGE, VI_RANGE_AUTO);
	ovi->SetMeasure(SLOT2, VI_CHAN3, VI_MODE_VOLTAGE, VI_RANGE_16V);

	ovi->Connect( SLOT2, VI_CHAN3, VI_REMOTE);
	tester->WaitmSec(10);
	result3v = ovi->MeasureVoltage( SLOT2, VI_CHAN3);

	sprintf(tStr,"Power Amplifier Monitor Voltage (Initial) %d %d", pot3, pot4);
	tester->DLog(tNum1++, tStr, result3v, 0.0, 8.0, U_V);

	result3vlast = result3v;

	while ( pot3 < 55 )
	{
		Rf16SetPots(MSB_TEST_SLOT,pinPortA,++pot3,pot4);
		tester->WaitmSec(10);
		result3v = ovi->MeasureVoltage( SLOT2, VI_CHAN3);

		sprintf(tStr,"Power Amplifier Monitor Voltage (Delta) %d %d", pot3, pot4);
		tester->DLog(tNum1++, tStr, result3v-result3vlast, .050, .100, U_mV);

		result3vlast = result3v;

		if ( (result3v> 2.78) && (result3v < 2.85) )
			break;

		Rf16SetPots(MSB_TEST_SLOT,pinPortA,pot3,++pot4);
		tester->WaitmSec(10);
		result3v = ovi->MeasureVoltage( SLOT2, VI_CHAN3);

		sprintf(tStr,"Power Amplifier Monitor Voltage (Delta) %d %d", pot3, pot4);
		tester->DLog(tNum1++, tStr, result3v-result3vlast, .050, .100, U_mV);

		result3vlast = result3v;

		if ( (result3v > 2.78) && (result3v < 2.85) )
			break;

		if ( result3v >= 2.85 )														// started too high, start digi pots lower
		{
			pot3 = pot3 - 11;
			pot4 = pot4 - 10;

			Rf16SetPots(MSB_TEST_SLOT,pinPortA,pot3,pot4);
			tester->WaitmSec(10);
			result3vlast = ovi->MeasureVoltage( SLOT2, VI_CHAN3);
		}
	}

	if (!strcmp(version,"00"))
	{
		sprintf(tStr,"Final Amp Cal Pot 1 Reg0");
		tester->DLog(AUTONUM,tStr,pot3,U_INT);

		sprintf(tStr,"Final Amp Cal Pot 2 Reg0");
		tester->DLog(AUTONUM,tStr,pot4,U_INT);

		sprintf(tStr,"Final Amp Cal Voltage");
		tester->DLog(AUTONUM,tStr,result3vlast,2.75,2.85,U_V);
	}

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	tester->WaitmSec(100);

	// Chuck's Rules:
	// set amp off voltage to 170mV 
	// unless atten is > 16dB then keep going to get 16dB
	// or if atten < 12dB then keep going to to make it 12dB
	// Start writing your test function here.

	pot00 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,0);
	pot10 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,0);
	pot01 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,1);
	pot11 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,1);
	pot02 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,2);
	pot12 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,2);

	if (!strcmp(version,"00"))
	{
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,1, pot00);
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,1, 0);								// write a zero to Pot 1 Reg 1

		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,2, 0);								// write a zero to Pot 0 Reg 2
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,2, 0);								// write a zero to Pot 1 Reg 2

		WaitmSec (100);

		pot01 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,1);
		pot11 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,1);
		pot02 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,2);
		pot12 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,2);

		rf16->IsolatePort(RF16_PORT2);									// Term Src B Input

		rf16->Source(sPort,srcLevel,freq);

		Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE,RF16_R1_NONE,RF16_R2_NONE,0.0);
		//Rf16SetPort(MSB_TEST_SLOT,pinPortB,RF16_SOURCE,RF16_R1_NONE,RF16_R2_NONE,0.0);

		rf16->MeasureSetup(RF16_PORT3,srcLevel+7.0,freq,RF16_3KHZ_BW,RF16_SCALAR);
		//rf16->MeasureSetup(mPort,srcLevel+7.0,freq,RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec (100);
		rfMeas = rf16->Measure(mPort);	

		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 0, 1);			// turn SRC OFF ( Pot 0 reg 1, pot 1 reg 1
		WaitmSec (100);
		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 1, 1);

		WaitmSec (100);
		rfMeas2 = rf16->Measure(mPort);

		atten = rfMeas-rfMeas2;

		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 0, 0);		  // turn SRC back ON
		WaitmSec (100);
		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 1, 0);

		WaitmSec (100);
		rfMeas = rf16->Measure(mPort);

		//	atten = rfMeas-rfMeas2;

	// Loop to check for freq response 
		sPort = RF16_PORT4;
		mPort = RF16_PORT3;
		srcLevel = -10;

//		Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE_ATTEN,RF16_R1_NONE,RF16_R2_NONE,0.0);
		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 0, 1);			// turn SRC OFF ( Pot 0 reg 1, pot 1 reg 1
		WaitmSec (100);
		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 1, 1);

		for ( i = 0; i < 6; i++ )
		{
			//rf16->Source(sPort,srcLevel,freq);
			rf16->Source(sPort,srcLevel,freqArray[i]);

			rf16->MeasureSetup(RF16_PORT3,srcLevel+7.0,freqArray[i],RF16_3KHZ_BW,RF16_SCALAR);
			Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 0, 0);		  // turn SRC back ON
			WaitmSec (100);
			Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 1, 0);

			WaitmSec (100);
			rfMeas = rf16->Measure(mPort);	
			//atten = rfMeas-rfMeas2;
			WaitmSec (100);

			Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 0, 1);			// turn SRC OFF ( Pot 0 reg 1, pot 1 reg 1
			WaitmSec (100);
			Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 1, 1);
			WaitmSec (100);
			rfMeas2 = rf16->Measure(mPort);	
			atten = rfMeas-rfMeas2;

			sprintf(tStr,"Amp Atten @ %s", freqStr[i]);
			//tester->DLog(AUTONUM, tStr, atten,LO_ATTENLIMIT,HI_ATTENLIMIT,U_dB);
			tester->DLog(AUTONUM, tStr, atten,8.0,16.0,U_dB);

		}

		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 0, 0);		  // turn SRC back ON
		WaitmSec (100);
		Rf16XferDataRegToWCR( MSB_TEST_SLOT,pinPortA, 1, 0);

		sprintf(tStr,"Amp Pot 0 Reg0");
		tester->DLog(AUTONUM, tStr, pot00,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg 0 ");
		tester->DLog(AUTONUM, tStr, pot10,U_INT);
		sprintf(tStr,"Amp Pot 0 Reg1 ");
		tester->DLog(AUTONUM, tStr, pot01,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg1 ");
		tester->DLog(AUTONUM, tStr, pot11,U_INT);
		sprintf(tStr,"Amp Pot 0 Reg2 ");
		tester->DLog(AUTONUM, tStr, pot02,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg2 ");
		tester->DLog(AUTONUM, tStr, pot12,U_INT);

	}
	else  // -01 Version
	{
		// Code above moved from DC TESTS

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6); //////////////

		ovi->SetMeasure(SLOT2, VI_CHAN3,VI_MODE_VOLTAGE,VI_RANGE_16V);
		tester->WaitmSec(10);
		result = ovi->MeasureVoltage(SLOT2, VI_CHAN3 );
		
		lowLimit = ampVoltage - 0.01f;
		highLimit = ampVoltage + 0.01f;

		while ( true )
		{
			pot1Data = digiPots[DIGIPOT_INDEX].pot1; //30 
			pot2Data = digiPots[DIGIPOT_INDEX].pot2; //30

			Rf16SetPots(MSB_TEST_SLOT,pinPortA,pot1Data,pot2Data);
			tester->WaitmSec(25);
			result = ovi->MeasureVoltage(SLOT2, VI_CHAN3 );

			if (result >(lowLimit) && result < highLimit)  
				break;
			DIGIPOT_INDEX--;
		}
		
		sprintf(tStr,"Final Amp Cal Voltage");
		tester->DLog(AUTONUM,tStr,result,lowLimit,highLimit,U_V);
		
		pot1[REG0] = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, POT1,REG0);	
		tester->WaitmSec(25);
		pot1[REG1] = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, POT1,REG1);
		tester->WaitmSec(25);
		pot2[REG0] = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, POT2,REG0);
		tester->WaitmSec(25);
		pot2[REG1] = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, POT2,REG1);
		tester->WaitmSec(25);

		sprintf(tStr,"Final Amp Cal Pot 1 Reg0");
		tester->DLog(AUTONUM,tStr,pot1[REG0],U_INT);

		sprintf(tStr,"Final Amp Cal Pot 2 Reg0");
		tester->DLog(AUTONUM,tStr,pot2[REG0],U_INT);

		if (pot11 == 0)
		{// reset
			Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,1, pot00);
			tester->WaitmSec (50);
			Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,1, pot10);
			tester->WaitmSec (50);
			pot01 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,1);
			pot11 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,1);
		}
		else
		{	// Make reg 2 same as reg 1 for init!
			if (pot02 != pot01)
			{
				Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,2, pot01);
				tester->WaitmSec (50);
			}
			if (pot12 != pot11)
			{
				Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,2, pot11);
				tester->WaitmSec (50);
			}
		}
//	} 

	rf16->IsolatePort(RF16_PORT2);									// Term Src B Input

	rf16->Source(sPort,srcLevel,freq);
	Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE,RF16_R1_NONE,RF16_R2_NONE,0.0);
	//rf16->MeasureSetupPortIF(mPort,RF16_R1_PAD,RF16_R2_AMP,24.0,freq,RF16_1KHZ_BW,RF16_SCALAR);
	rf16->MeasureSetup(RF16_PORT3,srcLevel+7.0,freq,RF16_3KHZ_BW,RF16_SCALAR);
	
	WaitmSec (100);
	rfMeas = rf16->Measure(mPort);	
	// AMPOFF
	//Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE_ATTEN,RF16_R1_NONE,RF16_R2_NONE,0.0);
	WaitmSec (100);
	rfMeas2 = rf16->Measure(mPort);	
	atten = rfMeas-rfMeas2;

	ovi->SetMeasure(SLOT2, VI_CHAN3,VI_MODE_VOLTAGE,VI_RANGE_16V);

	tester->WaitmSec(10);
	oviMeasure = ovi->MeasureVoltage(SLOT2, VI_CHAN3);

	BOOL resetAtten = false; 
	if ( (oviMeasure > 0.172) && (fabs(atten-15.5) > 0.75) )  // too high
	{
		resetAtten = true;							
	}

	if (atten < 12.0)
	{ //can't be lower than 12 db Atten
		resetAtten = true;
	}

	if ( (oviMeasure < 0.160) && (atten > 15) )  // ovi too low & atten too high!
	{
		resetAtten = true;
	}
	int dec = 1;
	if (resetAtten)
	{
		// reset & find attenuation point again
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,1, pot00);
		tester->WaitmSec (50);
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,1, pot10);
		tester->WaitmSec (50);
		pot01 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,1);
		pot11 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,1);

		int DIGIPOT_INDEX = findDigiPotArrayIndex(pot00,pot10);
		if (DIGIPOT_INDEX == -1)
			DIGIPOT_INDEX = 608;

		while (resetAtten)
		{
			UINT pot1Data = digiPots[DIGIPOT_INDEX].pot1;
			UINT pot2Data = digiPots[DIGIPOT_INDEX].pot2;
			Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,1, pot1Data);
			tester->WaitmSec(50);
			Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,1, pot2Data);
			tester->WaitmSec(50);
			Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE_ATTEN,RF16_R1_NONE,RF16_R2_NONE,0.0);
			WaitmSec (100);

			oviMeasure = ovi->MeasureVoltage(SLOT2, VI_CHAN3);
			rfMeas2 = rf16->Measure(mPort);	
			atten = rfMeas-rfMeas2;
			if ( atten < 3 )
				DIGIPOT_INDEX = DIGIPOT_INDEX + 50;
			else if ( atten < 5.0)
				DIGIPOT_INDEX = DIGIPOT_INDEX + 10;
			else if ( atten < 10.0)
				DIGIPOT_INDEX = DIGIPOT_INDEX + 5;
			else
				DIGIPOT_INDEX++;
			if (oviMeasure <= 0.171)
			{
				if (atten >= 12.1 && atten <= 15.9)
					resetAtten = false;
			}
			else if (atten >= 15.0)
				resetAtten = false;

			if (DIGIPOT_INDEX > 1123)
				resetAtten = false;
		}

		// Make reg 2 same as reg 1 for init!
		pot01 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,1);
		pot11 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,1);
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 0,2, pot01);
		tester->WaitmSec (50);
		Rf16WritePotReg(MSB_TEST_SLOT,pinPortA, 1,2, pot11);
		tester->WaitmSec (50);
		pot02 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 0,2);
		pot12 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortA, 1,2);

//		sprintf(tStr,"Amp Atten @ 1000MHz");
//		tester->DLog(AUTONUM, tStr, atten,LO_ATTENLIMIT,HI_ATTENLIMIT, U_dB);
//		sprintf(tStr,"Amp Voltage");
//		tester->DLog(AUTONUM, tStr,oviMeasure,U_V);

		Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE,RF16_R1_NONE,RF16_R2_NONE,0.0);

	// Loop to check for freq response 
		sPort = RF16_PORT4;
		mPort = RF16_PORT3;
		srcLevel = -10;

		Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE_ATTEN,RF16_R1_NONE,RF16_R2_NONE,0.0);
		for ( i = 0; i < 6; i++ )
		{
			//rf16->Source(sPort,srcLevel,freq);
			rf16->Source(sPort,srcLevel,freqArray[i]);

			rf16->MeasureSetup(RF16_PORT3,srcLevel+7.0,freqArray[i],RF16_3KHZ_BW,RF16_SCALAR);
			Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE,RF16_R1_NONE,RF16_R2_NONE,0.0);
			WaitmSec (100);
			rfMeas = rf16->Measure(mPort);	
			Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE_ATTEN,RF16_R1_NONE,RF16_R2_NONE,0.0);
			WaitmSec (100);
			rfMeas2 = rf16->Measure(mPort);	
			atten = rfMeas-rfMeas2;

			sprintf(tStr,"Amp Atten @ %s", freqStr[i]);
			//tester->DLog(AUTONUM, tStr, atten,LO_ATTENLIMIT,HI_ATTENLIMIT,U_dB);
			tester->DLog(AUTONUM, tStr, atten,10,18,U_dB);
		}

		sprintf(tStr,"Amp Pot 0 Reg 0 ");
		tester->DLog(AUTONUM, tStr, pot00,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg 0 ");
		tester->DLog(AUTONUM, tStr, pot10,U_INT);
		sprintf(tStr,"Amp Pot 0 Reg 1 ");
		tester->DLog(AUTONUM, tStr, pot01,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg 1 ");
		tester->DLog(AUTONUM, tStr, pot11,U_INT);
		sprintf(tStr,"Amp Pot 0 Reg 2 ");
		tester->DLog(AUTONUM, tStr, pot02,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg 2 ");
		tester->DLog(AUTONUM, tStr, pot12,U_INT);
	}					
	}

}

