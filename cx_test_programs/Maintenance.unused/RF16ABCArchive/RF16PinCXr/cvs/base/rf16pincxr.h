/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "rf16/ds1621.h"
#include "rf16/rf16idriver.h"

extern "C" TESTAPP_API void PowerUp(); 
extern "C" TESTAPP_API int readFrequencies(void);
extern "C" TESTAPP_API int readIFFrequencies(void);


extern double	freqArray[50];
extern float	loLimitArray[50];
extern float	hiLimitArray[50];
extern int		numFreqs;

#define MSB_TEST_SLOT 103
#define CH4_F_CUR .180

#define LOWLIM 0
#define HIGHLIM 1

#define MSB_FIXED_GAIN 24.0

#define HEADERCOUNT 11

extern double * cgLimit[6][2][2];
extern double * ifLimit[6][2][2];

extern double * cgFreq;
extern double * ifFreq;
extern 	RF16_PORT pinPortA;
extern 	RF16_PORT pinPortB;
extern STEPREG pinTestAdr[8];

///extern RF16_PORT	srcPort, measPort, loPort;

extern BOOL graph;

extern bool			abortTest;

extern bool			newFWDTest;		// see Rf16PinCXr.cpp 
extern bool         BGen;			// if B Gens in config.  for FWD conversion gain test.



typedef struct s_DigiPots {
	double voltage;
	UINT pot1;
	UINT pot2;
} s_DigiPots;

extern s_DigiPots digiPots[1124];
int findDigiPotArrayIndex(unsigned short pot1,unsigned short pot2);