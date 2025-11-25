/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "sony3320_dutbd.h"
#include "user.h"
#include "math.h"
#include "time.h"

#include "C:\\StepTech\\Include\\stidsp2.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//=========================================================================================
// USER DEFINED PROCEDURES
//=========================================================================================

int				addr;
unsigned int	start_vector;
unsigned int	stop_vector;
unsigned int	ND1;					// LO main    counter
unsigned int	NS1;					// LO swallow counter
char			data[50];

char XCEN	  = ONE;					// Control line - Transceiver enable
char TXON	  = ONE;					// Control line - Receive mode
char PLEN	  = ONE;					// Control line - PLL enable

double	digPhaseCal;
double	awgPhaseCal;
double	iMagCal;
double	qMagCal;

double	IMAGCAL = 1.0;
double	QMAGCAL = 1.0;
double	AWGPHASECAL;
double	ABSMAGCAL;


void powerUpDut(double Vcc)
{
	double  iClampHi, iClampLo;
	OVI_RANGES  iClampRange;

	iClampHi    =  100   mA;
	iClampLo    = -100   mA;
	iClampRange = OVI_RANGE_1A;

	if ( !dutPowerOn ) 
	{
		// ------------------------------------------------------------
		// For Vcc
		ovi->SetVoltageRange(4, 5, OVI_RANGE_16V );
		ovi->SetVoltage		(4, 5, Vcc, iClampHi, iClampLo, iClampRange );
		ovi->SetRelays		(4, 5, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);

		// For Power Enable
		ovi->SetVoltage (4, 7, Vcc, iClampHi, iClampLo, iClampRange );
		ovi->SetRelays  (4, 7, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);

		dutPowerOn	= true;
	}
}



