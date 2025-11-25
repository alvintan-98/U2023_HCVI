#include "DpdInterface.h"

#include "UTL_ModDemod.h" 
#include "MathSupport.h" 
#include "CalAlgo.h" 



#include <algorithm>

namespace UTL {
    namespace APPS {
    
    bool comparePair(const std::pair<int, double> &firstElement, const std::pair<int, double> &secondElement) 
    {
        return (firstElement.second < secondElement.second );
    }



    std::vector<int> SortByReferenceEnv(const FloatS1D &reference, FloatS signalCutoff)
    {
        FloatS1D refEnvelope;
        VSA.Math.Envelope(reference, refEnvelope);
        
        std::vector<std::pair<int, double>> envCurve;
        for (int i=0; i < refEnvelope.GetSize(); ++i){
            envCurve.push_back(std::make_pair(i, refEnvelope[i]));
        }
        
        std::sort(envCurve.begin(), envCurve.end(), comparePair);
    
        //find cutoff
        std::vector<int> sortedIndices;
        for(auto &sample : envCurve){
            if (CONV.MagRatioTodB(sample.second) > signalCutoff){
                sortedIndices.push_back(sample.first);
            }
        }
        
        return sortedIndices;
    }

    FloatM GetMagCorrectionError(FloatS1D &signal, FloatS1D &reference, BoolS debugFlag)
    {
        FloatS1D refEnvelope, outEnvelope;
        VSA.Math.Envelope(reference, refEnvelope);
        VSA.Math.Envelope(signal, outEnvelope);
        FloatS1D magError = (outEnvelope+1e-20)/(refEnvelope+1e-20);
        
        std::vector<int> amToAm = SortByReferenceEnv(reference, -20.0);
    
        std::vector<double> yvalues;
        std::vector<double> xvalues;
        FloatS1D errTerms(amToAm.size());
        
        for (int i=0; i < amToAm.size(); ++i){
            xvalues.push_back(double(refEnvelope[amToAm[i]]));
            yvalues.push_back(double(magError[amToAm[i]]));
            errTerms[i] = magError[amToAm[i]];
        }
    
        FloatM1D minError = MATH.Abs(1.0-errTerms);
    
         FloatM error = MATH.Average(minError);
    
        
        if(debugFlag){
    
            FloatS1D xyseries;
            FloatS1D magIn(xvalues.size());
            FloatS1D magErr(xvalues.size());
            for(int i = 0; i < xvalues.size(); ++i){
                magIn[i] = xvalues[i];
                magErr[i] = yvalues[i];
            }
            VSA.Math.InterleaveComplex(magIn, magErr, xyseries);
            VSAPlotter::PLOT.BasicXY("amtoam", "amam", "Am/Am",  xyseries);
        }
        
        return error;
    }

    std::vector<double> GetMagCorrectionFactors(FloatS1D &signal, FloatS1D &reference, IntS polyOrder, BoolS debugFlag, StringS plotTag="_plot")
    {
        FloatS1D refEnvelope, outEnvelope;
        VSA.Math.Envelope(reference, refEnvelope);
        VSA.Math.Envelope(signal, outEnvelope);
        FloatS1D magError = outEnvelope/refEnvelope;
        
        std::vector<int> amToAm = SortByReferenceEnv(reference, -20.0);
    
        std::vector<double> yvalues;
        std::vector<double> xvalues;
        
        for (int i=0; i < amToAm.size(); ++i){
            xvalues.push_back(double(refEnvelope[amToAm[i]]));
            yvalues.push_back(double(magError[amToAm[i]]));
        }
        
        std::vector<double> coeff(polyOrder);
        VSA.Math.PolyFit(yvalues, xvalues, polyOrder, coeff);
        
        if(debugFlag){
        
            FloatS1D bestFit(1000);
            
            auto getCorrection = [&coeff](FloatS x){
                    FloatS polynomial(0.0);
                    for(int i = 0; i < coeff.size(); ++i){
                        polynomial = polynomial + coeff[i]*MATH.Pow(x, i);
                    }
                    return polynomial;
                };
        
            for(int i = 0; i < 1000; ++i){
                FloatS x = i/1000.0;
                bestFit[i] =  getCorrection(x);
            }
            
            VSAPlotter::PLOT.BasicLine("Best Fit Mag"+plotTag, "Mag fit", "tag", bestFit);
    
            FloatS1D xyseries;
            FloatS1D magIn(xvalues.size());
            FloatS1D magErr(xvalues.size());
            for(int i = 0; i < xvalues.size(); ++i){
                magIn[i] = xvalues[i];
                magErr[i] = yvalues[i];
            }
            VSA.Math.InterleaveComplex(magIn, magErr, xyseries);
            VSAPlotter::PLOT.BasicXY("amtoam", "amam"+plotTag, "Am/Am",  xyseries);
        }
        
        return coeff;
    }
    
