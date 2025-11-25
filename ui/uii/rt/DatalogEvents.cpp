#include "ProgramEventsPublisherImpl.h"
#include "ExternalVarSupport.h"
#include "UTL_LimitTable.h"
#include "dev/UTLBurstSupport.h"

#include <limits>

using namespace LTXC;
using namespace UTL;

namespace
{
    // Ensure this warning is turned on
    #pragma GCC diagnostic error "-Wswitch"
    Uxi::TestMethodResult convert(TM_RESULT val)
    {
        switch(val)
        {
        case UTL::TM_RESULT::TM_PASS:       return Uxi::TestMethodResult::Pass;
        case UTL::TM_RESULT::TM_FAIL:       return Uxi::TestMethodResult::Fail;
        case UTL::TM_RESULT::TM_NOTEST:     return Uxi::TestMethodResult::NoTest;
        case UTL::TM_RESULT::TM_PARAM_FAIL: return Uxi::TestMethodResult::ParamFail;
        case UTL::TM_RESULT::TM_REPAIRABLE: return Uxi::TestMethodResult::Repairable;
        case UTL::TM_RESULT::TM_TIMEOUT:    return Uxi::TestMethodResult::Timeout;
        }
        // We should never hit here assuming we compile with -Wswitch
        return Uxi::TestMethodResult::Fail;
    }

    // This function uses the type defined in the datalog data
    // to pull the value out of the 'sv' arg and convert it to double
    // Returns NaN if the sv value is UTL_VOID or UTL_VOID_VALUE
    double getDoubleValue(BasicVar const & sv)
    {
        if (!sv.Valid())
            return std::numeric_limits<double>::quiet_NaN();

        switch(sv.GetType())
        {
            case SV_INT:
            {
                int val = static_cast<IntS const &>(sv);
                if (val != UTL_VOID_VALUE)
                    return static_cast<double>(val);
                break;
            }
            case SV_UINT:
            {
                unsigned val = static_cast<UnsignedS const &>(sv);
                if (val != UTL_VOID_VALUE)
                    return static_cast<double>(val);
                break;
            }
            case SV_FLOAT:
            {
                double val = static_cast<FloatS const &>(sv);
                if (val != UTL_VOID_VALUE)
                    return val;
                break;
            }
            default: // Datalog only deals with Int, Unsigned, and Double values
                break;
        }

        return std::numeric_limits<double>::quiet_NaN();
    };

    // To get scalar values, we need to cast to the right types...
    // Parametric is M
    template<class T>
    struct ScalarSVTypes
    {
        typedef IntM Int;
        typedef UnsignedM Unsigned;
        typedef FloatM Float;
    };
    // ParametricArray is M1D
    template<>
    struct ScalarSVTypes<UTL::DatalogParametricArray>
    {
        typedef IntM1D Int;
        typedef UnsignedM1D Unsigned;
        typedef FloatM1D Float;
    };

    // This lambda will convert from the specific SV type to double if the SV is scalar
    // Returns true for the pair if it was scalar, false and NaN otherwise
    template<class T>
    std::pair<bool,double> getScalarValue(BasicVar const & sv)
    {
        typedef ScalarSVTypes<T> types;
        typedef typename types::Int Int;
        typedef typename types::Unsigned Unsigned;
        typedef typename types::Float Float;
        typedef std::pair<bool,double> pair_type;
        if (sv.Valid() && sv.GetDataConfig() == SV_SCALAR_S)
        {
            switch(sv.GetType())
            {
            case SV_INT: return pair_type(true, static_cast<Int const &>(sv).GetScalarValue());
            case SV_UINT: return pair_type(true, static_cast<Unsigned const &>(sv).GetScalarValue());
            case SV_FLOAT: return pair_type(true, static_cast<Float const &>(sv).GetScalarValue());
            default: // Datalog only deals with Int, Unsigned, and Double values
                break;
            }
        }
        return pair_type(false, std::numeric_limits<double>::quiet_NaN());
    };

