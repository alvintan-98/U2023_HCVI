#pragma once
#include "UnisonVars.h"

namespace LTXC { namespace Datalog {

    inline int ValidVariableMap(const UTL::BasicVar &data1, const UTL::BasicVar &data2)
    {
        int ret = (data1 == UTL::UTL_VOID) ? 0 : 1;
        ret |= (data2 == UTL::UTL_VOID) ? 0 : 2;
        return ret;
    }

    inline bool SamePairConfig(int mask, const UTL::BasicVar &ldata1, const UTL::BasicVar &ldata2, const UTL::BasicVar &rdata1, const UTL::BasicVar &rdata2)
    {
        switch(mask) {
        case 1:     return (ldata1.GetType() == rdata1.GetType()) && (ldata1.GetConfig() == rdata1.GetConfig());
        case 2:     return (ldata2.GetType() == rdata2.GetType()) && (ldata2.GetConfig() == rdata2.GetConfig());
        case 3:     return ((ldata1.GetType() == rdata1.GetType()) && (ldata1.GetConfig() == rdata1.GetConfig()) && 
                            (ldata2.GetType() == rdata2.GetType()) && (ldata2.GetConfig() == rdata2.GetConfig()));
        default:   return true;            // Indicates all were UTL_VOID
        }
    }
} }