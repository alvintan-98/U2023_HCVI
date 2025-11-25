#pragma once

#include "templates/VarCommonMultisite.h"

template<UTL::SV_TYPE TYPE>
struct CommonM1D : public CommonMultisite<TYPE,UTL::SV_ARRAY_M1D>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_ARRAY_M1D;
    typedef CommonMultisite<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::SITE_EXT SITE_EXT;

    typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_M> M_ET;
    typedef typename M_ET::external_type M_EXT;
    typedef typename M_ET::internal_type M_INT;

    typedef typename sv_traits::types<TYPE,UTL::SV_SCALAR_S> S_ET;
    typedef typename S_ET::external_type S_EXT;
    typedef typename S_ET::internal_type S_INT;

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
    
                            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
                                retVal[*si1] = (*ptr)[*si1];
                        }
                    }
                    else
                        retVal = T();
                }
                return retVal;
            }
        };
        struct Binary : public OPERATORS::Binary
        {
            static bool Equal(const EXT * this_ptr, const M_EXT & val)
            {
                const INT * ptr = UTILS::GetPtr(this_ptr);
                const M_INT * optr = UTILS::GetPtr(val);
                if (COMMON::ValidPtr(ptr) && COMMON::ValidPtr(optr))
                    return (*ptr) == (*optr);
                return !(COMMON::ValidPtr(ptr) || COMMON::ValidPtr(optr));
            }
            static bool NotEqual(const EXT * this_ptr, const M_EXT & val)
            {
                return !Equal(this_ptr,val);
            }
            template<class T>
            static bool Equal(const EXT * this_ptr, const T & val)
            {
                return OPERATORS::Binary::Equal(this_ptr,val);
            }
            template<class T>
            static bool NotEqual(const EXT * this_ptr, const T & val)
            {
                return OPERATORS::Binary::NotEqual(this_ptr,val);
            }
        };
    };

    struct Methods : public METHODS
    {
        template<class T>
        static void Resize1D(EXT * this_ptr, size_t size, const T * arr)
        {
            METHODS::Resize1D(this_ptr,size,arr);
        }

        static void Resize1D(EXT * this_ptr, int size, UTL::SV_CONTENT content)
        {
            METHODS::Resize1D(this_ptr,size,content);
        }

        static void Resize1D(EXT * this_ptr, int size, const S_EXT & val, UTL::SV_CONTENT content)
        {
            METHODS::Resize1D(this_ptr,size,(DT)val,content);
        }

        template<class T>
        static void Resize1D(EXT * this_ptr, int size, const T & val, UTL::SV_CONTENT content)
        {
            METHODS::template Resize1D(this_ptr,size,val,content);
        }

        template<class T>
        static void Resize1D(EXT * this_ptr, const std::type_info & type, size_t size, const T * arr)
        {
            METHODS::Resize1D(this_ptr,type,size,arr);
        }

        static void Resize1D(EXT * this_ptr, const std::type_info & type, int size, UTL::SV_CONTENT content)
        {
            METHODS::Resize1D(this_ptr,type,size,content);
        }

        static void Resize1D(EXT * this_ptr, const std::type_info & type, int size, const S_EXT & val, UTL::SV_CONTENT content)
        {
            METHODS::Resize1D(this_ptr,type,size,(DT)val,content);
        }

        template<class T>
        static void Resize1D(EXT * this_ptr, const std::type_info & type, int size, const T & val, UTL::SV_CONTENT content)
        {
            METHODS::template Resize1D(this_ptr,type,size,val,content);
        }
    };

};
