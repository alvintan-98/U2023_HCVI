#pragma once

#include "templates/VarCommon.h"
#include <UTLErrorHandler.hxx>

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct CommonRef : public Common<TYPE,CFG>
{
    typedef Common<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::Construct CONSTRUCT;
    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    template<class T>
    static void SetEnumType(T * this_ptr, const std::type_info & type)
    {
        utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*this_ptr);
        INT * ptr = dynamic_cast<INT*>(hd.RD.GetPtr());
        if (ptr)
            ptr->SetEnumType(&type);
    }

    struct Construct
    {
        template<class T> static
        typename boost::enable_if<IsSInHdr<T> >::type
        Ref(T * this_ptr, EXT & ot)
        {
            INT * ptr = UTILS::GetPtr(this_ptr);
            INT * optr = UTILS::GetPtr(ot);
            if (ptr && optr)
                ptr->Reference(*optr);
            else
                ptr->Construct();
        }

        template<class T> static
        typename boost::disable_if<IsSInHdr<T> >::type
        Ref(T * this_ptr, EXT & ot)
        {
            utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*this_ptr);
            utl_StdHdr & ohd = UTILS::GetHdr(ot);
            INT * ptr = UTILS::GetPtr(ot);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(&ot,ptr);
                hd = ohd;
                ptr->IncRefs();
            }
            else //if (CFG == UTL::SV_SCALAR_S || CFG == UTL::SV_SCALAR_M)
            {
                ptr = INT::ObtainObj();
                ohd = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
                hd = ohd;
                if (ptr)
                {
                    ptr->IncRefs();
                    ptr->SetVoid(true);
                }
            }
            //else
                //UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Attempt to reference UTL_VOID");

            hd.SetRef();
        }

        template<class T> static
        typename boost::enable_if<IsSInHdr<T> >::type
        Ref(T * this_ptr, T const & ot)
        {
            INT * ptr = UTILS::GetPtr(this_ptr);
            INT * optr = UTILS::GetPtr(const_cast<T&>(ot));
            if (ptr && optr)
                ptr->Reference(*optr);
            else
                ptr->Construct();
        }

        template<class T> static
        typename boost::disable_if<IsSInHdr<T> >::type
        Ref(T * this_ptr, T const & ot)
        {
            utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*this_ptr);
            utl_StdHdr & ohd = reinterpret_cast<utl_StdHdr&>(const_cast<T&>(ot));
            if ( ohd.RD.IsRef )
            {
                INT * ptr = dynamic_cast<INT*>(ohd.RD.GetPtr());
                if ( ptr != NULL )
                {
                    hd = ohd;
                    ptr->IncRefs();
                }
                else
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Attempt to reference UTL_VOID");
            }
            else
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid argument");

            hd.SetRef();
        }

        
        // Enum*

        template<class T>
        static void Ref(T * this_ptr, const std::type_info & type, EXT const & ot)
        {
            Ref(this_ptr,const_cast<EXT&>(ot));
            SetEnumType(this_ptr,type);
        }
        template<class T>
        static void Ref(T * this_ptr, const std::type_info & type, T const & ot)
        {
            Ref(this_ptr,ot);
            SetEnumType(this_ptr,type);
        }
    };
};

