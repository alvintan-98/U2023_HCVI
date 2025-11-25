#pragma once


#include "span.h"
#include <complex>
#include <vector>
#include <memory>

// #define TD_CORRECT_DEBUG 0

namespace UTL {
    namespace APPS {
    
namespace CAL_ALGORITHM 
{
    //using spans to encapsulate pointer to existing data + size, span is non owning
    //it will not allocate or delete memory
    using complex_span = tcb::span<std::complex<double>>;
    using const_complex_span = tcb::span<const std::complex<double>>;
    using complex_vec = std::vector<std::complex<double>>;
    using double_span = tcb::span<double>;

    complex_vec FFT(const_complex_span input);
    void FFT(const_complex_span input,  complex_span output);
    
    complex_vec IFFT(const_complex_span input);
    void IFFT(const_complex_span input, complex_span output);
    
    //class which serves as a reference to existing time domain data
    //and allows easy access to time domain and frequency domain representions
    // of that data without the user having to perform fft's and ifft's
    // returns a span to representation that the user requests (time or frequency)
    // if you do not plan to modify the data use the GetConst versions as it may result
    // in less fft's and ifft's needing to be performed
    class SignalRef
    {
        public:
        SignalRef(complex_span timeDomain)
        : m_timeDomain(timeDomain),
         m_frequencyMemory(std::move(new std::complex<double>[timeDomain.size()])),
         m_freqDomain(m_frequencyMemory.get(), timeDomain.size()),
         m_timeDirty(false),
         m_freqDirty(true)
         {};
        
        complex_span GetFreqDomain() 
        { 
            m_timeDirty = true;
            if(m_freqDirty){
                FFT(m_timeDomain, m_freqDomain);
                m_freqDirty = false;
            }
            return m_freqDomain; 
        };
        
        const_complex_span GetConstFreqDomain()
        {
            if(m_freqDirty){
                FFT(m_timeDomain, m_freqDomain);
                m_freqDirty = false;
            }
            return m_freqDomain; 
        };
        
        complex_span GetTimeDomain() 
        { 
            m_freqDirty = true;
            if(m_timeDirty){
                IFFT(m_freqDomain, m_timeDomain);
                m_timeDirty = false;
            }
            return m_timeDomain; 
        };
        
        const_complex_span GetConstTimeDomain()
        {
            if(m_timeDirty){
                IFFT(m_freqDomain, m_timeDomain);
                m_timeDirty = false;
            }
            return m_timeDomain;
        }
        
        size_t size() { return m_timeDomain.size(); }
        
        private:
        complex_span m_timeDomain;
        std::unique_ptr<std::complex<double>[]> m_frequencyMemory;
        complex_span m_freqDomain;
        
        bool m_timeDirty;
        bool m_freqDirty;
    };
    
    //calculates the time domain error of the capture array with respect to the reference array, and stores the difference in the errorWave array
    //the capture does not need to be time aligned to the reference, but the arrays need to have the same number of samples
    void CalcTimeDomainError(complex_span capture, complex_span reference, complex_span errorWave, double sampleRate, double occupiedBandwidth, double centroidFreq);
    void CalcTimeDomainError(SignalRef &capture, SignalRef &reference, complex_span errorWave, double sampleRate, double occupiedBandwidth, double centroidFreq);
    
    void DpdSignalAlignment(SignalRef &capture, SignalRef &reference, double sampleRate, double occupiedBandwidth, double centroidFreq);

    //performs the power fft on a complex array, span or vector
    std::vector<double> PowerFFT(const_complex_span input);
    
    //shifts a complex fft so the negative frequency spectrum is on the left of the real spectrum
    void FftShift(complex_span input);
    void FftShift(std::vector<double> &input);
    
    //returns avg of segment from indexStart to indexStop
    double AvgSegment ( std::vector<double> &inAry , int indexStart , int indexStop );
    
    //unwraps a given phase line starting from activeLow and ending at activeHi indices
    //averages over segments to smooth out random phase pops during the unwrapping
    //set degrees to true if input phase is degrees, false if it is radians
    void PhaseUnwrapWithLocalAverage(std::vector<double> &phase, int activeHi, int activeLow, bool degrees);
    
    //given x-values and y-values and corresponding weight array, returns gain and offset of the line that best fits
    //the input data using the least squares method
    void Least_squares_fit_weighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset);
    
    void AlignSignalToReference(const_complex_span reference, complex_span signal);
    void AlignSignalToReference(SignalRef &reference, SignalRef &signal);
    
    std::vector<double> CorrelateComplex(const_complex_span pattern, const_complex_span search);
    std::vector<double> CorrelateComplex(SignalRef &pattern, SignalRef &search);
    
    void SampleAlignment(double delay, complex_span input, bool alignFractional=true);
    void SampleAlignment(double delay, SignalRef &input, bool alignFractional=true);
    
    void IntegerSampleAlignment(int delay, complex_span input);
    void IntegerSampleAlignment(int delay, SignalRef &input);
    
    void FractionalSampleAlignment(double delay, complex_span input);
    void FractionalSampleAlignment(double delay, SignalRef &input);
    
    
    std::vector<double> GetPhaseDifference(complex_span reference, complex_span capture);
    std::vector<double> GetPhaseDifference(SignalRef &reference, SignalRef &capture);
    

    std::vector<double> GetSpectrumPowerNormalized(complex_span inputTimeArray);
    std::vector<double> GetSpectrumPowerNormalized(SignalRef &input);
    
    std::vector<double> GetBestFitPhaseLine(std::vector<double> &phaseErr, std::vector<double> &powers);
    
    complex_vec GetPhaseCorrection(complex_span timeDomain, std::vector<double> &phases);
    void GetPhaseCorrection(SignalRef &timeDomain, std::vector<double> &phases);
    
    void NormalizePower(complex_span reference, complex_span capture);
    void NormalizePower(SignalRef &reference, SignalRef &capture);
    
    void ZeroOuterBins(complex_span inputTimeDomain, int startBinKeep, int stopBinKeep);
    void ZeroOuterFrequencyBins(complex_span inputSpectrum, int startBinKeep, int stopBinKeep);
    void ZeroOuterFrequencyBins(double_span inputSpectrum, int startBinKeep, int stopBinKeep);
    void ZeroOuterBins(SignalRef &inputSignal, int startBinKeep, int stopBinKeep);
    
    double FindSignalBandEdges ( SignalRef &inWave , double srcSampleRate , double &highEdge , double &lowEdge );
    double findDelaySamplesAndAlign(SignalRef &reference, SignalRef &signal, SignalRef &signalAligned);
    void correctSignalUsingDelaySLICED(SignalRef &reference, SignalRef &capture, double sampleRate, double occupiedBandwidth, double centroidFreq, SignalRef &captureFull, SignalRef &referenceFull);
};
    };
};
