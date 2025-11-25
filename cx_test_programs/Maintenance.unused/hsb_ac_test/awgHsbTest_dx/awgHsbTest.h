/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */
#include "mathConstants.h"
#include "DspHsbCommon.h"

#define ARRAY_SIZE 10 * 1024 * 1024 + 1
static float fArray[ARRAY_SIZE]; // 
static float fArray2[ARRAY_SIZE]; //
//static float tArray[3][ARRAY_SIZE]; // 

// Global Variables
static  bool  g_testFailed;    // was extern  
static  int   g_dlogTestNum;
static  int   g_dlogSubTestNum;
static  int   g_maxErrors;

extern	UINT  g_initialized;

static  DWORD procId;                 // needed to connect to the plotter

static  UINT  g_ccvStatus        = CCV_ABORTED;
static  UINT  g_firstBoardSlot   = 0;
static  UINT  g_slot             = 0;
// Mode Variables for Test Control
#define TEST_DIGHSB                 "TestDIGHSB"
#define FACTORY_TEST_MODE           "FactoryTestMode"
#define VERBOSE_MODE                "VerboseMode"
#define STOP_ON_ERROR               "StopOnError"
#define MAX_ERRORS                  "MaxErrors"
#define AWGHSB_COMPDAC_RLY_P 		0x01
#define AWGHSB_COMPDAC_RLY_P_GND	0x02
#define AWGHSB_COMPDAC_RLY_N		0x04
#define AWGHSB_COMPDAC_RLY_N_GND	0x08
#define AWGHSB_COMPDAC_RLY_P_50		0x10
#define	AWGHSB_COMPDAC_RLY_N_50		0x20
#define AWGHSB_ATT_0DB				0x924

#define AWGHSB_COMPDAC_RLY_50	(AWGHSB_COMPDAC_RLY_P_50 + AWGHSB_COMPDAC_RLY_N_50)
#define AWGHSB_COMPDAC_RLY_GND	(AWGHSB_COMPDAC_RLY_P_GND + AWGHSB_COMPDAC_RLY_N_GND)
#define AWGHSB_COMPDAC_RLY		(AWGHSB_COMPDAC_RLY_P + AWGHSB_COMPDAC_RLY_N)

const float          DAC_LSB = 5.0/32768;




void CreateSineWave (int nPoints, int nCycles, float amplitude, float phase, double offset, float *waveChan);
BOOL AwgFlatnessFunction(int awgSlot, int awg_chan, AWGHSB_CONN_TYPE connect,double range, 
						 double startFreq, double stopFreq, double stepFreq, char *fileName);
BOOL AwgFilterRangeFlatness(int awgSlot, int awg_chan, AWGHSB_CONN_TYPE connect,AWGHSB_FILTER  filter, 
						  double startFreq,	double stopFreq, double stepFreq, char *fileName);
BOOL AwgSourceWaveArray  (int awgSlot, int awg_chan, 
					      AWGHSB_CONN_TYPE connect, double range, AWGHSB_FILTER  filter,
						  unsigned int N, double sampleFreq, double *ftArray, int *mArray, 
						  double *outLevelArray, int numFreq);
BOOL AwgToDigGetAmplitude (int awgSlot, int awgChan, AWGHSB_CONN_TYPE awgConnect, double awgRange, AWGHSB_FILTER  awgFilter,
							  unsigned int awgN, double awgFs, double *toneArray, int *mArray, 
							  int digSlot, int digChan, DIGHSB_CONN_TYPE digConnect,DIGHSB_RANGE digRange,DIGHSB_FILTER digFilter,
							  unsigned int digN, double digFs, double *outLevelArray, double loLimit, double hiLimit, int sizeWaveArray, char *folderFileName);
void AwgHsbReadBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray);

void calCulateRippleAnd3dBpoint(int slot, int chan, AWGHSB_FILTER filter, double inRange, double startFreq, double stopFreq, double stepFreq,
								double *inFreqArray, double *inArray, float indBPoint,float *outRipple_dBPoint);
