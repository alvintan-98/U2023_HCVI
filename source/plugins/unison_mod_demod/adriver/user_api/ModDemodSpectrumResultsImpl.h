#pragma once 

#include "UTL_ModDemodSpectrumResults.h"
#include "UTL_ModDemodBaseResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "SpectrumExec.h"
#include "CalcManager.h"



namespace UTL {
    namespace APPS {

class SpectrumResults::SpectrumResultsImpl : public BaseResults::ResultsImpl
{
    public:
    SpectrumResultsImpl(const StringS &SetupName, const PinM &MeasurePin) 
    : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<SpectrumExec>(SetupName, MeasurePin, ExecType::Spectrum))
    {}
    
    auto setup() -> SpectrumExec*
    {  return static_cast<SpectrumExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> SpectrumExec const*
    {  return static_cast<SpectrumExec const*>(BaseResults::ResultsImpl::setup()); }

};

}
}