#pragma once 

#include "UTL_ModDemodNr5gResults.h"
#include "UTL_ModDemodSpectrumResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "Nr5gExec.h"
#include "CalcManager.h"

#include "BufferedData.h"

namespace UTL {
    namespace APPS {

class Nr5gResults::Nr5gResultsImpl : public BaseResults::ResultsImpl
{
    public:
    Nr5gResultsImpl(const StringS &SetupName, const PinM &MeasurePin)
           : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<Nr5gExec>(SetupName, MeasurePin, ExecType::Nr5g)), 
           m_specResults(SetupName+NR5G_SPEC_TAG, MeasurePin)
           {};
           
    auto setup() -> Nr5gExec*
    {  return static_cast<Nr5gExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> Nr5gExec const*
    {  return static_cast<Nr5gExec const*>(BaseResults::ResultsImpl::setup()); }

    SpectrumResults m_specResults;

    BoolS waitForResults(const FloatS &timeOutPeriod) const
    {
        const StringS localResultName = StringS((setup()->GetEvmResultsBuffName()).c_str());
        UnsignedM resultSize(DATABUFF.WaitForData(localResultName, setup()->CapturePin(), timeOutPeriod)); 

        if(resultSize.AnyEqual(0))
            return(true);
        return(false);
    };

    void SetDataTimeout(const FloatS& timeout) override 
    { 
        BaseResults::ResultsImpl::SetDataTimeout(timeout); 
        m_specResults.SetDataTimeOut(timeout);
    }
};

}
}