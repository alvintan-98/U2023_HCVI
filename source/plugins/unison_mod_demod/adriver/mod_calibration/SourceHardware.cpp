#include "SourceHardware.h"
#include "SwgHardware.h"

namespace UTL {
    namespace APPS {

void SourceHardware::SetSourcePort(const PinM &SourcePort)
{
    m_sourcePort = SourcePort;
}

PinM SourceHardware::GetSourcePort() const
{
    return m_sourcePort;
}

void SourceHardware::Cleanup()
{
    RF.SetSource(m_sourcePort, -100.0, m_frequency);
    RF.DeleteSetup(m_setup);
}
            
void SourceHardware::SetSetupName(const StringS &SetupName)
{
    m_setup = SetupName;
}

void SourceHardware::SetFrequency(const FloatS &Frequency)
{
    m_frequency = Frequency;
    
}


std::unique_ptr<SourceHardware> SourceFactory(RfBasebandSourceS bbSource)
{
    if(bbSource == SYSTEM_AWG)
        return std::move(std::unique_ptr<SourceHardware>(new SwgHardware));
    else
        return std::move(std::unique_ptr<SourceHardware>(new ExtAwgHardware));
}


void SourceHardware::SetSplitMode(const BoolS &EnableSplitMode)
{
    m_splitModeEnabled = EnableSplitMode;
}

BoolS SourceHardware::IsSplitModeEnabled() const
{
    return m_splitModeEnabled;
}

void SourceHardware::SetFilterFreq(const FloatS &FilterFreq)
{
    m_filterFreq = FilterFreq;
}

FloatS SourceHardware::GetFilterFreq() const
{
    return m_filterFreq;
}

void SourceHardware::SetWaveformName(const StringS &waveName)
{
    m_waveName = waveName;
}

void SourceHardware::DeleteWaveform() const
{
    RF.DeleteWaveform(m_waveName);
}

    }; //APPS
}; //UTL