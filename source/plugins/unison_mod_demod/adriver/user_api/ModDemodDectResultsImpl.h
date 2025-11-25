// Copyright 2022 Cohu

#pragma once

#include "UTL_ModDemodDectResults.h"
#include "BufferedData.h"
#include "CalcManager.h"
#include "DectExec.h"
#include "ModDemodBaseResultsImpl.h"

namespace UTL {
namespace APPS {

class DectResults::DectResultsImpl : public BaseResults::ResultsImpl {
 public:
  DectResultsImpl(const StringS& SetupName, const PinM& MeasurePin)
      : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<DectExec>(
            SetupName, MeasurePin, ExecType::Dect)) {}

  auto setup() -> DectExec* {
    return static_cast<DectExec*>(BaseResults::ResultsImpl::setup());
  }

  auto setup() const -> DectExec const* {
    return static_cast<DectExec const*>(BaseResults::ResultsImpl::setup());
  }
  
  BoolS WaitForResults(const FloatS& timeOutPeriod) const
  {
      const StringS localResultName = StringS((setup()->GetEvmResultsBuffName()).c_str());
      UnsignedM resultSize(DATABUFF.WaitForData(localResultName, setup()->CapturePin(), timeOutPeriod));
    
      if (resultSize.AnyEqual(0))
        return (true);  // we timed out !
        
      return (false);
   }

  FloatM GetEvm(DectExec::Dect_EVM_SCALAR_RESULTS resultType) const
  {
      FloatM res = 999.99;

      if (!setup()->GetDemodStatus()) return res;
      BoolS timedOut = WaitForResults(setup()->DataTimeout());

      if (timedOut) {
          UTL_ReportError(
              UTL_ERR_GENERIC_WARNING,
              "DectResults::GetEvm()->ERROR->Timeout while reading results. Attempt "
              "to read results before calculation has finished!",
              setup()->CapturePin(), NO_SITES,
              StringS((setup()->CalcName()).c_str()), __FILE__, __LINE__);

          return res;
      }

      if (setup()->IsWrongDeviceId()) 
      {
          return res;
      }

      std::string rname = setup()->GetEvmResultsBuffName();

      FloatM1D datas;
      DATABUFF.Read(StringS(rname.c_str()), setup()->CapturePin(), datas);

      res = datas[resultType];

      return (res);
  }
};

}  // namespace APPS
}  // namespace UTL
