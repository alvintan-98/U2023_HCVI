#pragma once

#include "templates/VarCommonMultisite.h"

template<UTL::SV_TYPE TYPE>
struct CommonML : public CommonMultisite<TYPE,UTL::SV_LIST_M>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_LIST_M;
    typedef CommonMultisite<TYPE,CFG> COMMON;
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
            // M conversions are by site
            template<class T>
            static T Convert(const EXT * this_ptr)
            {
                const INT *ptr = UTILS::GetPtr(this_ptr);
                typedef typename sv_traits::external_types<T> T_EXT_TD;
                typedef typename sv_traits::types<T_EXT_TD::TYPE,UTL::SV_LIST_S>::external_type T_SL;
                typedef typename T_EXT_TD::types::data_type T_DT;

                T retVal(UTL::UTL_VOID);
                if (COMMON::ValidPtr(ptr))
                {
                    retVal = T();
                    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
                        retVal[*si1] = (T_SL)((*ptr)[*si1]);

                    if ( ptr->GetDataConfig() == UTL::SV_SCALAR_S )
                        retVal = (T_DT)ptr->GetSingleValue();
                }
                return retVal;
            }
        };
    };

    struct Methods : public METHODS
    {
        template<class T>
        static const UTL::IntM Find(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            UTL::IntM retVal(-1);
            if ( COMMON::ValidPtr(ptr))
                retVal = ptr -> Find(ot);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }
        template<class T>
        static const UTL::IntM Find(const EXT * this_ptr, const T &ot, const UTL::IntM & position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            UTL::IntM retVal(-1);
            if ( COMMON::ValidPtr(ptr) )
                retVal = ptr -> Find(ot, position);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }

        template<class T>
        static const UTL::IntM RFind(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            UTL::IntM retVal(-1);
            if ( COMMON::ValidPtr(ptr) )
                retVal = ptr -> RFind(ot);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }

        template<class T>
        static const UTL::IntM RFind(const EXT * this_ptr, const T &ot, const UTL::IntM & position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            UTL::IntM retVal(-1);
            if ( COMMON::ValidPtr(ptr) )
                retVal = ptr -> RFind(ot, position);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }

        template<class T>
        static const UTL::IntM Count(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            UTL::IntM retVal(0);
            if ( COMMON::ValidPtr(ptr) )
                retVal = ptr -> Count(ot);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }

        static const UTL::IntM GetSize(const EXT * this_ptr, int dim)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            UTL::IntM retVal(0);
            if ( (dim == 0 || dim == 1) && COMMON::ValidPtr(ptr) )
                retVal = ptr -> GetSize();
            return retVal;
        }
    };
};
