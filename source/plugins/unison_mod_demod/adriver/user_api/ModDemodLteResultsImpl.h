#pragma once 

#include "UTL_ModDemodLteResults.h"
#include "UTL_ModDemodSpectrumResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "LteExec.h"
#include "CalcManager.h"

#include "BufferedData.h"

namespace UTL {
    namespace APPS {

class LteResults::LteResultsImpl : public BaseResults::ResultsImpl
{
    public:
    LteResultsImpl(const StringS &SetupName, const PinM &MeasurePin)
           : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<LteExec>(SetupName, MeasurePin, ExecType::lte)), 
           m_specResults(SetupName+LTE_SPEC_TAG, MeasurePin)
           {};
           
    auto setup() -> LteExec*
    {  return static_cast<LteExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> LteExec const*
    {  return static_cast<LteExec const*>(BaseResults::ResultsImpl::setup()); }

    SpectrumResults m_specResults;

    BoolS WaitForResults(const FloatS &timeOutPeriod) const
    {
        const StringS localResultName = StringS((setup()->GetEvmResultsBuffName()).c_str());
        UnsignedM resultSize(DATABUFF.WaitForData(localResultName, setup()->CapturePin(), timeOutPeriod)); 
        
        if(resultSize.AnyEqual(0)) //if(DATABUFF.IsDataComplete(localResultName, result()->setup()->CapturePin()).AnyEqual(false))
            return(true);  // we timed out ! 
        return(false);
    }

    void SetDataTimeout(const FloatS& timeout) override 
    { 
        BaseResults::ResultsImpl::SetDataTimeout(timeout); 
        m_specResults.SetDataTimeOut(timeout);
    }
};

}
}