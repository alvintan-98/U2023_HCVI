#include "CalAlgo.h"

#include "FftwImpl.h"

#include <algorithm>
#include <iomanip>
#include <limits>
#include <iostream>
#include <numeric>


#ifdef TD_CORRECT_DEBUG
    #include <Unison.h>
    #include <UTL_ModDemod.h>
#endif

namespace UTL {
    namespace APPS {

namespace CAL_ALGORITHM
{
    auto Vectorize = [](const_complex_span in){ 
                complex_vec out;
                for(int i =0; i < in.size(); ++i)
                    out.push_back(in[i]);
                return out;
            };

    void CalcTimeDomainError(complex_span capture, complex_span reference, complex_span errorWave, double sampleRate, double occupiedBandwidth, double centroidFreq)
    {       
            if(capture.size() != reference.size()){
                std::cout << "TimeDomainErrorCalc::Error capture and reference must be the same length" << std::endl;
                return;
            }
            AlignSignalToReference(reference, capture);
            
#ifdef TD_CORRECT_DEBUG        
            VSAPlotter::PLOT.BasicLine("Align", "tdalign", "ref", Vectorize(reference));
            VSAPlotter::PLOT.BasicLine("Align", "tdalign", "cap", Vectorize(capture));
#endif

            auto phaseDiff = GetPhaseDifference(reference, capture);
            FftShift(phaseDiff);
            
            
            double binResolution = sampleRate/(reference.size());
            double bandwidth = occupiedBandwidth;
            double centroid = centroidFreq;
            int halfIntegBins = (bandwidth/2)/binResolution;

         
            int offsBin =  (reference.size()/2)+(centroid/binResolution) ;

            int binStart = offsBin-halfIntegBins;
            int binStop = offsBin+halfIntegBins;
         
            ZeroOuterFrequencyBins(phaseDiff, binStart, binStop);
            PhaseUnwrapWithLocalAverage(phaseDiff, binStop, binStart, false);
            
            for(auto &phase : phaseDiff) { phase *= -1.0; } //???
            
#ifdef TD_CORRECT_DEBUG
         VSAPlotter::PLOT.BasicLine("Phase diff", "diff", "cap", phaseDiff);
#endif

            std::vector<double> capturePower = GetSpectrumPowerNormalized(reference);
            
#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("weights ramp", "diff", "cap", capturePower);
#endif

            std::vector<double> phaseRamp = GetBestFitPhaseLine(phaseDiff, capturePower);
            FftShift(phaseRamp);

#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("Phase ramp", "diff", "cap", phaseRamp);
#endif
            complex_vec timeCorrection = GetPhaseCorrection(capture, phaseRamp);
            
            NormalizePower(reference, timeCorrection);
#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("time correction", "diff", "cap", timeCorrection);
#endif

            for(int i = 0; i < reference.size(); ++i){
                errorWave[i] = (reference[i] - timeCorrection[i]);
            }
            
            if(errorWave.size() - binStop > 500 && binStart > 500)
                ZeroOuterBins(errorWave, binStart - 500, binStop + 500);
            
    }
    
