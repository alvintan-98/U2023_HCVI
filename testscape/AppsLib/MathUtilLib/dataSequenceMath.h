/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DATA_SEQUENCE_MATH_H
#define DATA_SEQUENCE_MATH_H

#include "mathConstants.h"

void prbsGen(int degree,bool complete,int *prbsSequence);
void prbsGen(int degree,bool complete,float *prbsSequence);
void prbsGen(int degree,bool complete,double *prbsSequence);

void bipolarData(int inPoints, int *inArray, int *outArray);
void bipolarData(int inPoints, int *inArray, float *outArray);
void bipolarData(int inPoints, int *inArray, double *outArray);
void bipolarData(int inPoints, float *inArray, float *outArray);
void bipolarData(int inPoints, double *inArray, double *outArray);

void clockGen(int numPoints,int *outArray);
void clockGen(int numPoints,float *outArray);
void clockGen(int numPoints,double *outArray);

void overSampledDataGen(int inPoints, int osf, int *inArray,int *outArray);
void overSampledDataGen(int inPoints, int osf, int *inArray,float *outArray);
void overSampledDataGen(int inPoints, int osf, int *inArray,double *outArray);
void overSampledDataGen(int inPoints, int osf, float *inArray,float *outArray);
void overSampledDataGen(int inPoints, int osf, float *inArray,double *outArray);
void overSampledDataGen(int inPoints, int osf, double *inArray,double *outArray);

void quadratureDataGen(int inPoints, int *inArray,int *outArrayI, int *outArrayQ);
void quadratureDataGen(int inPoints, int *inArray,float *outArrayI, float *outArrayQ);
void quadratureDataGen(int inPoints, int *inArray,double *outArrayI, double *outArrayQ);
void quadratureDataGen(int inPoints, float *inArray,float *outArrayI, float *outArrayQ);
void quadratureDataGen(int inPoints, float *inArray,double *outArrayI, double *outArrayQ);
void quadratureDataGen(int inPoints, double *inArray,double *outArrayI, double *outArrayQ);

void differentialEncoder(int inPoints, int modulus, int *inArray,int *outArray);
void lfsrSequenceGen(int degree, int numTaps, int numPoints, int *feedBackTaps, int *lsfrSequence);
void bitValue(int inVal, int modulus, bool lsbFirst, int *outArray);
void dataCoder(int inPoints, int *inArray, int *outArray, enum coderType codingFormat);

void symbolMapper(int inPoints, int *dataArray, double *outArray1, double *outArray2, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat);
void symbolMapper(int inPoints, int *dataArray, float *outArray1, float *outArray2, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat);
// For symbol mappings in one dimension 
void symbolMapper(int inPoints, int *dataArray, double *outArray1, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat);
void symbolMapper(int inPoints, int *dataArray, float *outArray1, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat);

#endif
