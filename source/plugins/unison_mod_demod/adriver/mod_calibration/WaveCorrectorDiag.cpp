
///////////////////////////////////////////////////////////////////
//Name:          
//Purpose:        
//Author:        
//Copyright:      
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
// 
///////////////////////////////////////////////////////////////////

#include "WaveCorrectorDiag.h"
#include "IqModCalibration.h"


namespace UTL {
    namespace APPS {

/////////////////////////////////////////////////////////////
//
//
/////////////////////////////////////////////////////////////
class WaveCorrectorDiag::WaveCorrectorDiagImpl
{
    public:
    WaveCorrectorDiagImpl()
    :m_iqCalibrator(),
    m_requiresPerFreqCal(true) {}

    IqModCalibration m_iqCalibrator;
    bool m_requiresPerFreqCal;


};

WaveCorrectorDiag::WaveCorrectorDiag()
: m_corrector(std::move(new WaveCorrectorDiagImpl()))
{

}

WaveCorrectorDiag::~WaveCorrectorDiag()
{
}

WaveCorrectorDiag::WaveCorrectorDiag(const WaveCorrectorDiag& other)
: m_corrector(std::move(std::unique_ptr<WaveCorrectorDiagImpl>(new WaveCorrectorDiagImpl(*other.m_corrector))))
{
   
}

BoolS WaveCorrectorDiag::RequiresWaveformPerCenterFreq()
{
    return m_corrector->m_requiresPerFreqCal;
}

void WaveCorrectorDiag::SetPerFreqRequirement(bool requiresCalPerCenterFreq)
{
    m_corrector->m_requiresPerFreqCal = requiresCalPerCenterFreq;
}

    
void WaveCorrectorDiag::SetBasebandSource(RfBasebandSourceS sourceInstrument)
{
     m_corrector->m_iqCalibrator.SetBasebandHardware(sourceInstrument);
}
RfBasebandSourceS WaveCorrectorDiag::GetBasebandSource()
{
    return m_corrector->m_iqCalibrator.GetBasebandHardware();

}

FloatM WaveCorrectorDiag::GetErrorValue()
{
    return m_corrector->m_iqCalibrator.GetErrorValue();
}

void WaveCorrectorDiag::SetDbg(int dbg)
{
    m_corrector->m_iqCalibrator.SetDebug(dbg);
}

void WaveCorrectorDiag::ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode , const StringS &waveName, const StringS &SetupName  )
{ 
    CalOptions diagOpts  = {true, SetupName}; 
    m_corrector->m_iqCalibrator.ApplyCorrection(iArray, qArray, sampleRate, awgFilter, RfFrequency, RfSourcePin, splitMode, waveName, diagOpts);
}


    }; //APPS
}; //UTL