    void CalcTimeDomainError(SignalRef &capture, SignalRef &reference, complex_span errorWave, double sampleRate, double occupiedBandwidth, double centroidFreq)
    {       
            if(capture.size() != reference.size()){
                std::cout << "TimeDomainErrorCalc::Error capture and reference must be the same length" << std::endl;
                return;
            }
            AlignSignalToReference(reference, capture);
            
#ifdef TD_CORRECT_DEBUG        
            VSAPlotter::PLOT.BasicLine("Align", "tdalign", "ref", Vectorize(reference.GetConstTimeDomain()));
            VSAPlotter::PLOT.BasicLine("Align", "tdalign", "cap", Vectorize(capture.GetConstTimeDomain()));
#endif
            auto phaseDiff = GetPhaseDifference(reference, capture);
            FftShift(phaseDiff);
            
            double binResolution = sampleRate/(reference.size());
            double bandwidth = occupiedBandwidth;
            double centroid = centroidFreq;
            int halfIntegBins = (bandwidth/2)/binResolution;

         
            int offsBin =  (reference.size()/2)+(centroid/binResolution) ;

            int binStart = offsBin-halfIntegBins;
            int binStop = offsBin+halfIntegBins;
#ifdef TD_CORRECT_DEBUG
         std::cout<< "OffsBin = " << offsBin<< " binStart=" << binStart<< " binStop= "<< binStop <<std::endl;
         std::cout<< "halfIntegBins = " << halfIntegBins << " centroid=" << centroid <<std::endl;
         std::cout<< "occupied BW: " <<  bandwidth << std::endl;
         
#endif
         
            ZeroOuterFrequencyBins(phaseDiff, binStart, binStop);
            PhaseUnwrapWithLocalAverage(phaseDiff, binStop, binStart, false);

#ifdef TD_CORRECT_DEBUG
         VSAPlotter::PLOT.BasicLine("Phase diff before -1 rot", "diff", "cap", phaseDiff);


            int numberPosValues = 0;
            for (int i = binStart; i < binStop; i++ )
            {
                numberPosValues += ( phaseDiff[i] > 0 ? 1 : -1);
            }
        
            std::cout<< "Number of positive values: " << numberPosValues << std::endl;
#endif

                for(auto &phase : phaseDiff) { phase *= -1.0; } //???
            
#ifdef TD_CORRECT_DEBUG
         VSAPlotter::PLOT.BasicLine("Phase diff", "diff", "cap", phaseDiff);
#endif
         
            std::vector<double> capturePower = GetSpectrumPowerNormalized(reference);
            std::vector<double> phaseRamp = GetBestFitPhaseLine(phaseDiff, capturePower);
            FftShift(phaseRamp);
            
#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("Spec Norm", "specNorm", "specN", capturePower);
            VSAPlotter::PLOT.BasicLine("Phase ramp", "diff", "cap", phaseRamp);
#endif
            GetPhaseCorrection(capture, phaseRamp);
            
            NormalizePower(reference, capture);
#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("time correction", "diff", "cap", Vectorize(capture.GetConstTimeDomain()));
#endif
            
            auto captureTime = capture.GetConstTimeDomain();
            auto referenceTime = reference.GetConstTimeDomain();
            for(int i = 0; i < reference.size(); ++i){
                errorWave[i] = (referenceTime[i] - captureTime[i]);
            }
            
            if(errorWave.size() - binStop > 500 && binStart > 500)
            {
                // std::cout<< "We are zerroing out bins ! " <<std::endl;
                ZeroOuterBins(errorWave, binStart - 500, binStop + 500);
            }
#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("error", "diff", "cap", Vectorize(errorWave));
#endif                                
    
    }
    
    void DpdSignalAlignment(SignalRef &capture, SignalRef &reference, double sampleRate, double occupiedBandwidth, double centroidFreq)
    {       
            AlignSignalToReference(reference, capture);
            
#ifdef TD_CORRECT_DEBUG        
            VSAPlotter::PLOT.BasicLine("Align", "tdalign", "ref", Vectorize(reference.GetConstTimeDomain()));
            VSAPlotter::PLOT.BasicLine("Align", "tdalign", "cap", Vectorize(capture.GetConstTimeDomain()));
#endif
            auto phaseDiff = GetPhaseDifference(reference, capture);
            FftShift(phaseDiff);
            
            
            
            double binResolution = sampleRate/(reference.size());
            double bandwidth = occupiedBandwidth;
            double centroid = centroidFreq;
            int halfIntegBins = (bandwidth/2)/binResolution;
         
            int offsBin =  (reference.size()/2)+(centroid/binResolution) ;

            int binStart = offsBin-halfIntegBins;
            int binStop = offsBin+halfIntegBins;

            ZeroOuterFrequencyBins(phaseDiff, binStart, binStop);
            PhaseUnwrapWithLocalAverage(phaseDiff, binStop, binStart, false);
            
            for(auto &phase : phaseDiff) { phase *= -1.0; } //???
            
#ifdef TD_CORRECT_DEBUG
         VSAPlotter::PLOT.BasicLine("Phase diff", "diff", "cap", phaseDiff);
#endif
         
            std::vector<double> capturePower = GetSpectrumPowerNormalized(reference);
            std::vector<double> phaseRamp = GetBestFitPhaseLine(phaseDiff, capturePower);

#ifdef TD_CORRECT_DEBUG
            VSAPlotter::PLOT.BasicLine("Phase diff", "diff", "ramp", phaseRamp);
//            std::vector<double> power = PowerFFT(capture.GetConstTimeDomain());
//            FftShift(power);
//            VSAPlotter::PLOT.BasicLine("Phase ramp", "diff", "cap", power);
#endif
            FftShift(phaseRamp);
            GetPhaseCorrection(capture, phaseRamp);
            
            
            capture.GetConstTimeDomain();
    }
    