void	setupIQoffset(double offset)
{
	double  iClampHi, iClampLo;
	OVI_RANGES  iClampRange;
//	double	iForce;
//	double  vClampHi, vClampLo;


	iClampHi    =  40 mA;
	iClampLo    = -40 mA;
	iClampRange = OVI_RANGE_AUTO;
//	iClampRange = OVI_RANGE_1A;

	// ------------------------------------------------------------
	// For I/Q offset
	// TIX
	ovi->SetVoltageRange(20, 5, OVI_RANGE_16V );
	ovi->SetVoltage (20, 5, offset,   iClampHi, iClampLo, iClampRange );
	ovi->SetRelays  (20, 5, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
	// TI
	ovi->SetVoltageRange(20, 6, OVI_RANGE_16V );
	ovi->SetVoltage (20, 6, offset,   iClampHi, iClampLo, iClampRange );
	ovi->SetRelays  (20, 6, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
	// TQX
	ovi->SetVoltageRange(20, 7, OVI_RANGE_16V );
	ovi->SetVoltage (20, 7, offset,   iClampHi, iClampLo, iClampRange );
	ovi->SetRelays  (20, 7, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
	// TQ
	ovi->SetVoltageRange(20, 8, OVI_RANGE_16V );
	ovi->SetVoltage (20, 8, offset,   iClampHi, iClampLo, iClampRange );
	ovi->SetRelays  (20, 8, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
}



// ----------------------------------------------------------
// Word 0 
//
// DATA REGISTER
//
// ----------------------------------------------------------

struct s_adr{
	char CPP;	// Polarity of Charge Pump
	char CPC1;	// Charge pump current control 1
	char CPC0;	// Charge pump current control 0
	char PGC4;	// Programmable gain control 4
	char PGC3;	// Programmable gain control 3
	char PGC2;	// Programmable gain control 2
	char PGC1;	// Programmable gain control 1
	char PGC0;	// Programmable gain control 0
	char PD4;	// Power down4:  Sum loop & modulator
	char PD3;	// Power down3:  IF VCO
	char PD2;	// Power down2:  1st Local buffer
	char PD1;	// Power down1:  Rx 1st mixer
	char PD0;	// Power down0:  IF PGC & demodulator
	char BS;	// Band switch GSM/DCS1800
	char LNA;	// Power control:  LNA gain
	char PSDR;	// Prescalar division ratio of 2LO
	char RXBB;	// Receive baseband gain control
	char TXBB;	// Transmit baseband sensitivity
};

s_adr dataBits;


void resetBus()
{
	initAdr0 ();
	writeAdr0();
}


void initAdr0()				// Equivalent to POWER ON state of device
{
	dataBits.CPP  = ZERO;
	dataBits.CPC1 = ZERO;
	dataBits.CPC0 = ZERO;
	dataBits.PGC4 = ZERO;
	dataBits.PGC3 = ZERO;
	dataBits.PGC2 = ZERO;
	dataBits.PGC1 = ZERO;
	dataBits.PGC0 = ZERO;
	dataBits.PD4  = ZERO;
	dataBits.PD3  = ZERO;
	dataBits.PD2  = ZERO;
	dataBits.PD1  = ZERO;
	dataBits.PD0  = ZERO;
	dataBits.BS   = ZERO;
	dataBits.LNA  = ZERO;
	dataBits.PSDR = ZERO;
	dataBits.RXBB = ZERO;
	dataBits.TXBB = ZERO;
}


void writeAdr0()
{
/*
	start_vector = WORD0;
	addr = start_vector;

//                    L
//                    A D
//                    T ACP
//                    C TLW
//                    H AKR
//				  87654 321
	sprintf(data,"XXXX1%c01",ZERO);
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%c01",ZERO);
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	// Set OVI Current for Voltage Measurement
	ovi->SetCurrent( 19, 4, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 38 pin

	// Close OVI Force & Sence Relays
	ovi->SetRelays(  19, 5, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 39 pin

	sprintf(data,"XXXX0%cT1",dataBits.TXBB);			//B17
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%cT1",dataBits.RXBB);			//B16
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%cT1",dataBits.PSDR);			//B15
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%cT1",dataBits.LNA);				//B14
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.BS);				//B13
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%cT1",dataBits.PD0);				//B12
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PD1);				//B11
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PD2);				//B10
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PD3);				//B9 
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PD4);				//B8
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PGC0);			//B7
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PGC1);			//B6
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.PGC2);			//B5
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%cT1",dataBits.PGC3);			//B4
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

	sprintf(data,"XXXX0%cT1",dataBits.PGC4);			//B3
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.CPC0);			//B2
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.CPC1);			//B1
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX0%cT1",dataBits.CPP);				//B0
	addr++;
	ddd_7->ddd_load_pattern(addr, data);
	
	sprintf(data,"XXXX1%c01",ZERO);
	addr++;
	ddd_7->ddd_load_pattern(addr, data);

//	ddd_7->ddd_stop_pattern();
//	delay (5);

	ddd_7->ddd_run_pattern(start_vector, addr);
//	delay (10);
*/
}

void setChargePumpI(short mode)
{
	if (mode == I_15)
	{
		dataBits.CPC0 = ZERO;
		dataBits.CPC1 = ZERO;
	}
	else
	if (mode == I_3)
	{
		dataBits.CPC0 = ONE;
		dataBits.CPC1 = ZERO;
	}
	else
	if (mode == I_45)
	{
		dataBits.CPC0 = ZERO;
		dataBits.CPC1 = ONE;
	}
	else
	if (mode == I_6)
	{
		dataBits.CPC0 = ONE;
		dataBits.CPC1 = ONE;
	}
}


void setChargePumpPolarity(short mode)
{
	if (mode == NEG)
		dataBits.CPP = ZERO;
	else
	if (mode == POS)
		dataBits.CPP = ONE;
}


void setChipMode(short mode)
{
	if (mode == GSM)
		dataBits.BS = ZERO;
	else
	if (mode == DCS1800)
		dataBits.BS = ONE;
}


void setPowerDown(int pd0, int pd1, int pd2, int pd3, int pd4)
{

//	dataBits.PD0 = pd0;
//	dataBits.PD1 = pd1;
//	dataBits.PD2 = pd2;
//	dataBits.PD3 = pd3;
//	dataBits.PD4 = pd4;


	dataBits.PD0 = '0' + pd0;
	dataBits.PD1 = '0' + pd1;
	dataBits.PD2 = '0' + pd2;
	dataBits.PD3 = '0' + pd3;
	dataBits.PD4 = '0' + pd4;
/*
	if (mode == PGC)
		dataBits.PD0 = ONE;
	else
	if (mode == RX_MIXER)
		dataBits.PD1 = ONE;
	else
	if (mode == RX_BUFFER)
	{
		dataBits.PD0 = ONE;
		dataBits.PD2 = ZERO;
	}
	else
	if (mode == TX_BUFFER)
	{
		dataBits.PD0 = ZERO;
		dataBits.PD2 = ZERO;
	}
	if (mode == IFVCO)
		dataBits.PD3 = ZERO;
	else
	if (mode == MODULATOR)
		dataBits.PD4 = ZERO;
*/
}


void setPrescalar(short mode)
{
// Prescalar division ratio of 2nd LO

	if (mode == NONE)
		dataBits.PSDR = ZERO;
	else
	if (mode == FIVE)
		dataBits.PSDR = ONE;
}


void setLNAGain(short mode)
{
	if (mode == OFF)
		dataBits.LNA = ZERO;
	else
	if (mode == ON)
		dataBits.LNA = ONE;
}


void setPGCGain(int pgc0, int pgc1, int pgc2, int pgc3, int pgc4)
{
//	dataBits.PGC0 = pgc0;
//	dataBits.PGC1 = pgc1;
//	dataBits.PGC2 = pgc2;
//	dataBits.PGC3 = pgc3;
//	dataBits.PGC4 = pgc4;

	dataBits.PGC0 = '0' + pgc0;
	dataBits.PGC1 = '0' + pgc1;
	dataBits.PGC2 = '0' + pgc2;
	dataBits.PGC3 = '0' + pgc3;
	dataBits.PGC4 = '0' + pgc4;
}


void setRxBBGain(short mode)
{
	if (mode == LOW)
		dataBits.RXBB = ZERO;
	else
	if (mode == HIGH)
		dataBits.RXBB = ONE;
}


void setTxBBGain(short mode)
{
	if (mode == LOW)
		dataBits.TXBB = ZERO;
	else
	if (mode == HIGH)
		dataBits.TXBB = ONE;
}


int loadSineWave(int mode, unsigned int startAdr, double phaseOffset)
{
	float	*waveArrayI;
	float	*waveArrayQ;
	STISTATUS stat;

	if((waveArrayI = new float[IQSINE_PTS]) == NULL || (waveArrayQ = new float[IQSINE_PTS]) == NULL)	// dynamically allocate
	{
		// box.error("Sine wave creation: Unable to allocate 'free store' memory.\n");
		return(1);
	}
	
	memset( waveArrayI, 0x00, IQSINE_PTS );
	memset( waveArrayQ, 0x00, IQSINE_PTS );

	if ( mode == 1)
		GenerateSineWave   (waveArrayI, waveArrayQ, IQSINE_PTS, phaseOffset );
	else if( mode == 2 )
		GenerateSineWaveInv(waveArrayI, waveArrayQ, IQSINE_PTS, phaseOffset );
	else if( mode == 3 )
		GenerateSineWaveCal(waveArrayI, waveArrayQ, IQSINE_PTS, phaseOffset );

	stat = awg->LoadWaveform (16, 1, startAdr, IQSINE_PTS, waveArrayI );
	stat = awg->LoadWaveform (16, 2, startAdr, IQSINE_PTS, waveArrayQ );


	delete(waveArrayI);
	delete(waveArrayQ);

	return(0);
}


void GenerateSineWave (float *waveArrayI, float *waveArrayQ, int size, double phaseOffset)
{
	double	cycles;
	double	pi = double(4.0*atan(1.0));
	double	x, y, z;

	cycles	= 1.0;						// Sine wave is one cycle

	for (int i=0; i<IQSINE_PTS; i++)
	{
		x =  2.0 * pi * i * cycles / (double)size;
		y =  cos(x);					// I data
		z =  -sin(x - phaseOffset);		// Q data
//		z =   sin(x + phaseOffset);		// Invert Q data

		waveArrayI[i] = (float)y;
		waveArrayQ[i] = (float)z;
	}
}

void GenerateSineWaveCal (float *waveArrayI, float *waveArrayQ, int size, double phaseOffset)
{
	double	cycles;
	double	pi = double(4.0*atan(1.0));
	double	x, y, z;

	cycles	= 1.0;						// Sine wave is one cycle

	for (int i=0; i<IQSINE_PTS; i++)
	{
		x =  2.0 * pi * i * cycles / (double)size;
		y =  cos(x);					// I data
		z =  cos(x - phaseOffset);			// Q data

		waveArrayI[i] = (float)y;
		waveArrayQ[i] = (float)z;
	}
}


void GenerateSineWaveInv(float *waveArrayI, float *waveArrayQ, int size, double phaseOffset)
{
	double	cycles;
	double	pi = double(4.0*atan(1.0));
	double	x, y, z;

	cycles	= 1.0;						// Sine wave is one cycle

	for (int i=0; i<IQSINE_PTS; i++)
	{
		x =  2.0 * pi * i * cycles / (double)size;
		y =  cos(x);					// I data
		z =  sin(x - phaseOffset);		// Q data
//		z =  sin(x + phaseOffset);		// Invert Q data

		waveArrayI[i] = (float)y;
		waveArrayQ[i] = (float)z;
	}
}



int loadAwgWaveform(char * fileName, unsigned int startAdr)
{
	FILE *		inFile;   
    char 		params[132];
	char		date	[20];
	char		waveName[132];
	float		clockFreq;
	float *		iArray = NULL;
	float *		qArray = NULL;
	int			numPoints;
	int			i;
	STISTATUS	stat;


    // check for file
	if( (inFile = fopen(fileName, "rt"))==NULL ) 
	{
		CString msg;
		msg.Format("CAN'T FIND FILE:  %s", fileName);
		TraceMessage (msg);
		return(1);
	}

	fscanf (inFile, "%s", date);
	fscanf (inFile, "%s", waveName);
	fscanf (inFile, "%f", &clockFreq);
	fscanf (inFile, "%s", params);
	fscanf (inFile, "%d", &numPoints);

	iArray = new float[numPoints];						// Allocate dimensions for arrays
	qArray = new float[numPoints];

	for ( i = 0 ; i < numPoints; i++)
		fscanf (inFile, "%f,%f", &iArray[i],&qArray[i]);

	fclose (inFile);

	stat = awg->LoadWaveform (16, 1, startAdr, numPoints, iArray);
	stat = awg->LoadWaveform (16, 2, startAdr, numPoints, qArray);

	delete (iArray);
	delete (qArray);

	Wait(10 ms);

    return(0);
}


int setupAwgWaveform(double clockFreq, float level, float offset)
{
	STISTATUS stat;

	stat = awg->SetClock   (16, AWG_DUAL_CHAN, AWG_CLOCK_A, clockFreq);		// AWG_Clock_A = DSP_Clock_A
	stat = awg->SelectClock(16, AWG_DUAL_CHAN, AWG_CLOCK_A);
	stat = awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_DIFF,   AWG_FILTER_2MHZ );
	stat = awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_1V, level,   AWG_50OHM );
	stat = awg->SetOffset  (16, AWG_DUAL_CHAN, offset, AWG_50OHM );

	Wait(10 ms);

    return(0);
}


int	loadAwgMarker(char * fileName, unsigned int startAdr)
{
	FILE *		inFile;   
    char 		params[ 132];
	char		date	[20];
	char		waveName[132];
	float		clockFreq;
	USHORT *	nullArray  = NULL;
	USHORT *	clockArray = NULL;
	USHORT *	dataArray  = NULL;
	USHORT *	latchArray = NULL;
	int			numPoints;
	int			i;
	STISTATUS	stat;


    // check for file
	if( (inFile = fopen(fileName, "rt"))==NULL ) 
	{
		CString msg;
		msg.Format("CAN'T FIND FILE:  %s", fileName);
		TraceMessage (msg);
		return(1);
	}

	fscanf (inFile, "%s", date);
	fscanf (inFile, "%s", waveName);
	fscanf (inFile, "%f", &clockFreq);
	fscanf (inFile, "%s", params);
	fscanf (inFile, "%d", &numPoints);

	clockArray = new USHORT[numPoints];						// Allocate dimensions for arrays
	dataArray  = new USHORT[numPoints];
	latchArray = new USHORT[numPoints];

	for ( i = 0 ; i < numPoints-1; i++)
		fscanf (inFile, "%u,%u,%u", &clockArray[i],&dataArray[i],&latchArray[i]);

	fclose (inFile);


#if 0
	// Load NULL Waveform
	float wave[1024];
	for (i=0; i < numPoints-1; i++)
		wave[i] = 0;
	awg->LoadWaveform (16,1, startAdr, numPoints-1,wave);
	awg->LoadWaveform (16,2, startAdr, numPoints-1,wave);
#endif


	stat = awg->LoadMarker(16, 1, startAdr, numPoints-1, AWG_MARKER_2,    clockArray);
	stat = awg->LoadMarker(16, 2, startAdr, numPoints-1, AWG_MARKER_BOTH, dataArray,  latchArray );

/*
	USHORT tmp1[1024], tmp2[1024], tmp3[1024];
	awg->ReadMarker (16,1,startAdr, numPoints-1,  AWG_MARKER_2,    tmp1);
	awg->ReadMarker (16,2,startAdr, numPoints-1,  AWG_MARKER_BOTH, tmp2, tmp3);
*/

	delete [] clockArray;
	delete [] dataArray;
	delete [] latchArray;


	Wait(10 ms);

    return(0);
}


int	loadAwgMarker2(char * fileName, unsigned int startAdr)
{
	FILE *		inFile;   

	char		tmp[256];
	char	    *p;
	
	char 		params[132];
	char		date	[20];
	char		waveName[132];
	float		clockFreq;

	unsigned short *	nullArray  = NULL;
	unsigned short *	clockArray = NULL;
	unsigned short *	dataArray  = NULL;
	unsigned short *	latchArray = NULL;
	int			numPoints;
	int			i;

	STISTATUS	stat;


    // check for file
	if( (inFile = fopen(fileName, "rt"))==NULL ) {
		return(1);
	}

	// date
	memset( date,     0x00, sizeof(date) );
	fgets(  date,     sizeof(date),      inFile);
	// waveName
	memset( waveName, 0x00, sizeof(waveName) );
	fgets(  waveName, sizeof(waveName),  inFile);
	// clockFreq
	memset( tmp,      0x00, sizeof(tmp) );
	fgets(  tmp,      sizeof(tmp),       inFile);
	clockFreq = (float)atof( tmp );
	// params
	memset( params,   0x00, sizeof(params) );
	fgets(  params,   sizeof(params),    inFile);
	// numPoints
	memset( tmp,      0x00, sizeof(tmp) );
	fgets(  tmp,      sizeof(tmp),       inFile);
	numPoints = atoi( tmp );

	
	clockArray = new unsigned short[numPoints];						// Allocate dimensions for arrays
	dataArray  = new unsigned short[numPoints];
	latchArray = new unsigned short[numPoints];

	memset( clockArray, 0, sizeof(clockArray));
	memset( dataArray,  0, sizeof(dataArray));
	memset( latchArray, 0, sizeof(latchArray));

	i = 0;
	for(;;) {
		p = fgets( tmp, sizeof(tmp), inFile);
		if ( p == (char *)NULL )
			break;

		clockArray[i] = (unsigned short)(tmp[0] - '0');
		dataArray[i]  = (unsigned short)(tmp[2] - '0');
		latchArray[i] = (unsigned short)(tmp[4] - '0');

		i ++;
	}


	fclose (inFile);

	stat = awg->LoadMarker(16, 1, startAdr, numPoints-1, AWG_MARKER_2,    clockArray);
	stat = awg->LoadMarker(16, 2, startAdr, numPoints-1, AWG_MARKER_BOTH, dataArray, latchArray );

	delete [] clockArray;
	delete [] dataArray;
	delete [] latchArray;


	Wait(50 ms);

    return(0);
}


int setupAwgMarker(float clockFreq, float level, float offset)
{
	STISTATUS stat;

//	stat = awg->Disconnect (16, AWG_CHAN_1);
//	stat = awg->Stop       (16, AWG_CHAN_1);

//	stat = awg->SetClock   (16, AWG_CHAN_1, AWG_CLOCK_A, clockFreq);		// AWG_Clock_A = DSP_Clock_A
//	stat = awg->SetClock   (16, AWG_CHAN_1, AWG_CLOCK_A, clockFreq);		// AWG_Clock_A = DSP_Clock_A

	stat = awg->SetClock   (16, AWG_DUAL_CHAN, AWG_CLOCK_A, clockFreq);		// AWG_Clock_A = DSP_Clock_A
	stat = awg->SelectClock(16, AWG_DUAL_CHAN, AWG_CLOCK_A);
	stat = awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_DIRECT, AWG_NO_FILTER );
	stat = awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_4V, level, AWG_50OHM );
	stat = awg->SetOffset  (16, AWG_DUAL_CHAN, offset, AWG_50OHM );
	stat = awg->EnableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );


