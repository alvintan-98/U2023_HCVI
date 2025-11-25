#include "UTL_ModDemodPowerVsTimeResults.h"
#include "ModDemodPowerVsTimeResultsImpl.h"

#include "CalcManager.h"

namespace UTL {
    namespace APPS {
    
PowerVsTimeResults::PowerVsTimeResults(const StringS &SetupName, const PinM &MeasurePin) 
: BaseResults(std::move(std::unique_ptr<PowerVsTimeResultsImpl>(new PowerVsTimeResultsImpl(SetupName, MeasurePin))))
{}
 
PowerVsTimeResults::~PowerVsTimeResults()
{}


FloatM PowerVsTimeResults::GetAveragePower()
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetAveragePower();
}

FloatM PowerVsTimeResults::GetAveragePower(const UnsignedS &CaptureNum)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetAveragePower(CaptureNum);
}

FloatM PowerVsTimeResults::GetPeakPower()
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetPeakPower();
}

FloatM PowerVsTimeResults::GetPeakPower(const UnsignedS &CaptureNum)
{
    ResultsSitesContext ctx(GetCalcSites());
    return result()->setup()->GetPeakPower(CaptureNum);
}
    
void PowerVsTimeResults::ReadAveragePower(FloatM1D &power)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->ReadAveragePower(power);
}

void PowerVsTimeResults::ReadPeakPower(FloatM1D &power)
{
    ResultsSitesContext ctx(GetCalcSites());
    result()->setup()->ReadPeakPower(power);
}

auto PowerVsTimeResults::result() -> PowerVsTimeResultsImpl*
{  return static_cast<PowerVsTimeResultsImpl*>(BaseResults::result()); }

auto PowerVsTimeResults::result() const -> PowerVsTimeResultsImpl const*
{  return static_cast<PowerVsTimeResultsImpl const*>(BaseResults::result()); }


}
}