    complex_vec FFT(const_complex_span input)
    {
        complex_vec freqDomain(input.size());
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &freqDomain[0], input.size());
        return freqDomain;

    }

    void FFT(const_complex_span input,  complex_span output)
    {
        wFft fourierTrans;
        fourierTrans.ScaledFft(&input[0], &output[0], input.size());
    }
    
    std::vector<double> PowerFFT(const_complex_span input)
    {
        wFft fourierTransform;
        complex_vec output(input.size());
        fourierTransform.ScaledFft(&input[0], &output[0], input.size());
        std::vector<double> power;
        power.reserve(output.size());
        for(auto &sample : output){
            power.emplace_back(std::norm(sample));
        }
        return power;
    }
    
    complex_vec IFFT(const_complex_span input)
    {
        complex_vec output(input.size());
        wFft invFourierTrans;
        invFourierTrans.InverseFft(&input[0], &output[0], input.size());
        return output;
    }

    void IFFT(const_complex_span input, complex_span output)
    {
        wFft invFourierTrans;
        invFourierTrans.InverseFft(&input[0], &output[0], input.size());
    }
    
    double AvgSegment ( std::vector<double> &inAry , int indexStart , int indexStop )
    {
        double avgVal;
        int i;
        avgVal = 0.0;
        for ( i = indexStart ; i < indexStop ; ++i )
            avgVal += inAry [ i ];
        avgVal /= ( 1 + indexStop - indexStart );
        return ( avgVal );
    }
    
    void PhaseUnwrapWithLocalAverage(std::vector<double> &phase, int activeHi, int activeLow, bool degrees)
    {
        double locAvg;
        double phaseOffset;
        double halfRotation;
        double fullRotation;
        if(degrees){
            halfRotation = 180.0;
            fullRotation = 360.0;
        }
        else{
            halfRotation = M_PI;
            fullRotation = 2*M_PI;
        }

        int i = 0;
        phaseOffset = 0.0;
        for ( i = activeLow  ; i < activeHi  ; ++i )
            {
            if ( phase [i + 1 ] + phaseOffset <  phase [ i ] - halfRotation )
                phaseOffset += fullRotation;
            else if ( phase [ i + 1 ] + phaseOffset >  phase [ i ] + halfRotation )
                phaseOffset -= fullRotation;
            phase [i + 1 ] += phaseOffset;
            }
       


        phaseOffset = 0.0;
        i =  activeLow +101;
        locAvg = AvgSegment ( phase , i - 100 , i-1 );
        for ( i =  activeLow +101  ; i <= activeHi  ; ++i )
            {
            locAvg += ( phase [ i - 1 ] - phase [ i - 100 ] ) / 100;
            if ( phase [ i ] - locAvg + phaseOffset < - halfRotation )
                phaseOffset += fullRotation;
            else if ( phase [ i ] - locAvg + phaseOffset > halfRotation )
                phaseOffset -= fullRotation;
            phase [ i ] += phaseOffset;
            }
        phaseOffset = 0.0;
        i =  activeHi - 101;
        locAvg = AvgSegment ( phase , i+1 , i + 100 );
        for ( i = activeHi - 101 ; activeLow < i  ; --i )
            {
            locAvg += ( phase [ i+1 ] - phase [ 100 + i ] ) / 100;
            if ( phase [i  ] - locAvg  + phaseOffset < - halfRotation )
                phaseOffset += fullRotation;
            else if ( phase [ i ] - locAvg + phaseOffset > halfRotation )
                phaseOffset -= fullRotation;
            phase [ i ] += phaseOffset;
            }
        phase [ 0 ] = locAvg;

    }