//	stat = awg->Disconnect (16, AWG_CHAN_2);
//	stat = awg->Stop       (16, AWG_CHAN_2);
//	stat = awg->SetClock   (16, AWG_CHAN_2, AWG_CLOCK_A, clockFreq);		// AWG_Clock_A = DSP_Clock_A

//	stat = awg->SelectClock(16, AWG_CHAN_2, AWG_CLOCK_A);
//	stat = awg->Connect    (16, AWG_CHAN_2, AWG_CONNECTION_DIRECT, AWG_NO_FILTER );
//	stat = awg->SetFS      (16, AWG_CHAN_2, AWG_RANGE_4V, level, AWG_50OHM );
//	stat = awg->SetOffset  (16, AWG_CHAN_2, offset, AWG_50OHM );
//	stat = awg->EnableMarker(16,AWG_CHAN_2, AWG_MARKER_BOTH );

//	Wait(10 ms);

    return(0);
}


void setupDig(DIG_CHANNEL chan, double clock_freq, DIG_RANGETYPE range)
{
	dig->SetClock    (6, chan, DSP_CLOCK_A, clock_freq); 
	dig->SelectClock (6, chan, DSP_CLOCK_A);
	dig->Connect     (6, chan, DIG_CONNECTION_DIRECT, DIG_NO_FILTER, range ,DIG_DC_COUPLED,DIG_50OHM);
//	dig->Connect     (6, chan, DIG_CONNECTION_DIFF, DIG_NO_FILTER, DIG_RANGE_4V ,DIG_AC_COUPLED,DIG_50OHM);

	Wait(10 ms);
}


void calDigMagPhase(void)
{
const int MAX        = 16384;
const int MAXSAMPLES =  4096;

	float *	ch1Array;
	float *	ch2Array;

	int		a,n;

	float	aArray		[4096];
	float	bArray		[4096];
	float	afftArray	[4096];
	float	bfftArray	[4096];

	double	pi = double(4.0*atan(1.0));
	double	aPhase, bPhase;

	STISTATUS stat;

	ch1Array = new float[MAX];
	ch2Array = new float[MAX];
	
	memset( ch1Array, 0x00, sizeof(ch1Array) );
	memset( ch2Array, 0x00, sizeof(ch2Array) );

	float	msrArray[MAXSAMPLES];


//	CALIBRATE DIGITIZER MAGNITUDE DIFFERENCE (CH1/CH2)

//	ovi->SetRelays	(20, 2, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
//	ovi->SetVoltage (20, 2, 0.75 V, 10 mA, -10 mA, OVI_RANGE_AUTO);

	ovi->SetCBits	(3, 7, OVI_RELAY_CLOSE);	// K7,8B

	awg->Connect    (16, AWG_CHAN1, AWG_CONNECTION_DIRECT,   AWG_FILTER_2MHZ );
	awg->SetDCOutput(16, AWG_CHAN1, 0.75 V, AWG_RANGE_1V, 1 V, 0.0 V, AWG_50OHM);

	dig->SetClock    (6, DIG_CHAN1, DSP_CLOCK_A, 4.096 MHz); 
	dig->SelectClock (6, DIG_CHAN1, DSP_CLOCK_A);
	dig->Connect     (6, DIG_CHAN1, DIG_CONNECTION_DIRECT, DIG_NO_FILTER, DIG_RANGE_1V, DIG_DC_COUPLED, DIG_IMPED_HIGH);
	Wait(20 ms);

	dig->Start		 (6, DIG_CHAN1, 0, MAXSAMPLES, DIG_TRIGGER_CPU);
	dig->ReadWaveform(6, DIG_CHAN1, 0, MAXSAMPLES, msrArray);

//	ovi->SetRelays	(20, 2, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	ovi->SetCBits	(3, 7, OVI_RELAY_OPEN);	// K7,8B
	dig->Disconnect	(6, DIG_CHAN1);


//	CALIBRATE DIGITIZER PHASE DIFFERENCE (CH1/CH2)

	// ICC Setup -- It is dummy.
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T1, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

	setupAwgWaveform(17.152 MHz, 0.5 V, 0   V);
	stat = awg->Start(16, AWG_CHAN1, IQSINE_START, IQSINE_PTS, AWG_TRIGGER_CPU, 0 );	// 0:Loop Forever
	Wait(100 ms);

	setupDig(DIG_DUAL_CHAN, 4.096 MHz, DIG_RANGE_1V);
	dig->Connect(6, DIG_DUAL_CHAN, DIG_CONNECTION_DIFF, DIG_NO_FILTER, DIG_RANGE_1V ,DIG_AC_COUPLED,DIG_IMPED_HIGH);

//	Digitizer CH_A measurement
	ovi->SetCBits(3, 7, OVI_RELAY_CLOSE);	// K7,  K8
	Wait(50 ms);

	dig->Start(6, DIG_DUAL_CHAN, 0, MAX, DIG_TRIGGER_CPU);

//	Wait(1 ms);
	for(long lval = 1L; lval <= 120000L; lval++) {;};

	ovi->SetCBits(4, 2, OVI_RELAY_CLOSE);	// K13,14B
	Wait(50 ms);

	dig->ReadWaveform(6, DIG_DUAL_CHAN, 0, MAX, ch1Array, ch2Array);
	Wait(50 ms);

	// I
	for (n = 0; n < MAXSAMPLES; n++)
		aArray[n] = ch1Array[n];

	// Q
	a = 0;
	for (n = MAX-1; n > MAX-MAXSAMPLES-1; n--)
		bArray[(MAXSAMPLES-1) - a++] = ch2Array[n];

	stiRfft (aArray, afftArray, MAXSAMPLES);
	stiRfft (bArray, bfftArray, MAXSAMPLES);

//	Get angle of CH1
	aPhase = atan2(afftArray[135], afftArray[134]);

//	Get angle of CH2
	bPhase = atan2(bfftArray[135], bfftArray[134]);

//	Compute phase imbalance		(ideal = 0)
	digPhaseCal = bPhase - aPhase;
	//	if result is between -350 deg and -370 deg., correct value.
	if( digPhaseCal <= (-2.0*pi + (10.0/180.0)*pi) && digPhaseCal >= (-2.0*pi - (10.0/180.0)*pi) )
		digPhaseCal += (2.0 * pi);

	double ch1, ch2, diff;
	ch1  = 180.0 * ( aPhase / pi );
	ch2  = 180.0 * ( bPhase / pi );
	diff = 180.0 * (digPhaseCal / pi );

	ovi->SetCBits(3, 7, OVI_RELAY_OPEN);	// K7,  8B
	ovi->SetCBits(4, 2, OVI_RELAY_OPEN);	// K13,14B

	dig->Disconnect(6, DIG_DUAL_CHAN);

	delete [] ch1Array;
	delete [] ch2Array;

/*
//		CALIBRATE DIGITIZER PHASE DIFFERENCE (CH1/CH2)
	int		a,n;
	float	iArray		[2048];
	float	qArray		[2048];
	float	ifftArray	[2048];
	float	qfftArray	[2048];
	double	iPhase, qPhase, phaseCal;
		loadSineWave(67 KHz, 0.5 V, 0.0 V, 0.0);
		setupDmodWaveform(4.288 MHz, 0.5 V, 0.0 V, 0.0, 0.0);

		dmod->start_waveform(WAVEFORM_A,IQSINE,64,LOOPFOREVER,swTrigger);
		dmod->start_waveform(WAVEFORM_B,IQSINE,64,LOOPFOREVER,swTrigger);
		delay(50);
		dmod->trigger_waveform(WAVEFORM_AB);

		rfx->RFD.connect		(RFD_CHAN1, RFD_DIRECT, RFD_NoFilter, RFD_LocalGS, RFD_1KHZ);
		rfx->RFD.connect		(RFD_CHAN2, RFD_DIRECT, RFD_NoFilter, RFD_LocalGS, RFD_1KHZ);
		rfx->RFD.measure_setup	(RFD_TIME, 67, MAXSAMPLES, 2.048 MHz, RFD_INT_TRIG);

//		Digitizer CH1 measurement
		dvi_9 ->close_relay (DVI_EXT_DRV1);
		delay(50);
		rfx->RFD.start(RFD_DualChan);
		delay(1);
		dvi_9 ->close_relay (DVI_EXT_DRV2);
		rfx->RFD.read (RFD_DualChan, ch1Array, ch2Array);


		for (n = 0; n < 2048; n++)
		{
			iArray[n] = ch1Array[n];
		}

		a = 0;
		for (n=MAXSAMPLES-1; n>MAXSAMPLES-2048-1; n--)
		{
			qArray[2047 - a++] = ch2Array[n];
		}

		stiRfft (iArray, ifftArray, 2048);
		stiRfft (qArray, qfftArray, 2048);

	//	Get angle of I
		iPhase = atan2(ifftArray[135], ifftArray[134]);

	//	Get angle of Q
		qPhase = atan2(qfftArray[135], qfftArray[134]);

	//	Compute phase imbalance		(ideal = 0)
		CH2PHASECAL = iPhase - qPhase;
		phaseCal = iPhase - qPhase;
*/
}


