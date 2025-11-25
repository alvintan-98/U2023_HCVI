#include "CommonDatalogUtils.h"
#include "UnisonVars.h"
#include "DatalogData.h"
#include "ExternalVarSupport.h"
#include <tuple>
#include "templates/Traits.h"

using namespace LTXC::Datalog;
using namespace UTL;

DatalogLimitPair::
DatalogLimitPair(const UTL::BasicVar &low_limit, const BasicVar &high_limit)
    : LLimit(low_limit)
    , HLimit(high_limit)
{
    if (low_limit.GetDataConfig() == SV_SCALAR_S)
    {
        LLimitScalar = UTL_SV_Helpers::GetScalarValue<double>(low_limit);
        LLimitIsScalar = true;
    }

    if (high_limit.GetDataConfig() == SV_SCALAR_S)
    {
        LLimitScalar = UTL_SV_Helpers::GetScalarValue<double>(high_limit);
        HLimitIsScalar = true;
    }
}

DatalogLimitPair::
DatalogLimitPair(const DatalogLimitPair &other)
    : LLimit(other.LLimit)
    , HLimit(other.HLimit)
    , LLimitScalar(other.LLimitScalar)
    , HLimitScalar(other.HLimitScalar)
    , LLimitIsScalar(other.LLimitIsScalar)
    , HLimitIsScalar(other.HLimitIsScalar)
{
}

DatalogLimitPair::
~DatalogLimitPair()
{
}

namespace
{
    template<SV_TYPE TYPE, class F>
    bool Dispatch(SV_CONFIG CFG, F func)
    {
        switch(CFG)
        {
            case SV_SCALAR_S:   return func.template operator()<TYPE,SV_SCALAR_S>();
            case SV_SCALAR_M:   return func.template operator()<TYPE,SV_SCALAR_M>();
            case SV_ARRAY_S1D:  return func.template operator()<TYPE,SV_ARRAY_S1D>();
            case SV_ARRAY_M1D:  return func.template operator()<TYPE,SV_ARRAY_M1D>();
            default: break;
        }
        return false;
    }
    template<class F>
    bool Dispatch(SV_TYPE TYPE, SV_CONFIG CFG, F func)
    {
        switch(TYPE)
        {
            case SV_INT:    return Dispatch<SV_INT>(CFG, func);
            case SV_UINT:   return Dispatch<SV_UINT>(CFG, func);
            case SV_FLOAT:  return Dispatch<SV_FLOAT>(CFG, func);
            default: break;
        }
        return false;
    }

    template<SV_TYPE LTYPE, SV_CONFIG LCFG>
    struct Pass2
    {
        typedef typename sv_traits::types<LTYPE,LCFG>::external_type LEXT;
        template<SV_TYPE RTYPE, SV_CONFIG RCFG>
        bool operator()() const
        {
            typedef typename sv_traits::types<RTYPE,RCFG>::external_type REXT;
            
            LEXT const & lhExt = static_cast<LEXT const &>(lh);
            REXT const & rhExt = static_cast<REXT const &>(rh);

            return lhExt < rhExt;
        }
        BasicVar const & lh;
        BasicVar const & rh;
    };

    struct Pass1
    {
        template<SV_TYPE LTYPE, SV_CONFIG LCFG>
        bool operator()() const
        {
            return Dispatch(rh.GetType(), rh.GetConfig(), Pass2<LTYPE,LCFG>{lh, rh});
        }
        BasicVar const & lh;
        BasicVar const & rh;
    };
}

bool DatalogLimitPair::
operator < (const DatalogLimitPair &other) const
{
    // If we're scalar, but other isn't, we're different so say we're less than
    // Below is basically doing an XOR and making sure we're consistent
    // with returning true of false regardless of what order the pairs are compared in
    switch(        LLimitIsScalar << 3| 
            (      HLimitIsScalar << 2) |
            (other.LLimitIsScalar << 1) |
            (other.HLimitIsScalar << 0))
    {
        case 0b1100:
        case 0b1000:
        case 0b0100: return true;
        case 0b0011:
        case 0b0010:
        case 0b0001: return false;
        // If all values are scalar, we can compare them:
        case 0b1111: return std::tie(LLimitScalar, HLimitScalar) < std::tie(other.LLimitScalar, other.HLimitScalar);
        // If two low limits or two high limits are scalar, we can compare them:
        case 0b1010:
        case 0b1011:
        case 0b1110: return LLimitScalar < other.LLimitScalar;
        case 0b0101:
        case 0b0111:
        case 0b1101: return HLimitScalar < other.HLimitScalar;
        default: break;
    }

    // If the left hand low limit is < right hand low limit, return true
    if (Dispatch(LLimit.GetType(), LLimit.GetConfig(), Pass1{LLimit, other.LLimit}))
        return true;

    // return left hand high limit < right hand high limit
    return Dispatch(HLimit.GetType(), HLimit.GetConfig(), Pass1{HLimit, other.HLimit});
}
