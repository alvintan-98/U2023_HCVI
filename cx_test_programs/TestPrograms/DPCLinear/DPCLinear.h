/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

///////////////// Defines ///////////////////
	
	#define DPC_VERNIER_LINEAR_PATTERN "dpc_vernier_linear_pattern.do"
	#define ALLPINS "allpins"
	#define TSET1 "tset1"
	#define	TSET2 "tset2"
	#define MAX_CHANNEL 16
	#define QUAD_VERNIERS 4
	#define MAX_VERNIER 80
	#define	VERNIER_LSB_IDEAL 210 * 1e-12
	#define DPCSLOT 12
	#define DSQSLOT 11
	#define UNITDELAY_READING_POPULATION 4000

	#define MAXDELAYUNITS 500
	#define GETREG(board,slot,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetReg ((address));
	#define SETREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
	
	#define GETPINREG(board,slot,pin,address) (board)->GetDpcBoard(slot)->BaseBoard()->GetPinReg ((pin),(address));
	#define SETPINREG(board,slot,pin,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetPinReg ((pin),(address),(reg_data));

	#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));
	#define GETDSQREG(board,slot,address) (board)->GetDsqBoard(slot)->BaseBoard()->GetReg ((address));
	#define SETDSQMASKEDREG(board,slot,address,data,mask) (board)->GetDsqBoard(slot)->BaseBoard()->SetMaskedReg ((address),(data),(mask));

	#define SIZEOFFLOAT  4

	/////////////// Definitions //////////////// 

	enum VERNIER_TYPE
	{	DRV_START_RISING_VER,
		DRV_START_FALLING_VER,
		DRV_END_RISING_VER,
		DRV_END_FALLING_VER,
		DRV_ENABLE_VER,
		DRV_DISABLE_VER,
		DRV_END_CMP_VER,
		DRV_START_CMP_VER, 
		LASTITEM_VERNIER // Cmp tests do not exsist
	}; 


	struct statsForNsamples
	{	
		float	absoluteMinOfNReadings;
		float	absoluteMaxOfNReadings;
		float	meanOfNReadings;
		float	stanDardDeviationOfNreadings;
		float	jitterOfreadings; // only calculated by Wavecrest
		int		numSamples;
		double	bestfitline;
		double	diff;
		double	sd;
	};

	struct testparams
	{	double DrvStart, DrvEnd, DrvEnabStart, DrvEnabEnd, CmpStart, CmpEnd, c0_period, t0_period, mclk_period;
		double vih, vil, voh, vol, ioh, iol, vc;
		double sweep_start_val,sweep_end_val,incremental,stationaryEdge, mclock_freq;
		DDP_CLOCK_SET clock_set;
		bool ACCal,DCCal;
		int c0_divider[16], t0_divider[16], channel;
		DDP_FORMAT format;
		char *BurstAt, *waveCrestMeasureType;
		VERNIER_TYPE VernierSelected; 
		UINT slot;
		statsForNsamples	svns[MAXDELAYUNITS][MAX_CHANNEL][LASTITEM_VERNIER]; 
		double	vernierSlopeSummary [MAX_CHANNEL][LASTITEM_VERNIER]; // The resultant slope calculated in best fit line 
																	 // for each channel Vs Vernier is placed here
						
		char *trial_description;
		char *trialDescriptionForTXTfile;
		int testNum;
		char *serialNumString;
	};

	/////////////////////////////////////////////	
	void Init_levels (void);
	void Init_Formats(void);
	void dd_init(void);

	void Stats(float data[], int samples, statsForNsamples *statResults);

	void CalcBestFitLine	(double dataInSet[][2], double bestFitLine[][2], double diffLine[][2] , unsigned int numpoints, 
							double * bout=0, double * mout=0);
	
	void AllUnmeasuredSilent (testparams *tPl);

	char * dateAndTimeString(void);
	
	void DumpEdgeVernierReadings (testparams *tPl);

	void DumpBoardSummary (testparams *tPl);

	void ReadDLLVoltages (int slot, double * readings);

	void SetVerniersDirect 	(UINT slot, int Tset, int Chan, 
							int drvStartRisingVer, int drvStartFallingVer, int drvEndRisingVer, int drvEndFallingVer, 
							int drvEnableVer, int drvDisableVer, int drvEndCmpver, int drvstartCmpVer);

	
	void TakeTemperatureRelatedData (testparams *tPl);
	void TakeDriverVernierReadings (testparams *tPl);


	void gpibW (int Handle, char * command);
	void gpibR (int Handle, char * reply, int CharsToRead);
	int gpibHandle(int address);

	////////////////////////////////////////////////