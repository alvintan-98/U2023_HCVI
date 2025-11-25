// Copyright 2023 Cohu
#include "UTL_ModDemodRFSweep.h"
#include "SweepSupport.h"

#include "UTL_ModDemod.h"

namespace UTL {
    namespace APPS {

class RfPowerSweep::RfPowerSweepImpl {
    public:
    explicit RfPowerSweepImpl(const StringS &name) :
        m_sweepPtr(GetDefaultSweepManager().GetSweep(static_cast<std::string>(name))) {}

    SweepPtr m_sweepPtr;
};




RfPowerSweep::RfPowerSweep(const StringS &sweepName)
    : m_impl(std::unique_ptr<RfPowerSweepImpl>(new RfPowerSweepImpl(sweepName))) {
}

void RfPowerSweep::SetSourcePin(const PinM &sourcePin)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetSourcePin(sourcePin);
}

PinM RfPowerSweep::GetSourcePin() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetSourcePin();
}

void RfPowerSweep::SetMeasurePins(const PinML &measurePins)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetMeasurePins(measurePins);
}

PinML RfPowerSweep::GetMeasurePins() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetMeasurePins();
}

void RfPowerSweep::SetSourceWaveform(const RfModulation::RfWaveformInfo &waveInfo)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetSourceWaveform(waveInfo);
}

void  RfPowerSweep::SetSourceSplitMode(const BoolS &splitEnabled)
{
    Profiler p(__PRETTY_FUNCTION__);
    SWEEP_HARDWARE.SetSourceSplitMode(splitEnabled);
}

void  RfPowerSweep::SetSourceRangingMode(const RfRangingMode &mode)
{
    Profiler p(__PRETTY_FUNCTION__);
    SWEEP_HARDWARE.SetSourceRangingMode(mode);
}

RfRangingMode RfPowerSweep::GetSourceRangingMode() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return SWEEP_HARDWARE.GetSourceRangingMode();
}


BoolS RfPowerSweep::IsSplitModeEnabled() const 
{
    Profiler p(__PRETTY_FUNCTION__);
    return SWEEP_HARDWARE.GetSourceSplitMode();
}

void RfPowerSweep::SetBasebandHardware(const RfBasebandSourceS &option)
{
    Profiler p(__PRETTY_FUNCTION__);
    SWEEP_HARDWARE.SetBasebandHardware(option);
}

RfBasebandSourceS RfPowerSweep::GetBasebandHardware() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return SWEEP_HARDWARE.GetBasebandHardware();
}

void RfPowerSweep::SetSyncTrigger(const StringS &syncRef,const DSPTriggerEventS &edge,  const FloatS &delaySeconds)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetSyncTrigger(syncRef, edge, delaySeconds);
}

void RfPowerSweep::SetSourceMode(RfSourceMode mode)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetSourceMode(mode);
}

RfSourceMode RfPowerSweep::GetSourceMode() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetSourceMode();
}

void RfPowerSweep::SetTriggerMode(const MeasureTriggerMode mode)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetTriggerMode(mode);
}

MeasureTriggerMode RfPowerSweep::GetTriggerMode() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetTriggerMode();
}


void RfPowerSweep::AddMeasurePoint(   const StringS &pointId, 
                        const FloatS &sourceLevel, 
                        const FloatS &measureLevel, 
                        const FloatS &sourceFrequency, 
                        const FloatS &measureFrequency, 
                        const FloatS &duration,
                        const UnsignedS &averages )
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->AddMeasurePoint(pointId, sourceLevel, measureLevel, sourceFrequency, measureFrequency, duration, averages);
}

void RfPowerSweep::AddMeasurePoint(   const StringS &pointId, 
                        const FloatM &sourceLevel, 
                        const FloatM &measureLevel, 
                        const FloatS &sourceFrequency, 
                        const FloatS &measureFrequency, 
                        const FloatS &duration,
                        const UnsignedS &averages )
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->AddMeasurePoint(pointId, sourceLevel, measureLevel, sourceFrequency, measureFrequency, duration, averages);
}

