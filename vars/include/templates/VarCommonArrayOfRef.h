#pragma once

#include "templates/ExtendedData.h"
#include "VarCommon.h"

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct CommonArrayOfRef : public Common<TYPE,CFG>
{
    typedef Common<TYPE,CFG> COMMON;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;

    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;

    typedef typename ET::arrayof ARRAYOF;
    typedef typename ARRAYOF::external_type ARR_EXT;
    typedef typename ARRAYOF::internal_type ARR_INT;

    typedef typename ARRAYOF::r_external_iter ARR_EXT_RIT;
    typedef typename ARRAYOF::r_internal_iter ARR_INT_RIT;

    typedef typename ARRAYOF::rw_external_iter ARR_EXT_RWIT;
    typedef typename ARRAYOF::rw_internal_iter ARR_INT_RWIT;

    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::UTILS UTILS;

    typedef typename COMMON::Construct  CONSTRUCT;
    typedef typename COMMON::Operators  OPERATORS;
    typedef typename COMMON::Methods    METHODS;

    // Helpers
    template<class T>
    static void SmartCopyCheck(T * this_ptr, typename UTILS::template ExtPtrType<T>::INT * & ptr)
    {
        if (ptr -> GetNumCopys() != 1 && ptr -> GetNumRefs() == 0)
            UTILS::GetHandle(this_ptr) = ptr -> SmartCopy(ptr);
    }

    template<class T>
    static void SetEnumType(T * this_ptr, const std::type_info & type)
    {
        utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*this_ptr);
        ARR_INT * ptr = dynamic_cast<ARR_INT*>(hd.RD.GetPtr());
        if (ptr)
            ptr->SetEnumType(&type);
    }

    struct Construct
    {
        template<class T>
        static void Ref(T * this_ptr, ARR_EXT & ot)
        {
            utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*this_ptr);
            utl_StdHdr & ohd = UTILS::GetHdr(ot);
            if ( !ohd.RD.IsRef )
            {
                ARR_INT * ptr = UTILS::GetPtr(ot);
                if ( ptr )
                {
                    SmartCopyCheck(&ot,ptr);
                    hd = ohd;
                    hd.SetRef();
                    ptr->IncRefs();
                }
                else
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Attempt to reference UTL_VOID");
            }
            else
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid argument");
        }
        template<class T>
        static void Ref(T * this_ptr, T & ot)
        {
            utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*this_ptr);
            utl_StdHdr & ohd = reinterpret_cast<utl_StdHdr&>(ot);
            if ( ohd.RD.IsRef )
            {
                ARR_INT * ptr = dynamic_cast<ARR_INT*>(ohd.RD.GetPtr());
                if ( ptr )
                {
                    hd = ohd;
                    ptr->IncRefs();
                }
                else
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Attempt to reference UTL_VOID");
            }
            else
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid argument");
        }

        
        // ArrayOfEnum*

        template<class T>
        static void Ref(T * this_ptr, const std::type_info & type, ARR_EXT & ot)
        {
            Ref(this_ptr,ot);
            SetEnumType(this_ptr,type);
        }
        template<class T>
        static void Ref(T * this_ptr, const std::type_info & type, T & ot)
        {
            Ref(this_ptr,ot);
            SetEnumType(this_ptr,type);
        }
    };
};