    void Least_squares_fit_weighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset)
    {
        size_t nelements = y_values.size();
        if(nelements!=x_values.size())
        {
            fprintf(stderr, "LSFW->nelements not equal to xvalues size\n");
            return;
        }
        double D;

        double sum_x_squared = 0.0;
        double sum_x = 0.0;
        double sum_xy = 0.0;
        double sum_y = 0.0;
        double sum_w = 0.0;
        for(size_t i = 0; i<nelements; i++)
        {

            sum_x += ((double)x_values[i] * weights[i]);
            sum_y  += ((double)y_values[i] * weights[i]);
            sum_xy += ( (double)(x_values[i]*y_values[i]*weights[i]));
            sum_x_squared += ((double)(x_values[i]*x_values[i]*weights[i]));
            sum_w+=weights[i];
        }


        D   =  (double)(sum_w)*sum_x_squared - sum_x * sum_x;

        gain  = ((double)(sum_w)*sum_xy - sum_x * sum_y ) /D;
        offset = (sum_y * sum_x_squared - sum_x * sum_xy) /D;

    //printf("GO = %f	%f\n", gain, offset);
    }


    std::vector<double> CorrelateComplex(const_complex_span pattern, const_complex_span search)
    {
        auto inputSpec = FFT(pattern);
        auto searchSpec = FFT(search);
        
        complex_vec correlation(pattern.size());
        std::transform(searchSpec.begin(), searchSpec.end(), inputSpec.begin(), correlation.begin(), [](std::complex<double> &arg1, std::complex<double> &arg2){
            return arg1*std::conj(arg2);
            });
        
        auto corrArray = IFFT(correlation);
        std::vector<double> output(corrArray.size());
        std::transform(corrArray.begin(), corrArray.end(), output.begin(), [](std::complex<double> &arg1){ return sqrt(std::norm(arg1)); });
        return output;
    }
    
    std::vector<double> CorrelateComplex(SignalRef &pattern, SignalRef &search)
    {
        auto inputSpec = pattern.GetConstFreqDomain();
        auto searchSpec = search.GetConstFreqDomain();
        
        complex_vec correlation(pattern.size());
        std::transform(searchSpec.begin(), searchSpec.end(), inputSpec.begin(), correlation.begin(), [](const std::complex<double> &arg1, const std::complex<double> &arg2){
            return arg1*std::conj(arg2);
            });
        
        auto corrArray = IFFT(correlation);
        std::vector<double> output(corrArray.size());
        std::transform(corrArray.begin(), corrArray.end(), output.begin(), [](std::complex<double> &arg1){ return sqrt(std::norm(arg1)); });
        return output;
    }
    
    double LocateInterpolatedPeak(const double_span searchData)
    {
        auto maxIter = std::max_element(searchData.begin(), searchData.end());
        auto peakSampleLocation = std::distance(searchData.begin(), maxIter);
        auto magAtPeak = searchData[peakSampleLocation];
        
        //catching wrap around cases
        double magAtPeakMinusOne = (peakSampleLocation == 0 ? searchData[searchData.size()-1] : searchData[peakSampleLocation -1]);  
        double magAtPeakPlusOne = (peakSampleLocation == searchData.size()-1 ? 0 : searchData[peakSampleLocation + 1]);
        
        auto peakAdjustment = (magAtPeakPlusOne - magAtPeakMinusOne) / (2 * (2 * magAtPeak - magAtPeakPlusOne - magAtPeakMinusOne));
        double peakLocation = peakSampleLocation + peakAdjustment;
        
        //again need to adjust if it should wrap around
        if(peakLocation < 0)
            peakLocation = searchData.size()-1 + peakLocation;
        
        if(peakLocation > searchData.size()-1)
            peakLocation = peakLocation - searchData.size()-1;

        return peakLocation;
    }
    

    std::vector<double> GetPhaseDifference(complex_span reference, complex_span capture)
    {
        complex_vec refSpec = FFT(reference);
        complex_vec capSpec = FFT(capture);   

        std::vector<double> phaseDiff(reference.size());
        std::transform( capSpec.begin(), 
                        capSpec.end(), 
                        refSpec.begin(), 
                        phaseDiff.begin(), 
                        [](std::complex<double> &arg1, std::complex<double> &arg2){
                                return std::arg(arg1/arg2);
                            });
        
        return phaseDiff;
    }
    
    std::vector<double> GetPhaseDifference(SignalRef &reference, SignalRef &capture)
    {
        auto refSpec = reference.GetConstFreqDomain();
        auto capSpec = capture.GetConstFreqDomain();    

        std::vector<double> phaseDiff(reference.size());
        std::transform( capSpec.begin(), 
                        capSpec.end(), 
                        refSpec.begin(), 
                        phaseDiff.begin(), 
                        [](const std::complex<double> &arg1, const std::complex<double> &arg2){
                                return std::arg(arg1/arg2);
                            });
        
        return phaseDiff;
    }
    
