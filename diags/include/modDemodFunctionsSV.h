#ifndef MODDEMOD_FUNCTIONS_SV_H
#define MODDEMOD_FUNCTIONS_SV_H

#include "BasicVars.h"
#include "IterVars.h"
#include "mathConstants.h"

void gfskQuadData(UTL::IntS inPoints, UTL::FloatS1D &dataArray, UTL::IntS osf, UTL::FloatS btProd, UTL::FloatS modIndex, UTL::IntS numSymbols, bool xsinx, UTL::FloatS1D &outArrayI ,UTL::FloatS1D &outArrayQ);
void iqData (UTL::IntS inPoints, UTL::FloatS1D &inArrayI, UTL::FloatS1D &inArrayQ, UTL::IntS osf, UTL::FloatS filterParameter, enum filterType filter, UTL::IntS numSymbols, bool xsinx, UTL::FloatS1D &outArrayI ,UTL::FloatS1D &outArrayQ);
void filteredData (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::IntS osf, UTL::FloatS filterParameter, enum filterType filter, UTL::IntS numSymbols, bool xsinx, UTL::FloatS1D &outArray);
void QuadratureDemodulator (UTL::IntS inPoints, UTL::IntS carOsf, UTL::IntS symbolOsf, UTL::FloatS1D &refArray, UTL::FloatS1D &inArray , UTL::FloatS1D &outArrayI , UTL::FloatS1D &outArrayQ);
void QuadratureModulator (UTL::IntS inPoints, UTL::IntS carOsf, UTL::FloatS carPhaseDeg, UTL::FloatS1D &inArrayI, UTL::FloatS1D &inArrayQ , UTL::FloatS1D &outArray);
void QuadratureModulatorImpaired (UTL::IntS inPoints, UTL::IntS carOsf, UTL::FloatS carPhaseDeg, UTL::FloatS percentAmpError, UTL::FloatS percentCarrierLeakage, UTL::FloatS phaseErrorDeg,  UTL::FloatS1D &inArrayI, UTL::FloatS1D &inArrayQ, UTL::FloatS1D &outArray);
void FmDemodulator (UTL::IntS inPoints, UTL::IntS carOsf, UTL::IntS symbolOsf, UTL::FloatS1D &refArray, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void complexModulation (UTL::IntS inPoints, UTL::IntS carOsf ,UTL::FloatS1D &inArrayI, UTL::FloatS1D &inArrayQ, UTL::FloatS1D &outArray);
void complexDemodulation (UTL::IntS inPoints, UTL::IntS carOsf ,UTL::FloatS1D &inArray, UTL::FloatS1D &outArrayI, UTL::FloatS1D &outArrayQ);
void complexFrequencyTranslation(UTL::IntS inPoints, UTL::FloatS pcntFreqShift, UTL::FloatS phaseOffsetRad, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ddcComplexEnvelope(UTL::IntS inPoints, UTL::IntS ptsPerCapture, UTL::BoolS isCW,UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ddcComplexEnvelopeMag(UTL::IntS inPoints, UTL::IntS ptsPerCapture, UTL::BoolS isCW,UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ddcComplexEnvelopePhase(UTL::IntS inPoints, UTL::IntS ptsPerCapture, UTL::BoolS isCW,UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
#endif