        std::vector<double> GetPhaseCorrectionFactors(FloatS1D &signal, FloatS1D &reference, IntS polyOrder, BoolS debugFlag)
    {
        std::vector<int> amToPm = SortByReferenceEnv(reference, -30.0);
    
        FloatS1D polar = CONV.CartesianToPolar(signal);
        FloatS1D polarRef = CONV.CartesianToPolar(reference);
        //FloatS1D difference = polarRef - polar;
        FloatS1D phaseError(polar.GetSize()/2);
    //    VP.Pick(difference, 1, 2, phaseError, 0, 1, phaseError.GetSize());
        
    
        FloatS1D difference(polar.GetSize()/2);
        FloatS1D phase(polar.GetSize()/2), phaseRef(polar.GetSize()/2);
        
        VP.Pick(polar, 1, 2, phase, 0, 1, phase.GetSize());
        VP.Pick(polarRef, 1, 2, phaseRef, 0, 1, phaseRef.GetSize());
    difference = phaseRef - phase;
        for(int i=0; i< difference.GetSize(); ++i){
            if(MATH.Abs(difference[i]) > 180){
                if(phaseRef[i] > 0)
                    difference[i] = phaseRef[i] - 360 - phase[i];
                else
                    difference[i] = phaseRef[i] + 360 - phase[i];
            }
       }
        
        FloatS1D refEnvelope;
        VSA.Math.Envelope(reference, refEnvelope);
        
        std::vector<double> yvalues;
        std::vector<double> xvalues;
        
        for (int i=0; i < amToPm.size(); ++i){
            xvalues.push_back(double(refEnvelope[amToPm[i]]));
            yvalues.push_back(double(difference[amToPm[i]]));
        }
        
        std::vector<double> coeff(polyOrder);
        VSA.Math.PolyFit(yvalues, xvalues, polyOrder, coeff);
        
        if(debugFlag){
        
            FloatS1D bestFit(amToPm.size());
            
            auto getCorrection = [&coeff](FloatS x){
                    FloatS polynomial(0.0);
                    for(int i = 0; i < coeff.size(); ++i){
                        polynomial = polynomial + coeff[i]*MATH.Pow(x, i);
                    }
                    return polynomial;
                };
        
            for(int i = 0; i < amToPm.size(); ++i){
                FloatS x = xvalues[i];
                bestFit[i] =  getCorrection(x);
            }
            
            VSAPlotter::PLOT.BasicLine("Best Fit Phase", "Phase fit", "tag", bestFit);
    
            FloatS1D xyseries;
            FloatS1D magIn(xvalues.size());
            FloatS1D phaseErr(xvalues.size());
            for(int i = 0; i < xvalues.size(); ++i){
                magIn[i] = xvalues[i];
                phaseErr[i] = yvalues[i];
            }
            VSA.Math.InterleaveComplex(magIn, phaseErr, xyseries);
            VSAPlotter::PLOT.BasicXY("amtopm", "ampm", "am/pm", xyseries);
    
        }
        
        return coeff;
    }