    std::vector<double> GetSpectrumPowerNormalized(complex_span inputTimeArray)
    {
     
        std::vector<double> power = PowerFFT(inputTimeArray);
        
        FftShift(power);
        
        auto maxElement = std::max_element(power.begin(), power.end());
        auto maxPower = *maxElement;
        
        for(auto &element : power){
            element /= maxPower; //normalize
        }
        return power;
    }
    
    std::vector<double> GetSpectrumPowerNormalized(SignalRef &input)
    {
        std::vector<double> power = PowerFFT(input.GetConstTimeDomain());
        FftShift(power);
        
        auto maxElement = std::max_element(power.begin(), power.end());
        auto maxPower = *maxElement;
        
        for(auto &element : power){
            element /= maxPower; //normalize
        }
        
        return power;
    }
    
    std::vector<double> GetBestFitPhaseLine(std::vector<double> &phaseErr, std::vector<double> &powers)
    {
        double gain, offset;
        std::vector<double> pvals(phaseErr.size());
        std::vector<double> rampy(phaseErr.size());
        std::vector<double> weights(phaseErr.size());
        for(size_t i = 0;i<pvals.size();i++)
        {   
            pvals[i] = phaseErr[i]*180.0/M_PI;
            rampy[i] = i;
            // building the weight array 
            if(pvals[i] == 0.0)weights[i] = 0.0;
            else
            { weights[i] = 1;
               if(powers[i] < 0.000125) // guessing the noise floor to be around 0.000125
                    weights[i] = 0;
            
            }
        }

      Least_squares_fit_weighted(pvals,rampy, weights,  gain,  offset);

      std::vector<double> rampit(phaseErr.size());
       for(size_t i = 0;i<pvals.size();i++)
        {  
            rampit[i] = (rampy[i]*gain+offset)*M_PI/180.0;
        }
        
        return rampit;
    }// end GetBestFitPhaseLine
    
    void FftShift(complex_span input)
    {
        std::rotate(input.begin(), input.begin()+input.size()/2, input.end());
    }
    
    void FftShift(std::vector<double> &input)
    {
        std::rotate(input.begin(), input.begin()+input.size()/2, input.end());
    }
    
    complex_vec GetPhaseCorrection(complex_span timeDomain, std::vector<double> &phases)
    {
    
        complex_vec spectrum = FFT(timeDomain);
        complex_vec correction(spectrum.size());

        std::transform( spectrum.begin(), 
                        spectrum.end(), 
                        phases.begin(), 
                        correction.begin(), 
                        [](std::complex<double> &arg1, double arg2){
                            return arg1*std::complex<double>{cos(arg2), sin(arg2)};
                        });

        complex_vec timeCorrection = IFFT(correction);
        return timeCorrection;
    }
    
    void GetPhaseCorrection(SignalRef &timeDomain, std::vector<double> &phases)
    {
    
        auto spectrum = timeDomain.GetFreqDomain();
        //complex_vec correction(spectrum.size());

        std::transform( spectrum.begin(), 
                        spectrum.end(), 
                        phases.begin(), 
                        spectrum.begin(), 
                        [](const std::complex<double> &arg1, double arg2){
                            return arg1*std::complex<double>{cos(arg2), sin(arg2)};
                        });

//        complex_vec timeCorrection = IFFT(correction);
//        return timeCorrection;
    }
    
    void NormalizePower(complex_span reference, complex_span capture)
    {
        auto refSum = std::accumulate(reference.begin(), reference.end(), 0.0, [](double sum, std::complex<double> &arg) { return sum + sqrt(std::norm(arg)); });
        auto refAvg = refSum/reference.size();
        
        auto capSum = std::accumulate(capture.begin(), capture.end(), 0.0, [](double sum, std::complex<double> &arg) { return sum + sqrt(std::norm(arg)); });
        auto capAvg = capSum/capture.size();
        
        auto gain = refAvg/capAvg;
        for(auto &sample : capture){
            sample *=gain;
        }
    }
    