    template<class F>
    void copyFromS1D(BasicVar const & sv, F func)
    {
        if (!sv.Valid())
            return;
        switch(sv.GetType())
        {
            case SV_INT:
            {
                IntS1D const & arr = static_cast<IntS1D const &>(sv);
                const int * start = nullptr, * end = nullptr;
                arr.GetPointers(start, end);
                func(start, end);
                break;
            }
            case SV_UINT:
            {
                UnsignedS1D const & arr = static_cast<UnsignedS1D const &>(sv);
                const unsigned int * start = nullptr, * end = nullptr;
                arr.GetPointers(start, end);
                func(start, end);
                break;
            }
            case SV_FLOAT:
            {
                FloatS1D const & arr = static_cast<FloatS1D const &>(sv);
                const double * start = nullptr, * end = nullptr;
                arr.GetPointers(start, end);
                func(start, end);
                break;
            }
            default:
                break;
        }
    }
    struct SetValueFunctor
    {
        template<class T>
        void operator()(const T * start, const T * end)
        {
            if (results.empty())
                results.resize(end - start);
            auto it = results.begin();
            for(; start != end; ++start, ++it)
            {
                it->value = *start;
            }
        }
        std::vector<LTXC::Uxi::TestDataStructs::ResultType> & results;
    };
    struct SetLowLimitFunctor
    {
        template<class T>
        void operator()(const T * start, const T * end)
        {
            if (results.empty())
                results.resize(end - start);
            auto it = results.begin();
            for(; start != end; ++start, ++it)
            {
                it->limits.low = *start;
            }
        }
        std::vector<LTXC::Uxi::TestDataStructs::ResultType> & results;
    };
    struct SetHighLimitFunctor
    {
        template<class T>
        void operator()(const T * start, const T * end)
        {
            auto it = results.begin();
            for(; start != end; ++start, ++it)
            {
                it->limits.high = *start;
            }
        }
        std::vector<LTXC::Uxi::TestDataStructs::ResultType> & results;
    };

    struct SetResultFunctor
    {
        template<class T>
        void operator()(const T * start, const T * end)
        {
            auto it = results.begin();
            for(; start != end; ++start, ++it)
            {
                it->result = convert(*start);
            }
        }
        std::vector<LTXC::Uxi::TestDataStructs::ResultType> & results;
    };

    std::pair<BasicVar const &,BasicVar const &> getMLimitData(DatalogParametric const & dlogData)
    {
        return std::pair<BasicVar const &,BasicVar const &>{
            dlogData.GetBaseMData(DatalogParametric::LowLimit),
            dlogData.GetBaseMData(DatalogParametric::HighLimit)
        };
    }

    std::pair<BasicVar const &,BasicVar const &> getMLimitData(DatalogParametricArray const & dlogData)
    {
        return std::pair<BasicVar const &,BasicVar const &>{
            dlogData.GetBaseM1DData(DatalogParametricArray::LowLimit),
            dlogData.GetBaseM1DData(DatalogParametricArray::HighLimit)
        };
    }

    // Returns a string in the form 'SubFlow.TestGroup'
    std::string getTestGroupName()
    {
        std::string ret;
        // Fill out the SubFlow.TestGroup name
        EVO_FlowNode * flowNodePtr = EV_CURTP->GetActiveEVOFlowNode();
        if (!flowNodePtr)
            return ret;
        EVO_SubFlow * subFlowPtr = flowNodePtr->GetSubFlowParent();
        if (!subFlowPtr)
            return ret;

        ret = subFlowPtr->GetDisplayName() ? : "";
        ret += '.';
        ret += flowNodePtr->GetDisplayName() ? : "";
        return ret;
    }

    template<class T>
    std::string getLimitStructName(T const & dlogData)
    {
        std::string limitStructName;
        int limitStructId = dlogData.GetLimitStructID();
        if (limitStructId >= 0)
        {
            UTL_LimitTable *activeLimitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
            if (activeLimitTable)
            {
                UTL_LimitStruct * limitStruct = activeLimitTable->GetLimit(limitStructId);
                if (limitStruct)
                    limitStructName = limitStruct->GetName() ? : "";
            }
        }
        return limitStructName;
    }

    // This is called by parametric and parametric array for filling out some common values
    // between them.
    template<class T>
    bool fillOutCommonData(LTXC::Uxi::TestDataData & data, T const & dlogData)
    {
        std::string testGroupName = getTestGroupName();
        // If there's no test group name, we're in a weird state, so we return failure
        if (testGroupName.empty())
            return false;

        std::string limitStructName = getLimitStructName(dlogData);

        data.eventTime = LTXC::Uxi::getCurrentTime();

        data.limitStructName = std::move(limitStructName);
        data.testGroupName = std::move(testGroupName);

        UnsignedS const & testId = dlogData.GetTestID();
        PinML const & pins = dlogData.GetPins();

        data.resultId = testId;

        // Fill in the pin list:
        data.pinNames.reserve(pins.GetNumPins());
        for (PinMLIter pIt = pins.Begin(); !pIt.End(); ++pIt)
        {
            data.pinNames.push_back(UTL_SV_Helpers::GetStdString((*pIt).GetName()));
        }

        return true;
    }