    void ComputeDpdCoefficients(const FloatM1D &refCapture, 
                                    const FloatM1D &distortedCapture, 
                                    FloatS sampleRate,
                                    int amToAmPoly,
                                    std::vector<double> &amToAm,
                                    int amToPmPoly,
                                    std::vector<double> &amToPm,
                                    BoolS debugFlag)
    {
        FloatM1D inputCapture = refCapture;
        FloatM1D outputCapture = distortedCapture;
        
        if(inputCapture.GetSize() != outputCapture.GetSize()){
            std::cout << "WARNING: Captures must be the same size. Resizing distorted capture to match refCapture" << std::endl; 
            
            outputCapture.Resize(inputCapture.GetSize());
        }
        
        VSA.Math.NormalizeToRss(inputCapture);
        FloatM1D inputEnvelope;
        VSA.Math.Envelope(inputCapture, inputEnvelope);
        FloatM averageInput = MATH.Average(inputEnvelope);
        
        
        FloatM1D outputEnvelope;
        VSA.Math.Envelope(outputCapture, outputEnvelope);
        FloatM averageOutput = MATH.Average(outputEnvelope);
        FloatM outputGain = averageOutput/averageInput;

        outputCapture = outputCapture/outputGain;
        
        SignalInfo refInfo;
        FloatM1D refI, refQ;
        VSA.Math.DeInterleaveComplex(inputCapture, refI, refQ);
        refInfo.CalculateSignalParams(refI, refQ, sampleRate, "dpdwavename");
        
        CAL_ALGORITHM::DpdAlignSignal(outputCapture, inputCapture, refInfo.SampleRate(), refInfo.OccupiedBandwidth());
        
        
        FloatS1D sig = outputCapture[*ActiveSites.Begin()];
        FloatS1D ref = inputCapture[*ActiveSites.Begin()];

        amToAm = GetMagCorrectionFactors(sig, ref, amToAmPoly, debugFlag);
        amToPm = GetPhaseCorrectionFactors(sig, ref, amToPmPoly, debugFlag);
    }
    
    
    
    FloatS ApplyPredistortion(FloatM1D &iArray, FloatM1D &qArray, std::vector<double> &amToAm, std::vector<double> &amToPm, BoolS applyMagCorrection, BoolS applyPhaseCorrection)
    {
        FloatM1D env;
        VSA.Math.Envelope(iArray, qArray, env);
        auto idealMag = MATH.Max(env);
    
        if(applyMagCorrection){
            
            auto getCorrection = [&amToAm](FloatM x){
                FloatM polynomial(0.0);
                for(int i = 0; i < amToAm.size(); ++i){
                    polynomial = polynomial + amToAm[i]*MATH.Pow(x, FloatM(i));
                }
                auto correction = 1/polynomial;
                return correction;
            };

        
            FloatM1D correction(env.GetSize());
            for(int i = 0 ; i < env.GetSize(); ++i){
                FloatM x = env[i];
                correction.SetValue(i, getCorrection(env[i]));
                FloatM newI = iArray[i]*correction[i];
                FloatM newQ = qArray[i]*correction[i];
                iArray.SetValue(i, newI);
                qArray.SetValue(i, newQ);
                
            }
        }
        
        if(applyPhaseCorrection){
            
            auto getCorrection = [&amToPm](FloatM x){
                FloatM polynomial(0.0);
                for(int i = 0; i < amToPm.size(); ++i){
                    polynomial = polynomial + amToPm[i]*MATH.Pow(x, FloatM(i));
                }
                auto correction = polynomial;
                return correction;
            };
            
            
            FloatM1D waveform;
            VSA.Math.InterleaveComplex(iArray, qArray, waveform);
            FloatM1D polar = CONV.CartesianToPolar(waveform);
            FloatM1D phase(polar.GetSize()/2);
            VP.Pick(polar, 1, 2, phase, 0, 1, phase.GetSize());
            
            for(int i = 0; i < phase.GetSize(); ++i){

                FloatM newPhase = phase[i] + getCorrection(env[i]);
                phase.SetValue(i, newPhase);
            }
            
            VP.Pick(phase, 0, 1, polar, 1, 2, phase.GetSize());
            FloatM1D shifted = CONV.PolarToCartesian(polar);
            VSA.Math.DeInterleaveComplex(shifted, iArray, qArray);

        }
        
        FloatM1D predistEnv;
        VSA.Math.Envelope(iArray, qArray, predistEnv);
        auto predistMag = MATH.Max(predistEnv);
        auto predistortionGain = CONV.MagRatioTodB(predistMag/idealMag);
        return predistortionGain[*ActiveSites.Begin()];
    }
    
