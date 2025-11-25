#pragma once

#include "templates/VarCommonSinglesite.h"

template<UTL::SV_TYPE TYPE>
struct CommonSL : public CommonSinglesite<TYPE,UTL::SV_LIST_S>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_LIST_S;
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
            // M conversions are by site
            template<class T>
            static T Convert(const EXT * this_ptr)
            {
                const INT *ptr = UTILS::GetPtr(this_ptr);

                typedef typename sv_traits::external_types<T> T_EXT_TD;
                typedef typename T_EXT_TD::types::data_type T_DT;
                typedef typename T_EXT_TD::types::internal_type T_INT;

                T retVal(UTL::UTL_VOID);
                if (COMMON::ValidPtr(ptr) && (ptr -> Empty() == false)) {
                    int size = ptr -> GetSize();
                    if (size > 0)
                    {
                        if ( ptr->GetDataConfig() == UTL::SV_SCALAR_S )
                            retVal.Resize(size, (T_DT)ptr->GetSingleValue());
                        else
                        {
                            retVal.Resize(size);
                            T_INT * retPtr = UTILS::GetPtr(retVal);
                            if (retPtr)
                                for(int it = 0; it < size; ++it)
                                    (*retPtr)[it] = (T_DT)(*ptr)[it];
                        }
                    }
                    else
                        retVal = T();
                }
                return retVal;
            }
        };
    };

    struct Methods : public METHODS
    {
        template<class T> static
        typename boost::disable_if<boost::is_same<T,UTL::BasicEnumS>,const int>::type
        Find(const EXT * this_ptr, const T &ot, int position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
                return ptr -> Find((DT)ot, position);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return -1;
        }

        template<class T> static
        typename boost::disable_if<boost::is_same<T,UTL::BasicEnumS>,const int>::type
        RFind(const EXT * this_ptr, const T &ot, int position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
                return ptr -> RFind((DT)ot, position);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return -1;
        }

        template<class T> static
        typename boost::disable_if<boost::is_same<T,UTL::BasicEnumS>,const int>::type
        Count(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
                return ptr -> Count((DT)ot);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return 0;
        }

        template<class T> static
        typename boost::enable_if<boost::is_same<T,UTL::BasicEnumS>,const int>::type
        Find(const EXT * this_ptr, const T &ot, int position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
                return ptr -> Find(ot.GetIntVal(), position);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return -1;
        }

        template<class T> static
        typename boost::enable_if<boost::is_same<T,UTL::BasicEnumS>,const int>::type
        RFind(const EXT * this_ptr, const T &ot, int position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
                return ptr -> RFind(ot.GetIntVal(), position);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return -1;
        }

        template<class T> static
        typename boost::enable_if<boost::is_same<T,UTL::BasicEnumS>,const int>::type
        Count(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
                return ptr -> Count(ot.GetIntVal());
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return 0;
        }
    };
};