    void NormalizePower(SignalRef &reference, SignalRef &capture)
    {
        auto refTime = reference.GetConstTimeDomain();
        auto refSum = std::accumulate(refTime.begin(), refTime.end(), 0.0, [](double sum, const std::complex<double> &arg) { return sum + sqrt(std::norm(arg)); });
        auto refAvg = refSum/reference.size();
        
        auto capTime = capture.GetTimeDomain();
        auto capSum = std::accumulate(capTime.begin(), capTime.end(), 0.0, [](double sum, std::complex<double> &arg) { return sum + sqrt(std::norm(arg)); });
        auto capAvg = capSum/capture.size();
        
        auto gain = refAvg/capAvg;
        for(auto &sample : capTime){
            sample *=gain;
        }
    }
    
    void FractionalSampleAlignment(double delay, complex_span input)
    {   
        double slope = (delay * 2*M_PI) / input.size();
        double offset = -(delay * 2 * M_PI)/2;
        
        auto ramp = [&slope, &offset](int i){
            return slope*i+offset;
        };
        
        complex_vec phaseRamp;
        phaseRamp.reserve(input.size());
        
        for(int i = 0; i < input.size(); ++i){
            phaseRamp.emplace_back(std::complex<double>{
                cos(ramp(i)), 
                sin(ramp(i))
            });
        }

        auto freqArray = FFT(input);
        
        auto dc_nyq = freqArray[0];
        std::rotate(phaseRamp.begin(), phaseRamp.begin()+phaseRamp.size()/2, phaseRamp.end());
        
        std::transform(freqArray.begin(), 
                        freqArray.end(), 
                        phaseRamp.begin(),  
                        freqArray.begin(), 
                        [](std::complex<double> arg1, std::complex<double> arg2) { return arg1*arg2; });
                    
        freqArray[0] = dc_nyq;
         IFFT(freqArray, input);
    }
    
    void FractionalSampleAlignment(double delay, SignalRef &input)
    {   
        double slope = (delay * 2*M_PI) / input.size();
        double offset = -(delay * 2 * M_PI)/2;
        
        auto ramp = [&slope, &offset](int i){
            return slope*i+offset;
        };
        
        complex_vec phaseRamp;
        phaseRamp.reserve(input.size());
        
        for(int i = 0; i < input.size(); ++i){
            phaseRamp.emplace_back(std::complex<double>{
                cos(ramp(i)), 
                sin(ramp(i))
            });
        }

        auto freqArray = input.GetFreqDomain();
        
        auto dc_nyq = freqArray[0];
        std::rotate(phaseRamp.begin(), phaseRamp.begin()+phaseRamp.size()/2, phaseRamp.end());
        
        std::transform(freqArray.begin(), 
                        freqArray.end(), 
                        phaseRamp.begin(),  
                        freqArray.begin(), 
                        [](std::complex<double> arg1, std::complex<double> arg2) { return arg1*arg2; });
                    
        freqArray[0] = dc_nyq;
    }
    
    void IntegerSampleAlignment(int delay, complex_span input)
    {
        if(delay > input.size()-1){
            std::cout << "SampleAlignment::Error delay exceeds input size " << std::endl;
            return;
        }
        std::rotate(input.begin(), input.begin()+delay, input.end());
    }
    
    void IntegerSampleAlignment(int delay, SignalRef &input)
    {
        if(delay > input.size()-1){
            std::cout << "SampleAlignment::Error delay exceeds input size " << std::endl;
            return;
        }
        auto timeDomain = input.GetTimeDomain();
        std::rotate(timeDomain.begin(), timeDomain.begin()+delay, timeDomain.end());
    }
    
    void SampleAlignment(double delay, complex_span input, bool alignFractional)
    {
        if(delay < 0 ){
            std::cout << "function doesn't support negative delay" << std::endl;
            return;
        }
            
        auto roundedDelay = floor(delay);
        auto sampleDelay = static_cast<int>(roundedDelay);
        auto fractionalDelay = delay - sampleDelay;
        
        if(sampleDelay != 0)
            IntegerSampleAlignment(sampleDelay, input);

        if((fractionalDelay != 0.0) && alignFractional)
            FractionalSampleAlignment(fractionalDelay, input);
    }
    
    void SampleAlignment(double delay, SignalRef &input, bool alignFractional)
    {
        if(delay < 0 ){
            std::cout << "function doesn't support negative delay" << std::endl;
            return;
        }
            
        auto roundedDelay = floor(delay);
        auto sampleDelay = static_cast<int>(roundedDelay);
        auto fractionalDelay = delay - sampleDelay;
        
        if(sampleDelay != 0)
            IntegerSampleAlignment(sampleDelay, input);

        if((fractionalDelay != 0.0) && alignFractional)
            FractionalSampleAlignment(fractionalDelay, input);

// printf("    roundedDelay %f fractionalDelay %f\n", roundedDelay, fractionalDelay);
    }
    
