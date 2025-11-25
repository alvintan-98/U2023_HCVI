// Copyright Cohu 2023
#pragma once

#include <algorithm>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>

#include <Unison.h>
#include <UTL_ModDemodEnums.h>
#include <UTL_ModDemodRfWaveformInfo.h>
#include "UTL_ModDemodLteRfMeasurement.h"
#include "UTL_ModDemodNr5gRfMeasurement.h"
#include "Internal_BaseMeasure.h"
#include "UTL_ModDemodLteCalc.h"
#include "UTL_ModDemodLteResults.h"
#include "dev/UnisonErrors.h"



namespace UTL
{
namespace APPS
{
    template<typename ResultType>
    struct ResultsStorage
    {
        ResultType* get(const PinM& pin)
        { 
            return const_cast<ResultType*>(static_cast<const ResultsStorage&>(*this).get(pin));
        }

        const ResultType* get(const PinM& pin) const
        { 
            auto pinIter = m_calcResults.find(std::string(pin.GetText()));
            if(pinIter == m_calcResults.end()) {
                 UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Results::Error::No associated calc with this name.", UTL_VOID, NO_SITES,  calcName,  __FILE__, __LINE__);
                 
                 return nullptr;
            }

            ResultType* ptr = pinIter->second.get();
            if(!ptr) {
                 UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Results::Error::No associated calc with this name.", UTL_VOID, NO_SITES,  calcName,  __FILE__, __LINE__);
            }
            return ptr;
        }

        void StoreResults(const StringS& name, const PinML& pins)
        {
            calcName = name;
            for(PinMLIter iter = pins.Begin();!iter.End();++iter)
            {
                m_calcResults.emplace(std::string((*iter).GetText()), std::unique_ptr<ResultType>(new ResultType(name, *iter)));
            }
        }

        private:

        std::unordered_map<std::string, std::unique_ptr<ResultType>> m_calcResults;
        StringS calcName;
    };
   
   

    
} // namespace APPS
} // namespace UTL