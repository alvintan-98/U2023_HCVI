#pragma once

#include "UTL_ModDemodBaseCalc.h"
#include "GenericCalcBuffered.h"

namespace UTL {
    namespace APPS {


//////////////////////////////////////////////
// This is the implementation class for the //
// BaseCalc. Ideally this will only hold    //
// a pointer to the GenericCalcBuffered and // 
// derived classes will access most methods //
// and data through the setup() interface.  //
// the setup() needs to be defined in each  //
// derived impl class to statically cast the//
// GenericCalc pointer to the derived class.//
// the only methods needed here are ones    //
// that need to be virtual                  //
//////////////////////////////////////////////

class BaseCalc::Impl
{
    public:
    Impl(std::shared_ptr<GenericCalcBuffered> DerivedSetup)
    : m_setup(DerivedSetup) {};
    
    Impl() {};
    
    auto setup() -> GenericCalcBuffered* { return m_setup.get(); };
    auto setup() const -> GenericCalcBuffered const* { return m_setup.get(); };
    
    virtual void Prepare() = 0;
    
    virtual StringS GetCalcName(){ return m_setup->CalcName().c_str(); };
    
    virtual StringS1D GetCalcNames()=0;
    
    virtual PinM GetCapturePin() const
    { return m_setup->CapturePin(); };
    
    virtual void SetOffsetSamples(const UnsignedM &OffsetSamples){
    m_setup->SetOffsetSamples(OffsetSamples);
    };
   
    virtual void SetOffsetTime(const FloatM &OffsetTime)
    { m_setup->SetOffsetTime(OffsetTime); };
    
    virtual UnsignedS CalcSamples() const
    { return m_setup->CalcSamples(); };
    
    virtual UnsignedM CalcOffsetSamples() const
    {  return m_setup->CalcOffsetSamples(); };
    
    virtual FloatS CalcTime()
    { return m_setup->CalcTime(); };
    
    virtual FloatM CalcOffsetTime()
    { return m_setup->CalcOffsetTime(); };
    
    virtual FloatS SampleRate()
    { return m_setup->SampleRate(); };
    
    virtual FloatS RfFrequency()
    { return setup()->RfFrequency(); };
    
    std::shared_ptr<GenericCalcBuffered> m_setup;
    
    virtual ~Impl() {};
};    
    
    }
}