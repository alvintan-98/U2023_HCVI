#pragma once

#include "templates/VarCommonMultisite.h"

template<UTL::SV_TYPE TYPE>
struct CommonM : public CommonMultisite<TYPE,UTL::SV_SCALAR_M>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_M;
    typedef CommonMultisite<TYPE,CFG> COMMON;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::SITE_EXT SITE_EXT;

    typedef typename COMMON::Construct CONSTRUCT;
    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    typedef typename sv_traits::types<UTL::SV_BOOL,CFG>::external_type BOOL_TYPE;

    struct Operators : public OPERATORS
    {
        struct Unary : public OPERATORS::Unary
        {
            // M conversions are by site
            template<class T>
            static T Convert(const EXT * this_ptr)
            {
                typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_S> ST;
                typedef typename sv_traits::external_types<T> T_ET;
                typedef typename T_ET::types::data_type T_DT;
                typedef typename ST::external_type ST_EXT;
                typedef typename IsSInHdr<ST_EXT>::internal_type SITE_INT;

                T retVal(UTL::UTL_VOID);
                const INT *ptr = UTILS::GetPtr(this_ptr);
                if (COMMON::ValidPtr(ptr)) {
                    if ( ptr->GetDataConfig() == UTL::SV_SCALAR_S )
                        retVal = (T_DT)ptr->GetSingleValue();
                    else
                    {
                        retVal = T();
                        for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
                        {
                            const SITE_INT * sptr = UTILS::GetPtr((*ptr)[*si1]);
                            retVal[*si1] = (T_DT)sptr->GetValue();
                        }
                    }
                }
                return retVal;
            }
        };
    };
};