void RfPowerSweep::AddMeasurePoint(   const StringS   &pointId, 
                            const UnsignedS &userGroup,
                            const FloatS    &sourceLevel, 
                            const FloatS    &measureLevel, 
                            const FloatS    &sourceFrequency, 
                            const FloatS    &measureFrequency, 
                            const FloatS    &duration,
                            const UnsignedS &averages  )
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->AddMeasurePoint(pointId, userGroup, sourceLevel, measureLevel, sourceFrequency, measureFrequency, duration, averages);
}

void RfPowerSweep::AddMeasurePoint(   const StringS   &pointId, 
                            const UnsignedS &userGroup,
                            const FloatM    &sourceLevel, 
                            const FloatM    &measureLevel, 
                            const FloatS    &sourceFrequency, 
                            const FloatS    &measureFrequency, 
                            const FloatS    &duration,
                            const UnsignedS &averages  )
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->AddMeasurePoint(pointId, userGroup, sourceLevel, measureLevel, sourceFrequency, measureFrequency, duration, averages);
}

void RfPowerSweep::Prepare()
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->Prepare();
}

void RfPowerSweep::ClearMeasurePoints()
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->ClearMeasurePoints();
}

void RfPowerSweep::ClearBandMeasurements()
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->ClearBandMeasurements();
}

void RfPowerSweep::StartNextPoint(const FloatS &wait)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->StartNextPoint(wait);
}

StringS RfPowerSweep::GetNextPoint()
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetNextPoint();
}

void RfPowerSweep::ReadMeasurePoints(StringS1D& tags) const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->ReadMeasurePoints(tags);
}

int RfPowerSweep::GetSize()
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetSize();
}

void RfPowerSweep::StartProcessing()
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->StartCalcs();
}

void RfPowerSweep::SpectrumSetRbw(const FloatS &rbw)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SpectrumSetRbw(rbw);
}

FloatS RfPowerSweep::GetSpectrumRbw() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetRbw();
}

void RfPowerSweep::SetupBandMeasure(const StringS &MeasureTag, const FloatS &Bandwidth)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetupBandMeasure(MeasureTag, Bandwidth);
}

void RfPowerSweep::SetMeasureType(const MeasurePower &powerType)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->SetMeasureType(powerType);
}

MeasurePower RfPowerSweep::GetMeasureType() const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetMeasureType();
}


void RfPowerSweep::OptimizeMeasurePoints(const BoolS &optimizeEnable) 
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->OptimizeMeasurePoints(optimizeEnable);
}

void RfPowerSweep::Cleanup()
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->Cleanup();
}

void RfPowerSweep::Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminateSource)
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->Cleanup(DisconnectTriggers, TerminateSource);
}

FloatM1D RfPowerSweep::GetPower(const StringS &pointId) const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetPower(pointId);
}

FloatM1D RfPowerSweep::GetPower(const StringS &pointId, const StringS &MeasureTag) const
{
    Profiler p(__PRETTY_FUNCTION__);
    return m_impl->m_sweepPtr->GetPower(pointId, MeasureTag);
}

void RfPowerSweep::ReadPower(const PinM &capturePin, StringS1D &powerTags, FloatM1D &powers) const
{
    Profiler p(__PRETTY_FUNCTION__);
    m_impl->m_sweepPtr->ReadPower(capturePin, powerTags, powers);
}
void RfPowerSweep::Print() const
{
    Profiler p(__PRETTY_FUNCTION__);
    std::cout<<*this<<std::endl;

}

std::ostream& operator<<(std::ostream& os, const RfPowerSweep &sweep)
{
    Profiler p(__PRETTY_FUNCTION__);
    os << *(sweep.m_impl->m_sweepPtr);
    return os;
}

RfPowerSweep::~RfPowerSweep() = default;
RfPowerSweep::RfPowerSweep(RfPowerSweep&& other) noexcept = default;
RfPowerSweep& RfPowerSweep::operator=(RfPowerSweep&& other) noexcept = default;

    } // namespace APPS
} // namespace UTL