#pragma once 

#include "UTL_ModDemodWlanTxResults.h"
// #include "UTL_ModDemodSpectrumResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "WlanTxCalcExec.h"
#include "CalcManager.h"

#include "BufferedData.h"

namespace UTL {
    namespace APPS {

class WlanTxResults::WlanTxResultsImpl : public BaseResults::ResultsImpl
{
    public:
    WlanTxResultsImpl(const StringS &SetupName, const PinM &MeasurePin)
           : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<WlanTxCalcExec>(SetupName, MeasurePin, ExecType::WlanTxCalc))
        //    , m_specResults(SetupName+DOT11_SPEC_TAG, MeasurePin)
        {};
           
    auto setup() -> WlanTxCalcExec*
    {  return static_cast<WlanTxCalcExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> WlanTxCalcExec const*
    {  return static_cast<WlanTxCalcExec const*>(BaseResults::ResultsImpl::setup()); }

    void SetDataTimeout(const FloatS& timeout) override 
    { 
        BaseResults::ResultsImpl::SetDataTimeout(timeout); 
        // m_specResults.SetDataTimeOut(timeout);
    }
    
    // SpectrumResults m_specResults;
};

}
}