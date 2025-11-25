/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifndef DSPSYSTEMCHECKER_H
#define DSPSYSTEMCHECKER_H

#include "resource.h"

extern bool  g_failFlag;
extern bool  g_passFlag;
extern int   failures;
extern int   failures;
extern int   g_dlogTestNum;

extern void  Test_Check (int, int, float, float, float, STI_UNITS, char [], char []);
extern void Create_Sine_Wave (int nPoints, float waveChan [2048]);

#endif
