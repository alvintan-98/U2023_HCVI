/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include <math.h>
#include "mathConstants.h"

const double MLIB_PI = acos(-1.0);
const double MLIB_EPS = 1.0e-21;   // used for avoiding divide by or log of zero
const double MLIB_SQRT2 = sqrt(2.0);

double MLIB_SOURCE_SAMPLE_FREQ;
double MLIB_SOURCE_DATA_RATE;
double MLIB_SOURCE_SYMBOL_RATE;
int MLIB_UNIT_SYMBOL_ARRAY_SIZE;
int MLIB_SOURCE_OSF; 
int MLIB_SOURCE_ARRAY_SIZE;  //default
//
double MLIB_LO_OFFSET_FREQ;
double MLIB_MEASURE_SAMPLE_FREQ;
int MLIB_MEASURE_ARRAY_SIZE; //default
int MLIB_MEASURE_OSF;
int MLIB_MEASURE_MOD_CARRIER_BIN;
