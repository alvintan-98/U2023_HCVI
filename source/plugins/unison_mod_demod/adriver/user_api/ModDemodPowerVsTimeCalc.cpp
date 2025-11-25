#include "UTL_ModDemodPowerVsTimeCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodPowerVsTimeCalcImpl.h"

namespace UTL {
    namespace APPS {
    
    
PowerVsTimeCalc::PowerVsTimeCalc(const StringS &SetupName, const PinM &MeasurePin) 
: BaseCalc(std::move(std::unique_ptr<PowerVsTimeCalcImpl>(new PowerVsTimeCalcImpl(SetupName, MeasurePin))))
{
}

PowerVsTimeCalc::~PowerVsTimeCalc()
{}

auto PowerVsTimeCalc::calc() -> PowerVsTimeCalcImpl*
{  return static_cast<PowerVsTimeCalcImpl*>(BaseCalc::calc()); }

auto PowerVsTimeCalc::calc() const -> PowerVsTimeCalcImpl const*
{  return static_cast<PowerVsTimeCalcImpl const*>(BaseCalc::calc()); }



void PowerVsTimeCalc::SetCalcSamples(const UnsignedS &Samples)
{
    calc()->setup()->SetCalcSamples(Samples);
}
    
void PowerVsTimeCalc::SetNumCaptures(const UnsignedS &NumCaptures)
{
    calc()->setup()->SetNumLoops(NumCaptures);
}

    }
}