void	calDigMag(void)
{
const int MAXSAMPLES  =  4096;

	float	msrArray[MAXSAMPLES];

//	ovi->SetRelays	(20, 2, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
//	ovi->SetVoltage (20, 2, 0.75 V, 10 mA, -10 mA, OVI_RANGE_AUTO);

	ovi->SetCBits	(3, 7, OVI_RELAY_CLOSE);	// K7,8B

	awg->Connect    (16, AWG_CHAN1, AWG_CONNECTION_DIRECT,   AWG_FILTER_2MHZ );
	awg->SetDCOutput(16, AWG_CHAN1, 0.75 V, AWG_RANGE_1V, 1 V, 0.0 V, AWG_50OHM);

	dig->SetClock    (6, DIG_CHAN1, DSP_CLOCK_A, 4.096 MHz); 
	dig->SelectClock (6, DIG_CHAN1, DSP_CLOCK_A);
	dig->Connect     (6, DIG_CHAN1, DIG_CONNECTION_DIRECT, DIG_NO_FILTER, DIG_RANGE_1V, DIG_DC_COUPLED, DIG_IMPED_HIGH);
	Wait(20 ms);

	dig->Start		 (6, DIG_CHAN1, 0, MAXSAMPLES, DIG_TRIGGER_CPU);
	dig->ReadWaveform(6, DIG_CHAN1, 0, MAXSAMPLES, msrArray);

//	ovi->SetRelays	(20, 2, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	ovi->SetCBits	(3, 7, OVI_RELAY_OPEN);	// K7,8B
	dig->Disconnect	(6, DIG_CHAN1);
}


void	calAwgMagPhase(void)
{
//	CALIBRATE DIGITIZER PHASE DIFFERENCE (CH1/CH2)

const int MAX         = 16384 * 4;
const int MAXSAMPLES  =  4096 * 4;
double    clock       =  4.096 MHz * 2;

//const int MAX        = 16192;
//const int MAXSAMPLES = 4048;

	int		a,n;


	double	iPhase, qPhase;
	double	iMag, qMag;
	double	pi = double(4.0*atan(1.0));
	STISTATUS stat;

//float	array[MAX];
	float *	array     = NULL;
	float *	iArray	  = NULL;
	float *	qArray	  = NULL;
	float *	ifftArray = NULL;
	float *	qfftArray = NULL;
	
	array      = new float[MAX];
//	if( array == (float *)NULL ) {
//		;
//	}

	iArray     = new float[MAXSAMPLES];
	qArray     = new float[MAXSAMPLES];
	ifftArray  = new float[MAXSAMPLES];
	qfftArray  = new float[MAXSAMPLES];


/*
	// ICC Setup -- It is dummy.
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T1, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);
*/
	setupAwgWaveform(17.152 MHz, 0.25 V, 0   V);
//	setupAwgWaveform(24.656 MHz, 0.25 V, 0   V);
	stat = awg->SetFS(16, AWG_CHAN1, AWG_RANGE_1V, 0.25 V * IMAGCAL,   AWG_50OHM );
	stat = awg->SetFS(16, AWG_CHAN2, AWG_RANGE_1V, 0.25 V * QMAGCAL,   AWG_50OHM );
	stat = awg->Start(16, AWG_DUAL_CHAN, CAL_IQSINE_START, IQSINE_PTS, AWG_TRIGGER_CPU, 0 );	// 0:Loop Forever
	Wait(100 ms);

	dig->SetClock    (6, DIG_CHAN1, DSP_CLOCK_A, clock); 
	dig->SelectClock (6, DIG_CHAN1, DSP_CLOCK_A);
	dig->Connect     (6, DIG_CHAN1, DIG_CONNECTION_DIFF, DIG_NO_FILTER, DIG_RANGE_1V,DIG_DC_COUPLED,DIG_50OHM);

//	Digitizer CH1 measurement
	// I
	ovi->SetCBits(3, 7, OVI_RELAY_CLOSE);	// K7,8B
	ovi->SetCBits(3, 8, OVI_RELAY_CLOSE);	// K9,10B
	Wait(50 ms);

	dig->Start   (6, DIG_CHAN1, 0, MAX, DIG_TRIGGER_CPU);

	for(long lval = 1L; lval <= 300000L; lval++) {;};

	// Q
	ovi->SetCBits(4, 1, OVI_RELAY_CLOSE);	// K11,12B

	Wait(20 ms);
	dig->ReadWaveform(6, DIG_CHAN1, 0, MAX, array);

	// Separate I array	
	for (n = 0; n < MAXSAMPLES; n++)
	{
		iArray[n] = array[n];
	}

	// Separate Q array
	a = 0;
	for (n = MAX-1; n > MAX-MAXSAMPLES-1; n--)
	{
		qArray[(MAXSAMPLES-1) - a++] = array[n];
	}

//	Get I gain factor
	stiRfft (iArray, ifftArray, MAXSAMPLES);
	stiRfft (qArray, qfftArray, MAXSAMPLES);

//	Get angle of I
	iPhase = atan2(ifftArray[269], ifftArray[268]);

//	Get angle of Q
	qPhase = atan2(qfftArray[269], qfftArray[268]);

//	Compute phase imbalance	in radians	(ideal = 0)
	awgPhaseCal = (qPhase - iPhase); // - (pi / 2.0);
	//	if result is between -350 deg and -370 deg., correct value.
	if( awgPhaseCal <= (-2.0*pi + (10.0/180.0)*pi) && awgPhaseCal >= (-2.0*pi - (10.0/180.0)*pi) )
		awgPhaseCal += (2.0 * pi);

//	Get magnitude of I (67KHz tone) RMS
//	iMag = sqrt(2.0*(ifftArray[134]*ifftArray[134] + ifftArray[135]*ifftArray[135])) / 2048;
	iMag = sqrt(2.0*(ifftArray[268]*ifftArray[268] + ifftArray[269]*ifftArray[269])) / MAXSAMPLES;
	iMag /= 2.0;

//	Get magnitude of Q (67KHz tone) RMS
//	qMag = sqrt(2.0*(qfftArray[134]*qfftArray[134] + qfftArray[135]*qfftArray[135])) / 2048;
	qMag = sqrt(2.0*(qfftArray[268]*qfftArray[268] + qfftArray[269]*qfftArray[269])) / MAXSAMPLES;
	qMag /= 2.0;

//	Compute I magnitude imbalance
	iMagCal = (0.25 / sqrt(2.0)) / iMag;

//	Compute Q magnitude imbalance
	qMagCal = (0.25 / sqrt(2.0)) / qMag;

//	QMAGCAL = ((qMag - 1.0 V) / 2.0) + *qMagCal;
//		*qMagCal = 2*(qMag - 0.24 V) + *qMagCal;


	double i, q, p;
	i = 180.0 * ( iPhase / pi );
	q = 180.0 * ( qPhase / pi );
	p = 180.0 * (awgPhaseCal / pi );


	ovi->SetCBits(3, 7, OVI_RELAY_OPEN);	// K7,8B
	ovi->SetCBits(3, 8, OVI_RELAY_OPEN);	// K9,10B
	ovi->SetCBits(4, 1, OVI_RELAY_OPEN);	// K11,12B

	dig->Disconnect(6, DIG_CHAN1);
	awg->Stop      (16,AWG_DUAL_CHAN);

	delete [] array;
	delete [] iArray;
	delete [] qArray;
	delete [] ifftArray;
	delete [] qfftArray;
}


