#pragma once

#include "templates/VarCommonSinglesite.h"

template<UTL::SV_TYPE TYPE>
struct CommonS1D : public CommonSinglesite<TYPE,UTL::SV_ARRAY_S1D>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_S1D;
    typedef CommonSinglesite<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    struct Operators : public OPERATORS
    {
        struct Unary : public OPERATORS::Unary
        {
            template<class T>
            static T Convert(const EXT * this_ptr)
            {
                typedef typename sv_traits::external_types<T> T_ET;
                typedef typename T_ET::types::data_type T_DT;

                const INT *ptr = UTILS::GetPtr(this_ptr);
                T retVal(UTL::UTL_VOID);
                if (COMMON::ValidPtr(ptr)) {
                    int size = ptr->GetSize();
                    if (size > 0)
                    {
                        if ( ptr->GetDataConfig() == UTL::SV_SCALAR_S )
                            retVal.Resize(size, (T_DT)ptr->GetSingleValue());
                        else
                        {
                            retVal.Resize(size);
                            typedef typename sv_traits::external_types<T>::types::rw_external_iter T_RWIT;
                            typedef typename sv_traits::external_types<T>::types::data_type T_DT;
                            typedef typename sv_traits::external_types<EXT>::types::r_external_iter EXT_RIT;
                            T_RWIT rwit = retVal.Begin();
                            for (EXT_RIT rit = this_ptr->Begin(); !rit.End(); ++rit, ++rwit)
                                (*rwit) = (T_DT)(DT)(*rit);
                        }
                    }
                    else
                        retVal = T();
                }
                return retVal;
            }
        };
    };
};

