
///////////////////////////////////////////////////////////////////
//Name:          
//Purpose:        
//Author:        
//Copyright:      
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
// 
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodWaveCorrector.h"
#include "IqModCalibration.h"


namespace UTL {
    namespace APPS {

/////////////////////////////////////////////////////////////
//
//
/////////////////////////////////////////////////////////////
class WaveCorrector::WaveCorrectorImpl
{
    public:
    WaveCorrectorImpl()
    :m_iqCalibrator() {}

    IqModCalibration m_iqCalibrator;


};

WaveCorrector::WaveCorrector()
: IqCorrector("wave_corrector"),
m_corrector(std::move(new WaveCorrectorImpl()))
{

}

WaveCorrector::~WaveCorrector()
{
}

WaveCorrector::WaveCorrector(const WaveCorrector& other)
: IqCorrector(other),
 m_corrector(std::move(std::unique_ptr<WaveCorrectorImpl>(new WaveCorrectorImpl(*other.m_corrector))))
{
   
}

 
IqCorrector * WaveCorrector::Clone()
{
    return(static_cast<IqCorrector*> (new WaveCorrector(*this)));
}

    
void WaveCorrector::SetBasebandSource(RfBasebandSourceS sourceInstrument)
{
     m_corrector->m_iqCalibrator.SetBasebandHardware(sourceInstrument);
}
RfBasebandSourceS WaveCorrector::GetBasebandSource()
{
    return m_corrector->m_iqCalibrator.GetBasebandHardware();

}

FloatM WaveCorrector::GetErrorValue()
{
    return m_corrector->m_iqCalibrator.GetErrorValue();
}

void WaveCorrector::SetDbg(int dbg)
{
    m_corrector->m_iqCalibrator.SetDebug(dbg);
}

void WaveCorrector::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode , const StringS &waveName  )
{ 
    CalOptions defaultOpts  = {false, "SourceSetupIQCal"}; 
    m_corrector->m_iqCalibrator.ApplyCorrection(iArray, qArray, sampleRate, awgFilter, RfFrequency, RfSourcePin, splitMode, waveName, defaultOpts);
}


    }; //APPS
}; //UTL