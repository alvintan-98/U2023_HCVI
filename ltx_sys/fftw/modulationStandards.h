/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//{MLIB_CT2,MLIB_DECT,MLIB_PACS,MLIB_PHS,MLIB_GSM,IS54,MLIB_PDC,MLIB_PACSUB,MLIB_DCS1800,MLIB_IS95,MLIB_WLAN80211A,MLIB_WLAN80211B} modulationStandard;

#ifndef MODULATION_STANDARDS_H
#define MODULATION_STANDARDS_H

#include "mathConstants.h"
#include "AppsLib/MathUtilLib/complexMath.h"
#include "AppsLib/MathUtilLib/modulationStandards.h"
#include "include/memory.h"
#include "AppsLib/MathUtilLib/signalGeneration.h"
#include "AppsLib/MathUtilLib/GNUplot.h"
#include "AppsLib/MathUtilLib/dataSequenceMath.h"
#include "AppsLib/MathUtilLib/complexMath.h"
#include "AppsLib/MathUtilLib/modulationStandards.h"
#include "include/memory.h"
#include "AppsLib/MathUtilLib/signalGeneration.h"
#include "AppsLib/MathUtilLib/GNUplot.h"
#include "AppsLib/MathUtilLib/dataSequenceMath.h"
#include "AppsLib/MathUtilLib/80211Baseband.h"
#include "AppsLib/MathUtilLib/complexMath.h"
#include "AppsLib/MathUtilLib/modulationStandards.h"
#include "include/memory.h"
#include "AppsLib/MathUtilLib/signalGeneration.h"
#include "AppsLib/MathUtilLib/GNUplot.h"
#include "AppsLib/MathUtilLib/dataSequenceMath.h"
#include "include/fftw.h"
#include "AppsLib/MathUtilLib/80211Baseband.h"
#include "AppsLib/MathUtilLib/cdmaBaseband.h"
#include "AppsLib/MathUtilLib/dspFilters.h"
#include "AppsLib/MathUtilLib/integerMath.h"
#include "include/fftw.h"
#include "AppsLib/MathUtilLib/cdmaBaseband.h"
#include "AppsLib/MathUtilLib/integerMath.h"
#include "AppsLib/MathUtilLib/dspFilters.h"
#include "include/fftw.h"
#include "AppsLib/MathUtilLib/80211Baseband.h"
#include "AppsLib/MathUtilLib/cdmaBaseband.h"
#include "AppsLib/MathUtilLib/dspFilters.h"
#include "AppsLib/MathUtilLib/integerMath.h"

void defineModulationSourceParameters(modulationStandard modulationStandard, double minArbSampleRate, double maxArbSampleRate, int maxPoints);
void defineModulationMeasureParameters(double symbolRate, double signalBW, double minDigSampleRate, double maxDigSampleRate, int maxPoints);
void defineOfdmModulationSourceParameters(ofdmModulationStandard ofdmModulationStandard, double minArbSampleRate, double maxArbSampleRate, int maxPoints);

void createModulationArbData(modulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,double *outArrayI, double *outArrayQ);
void createOfdmModulationArbData(ofdmModulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,double *outArrayI, double *outArrayQ);
double measureErrorVectorMagnitude(modulationStandard modulationStandard, int measurePoints, double *measureArray, double *refArrayI, double *refArrayQ);

// Single Precision
void createModulationArbData(modulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,float *outArrayI, float *outArrayQ);
void createOfdmModulationArbData(ofdmModulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,float *outArrayI, float *outArrayQ);
//float measureErrorVectorMagnitude(modulationStandard modulationStandard, int measurePoints, float *measureArray, float *refArrayI, float *refArrayQ);
#endif