void phaseNoiseSSB_v(RF_PORT rfPort, float carrierFreq, float offsetFreq, float measBand, int fftLength, float rfdClk, float systemNoise, int gain, float *lowerNoise, float *upperNoise)
{
//	This function returns the single sideband phase noise in dBc/Hz.

//	startFreq and stopFreq are referenced as offsets from the carrier
//	Ex.  carrierFreq = 236MHz, startFreq = 5KHz, stopFreq = 600KHz

//	Phase noise is calculated by adding the noise power in a certain bandwidth, and
//	computing its relationship with the power of the carrier.
//
//	The bandwidth is passed via startFreq and stopFreq.  DSP is setup through
//	fftLength and rfdClk.  The RFx Port, whether odd or even, determines which 
//	digitizer channel to use.  The power level of the carrier is passed to compute
//	the result in dBc.

//	NOTE:	To use this function, the bandwidth of the measurement 
//			(including the distance from the carrier) must be less than 2.5MHz.

	RFD_CHAN	rfdChan;
	int			side;
	int			n;
	int			startBin;
	int			stopBin;
	int			binWidth;
	int			carrierBin;
	float		* RFD_chan1_Array = NULL;		// Dynamically allocated array 
	float		* RFD_chan2_Array = NULL;		// of size [fftLength]
	float		* dataArray		  = NULL;
	float		* logArray		  = NULL;
	float		rfFactor, ifFactor, ifGain;
	float		powerInCarrierBand = 0.0;
	float		powerInLowerBand   = 0.0;
	float		powerInUpperBand   = 0.0;
	float		loOffset = 19 KHz;
	float		ifFreq;
	float		level;
	float		measFreq;


	if ((rfPort % 2) == 1) {					// Check if RF Port is odd or even
		// Even
		rfdChan = RFD_CHAN2;
		side = 2;
	}
	else {
		// Odd
		rfdChan = RFD_CHAN1;
		side = 1;
	}

	RFD_chan1_Array = new float[fftLength];		// Allocate dimensions for arrays
	RFD_chan2_Array = new float[fftLength];
	logArray		= new float[fftLength];

//	----------------------------------------
//	Get carrier power (30KHz bandwidth) dBm
//	----------------------------------------
	ifFreq		= 609.375 KHz;
	binWidth	= rfdClk / fftLength;
	carrierBin	= ifFreq / binWidth;
	level		= -15 dBm;
	gain		= 0;

	measFreq = carrierFreq - ifFreq - loOffset;
	rf->MeasureSetup(rfPort, level, measFreq, RF_NO_FILTER, RF_FREQ);

	rf->SetDigClock(rfPort, rfdClk);
	rf->DigMeasureSetup( RFD_FREQ,				// RFD_MeasType measType,
						 19, 					// short bin (throwaway),
						 fftLength, 			// int points,
						 RFD_INT_TRIG);			// RFD_TRIG_SRC = RFD_INT_TRIG
	
////	dig->SetRange(6, side, DIG_RANGE_1V);
	Wait(100 ms);	

	
/*
	rfFactor = rf->GetMeasureFactor(rfPort, RF_VECTOR_LO_MEASURE_LF, VECTOR_PORT, measFreq);
//?	ifFactor = rfx->measIFCalFactor	[rfdChan];
//  ifFactor = rf->GetIfCalFactor(side, range);
	ifGain   = rf->DigGetGain( rfdChan );
//?	rfx->setPort(rfxPort, RFX_LoMeas_LF);		// Turn on RF amplifier
	connectWBIF(rfPort, gain);					// Connect broadband output
////rfx->output(0x12,0x68);						// Bypass PGA's - IF DIRECT PATH
	Wait(50 ms);
*/
  
	rf->DigStart(rfdChan);
	rf->DigReadArray(rfdChan, RFD_chan1_Array, RFD_chan2_Array);

	// Set data pointer to appropriate array
	if (rfdChan == RFD_CHAN1)
		dataArray = RFD_chan1_Array;
	else
		dataArray = RFD_chan2_Array;


	// Sum power for all bins in carrier band
	startBin = carrierBin - 28;
	stopBin	 = carrierBin + 28;

	powerInCarrierBand = 0.0;

	for (n = startBin; n <= stopBin; n++)
		powerInCarrierBand += dataArray[n] * dataArray[n];

//	For debug only -- logarithmic plotting
	for (n = 0; n < fftLength; n++)
		logArray[n] = 10.0*log10(20.0*dataArray[n]*dataArray[n]);
	
//	-----------------------------
//	Measure Upper Side Band Noise
//	-----------------------------

/*	When we need the Notch Filter.

	gain = 32;
	rf->MeasureSetup(RF_PORT2, level, measFreq, RF_NO_FILTER, RF_FREQ);

	rf->DigMeasureSetup( DIG_FREQ,				// RFD_MeasType measType,
						 19, 					// short bin (throwaway),
						 fftLength, 			// int points,
						 rfdClk, 				// double freq  = RFX_CLOCK_FREQ,
						 DIG_INT_TRIG);			// RFD_TRIG_SRC = RFD_INT_TRIG
	
	dig->SetRange(6, rfdChan, DIG_RANGE_1V);
	Wait(100 ms);	

	rfFactor = rf->GetMeasureFactor(RF_PORT2, RF_VECTOR_LO_MEASURE_LF, VECTOR_PORT, measFreq);
//?	ifFactor = rfx->measIFCalFactor	[rfdChan];
//  ifFactor = rf->GetIfCalFactor(side, range);
	ifGain   = rf->DigGetGain( DIG_CHAN2 );
//?	rfx->setPort(RF_PORT2, RFX_LoMeas_LF);		// Turn on RF amplifier
	connectWBIF(RF_PORT2, gain);					// Connect broadband output
////rfx->output(0x12,0x68);						// Bypass PGA's - IF DIRECT PATH
	Wait(50 ms);
  
	rf->DigStart(DIG_CHAN2);
	rf->DigReadArray(DIG_CHAN2, RFD_chan1_Array, RFD_chan2_Array);

	// Set data pointer to appropriate array
	dataArray = RFD_chan2_Array;
*/

	startBin = carrierBin + (400 KHz / binWidth) - 28;
	stopBin  = carrierBin + (400 KHz / binWidth) + 28;

	powerInUpperBand = 0.0;

//	Sum power for all bins in noise band
	for (n = startBin; n <= stopBin; n++)
		powerInUpperBand += dataArray[n] * dataArray[n];

//	For debug only -- logarithmic plotting
	for (n = 0; n < fftLength; n++)
		logArray[n] = 10.0*log10(20.0*dataArray[n]*dataArray[n]);


//	--------------------------------
//	Calculate Lower Side Band Noise
//	--------------------------------
	startBin = carrierBin - (400 KHz / binWidth) - 28;
	stopBin  = carrierBin - (400 KHz / binWidth) + 28;

	powerInLowerBand = 0.0;

//	Sum power for all bins in noise band
	for (n = startBin; n <= stopBin; n++)
		powerInLowerBand += dataArray[n] * dataArray[n];

//	For debug only -- logarithmic plotting
//	for (n = 0; n < fftLength; n++)
//		logArray[n] = 10.0*log10(20.0*dataArray[n]*dataArray[n]);


	// Result ( Reeturn Value )
	* lowerNoise	= 10*log10(powerInLowerBand / powerInCarrierBand); // - 20*log10(gain) + 6 dB;
	* upperNoise	= 10*log10(powerInUpperBand / powerInCarrierBand); // - 20*log10(gain) + 6 dB;

	
	// Clear allocated memory
	delete(RFD_chan1_Array);
	delete(RFD_chan2_Array);
	delete(logArray);
}


void connectWBIF(RF_PORT portNum, float ifGain, RF_BANDWIDTH ifFilter)
{
/*
// This function connects the wide band IF path of port portNum to the Datel digitizer.  
	int		gain;

	gain = int(ifGain);

	if ((portNum % 2) == 0)						// ODD PORT NUMBER
	{
		if (gain==0)
			rfx->output(0x12,0x58);		// 50 ohm IF DIRECT PATH
		else if (ifFilter != RFX_NoFilter)
		{
			rfx->output(0x12,0x55);		// 50 ohm IF FILTER/PGA PATH
			setPgaGain(gain, portNum);
		}
		else
		{
			rfx->output(0x12,0x56);		// 50 ohm IF PGA PATH
			setPgaGain(gain, portNum);
		}
	}
	else										// EVEN PORT NUMBER
	{
		if (gain==0)
			rfx->output(0x12,0x158);	// 50 ohm IF DIRECT PATH
		else if (ifFilter != RFX_NoFilter)
		{
			rfx->output(0x12,0x155);	// 50 ohm IF FILTER/PGA PATH
			setPgaGain(gain, portNum);
		}
		else
		{
			rfx->output(0x12,0x156);	// 50 ohm IF PGA PATH
			setPgaGain(gain, portNum);
		}
	}

	selectIfPath(portNum, ifFilter);	// Set Port mux and filter select
*/
}


void connectWBIF(RF_PORT port_num, float ifGain)
{
/*
// This function connects the wide band IF path of port port_num to the datel digitizer.  
	int		gain;

	gain = int(ifGain);

	switch (port_num)
	{
    	case RFX_PORT1:
			{
				if (gain==0)
					rfx->output(0x12,0x58); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x56); // 50 ohm IF PGA PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x00);		// 50 ohm IF PORT 1
				break;

			}
    	case RFX_PORT2:
			{
				if (gain==0)
					rfx->output(0x12,0x158); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x156); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x100); // 50 ohm IF PORT 2
				break;
			}
    	case RFX_PORT3:
			{
				if (gain==0)
					rfx->output(0x12,0x58); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x56); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x10); // 50 ohm IF PORT 3
				break;
			}
    	case RFX_PORT4:
			{
				if (gain==0)
					rfx->output(0x12,0x158); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x156); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x110); // 50 ohm IF PORT 4
				break;
			}
    	case RFX_PORT5:
			{
				if (gain==0)
					rfx->output(0x12,0x58); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x56); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x20); // 50 ohm IF PORT 5
				break;
			}
    	case RFX_PORT6:
			{
				if (gain==0)
					rfx->output(0x12,0x158); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x156); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x120); // 50 ohm IF PORT 6
				break;
			}
    	case RFX_PORT7:
			{
				if (gain==0)
					rfx->output(0x12,0x58); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x56); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x30); // 50 ohm IF PORT 7
				break;
				
			}
    	case RFX_PORT8:
			{
				if (gain==0)
					rfx->output(0x12,0x158); // 50 ohm IF DIRECT PATH
				else
				{
					rfx->output(0x12,0x156); // 50 ohm IF DIRECT PATH
					setPgaGain(gain, port_num);
				}

				rfx->output(0x1A,0x130); // 50 ohm IF PORT 8
				break;
			}
		default: // error handling
			{
				break;
			}

	}	// end of switch	if (dmodChan == 0)
*/
}