    template<class T>
    std::pair<bool,bool> fillOutScalarLimits(LTXC::Uxi::TestDataData & data, T const & dlogData)
    {
        std::pair<bool,bool> ret {};
        // If limits are scalar, fill out scalar limits...
        // Keep track of if the limit was scalar or not for later in the per-site iteration
        auto limitPair = getMLimitData(dlogData);
        // Low limit
        auto lowLimitPair = getScalarValue<T>(limitPair.first);
        ret.first = lowLimitPair.first;
        data.scalarLimits.low = lowLimitPair.second;

        // High limit
        auto highLimitPair = getScalarValue<T>(limitPair.second);
        ret.second = highLimitPair.first;
        data.scalarLimits.high = highLimitPair.second;
        return ret;
    }
}


namespace LTXC { namespace Uxi {

bool isDatalogSubscribed()
{
    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();

    return publisher->isSubscribed(Uxi::ProgramEventType::TestData);
}

void testData(const UTL::DatalogParametric & dlogData)
{
    Uxi::TestDataData data = Uxi::TestDataData();
    data.testType = Uxi::TestDataStructs::TestType::Parametric;
    // There's some common data for all the datalog events
    // Do it all in one function instead of having a copy/paste
    // If there was no active flow/subflow, return.
    // This'll likely never happen, but we don't want to send data across that would make no sense.
    if (!fillOutCommonData(data, dlogData))
        return;

    auto scalarLimits = fillOutScalarLimits(data, dlogData);

    // Based on reviewing the code in Dlog.cpp, passFailResult will always have a value per site (ie. no UTL_VOIDs)
    TMResultM const & passFailResult = dlogData.GetResult();
    StringS const & unitsWithoutPrefix = dlogData.GetUnits();

    StringS unitsWithPrefix;
    double scale = DatalogBaseUserData::CalculateBaseUnitScale(unitsWithoutPrefix, unitsWithPrefix);

    data.resultCount = 1;
    // Fill in the results, per site:
    data.siteArray.resize(ActiveSites.GetNumSites());
    auto siteArrayIt = data.siteArray.begin();
    for (SiteIter sIt = ActiveSites.Begin(); !sIt.End(); ++sIt, ++siteArrayIt)
    {
        SITE site = *sIt;

        auto & siteData = *siteArrayIt;
        siteData.siteNum = static_cast<int>(site);

        auto & resultDataArray = siteData.results;
        resultDataArray.resize(1);
        Uxi::TestDataStructs::ResultType & resultData = resultDataArray.front();


        BasicVar const & valueSV = dlogData.GetBaseSData(DatalogParametric::Test, site);
        BasicVar const & lowLimitSV = dlogData.GetBaseSData(DatalogParametric::LowLimit, site);
        BasicVar const & highLimitSV = dlogData.GetBaseSData(DatalogParametric::HighLimit, site);

        double value = getDoubleValue(valueSV);
        resultData.value = value;

        // Convert TM_RESULT to Uxi::TestMethodResult
        resultData.result = convert(passFailResult[site]);

        // If we didn't have a scalar low limit, get the per site limit here
        if (!scalarLimits.first)
        {
            double lowLimit = getDoubleValue(lowLimitSV);
            resultData.limits.low = lowLimit;
        }
        else
            resultData.limits.low = std::numeric_limits<double>::quiet_NaN();

        // If we didn't have a scalar high limit, get the per site limit here
        if (!scalarLimits.second)
        {
            double highLimit = getDoubleValue(highLimitSV);
            resultData.limits.high = highLimit;
        }
        else
            resultData.limits.high = std::numeric_limits<double>::quiet_NaN();

        double realScale = scale;
        if (realScale == 0.0)
            realScale = DatalogBaseUserData::CalculateAutoRangeUnitScale(unitsWithoutPrefix, unitsWithPrefix, valueSV, lowLimitSV, highLimitSV);

        siteData.unitsScale.unitsWithPrefix = unitsWithPrefix;
        siteData.unitsScale.unitsWithoutPrefix = unitsWithoutPrefix;
        siteData.unitsScale.scale = realScale;
    }

    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();
    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testData, Uxi::ProgramEventType::TestData, data);
}

void testData(const UTL::DatalogParametricArray & dlogData)
{
    Uxi::TestDataData data = Uxi::TestDataData();
    data.testType = Uxi::TestDataStructs::TestType::Parametric;
    // There's some common data for all the datalog events
    // Do it all in one function instead of having a copy/paste
    // If there was no active flow/subflow, return.
    // This'll likely never happen, but we don't want to send data across that would make no sense.
    if (!fillOutCommonData(data, dlogData))
        return;

    auto scalarLimits = fillOutScalarLimits(data, dlogData);

    // Based on reviewing the code in Dlog.cpp, passFailResult will always have a value per site (ie. no UTL_VOIDs)
    TMResultM1D const & passFailResult = dlogData.GetResults();
    StringS const & unitsWithoutPrefix = dlogData.GetUnits();

    StringS unitsWithPrefix;
    double scale = DatalogBaseUserData::CalculateBaseUnitScale(unitsWithoutPrefix, unitsWithPrefix);

    // The limits, values, and the results will have the same S1D size, guaranteed in bifs/dlog/Dlog.cpp:
    data.resultCount = passFailResult.GetSize(0);

    // Fill in the results, per site:
    data.siteArray.resize(ActiveSites.GetNumSites());
    auto siteArrayIt = data.siteArray.begin();
    for (SiteIter sIt = ActiveSites.Begin(); !sIt.End(); ++sIt, ++siteArrayIt)
    {
        SITE site = *sIt;

        auto & siteData = *siteArrayIt;
        siteData.siteNum = static_cast<int>(site);

        auto & resultDataArray = siteData.results;

        BasicVar const & valueSV = dlogData.GetBaseS1DData(DatalogParametricArray::Test, site);
        BasicVar const & lowLimitSV = dlogData.GetBaseS1DData(DatalogParametricArray::LowLimit, site);
        BasicVar const & highLimitSV = dlogData.GetBaseS1DData(DatalogParametricArray::HighLimit, site);
        copyFromS1D(valueSV, SetValueFunctor{resultDataArray});

        // Convert TM_RESULT to Uxi::TestMethodResult
        auto resultSite = passFailResult[site];
        for(size_t it = 0; it < resultDataArray.size(); ++it)
            resultDataArray[it].result = convert(resultSite[it]);

        // If we didn't have a scalar low limit, get the per site limit here
        if (!scalarLimits.first)
            copyFromS1D(lowLimitSV, SetLowLimitFunctor{resultDataArray});
        else
        {
            for(auto & result : resultDataArray)
                result.limits.low = std::numeric_limits<double>::quiet_NaN();
        }

        // If we didn't have a scalar high limit, get the per site limit here
        if (!scalarLimits.second)
            copyFromS1D(highLimitSV, SetHighLimitFunctor{resultDataArray});
        else
        {
            for(auto & result : resultDataArray)
                result.limits.high = std::numeric_limits<double>::quiet_NaN();
        }

        double realScale = scale;
        if (realScale == 0.0)
            realScale = DatalogBaseUserData::CalculateAutoRangeUnitScale(unitsWithoutPrefix, unitsWithPrefix, valueSV, lowLimitSV, highLimitSV);

        siteData.unitsScale.unitsWithPrefix = unitsWithPrefix;
        siteData.unitsScale.unitsWithoutPrefix = unitsWithoutPrefix;
    }

    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();
    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testData, Uxi::ProgramEventType::TestData, data);
}

