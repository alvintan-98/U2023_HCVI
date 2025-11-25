#include "SignalInfo.h"
#include "MathSupport.h"
#include <UTL_ModDemod.h>
#include "CalAlgo.h"

namespace UTL {
    namespace APPS {


SignalInfo::SignalInfo()
{
}

SignalInfo::~SignalInfo()
{
}

void SignalInfo::CalculateSignalParams(   const FloatM1D &iArray, 
                                const FloatM1D &qArray, 
                                const FloatS &SampleRate,  
                                const StringS &WaveName
                            )
{
    m_sampleRate = SampleRate;
    m_waveName = WaveName;

    FloatM1D complexArray;
    VSA.Math.InterleaveComplex(iArray, qArray, complexArray);
    FloatS1D complexArrayS1D = complexArray[*ActiveSites.Begin()];
    
    CAL_ALGORITHM::complex_span capture1 = CAL_ALGORITHM::GetSpan(complexArrayS1D);
    CAL_ALGORITHM::SignalRef capSig(capture1);
    
    double stopFreqDouble;
    double startFreqDouble;
    m_occupiedBandwidth = CAL_ALGORITHM::FindSignalBandEdges ( capSig , SampleRate , stopFreqDouble , startFreqDouble );
    m_stopFreqOccupied  = stopFreqDouble;
    m_startFreqOccupied = startFreqDouble;
#ifdef TD_CORRECT_DEBUG     
    std::cout<<"SignalInfo::CalculateSignalParams occBW" << m_occupiedBandwidth <<std::endl; 
    std::cout<<"SignalInfo::CalculateSignalParams stopFreq" << m_stopFreqOccupied <<std::endl;
    std::cout<<"SignalInfo::CalculateSignalParams startFreq" << m_startFreqOccupied <<std::endl;
#endif
}

void SignalInfo::SetRfFrequency(const FloatS &Frequency)
{
    m_rfFrequency = Frequency;
}

void SignalInfo::SetRfLevel(const FloatM &Level)
{
    m_level = Level;
}

    }; //APPS
}; //UTL