void setPgaGain(int pgaGain, RF_PORT rfPort)
{
/*
unsigned short pgaBits;

	switch(pgaGain)
	{
		case 1:
			pgaBits = 0x00;
			break;
		case 2:
			pgaBits = 0x01;
			break;
		case 4:
			pgaBits = 0x09;
			break;
		case 8:
			pgaBits = 0x0a;
			break;
		case 16:
			pgaBits = 0x12;
			break;
		case 32:
			pgaBits = 0x13;
			break;
		case 64:
			pgaBits = 0x1b;
			break;
		case 128:
			pgaBits = 0x1c;
			break;
		case 256:
			pgaBits = 0x24;
			break;
	}

	// manually set gains of the two series PGAs
	if ((rfPort % 2) == 0)						// Check if RFx Port is odd or even
			rfx->output(0x10, pgaBits+0x000);	// left side bit is 0x000
	else
			rfx->output(0x10, pgaBits+0x100);	// right side bit is 0x100


int ifGain   = rfx->RFD.get_gain(RFD_CHAN2);
*/
}


void selectIfPath(RF_PORT portNum, RF_BANDWIDTH ifFilter)
{
/*
// This function connects the wide band IF path of port portNum to the Datel digitizer.  

	switch (portNum)
	{
    	case RFX_PORT1:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x00);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x01);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x02);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x04);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x08);
				break;

			}
    	case RFX_PORT2:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x100);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x101);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x102);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x104);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x108);
				break;
			}
    	case RFX_PORT3:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x10);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x11);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x12);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x14);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x18);
				break;
			}
    	case RFX_PORT4:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x110);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x111);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x112);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x114);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x118);
				break;
			}
    	case RFX_PORT5:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x20);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x21);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x22);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x24);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x28);
				break;
			}
    	case RFX_PORT6:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x120);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x121);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x122);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x124);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x128);
				break;
			}
    	case RFX_PORT7:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x30);
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x31);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x32);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x34);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x38);
				break;
				
			}
    	case RFX_PORT8:
			{
				if (ifFilter == RFX_NoFilter)
					rfx->output(0x1A,0x130); // 50 ohm IF PORT 8
				if (ifFilter == RFX_25KLPF)
					rfx->output(0x1A,0x131);
				if (ifFilter == RFX_125KLPF)
					rfx->output(0x1A,0x132);
				if (ifFilter == RFX_250KLPF)
					rfx->output(0x1A,0x134);
				if (ifFilter == RFX_455KBPF)
					rfx->output(0x1A,0x138);
				break;
			}
		default: // error handling
			{
				break;
			}
	}
*/
}


float getMagnitudeBin1kHz( float *fftArray, unsigned int bin, unsigned int points )
{
	float mag;
//magn[ch]	= (float)(sqrt(2.0*(freq[0]*freq[0] + freq[1]*freq[1])) /digNumPoints);	// Vrms

	mag = sqrt( 2.0 * (fftArray[bin*2] * fftArray[bin*2]) + (fftArray[bin*2+1] * fftArray[bin*2+1]) );
	mag /= (float)points;

	return(mag);
}

void awg_dig_test(void)
{

//	int bp;
//	USHORT tmp1[8192], tmp2[8192], tmp3[8192];


	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
//	awg->ReadMarker (16,1,0, 545,  AWG_MARKER_2, tmp1);
//	awg->ReadMarker (16,2,0, 545,  AWG_MARKER_BOTH, tmp2, tmp3);

//	awg->Start(16, AWG_DUAL_CHAN, T101, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 0:Loop Forever
//	awg->SetClock   (16, AWG_DUAL_CHAN, AWG_CLOCK_A, MKR_CLK_FREQ);		// AWG_Clock_A = DSP_Clock_A
	awg->Start(16, AWG_DUAL_CHAN, T101, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
//	bp = bp;

/*
	// ----------------------------------	
	// TEST : Measure with Digitizer Mkr   
	dig->SetClock    (6, DIG_DUAL_CHAN, DSP_CLOCK_A, 4.096 MHz); 
	dig->SelectClock (6, DIG_DUAL_CHAN, DSP_CLOCK_A);
	dig->Connect     (6, DIG_DUAL_CHAN, DIG_CONNECTION_DIRECT,
							DIG_NO_FILTER,
							DIG_RANGE_4V,
							DIG_DC_COUPLED,
							DIG_50OHM);
	dig->EnableMarker(6, DIG_DUAL_CHAN, DIG_MARKER_BOTH);
	dig->Start       (6, DIG_DUAL_CHAN, 0, 4096, DIG_TRIGGER_CPU);
	Wait(50 ms);
	dig->ReadMarker  (6, 1, 0, 4096, DIG_MARKER_2,    tmp1 );
	dig->ReadMarker  (6, 2, 0, 4096, DIG_MARKER_BOTH, tmp2, tmp3 );
	dig->Disconnect  (6, DIG_DUAL_CHAN);
	// ----------------------------------	
*/
  
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );

	awg->Stop       (16, AWG_DUAL_CHAN);

	// ----------------------------------	
	// TEST : AWG    
	// ----------------------------------	

	// -- Sine Wave ---------------------	
//	awg->ReadData (16, 1, IQSINE_START, IQSINE_PTS, tmp1 );
//	awg->ReadData (16, 2, IQSINE_START, IQSINE_PTS, tmp2 );
/*
awg->SetClock   (16, AWG_CHAN_1, AWG_CLOCK_A, 17.152 MHz);		// AWG_Clock_A = DSP_Clock_A
awg->SetClock   (16, AWG_CHAN_1, AWG_CLOCK_A, 17.152 MHz);		// AWG_Clock_A = DSP_Clock_A
awg->SelectClock(16, AWG_DUAL_CHAN, AWG_CLOCK_A);
awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_DIRECT, AWG_NO_FILTER );
awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_1V, 1 V, AWG_50OHM );
awg->SetOffset  (16, AWG_DUAL_CHAN, 0 V, AWG_50OHM );
awg->EnableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
*/
	awg->SetClock   (16, AWG_DUAL_CHAN, AWG_CLOCK_A, 17.152 MHz);
	awg->SelectClock(16, AWG_DUAL_CHAN, AWG_CLOCK_A);

	awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_DIRECT, AWG_FILTER_2MHZ );
//	awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_AUX_J1, AWG_FILTER_2MHZ );

	awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_1V, 1 V, AWG_50OHM );
//	awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_4V, 2 V, AWG_OPEN );
//	awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_4V, 4 V, AWG_50OHM );

	awg->SetOffset  (16, AWG_DUAL_CHAN,  0 V, AWG_50OHM );
//	awg->SetOffset  (16, AWG_DUAL_CHAN, -1 V, AWG_OPEN );
//	awg->SetOffset  (16, AWG_DUAL_CHAN, -1 V, AWG_50OHM );

	awg->Start		(16, AWG_DUAL_CHAN, IQSINE_START, IQSINE_PTS, AWG_TRIGGER_CPU, 0 );
////	awg->Start      (16, AWG_DUAL_CHAN, GMSK_START, GMSK_PTS, AWG_TRIGGER_CPU, 0 );
//	awg->Disconnect (16, AWG_DUAL_CHAN);
//	awg->Stop       (16, AWG_DUAL_CHAN);
	Wait(100 ms);
//	bp = bp;

	awg->Stop       (16, AWG_DUAL_CHAN);
//	Wait(100 ms);
//	bp = bp;


	// -- GMSK --------------------------
//	awg->ReadData (16, 1, GMSK_START, GMSK_PTS, tmp1 );
//	awg->ReadData (16, 2, GMSK_START, GMSK_PTS, tmp2 );

	awg->SetClock   (16, AWG_DUAL_CHAN, AWG_CLOCK_A, 4.333333 MHz);
	awg->SelectClock(16, AWG_DUAL_CHAN, AWG_CLOCK_A);

//	awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_DIRECT, AWG_NO_FILTER );
	awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_DIRECT, AWG_FILTER_2MHZ );
//	awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_AUX_J1, AWG_FILTER_2MHZ );
//	awg->Connect    (16, AWG_DUAL_CHAN, AWG_CONNECTION_AUX_J1, AWG_NO_FILTER );

	awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_1V, 1 V, AWG_50OHM );
//	awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_4V, 2 V, AWG_OPEN );
//	awg->SetFS      (16, AWG_DUAL_CHAN, AWG_RANGE_4V, 4 V, AWG_50OHM );

	awg->SetOffset  (16, AWG_DUAL_CHAN,  0 V, AWG_50OHM );
//	awg->SetOffset  (16, AWG_DUAL_CHAN,  0 V, AWG_OPEN );
//	awg->SetOffset  (16, AWG_DUAL_CHAN, -1 V, AWG_50OHM );

	awg->Start      (16, AWG_DUAL_CHAN, GMSK_START, GMSK_PTS, AWG_TRIGGER_CPU, 0 );
//	awg->Start      (16, AWG_DUAL_CHAN, 0, 256, AWG_TRIGGER_CPU, 0 );
//	awg->Disconnect (16, AWG_DUAL_CHAN);

	Wait(100 ms);
	awg->Stop(16, AWG_DUAL_CHAN);
//	bp = bp;

}


void SetupDutRelays(int RLY1,int RLY2,int RLY3,int RLY4,int RLY5)
{
/*
	if (RLY1)
		dvi_9 ->close_relay (DVI_EXT_DRV1);
	else
		dvi_9 ->open_relay  (DVI_EXT_DRV1);
	
	if (RLY2)
		dvi_9 ->close_relay (DVI_EXT_DRV2);
	else
		dvi_9 ->open_relay  (DVI_EXT_DRV2);

//	if (RLY3)
//		tmu_6 ->close_relay (TMU_EXT_DRV3);
//	else
//		tmu_6 ->open_relay  (TMU_EXT_DRV3);

//	if (RLY4)
//		tmu_6 ->close_relay (TMU_EXT_DRV2);
//	else
//		tmu_6 ->open_relay  (TMU_EXT_DRV2);

//	if (RLY5)
//		tmu_6 ->close_relay (TMU_EXT_DRV1);
//	else
//		tmu_6 ->open_relay  (TMU_EXT_DRV1);
*/
}



int fcmp(const void *a, const void *b)
{
	if ( (*(float *)a) < (*(float *)b) )
		return(-1);
	else if( (*(float *)a) == (*(float *)b) )
		return(0);
	else
		return(1);
}



