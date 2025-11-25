/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */


#include "mathConstants.h"
#include "DspHsbCommon.h"


#define ARRAY_SIZE 10* 1024 * 1024
static float fArray[ARRAY_SIZE]; //
static float fArray2[ARRAY_SIZE]; //
//static float tArray[3][ARRAY_SIZE]; // 
//static double fArray[ARRAY_SIZE]; //
// Global Variables
#define QK_RDBCK  0x024	
#define CH1_QK_OVERRIDE  0x026
#define CH2_QK_OVERRIDE  0x027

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


extern BOOL FlatnessFunction(int slot, int chan, 
								DIGHSB_CONN_TYPE connect,
								DIGHSB_RANGE range,double startFreq, 
								double stopFreq, double stepFreq, char *fileName, BOOL dualChan, BOOL debug);
extern BOOL TOIFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, DIGHSB_FILTER filter, double startFreq, 
					  double stopFreq, double stepFreq, double offsetFreq, char *fileName);
extern BOOL AcTestFunction(int slot, int chan, 
					DIGHSB_CONN_TYPE connect,
					DIGHSB_RANGE range, unsigned int N, double dds_fr_freq,
					double startFreq, double stopFreq, double stepFreq, char *fileName);
/*
extern BOOL AcArrayTestFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, unsigned int N, double dds_fr_freq,
					  double *inFreq, char *fileName);*/
extern BOOL AcArrayTestFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, unsigned int N, double dds_fr_freq,
					  const doubleArray& inFreq, char *fileName);
void configMemAddr( int slot, int chan, unsigned int length, unsigned int startAdr);
void configDSPDMA (int slot, int chan, unsigned int length, bool singleMode, int dataMode, int loopCount);
void read32_peek_poke_NewFirm(int slot, int chan, int totalCount, float *flArray);
void read16Binary_peek_poke_NewFirm(int slot, int chan, int totalCount, unsigned short *readArray);
void read16_put32_NewFirm(int slot, int chan, int totalCount, float *flArray);
void read16_putComplex32_NewFirm(int slot, int chan, unsigned long address,  int totalCount, float *flArray);
void configUTP (int slot, int chan, unsigned int UTPlength, int utpNumAvg, bool);
void read16_put32_NewFirm(int slot, int chan, int totalCount, double *flArray);