    void AlignSignalToReference(const_complex_span reference, complex_span signal)
    {
        auto corrArray = CorrelateComplex(reference, signal);
        auto signalLoc = LocateInterpolatedPeak(corrArray);

        SampleAlignment(signalLoc, signal, true);
    }
    
    void AlignSignalToReference(SignalRef &reference, SignalRef &signal)
    {
        auto corrArray = CorrelateComplex(reference, signal);
        auto signalLoc = LocateInterpolatedPeak(corrArray);

        SampleAlignment(signalLoc, signal, true);
    }
    
    void ZeroOuterFrequencyBins(double_span inputSpectrum, int startBinKeep, int stopBinKeep)
    {
        for(int bin = 0; bin < startBinKeep; ++bin){
            inputSpectrum[bin] = 0;
        }
        
        for(int bin = stopBinKeep; bin < inputSpectrum.size(); ++bin){
            inputSpectrum[bin] = 0;
        }
    }
    
    void ZeroOuterFrequencyBins(complex_span inputSpectrum, int startBinKeep, int stopBinKeep)
    {
        for(int bin = 0; bin < startBinKeep; ++bin){
            inputSpectrum[bin] = 0;
        }
        
        for(int bin = stopBinKeep; bin < inputSpectrum.size(); ++bin){
            inputSpectrum[bin] = 0;
        }
    }
    
    void ZeroOuterBins(complex_span inputTimeDomain, int startBinKeep, int stopBinKeep)
    {
       complex_vec spectrum = FFT(inputTimeDomain);
       FftShift(spectrum);
       ZeroOuterFrequencyBins(spectrum, startBinKeep, stopBinKeep);
       FftShift(spectrum);
       IFFT(spectrum, inputTimeDomain);
    }
    
    void ZeroOuterBins(SignalRef &inputSignal, int startBinKeep, int stopBinKeep)
    {
        complex_span spectrum = inputSignal.GetFreqDomain();
        FftShift(spectrum);
        ZeroOuterFrequencyBins(spectrum, startBinKeep, stopBinKeep);
        FftShift(spectrum);
    }

    double FindSignalBandEdges ( SignalRef &inWave , double srcSampleRate , double &highEdge , double &lowEdge )
    {
        int activeLow , activeHi , i;
        complex_span refSpectrum = inWave.GetFreqDomain() ;

        std::vector<double> refSpectrumMag;
        refSpectrumMag.reserve(refSpectrum.size());
        for(auto &bin : refSpectrum){ refSpectrumMag.emplace_back(std::abs(bin)); };

        FftShift(refSpectrumMag);
        auto maxBin = std::max_element(refSpectrumMag.begin(), refSpectrumMag.end());
        double refSpectrumSliceLevel = 0.31 * (*maxBin); // set at -10dB to start
#ifdef TD_CORRECT_DEBUG     
        std::cout<< "CalAlgo::FindSignalBandEdges:: refSpectrumSliceLevel" << refSpectrumSliceLevel<< std::endl;
        // building an array to plot later on.
        FloatS1D specArr(refSpectrumMag.size(), 0); 
        for(size_t i =0; i<refSpectrum.size(); i++)
        {
            specArr[i]=refSpectrumMag[i];
//            specArr.SetValue(i, refSpectrum[i]);
        }
#endif
        for ( i = 0 ; i < refSpectrum.size() ; ++i )
            if ( refSpectrumMag [ i ] > refSpectrumSliceLevel )
                break;
        activeLow = i;
        for ( i = refSpectrum.size() - 1  ; i > 0 ; --i )
            if ( refSpectrumMag [ i ] > refSpectrumSliceLevel )
                break;
        activeHi = i;
        if ( activeLow < activeHi )
            {
            double ff = srcSampleRate / refSpectrum.size();
            lowEdge = ff * ( activeLow - (int)(refSpectrum.size() / 2) );
            highEdge = ff * ( activeHi - (int)(refSpectrum.size() / 2) );
            double bw = ( ( ff * ( activeHi - activeLow ) ) );
#ifdef TD_CORRECT_DEBUG  
            std::cout<< "CalAlgo::FindSignalBandEdges:: lowEdge=" << lowEdge << " highEdge="<< highEdge << " ff =  " << ff << std::endl;  
            std::cout<< "CalAlgo::FindSignalBandEdges:: bw="<< bw << std::endl;
#endif
            return ( bw );
            }
        else
            {
            lowEdge = 0.0;
            highEdge = 0.0;
            return ( 0.0 );
            }
        }