//=================================================================================================
void calibrateArbIQ(double *iMagCal, double *qMagCal, double *phaseCal)
{
/*
#define MAXSAMPLES		12288

	float	msrArray	[MAXSAMPLES];
	float	nullArray	[MAXSAMPLES];
	float	iArray		[4096];
	float	qArray		[4096];
	float	ifftArray	[4096];
	float	qfftArray	[4096];
	float	ifGain;
	double	calDiff;
	double	iMag, qMag;
	double	iPhase, qPhase;
	double	pi = double(4.0*atan(1.0));
	int		a,n;
	int		i = 50;

//	----------------------
//	GAIN CALIBRATION (DIRECT PATH)
//	----------------------
	*iMagCal = 0.0;
	*qMagCal = 0.0;
	calDiff  = 999;
	rfx->RFD.connect(RFD_CHAN3, RFD_DIRECT, RFD_NoFilter, RFD_LocalGS, RFD_1KHZ);

if (true)
{
	while (fabs(calDiff) > (0.25 mV))
	{
		setupDmodWaveform(4.288 MHz, 0.5 V, 0.0 V, *iMagCal, *qMagCal);
		dmod->start_waveform(WAVEFORM_A,IQSINE,64,LOOPFOREVER,swTrigger);
		dmod->start_waveform(WAVEFORM_B,IQSINE,64,LOOPFOREVER,swTrigger);

		delay(50);
		dmod->trigger_waveform(WAVEFORM_AB);

		rfx->RFD.measure_setup	(RFD_TIME, 19, MAXSAMPLES, 4.096 MHz, RFD_INT_TRIG);
		delay(100);

		dvi_9 ->open_relay  (DVI_EXT_DRV2);		// Q DATA
		dvi_9 ->close_relay (DVI_EXT_DRV1);		// I DATA

		rfx->RFD.start(RFD_CHAN3);
		delay(1);
		dvi_9 ->open_relay  (DVI_EXT_DRV1);		// I DATA
		dvi_9 ->close_relay (DVI_EXT_DRV2);		// Q DATA

		rfx->RFD.read (RFD_CHAN3, msrArray, nullArray);

		for (n=0; n<4096; n++)
		{
			iArray[n] = msrArray[n];
		}

		a = 0;
		for (n=MAXSAMPLES-1; n>MAXSAMPLES-4096-1; n--)
		{
			qArray[4095 - a++] = msrArray[n];
		}

		stiRfft (iArray, ifftArray, 4096);
		stiRfft (qArray, qfftArray, 4096);

	//	Get magnitude of I (67KHz tone)
		iMag = sqrt(ifftArray[134]*ifftArray[134] + ifftArray[135]*ifftArray[135]) / 2048;

	//	Get magnitude of Q
		qMag = sqrt(qfftArray[134]*qfftArray[134] + qfftArray[135]*qfftArray[135]) / 2048;

	//	Compute I magnitude imbalance
		*iMagCal = ((iMag - 1.0 V) / 2.0) + *iMagCal;
//		*iMagCal = 2*(iMag - 0.24 V) + *iMagCal;

	//	Compute Q magnitude imbalance
		*qMagCal = ((qMag - 1.0 V) / 2.0) + *qMagCal;
//		*qMagCal = 2*(qMag - 0.24 V) + *qMagCal;

		calDiff = 1.0 - (iMag + qMag) / 2.0;

	
		if(i-- < 0)
			break;
	}
}

//	----------------------
//	PHASE CALIBRATION
//	----------------------
	setupDmodWaveform(4.288 MHz, 0.5 V, 0.0 V, *iMagCal, *qMagCal);

	rfx->RFD.connect(RFD_CHAN3, 0.2 V, RFD_NoFilter, RFD_LocalGS, RFD_1KHZ);
	ifGain	 = rfx->RFD.get_gain(RFD_CHAN3);

	dmod->start_waveform(WAVEFORM_A,IQSINE,64,LOOPFOREVER,swTrigger);
	dmod->start_waveform(WAVEFORM_B,IQSINE,64,LOOPFOREVER,swTrigger);

	delay(50);
	dmod->trigger_waveform(WAVEFORM_AB);

	rfx->RFD.measure_setup	(RFD_TIME, 19, MAXSAMPLES, 4.096 MHz, RFD_INT_TRIG);
	delay(100);

	dvi_9 ->open_relay  (DVI_EXT_DRV2);		// Q DATA
	dvi_9 ->close_relay (DVI_EXT_DRV1);		// I DATA

	rfx->RFD.start(RFD_CHAN3);
	delay(1);
	dvi_9 ->open_relay  (DVI_EXT_DRV1);		// I DATA
	dvi_9 ->close_relay (DVI_EXT_DRV2);		// Q DATA

	rfx->RFD.read (RFD_CHAN3, msrArray, nullArray);

	for (n=0; n<4096; n++)
	{
		iArray[n] = msrArray[n];
	}

	a = 0;
	for (n=MAXSAMPLES-1; n>MAXSAMPLES-4096-1; n--)
	{
		qArray[4095 - a++] = msrArray[n];
	}

	stiRfft (iArray, ifftArray, 4096);
	stiRfft (qArray, qfftArray, 4096);

//	Get angle of I
	iPhase = atan2(ifftArray[135], ifftArray[134]);

//	Get angle of Q
	qPhase = atan2(qfftArray[135], qfftArray[134]);

//	Compute phase imbalance		(ideal = -pi/2)
	*phaseCal = iPhase - qPhase;

	if (*phaseCal > pi)
		*phaseCal = *phaseCal - 2*pi;
	else if (*phaseCal < -pi)
		*phaseCal = *phaseCal + 2*pi;

	rfx->RFD.disconnect(RFD_CHAN3);
	dvi_9 ->open_relay  (DVI_EXT_DRV1);		// I DATA
	dvi_9 ->open_relay  (DVI_EXT_DRV2);		// Q DATA
*/
}


void writeArbFile(char *fileName, float *iArray, float *qArray, int numPoints)
{
/*
			FILE 		*outStream;
			char 		msg[80], outFile[80];
			Text_box	box;
			int			n;

			sprintf(msg, fileName);
			strcpy(outFile, msg);
			if((outStream = fopen(outFile, "wt"))==NULL)	// try to open output file
			{
				box.capture();
				sprintf (msg,"Can't open %s\n", outFile);
				box.error(msg);
				box.restore();
				fclose (outStream);
			}

			for (n=0; n < numPoints; n++)
				fprintf(outStream, "%8.5f, %8.5f\n", iArray[n], qArray[n]);

			fclose (outStream);
*/
}


void writeArbFile(char *fileName, float *iArray, float *qArray, int numPoints, float clockRate, char *params)
{
/*
			FILE 		*outStream;
			char 		msg[80], outFile[80];
			Text_box	box;
			int			n;

			sprintf(msg, fileName);
			strcpy(outFile, msg);
			if((outStream = fopen(outFile, "wt"))==NULL)	// try to open output file
			{
				box.capture();
				sprintf (msg,"Can't open %s\n", outFile);
				box.error(msg);
				box.restore();
				fclose (outStream);
			}

			
			fprintf(outStream, "05-Nov-1999\n");	// date
			fprintf(outStream, "%s\n",fileName);	// filanem
			fprintf(outStream, "%f\n",clockRate);	// Digitizer clockrate
			fprintf(outStream, "%s\n",params);		// fmlin_iq parameters
			fprintf(outStream, "%d\n",numPoints);	// number of points

			for (n=0; n < numPoints; n++)
				fprintf(outStream, "%8.5f, %8.5f\n", iArray[n], qArray[n]);

			fclose (outStream);
*/
}


int loadDmodTxMemory(char * fileName)
{
/*

	FILE *		inFile;   
	Text_box	box;
	const		maxPoints = 10000;
	double		myClk     = 1.536 MHz;		// Iris transmit rate
    char 		msg[80];
	short *		txArray = NULL;
	int			inValue;
	int			numPoints;


    // check for file
	if((inFile = fopen(fileName, "rt"))==NULL)
		{
        box.capture();
		sprintf (msg,"Can't find file %s\n", fileName);
        box.error(msg);
        box.restore();
        return 1;
		}

	dmod->stop_transmit();

	txArray = new short[maxPoints];						// Allocate max dimension for Tx Array

	numPoints = 0;

	while (fscanf (inFile, "%d", &inValue) != EOF)
	{
		txArray[numPoints++] = inValue;

		if (numPoints > maxPoints)
		{
	        box.capture();
			sprintf (msg,"Can't allocate more than %d points for DMOD transmit", maxPoints);
			box.error(msg);
			box.restore();
	        return 1;
		}
	}

	fclose (inFile);

    dmod->load_transmit_memory(txArray, 0, numPoints);

	dmod->set_clock		(Tx_CLK, myClk, 0);				// clk, frq, phase 
 	dmod->start_transmit(0, numPoints, LOOPFOREVER, triggerNow);

	delete (txArray);
*/
    return(0);
}


