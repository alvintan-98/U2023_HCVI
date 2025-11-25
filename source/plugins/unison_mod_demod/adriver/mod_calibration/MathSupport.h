#pragma once

#include <Unison.h>
#include "CalAlgo.h"
#include "SignalInfo.h"

namespace UTL {
    namespace APPS {

namespace CAL_ALGORITHM 
{
    complex_span GetSpan(FloatS1D &UnisonArray);
    complex_span GetSpan(FloatS1DRef UnisonArray);

    FloatM CalcTimeDomainErrorGeneric (FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave , SignalInfo info);
    
    void DpdAlignSignal (FloatM1D &inWave , FloatM1D &refWave,  double sampleRate, double bandwidth);
    FloatM findDelaySamplesAndAlign(FloatM1D &refWave, FloatM1D &inWave, FloatM1D &waveAligned);
    void correctSignalUsingDelaySLICED(FloatM1D &refWave, FloatM1D &inWave, double sampleRate, double bandwidth, FloatM1D &inWaveFull, FloatM1D &refFull);

    FloatS FindSignalBandEdges ( FloatS1D inWave , FloatS srcSampleRate , FloatS &highEdge , FloatS &lowEdge );
    UnsignedS FindGoodFftSize(const UnsignedS &inputSize, const UnsignedS &ModuloRestriction=0);
    FloatS FindMeasureSampleRate(const FloatS &Occupiedbandwidth, const FloatS &SourceSampleRate, const UnsignedS &SourceSamples);
    FloatS FindMeasureSampleRate(const FloatS &LowEdge, const FloatS &HighEdge, const FloatS &SourceSampleRate, const UnsignedS &SourceSamples);
    FloatM1D IncreaseBandwidthCplx(const FloatM1D &ComplexCapture, const UnsignedS &NumSamplesNew);
    
    class WaveCompressor
    {
        public:
        FloatM1D CompressWaveform(FloatM1D &ComplexArray, const FloatS SampleRate);
        FloatM1D DecompressWaveform(const FloatM1D &ComplexArray, const FloatS SampleRate);
        
        private:
        FloatS m_integrationPeriod = 4_us;
        std::vector<double> m_blocks;
        
        
        class Burst
        {
            public:
            Burst(unsigned StartSample, unsigned StopSample, bool IsData)
            : m_isData(IsData),
              m_startSample(StartSample),
              m_stopSample(StopSample)
              {};
              
            bool IsData() { return m_isData; };
            
            unsigned GetStartSample() { return m_startSample; };
            unsigned GetStopSample() { return m_stopSample; };
            
            private:
            bool m_isData;
            unsigned m_startSample;
            unsigned m_stopSample;
            
        };
        
        std::vector<Burst> m_data;
    };

};
    }; //APPS
}; //UTL