   DpdInfo MemoryPolynomialFit(const FloatM1D &reference, const FloatM1D &capture, const FloatS sampleRate, const int trainingLength, const int degree, const int memorylength, const int crossTermDegree, const int crossTermMemory, const FloatS alignmentBandwidth, const int offsetSamples)
   {
   
        FloatM1D inputCapture = reference;
        FloatM1D outputCapture = capture;
        
        
        
        if(inputCapture.GetSize() != outputCapture.GetSize()){
            std::cout << "WARNING: Captures must be the same size. Resizing distorted capture to match refCapture" << std::endl; 
            
            outputCapture.Resize(inputCapture.GetSize());
        }
        
        VSA.Math.NormalizeToRss(inputCapture);
        FloatM1D inputEnvelope;
        VSA.Math.Envelope(inputCapture, inputEnvelope);
        FloatM averageInput = MATH.Average(inputEnvelope);
        
        
        FloatM1D outputEnvelope;
        VSA.Math.Envelope(outputCapture, outputEnvelope);
        FloatM averageOutput = MATH.Average(outputEnvelope);
        FloatM outputGain = averageOutput/averageInput;

        outputCapture = outputCapture/outputGain;
        
        double bandwidth = alignmentBandwidth;
        if(!(alignmentBandwidth > 0.0)){
            SignalInfo refInfo;
            FloatM1D refI, refQ;
            VSA.Math.DeInterleaveComplex(inputCapture, refI, refQ);
            refInfo.CalculateSignalParams(refI, refQ, sampleRate, "dpdwavename");
            bandwidth = refInfo.OccupiedBandwidth();
        }
        
        CAL_ALGORITHM::DpdAlignSignal(outputCapture, inputCapture, sampleRate, bandwidth);

        FloatS1D sig = outputCapture[*ActiveSites.Begin()];
        FloatS1D ref = inputCapture[*ActiveSites.Begin()];
        
        vectComplex xvals;
        for(int i = 0; i < ref.GetSize(); i = i+2){

            xvals.push_back({ref[i], ref[i+1]});
        }
        
        vectComplex yvals;
        for(int i = 0; i < sig.GetSize(); i = i+2){

            yvals.push_back({sig[i], sig[i+1]});
        }
        return MemoryPolynomialFit(xvals, yvals, trainingLength, degree, memorylength, crossTermDegree, crossTermMemory, offsetSamples);
   }
   
   
   
   void ApplyMemoryPredistortion(FloatM1D &iArray, FloatM1D &qArray, DpdInfo &settings)
   {
        FloatS1DRef refI = iArray[*ActiveSites.Begin()];
        FloatS1DRef refQ = qArray[*ActiveSites.Begin()];
        vectComplex xvals;
        for(int i = 0; i < refI.GetSize(); ++i){
            xvals.push_back({refI[i], refQ[i]});
        }
        
        DpdApplyPredistortion(xvals, settings);
        
        for(int i = 0; i < xvals.size(); ++i){
            iArray.SetValue(i, real(xvals[i])); 
            qArray.SetValue(i, imag(xvals[i])); 
        }
   }
  
  
   
   };
  
  };