void testData(const UTL::DatalogFunctional & dlogData)
{
    Uxi::TestDataData data = Uxi::TestDataData();
    data.testType = Uxi::TestDataStructs::TestType::Functional;
    // There's some common data for all the datalog events
    // Do it all in one function instead of having a copy/paste
    // If there was no active flow/subflow, return.
    // This'll likely never happen, but we don't want to send data across that would make no sense.
    if (!fillOutCommonData(data, dlogData))
        return;

    // Functional has no limits
    data.scalarLimits.low = std::numeric_limits<double>::quiet_NaN();
    data.scalarLimits.high = std::numeric_limits<double>::quiet_NaN();

    // Based on reviewing the code in Dlog.cpp, passFailResult will always have a value per site (ie. no UTL_VOIDs)
    TMResultM const & passFailResult = dlogData.GetResult();

    data.resultCount = 1;

    // For now, we are not including any pattern info with the functioal data results, only the pass/fail value

    // Fill in the results, per site:
    data.siteArray.resize(ActiveSites.GetNumSites());
    auto siteArrayIt = data.siteArray.begin();
    for (SiteIter sIt = ActiveSites.Begin(); !sIt.End(); ++sIt, ++siteArrayIt)
    {
        SITE site = *sIt;

        auto & siteData = *siteArrayIt;
        siteData.siteNum = static_cast<int>(site);

        auto & resultDataArray = siteData.results;
        resultDataArray.resize(1);
        Uxi::TestDataStructs::ResultType & resultData = resultDataArray.front();

        // Functional has no limits
        resultData.limits.low = std::numeric_limits<double>::quiet_NaN();
        resultData.limits.high = std::numeric_limits<double>::quiet_NaN();
        
        resultData.result = convert(passFailResult[site]);
        // No numeric value. RITdb uses the cycle count per record here, but we don't fill it in for TEMS yet
        resultData.value = std::numeric_limits<double>::quiet_NaN();
    }

    Uxi::ProgramEventsPublisherImpl *publisher = Uxi::ProgramEventsPublisherImpl::instance();
    publisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testData, Uxi::ProgramEventType::TestData, data);
}

} }
