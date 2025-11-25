#pragma once

#include "DpdCalculator.h"
#include <Unison.h>
#include <complex> 

namespace UTL {
    namespace APPS {
    
    void ComputeDpdCoefficients(const FloatM1D &refCapture, 
                                    const FloatM1D &distortedCapture, 
                                    FloatS sampleRate,
                                    int amToAmPoly,
                                    std::vector<double> &amToAm,
                                    int amToPmPoly,
                                    std::vector<double> &amToPm,
                                    BoolS debugFlag);
    
    FloatS ApplyPredistortion(FloatM1D &iArray, 
                                FloatM1D &qArray, 
                                std::vector<double> &amToAm, 
                                std::vector<double> &amToPm, 
                                BoolS applyMagCorrection, 
                                BoolS applyPhaseCorrection);
                                
                                
                                    
                                    
   DpdInfo MemoryPolynomialFit(const FloatM1D &reference, 
                                const FloatM1D &capture,
                                const FloatS sampleRate,
                                const int trainingLength, 
                                const int degree, 
                                const int memorylength, 
                                const int crossTermDegree, 
                                const int crossTermMemory, 
                                const FloatS alignmentBandwidth=0.0,
                                const int offsetSamples=0);
                                              
                                    
   void ApplyMemoryPredistortion(FloatM1D &iArray, FloatM1D &qArray, DpdInfo &settings);
   
   };
                                    
 };
