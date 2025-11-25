#ifndef DATA_SEQUENCE_MATH_SV_H
#define DATA_SEQUENCE_MATH_SV_H

#include "BasicVars.h"
#include "IterVars.h"
#include "mathConstants.h"

void prbsGen(UTL::IntS degree,bool complete,UTL::IntS1D &prbsSequence);
void prbsGen(UTL::IntS degree,bool complete,UTL::FloatS1D &prbsSequence);

void bipolarData(UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void bipolarData(UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);
void bipolarData(UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void clockGen(UTL::IntS numPoints,UTL::IntS1D &outArray);
void clockGen(UTL::IntS numPoints,UTL::FloatS1D &outArray);

void overSampledDataGen(UTL::IntS inPoints, UTL::IntS osf, UTL::IntS1D &inArray,UTL::IntS1D &outArray);
void overSampledDataGen(UTL::IntS inPoints, UTL::IntS osf, UTL::IntS1D &inArray,UTL::FloatS1D &outArray);
void overSampledDataGen(UTL::IntS inPoints, UTL::IntS osf, UTL::FloatS1D &inArray,UTL::FloatS1D &outArray);

void quadratureDataGen(UTL::IntS inPoints, UTL::IntS1D &inArray,UTL::IntS1D &outArrayI, UTL::IntS1D &outArrayQ);
void quadratureDataGen(UTL::IntS inPoints, UTL::IntS1D &inArray,UTL::FloatS1D &outArrayI, UTL::FloatS1D &outArrayQ);
void quadratureDataGen(UTL::IntS inPoints, UTL::FloatS1D &inArray,UTL::FloatS1D &outArrayI, UTL::FloatS1D &outArrayQ);

void differentialEncoder(UTL::IntS inPoints, UTL::IntS modulus, UTL::IntS1D &inArray,UTL::IntS1D &outArray);
void lfsrSequenceGen(UTL::IntS degree, UTL::IntS numTaps, UTL::IntS numPoints, UTL::IntS1D &feedBackTaps, UTL::IntS1D &lsfrSequence);
void bitValue(UTL::IntS inVal, UTL::IntS modulus, bool lsbFirst, UTL::IntS1D &outArray);
void dataCoder(UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::IntS1D &outArray, enum coderType codingFormat);
#endif