    double findDelaySamplesAndAlign(SignalRef &reference, SignalRef &signal, SignalRef &signalAligned)
    {
        double estimatedDelay = 0;
        auto corrArray = CorrelateComplex(reference, signal);
        auto signalLoc = LocateInterpolatedPeak(corrArray);
        if(signalLoc > corrArray.size()/2){
            signalLoc -= corrArray.size(); //delay is neg, make it pos w.r.t. entire time domain
            signalLoc = (double)signalAligned.size() + signalLoc;
        }

        SampleAlignment(signalLoc, signalAligned, true);
        signalAligned.GetConstTimeDomain(); //need to call this to update time domain bc freq domain has been changed

        estimatedDelay = (double)signalLoc;
        return(estimatedDelay);
    }

    void correctSignalUsingDelaySLICED(SignalRef &reference, SignalRef &capture, double sampleRate, double occupiedBandwidth, double centroidFreq, SignalRef &captureFull, SignalRef &referenceFull)
    {       
        auto phaseDiff = GetPhaseDifference(reference, capture);
        FftShift(phaseDiff);
        
        double binResolution = sampleRate/(reference.size());
        double bandwidth = occupiedBandwidth;
        double centroid = centroidFreq;
        int halfIntegBins = (bandwidth/2)/binResolution;
        int offsBin =  (reference.size()/2)+(centroid/binResolution) ;
        int binStart = offsBin-halfIntegBins;
        int binStop = offsBin+halfIntegBins;
        ZeroOuterFrequencyBins(phaseDiff, binStart, binStop);
        PhaseUnwrapWithLocalAverage(phaseDiff, binStop, binStart, false);
        for(auto &phase : phaseDiff) { phase *= -1.0; }
 
        std::vector<double> capturePower = GetSpectrumPowerNormalized(reference);
        std::vector<double> phaseRamp = GetBestFitPhaseLine(phaseDiff, capturePower);

        std::vector<double> newRamp;
        if(phaseRamp.size() < captureFull.size()){
            double newSlope = (phaseRamp.back() - phaseRamp.front())/(double)captureFull.size();
            double newOffset = phaseRamp.front();
            newRamp.resize(captureFull.size());
            for(int i=0; i<newRamp.size(); i++){newRamp[i] = newSlope*i+ newOffset;};
        }else{
            newRamp = phaseRamp;
        }
        
        FftShift(newRamp);
        
        //Apply correction to entire time domain
        GetPhaseCorrection(captureFull, newRamp);
        captureFull.GetConstTimeDomain();


        // //DEBUG -- alignment peformance metric
        // phaseDiff = GetPhaseDifference(referenceFull, captureFull);
        // FftShift(phaseDiff);
        // binResolution = sampleRate/(referenceFull.size());
        // bandwidth = occupiedBandwidth;
        // centroid = centroidFreq;
        // halfIntegBins = (bandwidth/2)/binResolution;
        // offsBin =  (referenceFull.size()/2)+(centroid/binResolution) ;
        // binStart = offsBin-halfIntegBins;
        // binStop = offsBin+halfIntegBins;
        // ZeroOuterFrequencyBins(phaseDiff, binStart, binStop);
        // PhaseUnwrapWithLocalAverage(phaseDiff, binStop, binStart, false);
        // for(auto &phase : phaseDiff) { phase *= -1.0; }
        // capturePower = GetSpectrumPowerNormalized(referenceFull);
        // phaseRamp = GetBestFitPhaseLine(phaseDiff, capturePower);
        // double tempAcc = 0;
        // for(auto &temp : phaseRamp){tempAcc += std::fabs(temp);}
        // tempAcc /= phaseRamp.size();
        // std::printf("ramp residual avg :: %f \n", tempAcc);
        // saveRealDoubleArray("/tmp/phaseRampSLICEDRESIDUAL.txt", phaseRamp);
    }//correctSignalUsingDelaySLICED()


};// CAL_ALGORITHM

    };// APPS
};// UTL
