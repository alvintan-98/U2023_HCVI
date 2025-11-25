// Copyright 2023 Cohu
#include "UTL_ModDemodRFSource.h"
#include "UTL_ModDemodHardware.h"

#include <memory>
#include "Internal_RFSource.h"

namespace UTL
{
namespace APPS
{
    class RFSource::RFSourceImpl {
        public:
        explicit RFSourceImpl(const StringS &sourceIdString) :
        m_source(sourceManager().GetObject<Internal_RFSource>(std::string(sourceIdString)))
        {};

        std::shared_ptr<Internal_RFSource> m_source;
    };
    
    
    RFSource::RFSource(const StringS& sourceIdString)
        : m_impl(std::unique_ptr<RFSourceImpl>(new RFSourceImpl(sourceIdString))) 
    {
    }

    RFSource::~RFSource() = default;

    void RFSource::Initialize()
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->Initialize();
    }

    void RFSource::SetPins(const PinML& Pins)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetPins(Pins);
    }

    void RFSource::SetWaveform(const PinM& Pin, const RfModulation::RfWaveformInfo& waveInfo)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetWaveform(Pin, waveInfo);
    }
    
    void RFSource::SetSourceMode(RfSourceMode mode)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetSourceMode(mode);
    }
    
    void RFSource::SetLoops(const IntS& loops)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetLoops(loops);
    }

    void RFSource::SetSplitMode(const BoolS& enable)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetSplitMode(enable);
    }

    void RFSource::SetBasebandSource(const RfBasebandSourceS &bbOption)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetBasebandSource(bbOption);
    }
    
    void RFSource::Prepare()
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->Prepare();
    }

    void RFSource::Prepare(const BoolS& forceLoad)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->Prepare(forceLoad);
    }

    void RFSource::UpdateRF()
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->UpdateRF();
    }
    
    void RFSource::StartBasebandSource()
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->StartBasebandSource();
    }
    
    void RFSource::StopBasebandSource()
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->StopBasebandSource();
    }

    void RFSource::SetLevel(const FloatM& level)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetLevel(level);
    }

    void RFSource::SetLevel(const FloatM& level, const FloatS& maxLevel)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetLevel(level, maxLevel);
    }

    void RFSource::SetRangingMode(const RFPerformanceS& rangingMode)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetRangingMode(rangingMode);
    }

    void RFSource::SetFrequency(const FloatS& frequency)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetFrequency(frequency);
    }

    void RFSource::SetTriggerMode(const SourceTriggerMode mode)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetTriggerMode(mode);
    }
    
    void RFSource::SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS& whichEdge)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->SetSyncBusTrigger(syncRef, whichEdge);
    }

    void RFSource::EnableIQCal(const BoolS& enable)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->EnableIQCal(enable);
    }

    void RFSource::Cleanup()
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->Cleanup();
    }

    void RFSource::Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminatePort)
    {
        Profiler p(__PRETTY_FUNCTION__);
        m_impl->m_source->Cleanup(DisconnectTriggers, TerminatePort);
    }

    StringS RFSource::GetWaveformName(const PinM& sourcePin) const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetWaveformName(sourcePin);
    }
    
    PinML RFSource::GetPins() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetPins();
    }
    
    RfSourceMode RFSource::GetSourceMode() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetSourceMode();
    }
    
    UnsignedS RFSource::GetNumLoops() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetNumLoops();
    }
    
    BoolS RFSource::GetSplitModeEnabled() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetSplitModeEnabled();
    }
    
    FloatM RFSource::GetLevel() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetLevel();
    }
    
    FloatS RFSource::GetFrequency() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetFrequency();
    }
    
    RfBasebandSourceS RFSource::GetBasebandSource() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetBasebandSource();
    }
    
    SourceTriggerMode RFSource::GetSourceTriggerMode() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->GetSourceTriggerMode();
    }

    std::ostream& operator<<(std::ostream& os, const RFSource& source)
    {
        os << *source.m_impl->m_source;
        return os;
    }

    void RFSource::Print() const
    {
        Profiler p(__PRETTY_FUNCTION__);
        std::cout << *this << std::endl;
    }

    void RFSource::Display()
    {
        Profiler p(__PRETTY_FUNCTION__);
        return m_impl->m_source->Display();
    }

} // namespace APPS
} // namespace UTL