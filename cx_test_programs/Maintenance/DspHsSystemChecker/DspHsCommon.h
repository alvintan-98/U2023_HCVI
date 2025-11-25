/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DSPHS_COMMON_H
#define DSPHS_COMMON_H

//#include "AwgHsIDriver.h"
//#include "AwgHsSupport.h"
#include "AwgHsRegisterMap.h"

// change revision HERE, add comment below
#define REVISION "1.00.03"
#define LAST_COMPILE __DATE__
// +--------+----+--------+-----------------------------------------------------+
// |REV		|Eng.|Date    |Comment												|
// |--------+----+--------+-----------------------------------------------------|
// |1.00.00	|BRC |03-07-03|Initial checker version								|
// |1.00.01	|BRC |05-01-03|Added DspHsMiscTests- including DigHs TMU Connect 	|
// |        |    |        |  test; also added datalog indicating state of		|
// |		|	 |		  |  Factory Test Mode variable.						|
// |1.00.02	|BRC |05-15-03|Added DigHs TMU Disconnect Test to DspHsMiscTests.  	|
// |        |    |        |  Also, AwgHsSourcVoltsPeak test parameter to		|
// |		|	 |		  |  to DspHsMiscTests sequence and set to 0.3V (~0dBm).|
// |1.00.03 |BRC |06-17-03|Lowered max frequency in DIGHS 32MHz Filter test;    |
// |        |    |        |  added small offset to expect voltage for DUT DIFF  |
// |        |    |        |  connect test.
// +--------+----+--------+-----------------------------------------------------+

// Test Result Definitions
#define TEST_SKIPPED			3
#define TEST_ABORTED			2
#define TEST_SUCCESS			1
#define TEST_FAILED 			0


#define FACTORY_TEST_MODE	"FactoryTestMode"
#define VERBOSE_MODE		"VerboseMode"
#define STOP_ON_ERROR		"StopOnError"
#define MAX_ERRORS			"MaxErrors"

#define	OVI_SLOT			2
#define	HP34401_ADDR		22
#define SME_CLK				5

#define TEST_MARGIN			    0.200f
#define FACTORY_TEST_MARGIN     0.100f
#define MIN_FS_SEP_1VR_HI_Z     2.010f
#define MIN_FS_SEP_1VR_50OHM    1.010f
#define MIN_FS_DIFF_1VR_HI_Z    4.020f
#define MIN_FS_SEP_250mVR_HI_Z  0.505f
#define MAX_FS_SEN_1VR_HI_Z    -2.010f
#define MIN_FS_OS_HI_Z		    3.010f

#define DSPHS_CHAN_1  1
#define DSPHS_CHAN_2  2

#define DSPHS_CLKSEL_EXT_SYS	DSPHS_CLKSEL_1
#define DSPHS_CLKSEL_EXT_DUT	DSPHS_CLKSEL_2
#define DSPHS_CLKSEL_REF_DUT	DSPHS_CLKSEL_3

#define CONN_DUT_SE_P_A	1
#define CONN_DUT_SE_N_A	2
#define CONN_DUT_DIFF_A	3
#define CONN_DUT_SE_P_B	4
#define CONN_DUT_SE_N_B	5
#define CONN_DUT_DIFF_B	6

#define OFF_REF_DUT_A 1
#define OFF_REF_DUT_B 2

// Global Variables
extern UINT			g_dlogSubTestNum;
extern bool 		g_passFlag;
extern bool 		g_initialized;
extern CCV_STATE	g_calState;
extern SYS_TYPE		sysType;
extern UINT         g_firstAwgHsBoardSlot;
extern UINT         g_firstDigHsBoardSlot;

// Exported functions common to project
void	ShowRevisionDetails(UINT awgHsSlot, UINT digHsSlot);
void	ShowTraceMessage (const char *message, TRACE_MESSAGE_TYPE TypeID);
UINT	GetAwgHsSlotNumber (void); 
UINT	GetAwgHsClkSlotNumber (void);
UINT	GetDigHsSlotNumber (void); 
UINT	GetDpcSlotNumber (void);
UINT	GetDsqSlotNumber (void);
void	SetMaxErrors (void);
UINT	GetMaxErrors (void);
BOOL	ReadCompareReg (int slot, unsigned short address, unsigned short exp_data);
float	MeasureError (AWGHS_RANGE range, AWGHS_CONN_TYPE connectType, BOOL factoryTestMode);
void	SetupAwgHsClockSource(UINT awgHsSlot, UINT chan, float clkFreq);
void	DigHsMemInit (UINT slot, UINT channel, UINT startAddr, UINT numPoints);
void	CreateSineWave (int nPoints, int nCycles, float *waveChan);
void	CreateSquareWave (int nPoints, float *waveChan);
void	CreateSawtoothWave (int nPoints, float *waveChan);
float	GetAvgDCVoltage(unsigned short numPoints, float *waveChan);
void	Magfft (int inPoints, float *inArray, float *outArray);
void	Pwrfft (int inPoints, float *inArray, float *outArray);
void	LogdBc (int inPoints, int refBin, float *timeArray, float *dBcArray);
void	LogdBm (int inPoints, float *timeArray ,float *dBmArray);
void	NormalizeData (float *dataArray, float *nDataArray, int numPoints);

#endif
