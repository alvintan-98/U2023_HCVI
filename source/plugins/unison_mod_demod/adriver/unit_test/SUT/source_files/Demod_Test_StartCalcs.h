
#pragma once

#include <Unison.h>
#include <iostream>
#include    <UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"
#include "unit_test/LtxSutMacros.h"
#include "support_lib/rf/rfUnitTestDebug.h"

TMResultM testStartCalcsFromArray();
TMResultM StartCalcsFromArraySetup(StringS refWaveformFileName, StringS captureWaveformFileName, BoolS isNegTest = false, 
                                    UnsignedS calcSamples = 0, UnsignedS calcOffsetSamples = 0,
                                    BoolS doSpecCalc = true, UnsignedS specCalcSamples = 0, UnsignedS specCalcOffsetSamples = UnsignedS(0)); 
                                    
const std::vector<FloatS> sourceFrequenyOffsetsDefault { 0e6, 10e6, 30e6, 50e6 };
TMResultM StartCalcsFromArrayMultipleCapturesSetup(const BoolS isNegTest, const std::vector<FloatS>& sourceFrequencyOffsets = sourceFrequenyOffsetsDefault);

TMResultM StartCalcsFromArraySetup1(StringS refWaveformFileName, StringS captureWaveformFileName, BoolS isNegTest = false, 
                                    UnsignedS calcSamples = 0, UnsignedS calcOffsetSamples = 0,
                                    BoolS doSpecCalc = true, UnsignedS specCalcSamples = 0, UnsignedS specCalcOffsetSamples = UnsignedS(0));
                                    
IntS OpenForRead(StringS fileName);

void writeCxArrayFromTxtFile(std::string fileName, const FloatM1D& cxArray);