#pragma once

#include "templates/VarCommonSinglesite.h"

template<UTL::SV_TYPE TYPE>
struct CommonS : public CommonSinglesite<TYPE,UTL::SV_SCALAR_S>
{
    static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_S;
    typedef CommonSinglesite<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    struct Operators : public OPERATORS
    {
        struct Binary : public OPERATORS::Binary
        {
            static EXT Add(const EXT * this_ptr, const UTL::BasicVar & ot)
            {
                return *this_ptr + ot.GetText();
            }

            template<class T>
            static EXT Add(const EXT * this_ptr, const T & ot)
            {
                return OPERATORS::Binary::Add(this_ptr,ot);
            }
        };

        struct Index : public OPERATORS::Index
        {
            static char & ByIndex(EXT * this_ptr, int index)
            {
                INT *ptr = UTILS::GetPtr(this_ptr);

                if ( COMMON::ValidPtr(ptr) )
                {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    int len = ptr -> Length();
                    if ( index < len )
                        return (ptr->GetValueReference())[index];
                    utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index past end of string");
                }
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
                static char blank;
                blank = '\0';
                return blank;
            }
            static const char ByIndex(const EXT * this_ptr, int index)
            {
                const INT *ptr = UTILS::GetPtr(this_ptr);
                if ( COMMON::ValidPtr(ptr) )
                {
                    int len = ptr -> Length();
                    if ( index < len )
                        return((DT)(*ptr))[index];
                    utl_SVReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Attempt to index past end of string");
                }
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
                return '\0';
            }
        };
    };
};
