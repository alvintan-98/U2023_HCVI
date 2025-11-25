#pragma once 

#include "UTL_ModDemodPowerVsTimeResults.h"
#include "UTL_ModDemodBaseResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "PowerVsTimeExec.h"



namespace UTL {
    namespace APPS {

class PowerVsTimeResults::PowerVsTimeResultsImpl : public BaseResults::ResultsImpl
{
    public:
    PowerVsTimeResultsImpl(const StringS &SetupName, const PinM &MeasurePin) 
    : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<PowerVsTimeExec>(SetupName, MeasurePin, ExecType::PowerVsTime))
    {}
    
    auto setup() -> PowerVsTimeExec*
    {  return static_cast<PowerVsTimeExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> PowerVsTimeExec const*
    {  return static_cast<PowerVsTimeExec const*>(BaseResults::ResultsImpl::setup()); }

};

}
}