void setSMIQVectorModulation(char state)
{
/*
	if (state !=  dutSetup->SMIQstatus)					// Only execute GPIB calls if change of status
	{
		rfx->rfxGPIB.current_address = 2;
		rfx->rfxGPIB.we_talk();							// pc is the contoller
		delay(1);

		if (state)										// Vector Modulation: ON | OFF
			rfx->rfxGPIB.ibwrt("SOUR:DM:IQ:STAT ON");
		else
			rfx->rfxGPIB.ibwrt("SOUR:DM:IQ:STAT OFF");

//	rfx->rfxGPIB.ibwrt("SOUR:DM:IQ:PRAM OFF");		// Ext power ramp: ON | AEXT

//	rfx->rfxGPIB.ibwrt("SOUR:DM:IQ:IMP: STATE OFF");// I/Q Impairment: ON | OFF
//	rfx->rfxGPIB.ibwrt("SOUR:DM:LEAK 10PCT");		// Leakage: 0 to 50PCT
//	rfx->rfxGPIB.ibwrt("SOUR:DM:IQR 0PCT");			// Imbalance: -12.0 to 12.0 PCT
//	rfx->rfxGPIB.ibwrt("SOUR:DM:QUAD:ANGL 0DEG");	// Quad Offset: -10 to 10 DEG

//	if (swap)	// I/Q SWAP: ON | OFF
//		rfx->rfxGPIB.ibwrt("SOUR:DM:IQSW: OFF");
//	else
//		rfx->rfxGPIB.ibwrt("SOUR:DM:IQSW: ON");

		delay(1);
		rfx->rfxGPIB.they_talk();
	
		dutSetup->SMIQstatus = state;					// Shadow register
	}
*/
}


void powerDist(float *rawArray, int numPoints, float level, float adcClock, float freqOffset, float *lowerDist, float *upperDist, float *lowerDev, float *upperDev, float *modFreq)
{
float	totalPower		= 0.0;
	float	lowerPower		= 0.0;
	float	lowerPowerPrd	= 0.0;
	float	upperPower		= 0.0;
	float	upperPowerPrd	= 0.0;
	float	lowerBin1, lowerBin2, upperBin1, upperBin2;
	float	freqRes;
	float	temp;
	float	binProduct	= 0.0;
	float	binSum		= 0.0;
	float	valueSum	= 0.0;
	float	peakSpacing;
	float	binPeaks [20];
	float	binDeltas[10];
	int		binSave[2][20];
	int		pkCnt=0; 
	int		binTest, binNum=0, binCnt=0, i;
	int		carrierBinIdeal=0;
	int		carrierBinGuess;
	int		carrierBinActual;
	int		carrierDev;
	int		firstBigPeak = 0;


	freqRes = adcClock / float(numPoints);	// Hz/Bin
	carrierBinIdeal = freqOffset / freqRes;	// Ideal carrier
	carrierDev = 50;						// Number of bins to search (+/-) for real carrier

	for (binTest=0; binTest<20; binTest++)
	{	// clear the array
		binSave[0][binTest]= 0;				// Peaks
		binSave[1][binTest]= 0;				// Deltas
	}

//	Search for peaks above (level) threshold
	for (binTest=0; binTest<numPoints/2; binTest++)
	{
		if (rawArray[binTest] > level)		// found a peak
		{
			pkCnt++;

			for (i=0; i < 25; i++)					// Search for highest peak in 
			{										// next 25 bins
				if (binTest+i > numPoints/2)		// Don't exceed array size
					break;

				if (rawArray[binTest+i] > temp)
				{
					temp = rawArray[binTest+i];		// Found highest peak
					binSave[0][pkCnt-1] = binTest+i;
				}
			}

			temp    = 0.0;
			binTest = binTest + i;

//			if (pkCnt>1)				// calc diff between peaks
//				binSave[1][pkCnt-1] = binSave[0][pkCnt-1] 
//								    - binSave[0][pkCnt-2];

			if (!firstBigPeak && rawArray[binSave[0][pkCnt-1]] > level)		// Found the first large peak
				firstBigPeak = binSave[0][pkCnt-1];							// used later to find carrier bin
		}
	}

//	--------------------------
//	MODULATION FREQUENCY
//	--------------------------
//	Find center of each peak
	for (binTest=0; binTest<pkCnt; binTest++)
	{
		binProduct  = 0;
		valueSum	= 0;

		for (i=-10; i <= 10; i++)				// Get weighted average of each peak 
		{										// for better peak-peak accuracy
			if (binSave[0][binTest]+i < 0 || binSave[0][binTest]+i > numPoints/2)
				break;							// Error checking

			binProduct	+= rawArray[binSave[0][binTest]+i] * (binSave[0][binTest]+i);	//Product
			valueSum	+= rawArray[binSave[0][binTest]+i];
		}

		binPeaks[binTest] = binProduct/valueSum;

		if (binTest>0)							// calc diff between peaks
			binDeltas[binTest-1] = binPeaks[binTest] - binPeaks[binTest-1];
	}

//	Average the acceptable peaks to calculate modulation frequency
	binSum=0.0; binCnt=0;
	for (i=0; i<pkCnt; i++)
	{
		if ((binDeltas[i] > 145) && (binDeltas[i] < 160) )
		{
			binSum += binDeltas[i];
			printf("peak: %2d  bin: %4d  delta: %4.2f\n",binTest+1,binSave[0][i],binDeltas[i]);
			binCnt ++;
		}
	}

	if (binCnt>=4)
		peakSpacing = binSum/binCnt;
	else
		peakSpacing = 0.0;

	*modFreq  = peakSpacing * adcClock/float(numPoints) * 10;		// Pattern running 1/10 rate

//	--------------------------
//	MODULATION POWER
//	--------------------------
//	Sweep +/- carrierDev to find real carrier bin
	temp = 0.0;
	carrierBinGuess = firstBigPeak + (4 * (1.536 MHz)/10/freqRes);	// Carrier is 4 peaks away from first big peak

	for (binTest=0; binTest < carrierDev*2; binTest++)
	{
		binNum = carrierBinGuess - carrierDev + binTest;
//		binNum = carrierBinIdeal - carrierDev + binTest;

		if (rawArray[binNum] > temp)
		{
			temp			 = rawArray[binNum];	// Highest value found so far
			carrierBinActual = binNum;				// Save index
		}
	}
printf("Carrier Bin Ideal : %2d  \n",carrierBinIdeal);
printf("Carrier Bin Guess : %2d  \n",carrierBinGuess);
printf("Carrier Bin Actual: %2d  \n",carrierBinActual);

//	Calculate search bins for upper and lower bands
	lowerBin1 = carrierBinActual - (650 KHz / freqRes);
	lowerBin2 = carrierBinActual - (250 KHz / freqRes);
	upperBin1 = carrierBinActual + (250 KHz / freqRes);
	upperBin2 = carrierBinActual + (650 KHz / freqRes);

//	Find total power and power in upper and lower bands
	for (binTest=1; binTest<numPoints/2; binTest++)
	{
		totalPower += (rawArray[binTest]*rawArray[binTest]);

		if ((binTest >= lowerBin1) && (binTest <= lowerBin2))	// Lower band
		{
			lowerPower	  += (rawArray[binTest]*rawArray[binTest]);
			lowerPowerPrd += (rawArray[binTest]*rawArray[binTest]) * binTest;
		}

		if ((binTest >= upperBin1) && (binTest <= upperBin2))	// Upper band
		{
			upperPower    += (rawArray[binTest]*rawArray[binTest]);
			upperPowerPrd += (rawArray[binTest]*rawArray[binTest]) * binTest;
		}
	}

//	Calculate percentage of power concentrated in upper and lower bands
	*lowerDist = lowerPower/totalPower * 100;
	*upperDist = upperPower/totalPower * 100;

//	Calculate power center in each band from power product (Deviation)
	*lowerDev = (carrierBinActual - (lowerPowerPrd/lowerPower)) * freqRes;
	*upperDev = ((upperPowerPrd/upperPower) - carrierBinActual) * freqRes;
}


float Rms(float * time_array, int array_size)
{
	int i;
	float mean,rms,sum;

	sum = 0.0;
	for (i=0; i<array_size; i++)
	{	
		sum = sum + time_array[i];
	}
	mean = sum/((float)array_size);

	sum = 0.0;
	for (i=0; i<array_size; i++)
	{	
		sum = sum + (time_array[i]-mean)*(time_array[i]-mean);
	}

	rms = sqrt(sum/((float)array_size));
	return(rms);			
}

void setSMEoff(void)
{
/*
		rfx->rfxGPIB.current_address = 1;
		rfx->rfxGPIB.we_talk();							// pc is the contoller
		delay(1);
		rfx->rfxGPIB.ibwrt(":OUTP:STAT ON");
		delay(3);
		rfx->rfxGPIB.ibwrt(":OUTP:STAT OFF");
		delay(1);
		rfx->rfxGPIB.they_talk();

		
		rfx->rfxGPIB.current_address = 2;
		rfx->rfxGPIB.we_talk();							// pc is the contoller
		delay(1);
		rfx->rfxGPIB.ibwrt(":OUTP:STAT ON");
		delay(3);
		rfx->rfxGPIB.ibwrt(":OUTP:STAT OFF");
		delay(1);
		rfx->rfxGPIB.they_talk();


		
//		delay(1);
//		rfx->rfxGPIB.current_address = 3;
//		rfx->rfxGPIB.we_talk();							// pc is the contoller
//		delay(1);
//		rfx->rfxGPIB.ibwrt(":OUTP:STAT ON");
//		delay(3);
//		rfx->rfxGPIB.ibwrt(":OUTP:STAT OFF");
//		delay(1);
//		rfx->rfxGPIB.they_talk();

		
//		rfx->rfxGPIB.current_address = 4;
//		rfx->rfxGPIB.we_talk();							// pc is the contoller
//		delay(1);
//		rfx->rfxGPIB.ibwrt(":OUTP:STAT ON");
//		delay(3);
//		rfx->rfxGPIB.ibwrt(":OUTP:STAT OFF");
//		delay(1);
//		rfx->rfxGPIB.they_talk();
*/
}

void readModWaveform(char * fileName, short * inArray, int numPoints)
{
/*
	FILE *		inFile;   
	Text_box	box;
    char 		msg [80];
	int			i;

	if((inFile = fopen(fileName, "rt"))==NULL)
		{
        box.capture();
		sprintf (msg,"Can't find file %s\n", fileName);
        box.error(msg);
        box.restore();
		return;
		}
	
	for ( i = 0 ; i < numPoints; i++)
		fscanf (inFile, "%d", &inArray[i]);

	fclose (inFile);
*/
}	
