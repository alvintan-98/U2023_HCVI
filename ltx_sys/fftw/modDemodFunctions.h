/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef MODDEMOD_FUNCTIONS_H
#define MODDEMOD_FUNCTIONS_H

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

void gfskQuadData(int inPoints, double *dataArray, int osf, double btProd, double modIndex, int numSymbols, bool xsinx, double *outArrayI ,double *outArrayQ);
void iqData (int inPoints, double *inArrayI, double *inArrayQ, int osf, double filterParameter, enum filterType filter, int numSymbols, bool xsinx, double *outArrayI ,double *outArrayQ);
void filteredData (int inPoints, double *inArray, int osf, double filterParameter, enum filterType filter, int numSymbols, bool xsinx, double *outArray);
void QuadratureDemodulator (int inPoints, int carOsf, int symbolOsf, double *refArray, double *inArray ,double *outArrayI ,double *outArrayQ);
void QuadratureModulator (int inPoints, int carOsf, double carPhaseDeg, double *inArrayI ,double *inArrayQ ,double *outArray);
void QuadratureModulatorImpaired (int inPoints, int carOsf, double carPhaseDeg, double percentAmpError, double percentCarrierLeakage, double phaseErrorDeg,  double *inArrayI ,double *inArrayQ ,double *outArray);
void FmDemodulator (int inPoints, int carOsf, int symbolOsf, double *refArray, double *inArray ,double *outArray);
void complexModulation (int inPoints, int carOsf ,double *inArrayI, double *inArrayQ ,double *outArray);
void complexDemodulation (int inPoints, int carOsf ,double *inArray, double *outArrayI ,double *outArrayQ);
void complexFrequencyTranslation(int inPoints, double pcntFreqShift, double phaseOffsetRad ,double *inArray, double *outArray);

void gfskQuadData(int inPoints, float *dataArray, int osf, float btProd, float modIndex, int numSymbols, bool xsinx, float *outArrayI ,float *outArrayQ);
void iqData (int inPoints, float *inArrayI, float *inArrayQ, int osf, float filterParameter, enum filterType filter, int numSymbols, bool xsinx, float *outArrayI ,float *outArrayQ);
void filteredData (int inPoints, float *inArray, int osf, float filterParameter, enum filterType filter, int numSymbols, bool xsinx, float *outArray);
void QuadratureDemodulator (int inPoints, int carOsf, int symbolOsf, float *refArray, float *inArray ,float *outArrayI ,float *outArrayQ);
void QuadratureModulator (int inPoints, int carOsf, float carPhaseDeg, float *inArrayI ,float *inArrayQ ,float *outArray);
void QuadratureModulatorImpaired (int inPoints, int carOsf, float carPhaseDeg, float percentAmpError, float percentCarrierLeakage, float phaseErrorDeg,  float *inArrayI ,float *inArrayQ ,float *outArray);
void FmDemodulator (int inPoints, int carOsf, int symbolOsf, float *refArray, float *inArray ,float *outArray);
void complexModulation (int inPoints, int carOsf ,float *inArrayI, float *inArrayQ ,float *outArray);
void complexDemodulation (int inPoints, int carOsf ,float *inArray, float *outArrayI ,float *outArrayQ);
void complexFrequencyTranslation(int inPoints, double pcntFreqShift, double phaseOffsetRad ,float *inArray, float *outArray);

#endif
