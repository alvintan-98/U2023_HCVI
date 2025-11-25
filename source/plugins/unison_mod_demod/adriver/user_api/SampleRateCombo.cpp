#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {
    
class SampleRateCombo::SampleRateComboImpl
{
    public:
    FloatS m_converterRate;
    UnsignedS m_decimationRatio;
    FloatS m_sampleRate;
    
    SampleRateComboImpl(const FloatS &ConverterRate, const UnsignedS &DecimationRatio)
    : m_converterRate(ConverterRate),
       m_decimationRatio(DecimationRatio),
       m_sampleRate(ConverterRate/DecimationRatio)
    {};
};

SampleRateCombo::~SampleRateCombo()
{
}

SampleRateCombo::SampleRateCombo(const FloatS &ConverterRate, const UnsignedS &DecimationRatio)
: m_sampleRateCombo(new SampleRateComboImpl(ConverterRate, DecimationRatio))
{
}
  
FloatS SampleRateCombo::ConverterRate() const
{
    return m_sampleRateCombo->m_converterRate;
}

UnsignedS SampleRateCombo::DecimationRatio() const
{
    return m_sampleRateCombo->m_decimationRatio;
}

FloatS SampleRateCombo::SampleRate() const
{
    return m_sampleRateCombo->m_sampleRate;
}

SampleRateCombo::SampleRateCombo(const SampleRateCombo& other)
: m_sampleRateCombo(std::unique_ptr<SampleRateComboImpl>(new SampleRateComboImpl(*other.m_sampleRateCombo)))
{
}

SampleRateCombo::SampleRateCombo(SampleRateCombo&& other) noexcept
: m_sampleRateCombo(std::move(other.m_sampleRateCombo))
{
}

SampleRateCombo& SampleRateCombo::operator=(const SampleRateCombo& other)
{
    m_sampleRateCombo.reset(new SampleRateComboImpl(*other.m_sampleRateCombo));
    return *this;
}

SampleRateCombo& SampleRateCombo::operator=(SampleRateCombo&& other) noexcept
{
    m_sampleRateCombo = std::move(other.m_sampleRateCombo);
    return *this;
}


    }
}