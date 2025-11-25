#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodMath.h"
#include <math.h>


namespace UTL {
    namespace APPS {
    
class EnvelopePowerMeasureSetup::EnvelopePowerMeasureSetupImpl
{
    
    public:
    FloatS m_timeGateStart;
    FloatS m_timeGateDuration;
    //FloatS m_sampleRate;
    UnsignedS m_hold;
    UnsignedS m_window;
    const UnsignedS m_decimation;
    
    public:
    EnvelopePowerMeasureSetupImpl(const FloatS &timeGateStart, const FloatS &timeGateDuration, const UnsignedS decimation)
    : m_timeGateStart(timeGateStart),
       m_timeGateDuration(timeGateDuration),
       m_hold(UTL_VOID), //(unsigned)MATH.Round(timeGateStart * 1.0))
       m_window(UTL_VOID), //UnsignedS((unsigned)MATH.Round(timeGateDuration * 1.0))
       m_decimation(decimation)    
    {};
    
    EnvelopePowerMeasureSetupImpl(const UnsignedS &holdSamples, const UnsignedS &windowSamples, const UnsignedS decimation)
    : m_timeGateStart(UTL_VOID), //holdSamples / 1.0
       m_timeGateDuration(UTL_VOID), //windowSamples / 1.0
       m_hold(holdSamples),
       m_window(windowSamples),
       m_decimation(decimation)     
    {};
        
};

EnvelopePowerMeasureSetup::~EnvelopePowerMeasureSetup()
{
}

EnvelopePowerMeasureSetup::EnvelopePowerMeasureSetup(const FloatS &timeGateStart, const FloatS &timeGateDuration, const UnsignedS decimation)
: m_EnvelopePowerMeasureSetup(new EnvelopePowerMeasureSetupImpl(timeGateStart, timeGateDuration, decimation))
{
}

EnvelopePowerMeasureSetup::EnvelopePowerMeasureSetup(const UnsignedS &holdSamples, const UnsignedS &windowSamples, const UnsignedS decimation)
: m_EnvelopePowerMeasureSetup(new EnvelopePowerMeasureSetupImpl(holdSamples, windowSamples, decimation))
{
}

/*
void EnvelopePowerMeasureSetup::ApplySampleRate(const FloatS &sampleRate)
{
    m_EnvelopePowerMeasureSetup->m_timeGateStart = m_EnvelopePowerMeasureSetup->m_timeGateStart_init / sampleRate;
    m_EnvelopePowerMeasureSetup->m_timeGateDuration = m_EnvelopePowerMeasureSetup->m_timeGateDuration_init / sampleRate;
    m_EnvelopePowerMeasureSetup->m_hold = UnsignedS((unsigned int)(m_EnvelopePowerMeasureSetup->m_timeGateStart * sampleRate));
    m_EnvelopePowerMeasureSetup->m_window = UnsignedS((unsigned int)(m_EnvelopePowerMeasureSetup->m_timeGateDuration * sampleRate));        
}
*/
  
FloatS EnvelopePowerMeasureSetup::TimeGateStart() const
{
    return m_EnvelopePowerMeasureSetup->m_timeGateStart;
}

FloatS EnvelopePowerMeasureSetup::TimeGateDuration() const
{
    return m_EnvelopePowerMeasureSetup->m_timeGateDuration;
}

UnsignedS EnvelopePowerMeasureSetup::Hold() const
{
    return m_EnvelopePowerMeasureSetup->m_hold;
}

UnsignedS EnvelopePowerMeasureSetup::Window() const
{
    return m_EnvelopePowerMeasureSetup->m_window;
}

UnsignedS EnvelopePowerMeasureSetup::Decimation() const
{
    return m_EnvelopePowerMeasureSetup->m_decimation;
}

EnvelopePowerMeasureSetup::EnvelopePowerMeasureSetup(const EnvelopePowerMeasureSetup& other)
: m_EnvelopePowerMeasureSetup(std::unique_ptr<EnvelopePowerMeasureSetupImpl>(new EnvelopePowerMeasureSetupImpl(*other.m_EnvelopePowerMeasureSetup)))
{
}

EnvelopePowerMeasureSetup::EnvelopePowerMeasureSetup(EnvelopePowerMeasureSetup&& other) noexcept
: m_EnvelopePowerMeasureSetup(std::move(other.m_EnvelopePowerMeasureSetup))
{
}

EnvelopePowerMeasureSetup& EnvelopePowerMeasureSetup::operator=(const EnvelopePowerMeasureSetup& other)
{
    m_EnvelopePowerMeasureSetup.reset(new EnvelopePowerMeasureSetupImpl(*other.m_EnvelopePowerMeasureSetup));
    return *this;
}

EnvelopePowerMeasureSetup& EnvelopePowerMeasureSetup::operator=(EnvelopePowerMeasureSetup&& other) noexcept
{
    m_EnvelopePowerMeasureSetup = std::move(other.m_EnvelopePowerMeasureSetup);
    return *this;
}


    }
}