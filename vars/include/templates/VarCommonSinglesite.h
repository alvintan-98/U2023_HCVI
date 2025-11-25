#pragma once

#include "templates/VarCommon.h"
#include <limits>

template<UTL::SV_TYPE TYPE,UTL::SV_CONFIG CFG>
struct CommonSinglesite : public Common<TYPE,CFG>
{
    typedef Common<TYPE,CFG> COMMON;
    typedef typename COMMON::UTILS UTILS;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;
    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::Operators OPERATORS;
    typedef typename COMMON::Methods METHODS;

    typedef typename sv_traits::types<TYPE,CFG>::r_external_iter  R_IT;
    typedef typename sv_traits::types<TYPE,CFG>::rw_external_iter RW_IT;

    struct Operators : public OPERATORS
    {
        struct Index : public OPERATORS::Index
        {
            static DT & ByIndex(EXT * this_ptr, int index)
            {
                INT *ptr = UTILS::GetPtr(this_ptr);
                if (COMMON::ValidPtr(ptr)) {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    return (*ptr)[index];
                }
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
                static DT retval;
                retval = DT();
                return retval;
            }
            static DT ByIndex(const EXT * this_ptr, int index)
            {
                const INT *ptr = UTILS::GetPtr(this_ptr);
                if (COMMON::ValidPtr(ptr))
                    return (*ptr)[index];
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
                return DT();
            }
        };
    };

    struct Methods : public METHODS
    {
        static EXT RotateLeft(const EXT * this_ptr, int bits, unsigned wordsize)
        {
            EXT retVal(UTL::UTL_VOID);
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr))
        	retVal = ptr -> RotateLeft(bits, wordsize);
            return retVal;
        }
        static EXT RotateRight(const EXT * this_ptr, int bits, unsigned wordsize)
        {
            EXT retVal(UTL::UTL_VOID);
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr))
        	retVal = ptr -> RotateRight(bits, wordsize);
            return retVal;
        }

        static DT GetScalarValue(const EXT * this_ptr)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                return ptr->GetSingleValue();
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to get value of UTL_VOID");
            return DT();
        }

        static EXT Slice(const EXT * this_ptr, int start, int end)
        {
            EXT retVal;
            utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(retVal);
            rhd = utl_StdHdr(TYPE, CFG, (utl_BasicVar*)NULL);
            rhd.RD.IsSlave = true;

            INT *ptr = UTILS::GetPtr(const_cast<EXT*>(this_ptr));
            if ( COMMON::ValidPtr(ptr) )
            {
                INT *ptr2 = INT::ObtainObj();
                if (ptr2 != NULL) {
                    UTILS::SmartCopyCheck(const_cast<EXT*>(this_ptr),ptr);
                    ptr2 -> GetSlice(*ptr, start, end);
                    rhd.RD.GetPtr() = ptr2;
                    ptr2->GetExt() = ptr->GetExt();
                    ptr2 -> IncCopys();
                    return retVal;
                }
            }
            retVal = UTL::UTL_VOID;
            return retVal;
        }

        template<class T>
        static void Slice(EXT * this_ptr, int start, int end, T & retVal)
        {
            utl_StdHdr & rhd = reinterpret_cast<utl_StdHdr&>(retVal);
            rhd = utl_StdHdr(TYPE, CFG, (utl_BasicVar*)NULL);
            rhd.SetRef();
            rhd.RD.IsSlave = true;

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( COMMON::ValidPtr(ptr) )
            {
                INT *ptr2 = INT::ObtainObj();
                if (ptr2 != NULL) {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    ptr2 -> GetSlice(*ptr, start, end);
                    rhd.RD.GetPtr() = ptr2;
                    ptr2->GetExt() = ptr->GetExt();
                    ptr2 -> IncRefs();
                    ptr2 -> DecCopys();
                }
            }
        }

        static RW_IT Begin(EXT * this_ptr)
        {
            RW_IT retVal;
            INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                retVal = *this_ptr;
            }
            return retVal;
        }

        static R_IT Begin(const EXT * this_ptr)
        {
            R_IT retVal;
            INT *ptr = UTILS::GetPtr(const_cast<EXT*>(this_ptr));
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(const_cast<EXT*>(this_ptr),ptr);
                retVal = *this_ptr;
            }
            return retVal;
        }

        static RW_IT RBegin(EXT * this_ptr)
        {
            RW_IT retVal;
            INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                retVal = *this_ptr;
                retVal.RBegin();
            }
            return retVal;
        }

        static R_IT RBegin(const EXT * this_ptr)
        {
            R_IT retVal;
            INT *ptr = UTILS::GetPtr(const_cast<EXT*>(this_ptr));
            if (COMMON::ValidPtr(ptr)) {
                UTILS::SmartCopyCheck(const_cast<EXT*>(this_ptr),ptr);
                retVal = *this_ptr;
                retVal.RBegin();
            }
            return retVal;
        }

        // 1/2D

        // GetPointers
        static void GetPointers(EXT * this_ptr, DT *& start, DT *& end)
        {
            INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr))
                ptr->GetPointers(start,end);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to get value of UTL_VOID");
        }
        
        static void GetPointers(const EXT * this_ptr, const DT *& start, const DT *& end)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if (COMMON::ValidPtr(ptr))
                ptr->GetPointers(start,end);
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to get value of UTL_VOID");
        }
    };
};
