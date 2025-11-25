/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef MATH_CONSTANTS_H
#define MATH_CONSTANTS_H
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <iostream>

//to use fft
#ifndef USE_NS
#define USE_NS
#endif
#undef   FFTW_NS


#undef NS
#if defined( FFTW_NS )
#define NS FFTW_NS
#endif

//#include "rfftw.h"


extern const double MLIB_PI;
extern const double MLIB_EPS;
extern const double MLIB_SQRT2;

extern double MLIB_SOURCE_SAMPLE_FREQ;
extern double MLIB_SOURCE_DATA_RATE;
extern double MLIB_SOURCE_SYMBOL_RATE;
extern int MLIB_UNIT_SYMBOL_ARRAY_SIZE;  //minimum number of symbols to force unit Sampling rate
extern int MLIB_SOURCE_OSF; 
extern int MLIB_SOURCE_ARRAY_SIZE;  //default

extern double MLIB_LO_OFFSET_FREQ;
extern double MLIB_MEASURE_SAMPLE_FREQ;
extern int MLIB_MEASURE_ARRAY_SIZE;
extern int MLIB_MEASURE_OSF;
extern int MLIB_MEASURE_MOD_CARRIER_BIN;

typedef enum {FSKTYPE,IQTYPE,OFDMTYPE} ModDemodType;
typedef enum codingRate {MLIB_ONEHALF,MLIB_THREEQUARTERS,MLIB_TWOTHIRDS} codingRate;
typedef enum filterType {MLIB_NOFILTER,MLIB_GAUSSIAN,MLIB_RAISED_COSINE,MLIB_ROOT_RAISED_COSINE,MLIB_IS95_FILTER,MLIB_IS95_FILTER_PA} filterType;
//typedef enum filterType {MLIB_NOFILTER,MLIB_GAUSSIAN,MLIB_RAISED_COSINE,MLIB_ROOT_RAISED_COSINE} filterType;
typedef enum coderType {MLIB_CODING_BYPASS,MLIB_GREY,MLIB_DIFF,MLIB_GREY_DIFF,MLIB_MLIB_GSM_DIFF,MLIB_NADC,MLIB_TFTS,MLIB_MSAT_DIFF} coderType ;
typedef enum modulationType {MLIB_MOD_BYPASS,MLIB_OOK,MLIB_BPSK,MLIB_QPSK,MLIB_OQPSK,MLIB_PI_OVER4_DQPSK,MLIB_ROTATED8PSK,MLIB_MPSK,MLIB_M2MPSK,MLIB_MQAM,MLIB_MOQAM,MLIB_M2FSK,MLIB_M4FSK } modulationType;
typedef enum modulationStandard {MLIB_CT2,MLIB_DECT,MLIB_PACS,MLIB_PHS,MLIB_GSM,MLIB_EDGE,MLIB_USDC,MLIB_PDC,MLIB_PACSUB,MLIB_DCS1800,MLIB_IS95,MLIB_IS95_PA} modulationStandard;
typedef enum ofdmModulationStandard {MLIB_WLAN80211A_TEST,MLIB_WLAN80211A_6MBps,MLIB_WLAN80211A_9MBps,MLIB_WLAN80211A_12MBps,MLIB_WLAN80211A_18MBps,MLIB_WLAN80211A_24MBps,MLIB_WLAN80211A_36MBps,MLIB_WLAN80211A_48MBps,MLIB_WLAN80211A_54MBps,MLIB_WLAN80211B} ofdmModulationStandard;
// header files

#include "arrayManipulation.h"
#include "arrayMetrics.h"
#include "dspFunctions.h"
#include "scalarFunctions.h"
#include "modDemodFunctions.h"
#include "dspMeasurement.h"


#endif

