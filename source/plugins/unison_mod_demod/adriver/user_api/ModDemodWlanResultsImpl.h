#pragma once 

#include "UTL_ModDemodWlanResults.h"
#include "UTL_ModDemodSpectrumResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "WlanExec.h"
#include "CalcManager.h"

#include "BufferedData.h"

namespace UTL {
    namespace APPS {

class WlanResults::WlanResultsImpl : public BaseResults::ResultsImpl
{
    public:
    WlanResultsImpl(const StringS &SetupName, const PinM &MeasurePin)
           : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<WlanExec>(SetupName, MeasurePin, ExecType::Wlan)), 
           m_specResults(SetupName+DOT11_SPEC_TAG, MeasurePin)
           {};
           
    auto setup() -> WlanExec*
    {  return static_cast<WlanExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> WlanExec const*
    {  return static_cast<WlanExec const*>(BaseResults::ResultsImpl::setup()); }

    void SetDataTimeout(const FloatS& timeout) override 
    { 
        BaseResults::ResultsImpl::SetDataTimeout(timeout); 
        m_specResults.SetDataTimeOut(timeout);
    }
    
    SpectrumResults m_specResults;
};

}
}