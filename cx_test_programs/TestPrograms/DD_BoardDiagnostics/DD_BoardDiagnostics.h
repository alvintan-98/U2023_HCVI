/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

 

//global params

#define	ALLPINS "Allpins"
#define TSET1 "Tset1"
#define AC_CAL_FLAG  false
#define DC_CAL_FLAG  false


enum pulsetype
{
	Normal,
	Inverted
}; 

struct MinPulseTestParams
{
	
	pulsetype sensepulse;
	float ch1Position;
	float ch1VeritcalAtten;
	int TriggerPosition;
	float stimVolts;
	float scope_observation_width;
};	


void SetMuxRelay(int viewChannel);

void SetVerniersDirect 	(UINT slot, int Tset, int Chan, 
						int drvStartRisingVer, int drvStartFallingVer, int drvEndRisingVer, int drvEndFallingVer, 
						int drvEnableVer, int drvDisableVer, int drvEndCmpver, int drvstartCmpVer);

void SetDelayCountersDirect (UINT slot,int Tset, int Chan, 
						int drvStartRisingCNT, int drvStartFallingCNT, int drvEndRisingCNT, int drvEndFallingCNT, 
						int drvEnableCNT, int drvDisableCNT, int drvEndCmpCNT, int drvstartCmpCNT);

void SetupTds510aForPulse(int intAddrGPIB,FILE * realTime, MinPulseTestParams  * mptp);

void CheckForBadMeasure (int intAddrGPIB);
double MeasureAmplitude (int intAddrGPIB, int numberOfreadingsToAvg);

double MeasurePulseWidth (int intAddrGPIB, pulsetype Sense, int numberOfreadingsToAvg);
double MeasureT0RisingEdgeToEdge(int intAddrGPIB, pulsetype Sense, int numberOfreadingsToAvg);

void AllPinsLowExcept (int ZeroBasedChannel);

double RunningAverage (double reading, bool resetStatistic = false);
void ScopeWait (int intAddrGPIB);

	#define MAXDELAYUNITS 500
	#define GETREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
	#define SETREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
	
	#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
	#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));

	#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
	#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
	#define SETDSQMASKEDREG(board,slot,address,data,mask) (board)->GetDsqBoard(slot)->BaseBoard()->SetMaskedReg ((address),(data),(mask));


