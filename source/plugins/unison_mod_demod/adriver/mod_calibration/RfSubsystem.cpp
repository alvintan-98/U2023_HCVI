#include "RfSubsystem.h"
#include "MathSupport.h"
#include "IqModCalibration.h"

namespace UTL {
    namespace APPS {


RfSubsystem::RfSubsystem(const RfBasebandSourceS &SourceType, const PinM MeasurePin, const CalOptions Options)
: m_source(SourceFactory(SourceType)),
  m_measure(MeasureFactory(MeasurePin)),
  m_options(Options)
{
}

RfSubsystem::~RfSubsystem()
{
}

RfSubsystem::RfSubsystem(const RfSubsystem& other)
{
    m_measure = other.m_measure->Clone();
    m_source = other.m_source->Clone();
    m_options = other.m_options;
}

RfSubsystem& RfSubsystem::operator=(RfSubsystem const& other)
{
    m_measure = other.m_measure->Clone();
    m_source = other.m_source->Clone();
    m_options = other.m_options;
    return *this;
}


FloatS RfSubsystem::SetupLoopback (  FloatM1D &iArray, 
                 FloatM1D &qArray, 
                 const SignalInfo &info,
                 int debugInfo
                )
{   
    FloatS level(-10.0);
    
    auto calFreq = m_measure->GetCalFrequency( info.RfFrequency() );
    
    if( IsActive(debugInfo, debugType::forceFrequency) ){
        calFreq = info.RfFrequency();
    }
    
    m_source->Setup(m_options, level, calFreq, info.SampleRate(), iArray, qArray);

    FloatS captureSampleRate = CAL_ALGORITHM::FindMeasureSampleRate(info.StartFreqOccupied(), info.StopFreqOccupied() , info.SampleRate(), iArray.GetSize());
    FloatS waveformPeriod = iArray.GetSize()/info.SampleRate();
    UnsignedS captureSamples = (unsigned)MATH.Round(captureSampleRate*waveformPeriod);

    //-10 because of high coupler path attenuation.. might need autolevel implemented
    m_measure->Setup("MeasureSetupIQCal", level, calFreq, captureSampleRate, captureSamples);
    return captureSampleRate;
}


void RfSubsystem::MeasureLoopback(FloatM1D &timeDomain)
{
    m_source->StartSource();
    m_measure->Measure();
    m_measure->ReadData(timeDomain);
}

void RfSubsystem::SetSourcePin(const PinM &SourcePin)
{
    m_source->SetSourcePort(SourcePin);
}

PinM RfSubsystem::GetSourcePin() const
{
    return m_source->GetSourcePort();
}

void RfSubsystem::SetSourceSplitMode(const BoolS &IsSplit)
{
    m_source->SetSplitMode(IsSplit);
}

BoolS RfSubsystem::IsSplitModeEnabled() const
{
    return m_source->IsSplitModeEnabled();
}

void RfSubsystem::SetAwgFilter(const FloatS &AwgFilter)
{
    m_source->SetFilterFreq(AwgFilter);
}

FloatS RfSubsystem::GetAwgFilter() const
{
    return m_source->GetFilterFreq();
}

void RfSubsystem::SetMeasurePin(const PinM &MeasurePin)
{
    m_measure->SetMeasurePort(MeasurePin);
}

PinM RfSubsystem::GetMeasurePin() const
{
    return m_measure->GetMeasurePort();
}

void RfSubsystem::SetMeasureAverages(const UnsignedS &Averages)
{
    m_measure->SetAverages(Averages);
}

void RfSubsystem::DeleteWaveform()
{
    m_source->DeleteWaveform();
}

void RfSubsystem::Cleanup()
{
    DeleteWaveform();
    if(m_options.diag == false){
        m_source->Cleanup();
    }
    m_measure->Cleanup();
}

UnsignedS RfSubsystem::GetSourceModuloRestriction()
{
    return m_source->GetModuloRestriction();
}

    }; //APPS
}; //UTL