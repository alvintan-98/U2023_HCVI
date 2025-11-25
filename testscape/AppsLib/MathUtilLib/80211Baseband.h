/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef ieee80211_BASEBAND_H
#define ieee80211_BASEBAND_H

#include "mathConstants.h"

int dataGeneration80211a(int dataLength, enum codingRate codingRateVal, int bitsPerSubcarrier, int minTestBits, bool test, int *outData);
int convolutionalEncoder(int inPoints, int constraintLength, int *inData, int numTapsA, int numTapsB, int *genPolyA, int *genPolyB, int *punctureA, int *punctureB, int *encodedSequence);
void dataInterleaver80211a(int inPoints, int codedBitsPerSubcarrier, int *inData, int *outData);
void dataScrambler(int srLength, int inPoints, int numTaps, int *feedBackTaps, int *inData, int *scrambledData, bool test);
void define80211aTestData (int *testData);
void signalFieldDataGeneration80211a(enum ofdmModulationStandard modulationStandard, int dataLengthOctets, int *signalFieldData);

void preambleGeneration80211a(double *preamble80211a, double *sampleOverlap);
void preambleGeneration80211a(float *preamble80211a, float *sampleOverlap);

#endif
