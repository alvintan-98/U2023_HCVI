#pragma once

#include "templates/VarCommon.h"
#include "boost/utility/enable_if.hpp"

static const UTL::SV_TYPE    BV_TYPE = UTL::SV_ARRAY_OF;
static const UTL::SV_CONFIG  BV_CFG  = UTL::SV_CONFIG_NONE;

template<UTL::SV_TYPE TYPE,UTL::SV_CONFIG CFG>
struct CommonArrayOf : public Common<TYPE,CFG>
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

    static void SetEnumType(ARR_EXT * this_ptr, const std::type_info & type)
    {
        ARR_INT *ptr = UTILS::GetPtr(this_ptr);
        if (ptr)
            ptr->SetEnumType(&type);
    }

    static bool CheckEnumType(const ARR_EXT & ot, const std::type_info & type)
    {
        const ARR_INT *optr = UTILS::GetPtr(ot);
        if (!optr)
            return true;

        LTXC::SVEnumMap::data_ptr_type lhEnumData = optr->GetExt().ptr;
        LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

        if (lhEnumData != rhEnumData)
        {
            COMMON::EnumMismatchError(rhEnumData, lhEnumData);
            return false;
        }
        return true;
    }

    // Constructors

    struct Construct
    {
        static void Size(ARR_EXT * this_ptr, int size)
        {
            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT *ptr = ARR_INT::ObtainObj(size);
            hd.HD = ptr ? ptr -> GetHandle() : utl_StdHdr(UTL::SV_ARRAY_OF, UTL::SV_CONFIG_NONE, UTL_MAGIC_VOID).HD;
        }

        static void Size(ARR_EXT * this_ptr, const std::type_info & type, int size)
        {
            Size(this_ptr,size);
            SetEnumType(this_ptr,type);
        }
        

        static void Val(ARR_EXT * this_ptr,  int size, const EXT & val)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT *ptr = ARR_INT::ObtainObj(size, val);
            hd.HD = ptr ? ptr -> GetHandle() : utl_StdHdr(UTL::SV_ARRAY_OF, UTL::SV_CONFIG_NONE, UTL_MAGIC_VOID).HD;
        }

        static void Val(ARR_EXT * this_ptr, const std::type_info & type, int size, const EXT & val)
        {
            Val(this_ptr,size,val);
            SetEnumType(this_ptr,type);
        }
    
        static void Magic(ARR_EXT * this_ptr, const UTL::MagicVar & ot)
        {
            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            const utl_SVHdr & ohd = UTILS::GetHdr(ot);
            hd.RD.Type = UTL::SV_ARRAY_OF;
            hd.RD.Cfg = UTL::SV_CONFIG_NONE;
            hd.RD.MType = ohd.RD.MType;
        }

        static void Copy(ARR_EXT * this_ptr, ARR_EXT & ot)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
            utl_SVHdr & ohd = UTILS::GetHdr(ot);
            if (ohd.RD.GetPtr() != NULL) {
                if (ohd.RD.IsRef) {
                    utl_SVHdr::CopyHdr(hd.HD, ohd.HD);      // need all the attributes
                    ohd.RD.GetPtr() -> IncRefs();		// tell internal object about us
                }
                else if (ohd.RD.GetPtr() -> GetNumRefs() < 1) {
                        // the following is the behavior of the smart copy. When one valid
                        // variable is assigned to another, the changing variable simply
                        // becomes a reference to the other. But when one changes, they
                        // are separated again. This is necessary to not incur performance
                        // hits when passing variables by value.
                    utl_SVHdr::CopyHdr(hd.HD, ohd.HD);      // need all the attributes
                    hd.RD.GetPtr() -> IncCopys();
                }
                else {                                  // got to make a real copy
                    const ARR_INT *optr = UTILS::GetPtr(ot);
                    ARR_INT *ptr = ARR_INT::ObtainObj(*optr);
                    hd.HD = ptr ? ptr -> GetHandle() : utl_StdHdr(UTL::SV_ARRAY_OF, UTL::SV_CONFIG_NONE, UTL_MAGIC_VOID).HD;
                }
            }
            else {
                hd.RD.Type = UTL::SV_ARRAY_OF;
                hd.RD.Cfg = UTL::SV_CONFIG_NONE;
            }
        }

        static void Copy(ARR_EXT * this_ptr, const std::type_info & type, ARR_EXT & ot)
        {
            if (CheckEnumType(ot,type))
            {
                Copy(this_ptr,ot);
                SetEnumType(this_ptr,type);
            }
        }

        static void Copy(ARR_EXT * this_ptr, const ARR_EXT & ot)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
            const utl_SVHdr & ohd = UTILS::GetHdr(ot);
            if (ohd.RD.GetPtr() != NULL) {
                if (ohd.RD.GetPtr() -> GetNumRefs() < 1) {
                        // the following is the behavior of the smart copy. When one valid
                        // variable is assigned to another, the changing variable simply
                        // becomes a reference to the other. But when one changes, they
                        // are separated again. This is necessary to not incur performance
                        // hits when passing variables by value.
                    utl_SVHdr::CopyHdr(hd.HD, ohd.HD);      // need all the attributes
                    hd.RD.GetPtr() -> IncCopys();
                }
                else {                                  // got to make a real copy
                    const ARR_INT *optr = UTILS::GetPtr(ot);
                    ARR_INT *ptr = ARR_INT::ObtainObj(*optr);
                    hd.HD = ptr ? ptr -> GetHandle() : utl_StdHdr(UTL::SV_ARRAY_OF, UTL::SV_CONFIG_NONE, UTL_MAGIC_VOID).HD;
                }
            }
            else {
                hd.RD.Type = UTL::SV_ARRAY_OF;
                hd.RD.Cfg = UTL::SV_CONFIG_NONE;
            }
        }

        static void Copy(ARR_EXT * this_ptr, const std::type_info & type, const ARR_EXT & ot)
        {
            if (CheckEnumType(ot,type))
            {
                Copy(this_ptr,ot);
                SetEnumType(this_ptr,type);
            }
        }
    };

    struct Operators
    {
        struct Binary
        {
            static bool Equal(const ARR_EXT * this_ptr, const UTL::MagicVar & ot)
            {
                const utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                return ((hd.RD.GetPtr() == NULL) && (hd.RD.MType == ohd.RD.MType));;
            }

            static bool Equal(const ARR_EXT * this_ptr, const EXT & ot)
            {
                if constexpr (std::is_same_v<EXT, UTL::BasicVar>)
                {
                    const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                    if (ohd.RD.Type == UTL::SV_ARRAY_OF && ohd.RD.Cfg == UTL::SV_CONFIG_NONE)
                        return Equal(this_ptr, static_cast<const UTL::ArrayOfBasicVar&>(ot));
                }

                const ARR_INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL)
                    return (*ptr) == ot;
                return false;
            }

            static bool Equal(const ARR_EXT * this_ptr, const ARR_EXT & ot)
            {
                const ARR_INT *ptr = UTILS::GetPtr(this_ptr);
                const ARR_INT *optr = UTILS::GetPtr(ot);
                if ((ptr != NULL) && (optr != NULL))
                    return (*ptr) == (*optr);
                return (ptr == optr) ? true : false;
            }

            template<class T>
            static bool NotEqual(const ARR_EXT * this_ptr, const T & val)
            {
                return !Equal(this_ptr,val);
            }
        };

        struct Assign
        {
            static ARR_EXT & Copy(ARR_EXT * this_ptr, const UTL::MagicVar & ot)
            {
                COMMON::CheckForUtlVoid(this_ptr);

                utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
                const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                if (hd.RD.GetPtr() != NULL)
                    this_ptr->Clear();
                hd.RD.MType = ohd.RD.MType;
                return *this_ptr;
            }

            static ARR_EXT & Copy(ARR_EXT * this_ptr, const EXT & ot)
            {
                COMMON::CheckForUtlVoid(this_ptr);

                ARR_INT * ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL) {
                    SmartCopyCheck(this_ptr,ptr);
                    (*ptr) = ot;
                }
                return *this_ptr;
            }

            static ARR_EXT & Copy(ARR_EXT * this_ptr, const ARR_EXT & ot)
            {
                COMMON::CheckForUtlVoid(this_ptr);

                utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                ARR_INT * ptr = UTILS::GetPtr(this_ptr);
                //const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                const ARR_INT * optr = UTILS::GetPtr(ot);
                if ( ptr == optr )                               // protect against myself
                    return *this_ptr;
                if ( optr != NULL )
                {
                    // if the IsRef flag is set, we're looking into another object
                    // or a slave (part of an M) who has references to it
                    if ( hd.RD.IsRef || ( hd.RD.IsSlave && ptr && ptr->GetNumRefs() > 0 ) )
                    {
                        if ( ptr && ptr -> SafeCopy(*optr) == false )
                        {
                            utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to copy arrays of different sizes");
                        }
                    }
                    else if ( optr -> GetNumRefs() > 0 )
                    {
                        if ( ptr == NULL )
                        {
                            if ( hd.RD.Type == UTL::SV_ARRAY_OF )
                            {
                                ptr = ARR_INT::ObtainObj(*optr);
                                hd.HD = ptr -> GetHandle();
                            }
                        }
                        else
                            (*ptr) = (*optr);
                    }
                    else
                    {
                        // the following is the behavior of the smart copy. When one valid
                        // variable is assigned to another, the changing variable simply
                        // becomes a reference to the other. But when one changes, they
                        // are separated again. This is necessary to not incur performance
                        // hits when passing variables by value.
                        if ( hd.RD.GetPtr() != NULL )
                            this_ptr->Clear();
                        hd.RD.GetPtr() = (utl_BasicVar *)optr;
                        hd.RD.GetPtr() -> IncCopys();
                    }
                }
                else if ( hd.RD.GetPtr() != NULL )
                    this_ptr->Clear();
                return *this_ptr;
            }
        };

        struct Index
        {
            static EXT & Val(ARR_EXT * this_ptr, int index)
            {
                ARR_INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL) {
                    SmartCopyCheck(this_ptr,ptr);
                    return (*ptr)[index];
                }
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
                static EXT retval;
                retval = UTL::UTL_VOID;
                return retval;
            }
            static EXT Val(const ARR_EXT * this_ptr, int index)
            {
                const ARR_INT *ptr = UTILS::GetPtr(this_ptr);
                EXT retVal(UTL::UTL_VOID);
                if (ptr != NULL)
                    retVal = (*ptr)[index];
                return retVal;
            }
        };
    };

    struct Methods
    {
        static void SetFixedType(ARR_EXT * this_ptr, UTL::SV_TYPE type)
        {
            utl_SVReportError(UTL_ERR_GENERIC_WARNING, "SetFixedType no longer supported");
        }

        static UTL::SV_TYPE GetArrayType(const ARR_EXT * this_ptr)
        {
            //utl_SVReportError(UTL_ERR_GENERIC_WARNING, "GetFixedType being deprecated, use GetArrayType instead");
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
                return ptr -> GetArrayType();
            return UTL::SV_TYPE_NONE;
        }

        static void SetFixedConfig(ARR_EXT * this_ptr, UTL::SV_CONFIG config)
        {
            utl_SVReportError(UTL_ERR_GENERIC_WARNING, "SetFixedConfig no longer supported");
        }

        static UTL::SV_CONFIG GetArrayConfig(const ARR_EXT * this_ptr)
        {
            //utl_SVReportError(UTL_ERR_GENERIC_WARNING, "GetFixedConfig being deprecated, use GetArrayConfig instead");
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
                return ptr -> GetArrayConfig();
            return UTL::SV_CONFIG_NONE;
        }

        template<class T>
        static typename boost::disable_if_c<sv_traits::external_types<T>::TYPE == UTL::SV_ENUM,ARR_EXT>::type
            Slice(const T * this_ptr, int start, int end)
        {
            ARR_EXT retVal;
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                ARR_INT * ptr2 = UTILS::GetPtr(retVal);
                if ( ptr2 != NULL )
                {
                    ptr2 -> CopySlice(*ptr, start, end);
                    return retVal;
                }
            }
            retVal = UTL::UTL_VOID;
            return retVal;
        }

        template<class T>
        static typename boost::enable_if_c<sv_traits::external_types<T>::TYPE == UTL::SV_ENUM,ARR_EXT>::type
            Slice(const T * this_ptr, int start, int end)
        {
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            ARR_EXT retVal(UTL::UTL_VOID);
            if ( ptr != NULL && ptr->GetEnumType() != NULL  )
            {
                retVal = ARR_EXT(* ptr->GetEnumType());
                ARR_INT * ptr2 = UTILS::GetPtr(retVal);
                if ( ptr2 != NULL )
                {
                    ptr2 -> CopySlice(*ptr, start, end);
                    return retVal;
                }
            }
            return retVal;
        }

        template<class T>
        static typename boost::disable_if_c<sv_traits::external_types<T>::TYPE == UTL::SV_ENUM,ARR_EXT>::type
            Slice(T * this_ptr, int start, int end)
        {
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                ARR_EXT temp;
                utl_SVHdr &hd2 = UTILS::GetHdr(temp);
                ARR_INT *ptr2 = UTILS::GetPtr(temp);
                if ( ptr2 != NULL )
                {
                    SmartCopyCheck(this_ptr,ptr);
                    ptr2 -> GetSlice(*ptr, start, end);
                    hd2.SetRef();
                    ptr2 -> IncRefs();
                    ptr2 -> DecCopys();
                    return temp;
                }
            }
            return UTL::UTL_VOID;
        }

        template<class T>
        static typename boost::enable_if_c<sv_traits::external_types<T>::TYPE == UTL::SV_ENUM,ARR_EXT>::type
            Slice(T * this_ptr, int start, int end)
        {
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL && ptr->GetEnumType() != NULL )
            {
                ARR_EXT temp(*ptr->GetEnumType());
                utl_SVHdr &hd2 = UTILS::GetHdr(temp);
                ARR_INT *ptr2 = UTILS::GetPtr(temp);
                if ( ptr2 != NULL )
                {
                    SmartCopyCheck(this_ptr,ptr);
                    ptr2 -> GetSlice(*ptr, start, end);
                    hd2.SetRef();
                    ptr2 -> IncRefs();
                    ptr2 -> DecCopys();
                    return temp;
                }
            }
            return UTL::UTL_VOID;
        }

        static int GetSize(const ARR_EXT * this_ptr)
        {
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
                return ptr -> GetSize();
            return 0;
        }

        static void Resize(ARR_EXT * this_ptr, int size, UTL::SV_CONTENT content)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            COMMON::CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
            }
            else if ( ptr != NULL )
            {
                SmartCopyCheck(this_ptr,ptr);
                ptr -> Resize(size, content);
            }
            else
            {
                ARR_INT *ptr = ARR_INT::ObtainObj(size);
                hd.HD = ptr -> GetHandle();
            }
        }

        static void Resize(ARR_EXT * this_ptr, const std::type_info & type, int size, UTL::SV_CONTENT content)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            COMMON::CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
            }
            else if ( ptr != NULL )
            {
                SmartCopyCheck(this_ptr,ptr);
                ptr -> Resize(type, size, content);
            }
            else
            {
                ARR_INT *ptr = ARR_INT::ObtainObj(size);
                hd.HD = ptr -> GetHandle();
                SetEnumType(this_ptr,type);
            }
        }

        static void Resize(ARR_EXT * this_ptr, int size, const EXT &val, UTL::SV_CONTENT content)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            COMMON::CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
            }
            else if ( ptr != NULL )
            {
                SmartCopyCheck(this_ptr,ptr);
                ptr -> Resize(size, val, content);
            }
            else
            {
                ARR_INT *ptr = ARR_INT::ObtainObj(size, val);
                hd.HD = ptr -> GetHandle();
            }
        }

        static void Resize(ARR_EXT * this_ptr, const std::type_info & type, int size, const EXT &val, UTL::SV_CONTENT content)
        {
            bool & active = UseActiveSites();
            bool backup = active;
            BOOST_SCOPE_EXIT_TPL( (&active)(&backup) ) { active = backup; } BOOST_SCOPE_EXIT_END;
            active = false;

            COMMON::CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
            }
            else if ( ptr != NULL )
            {
                SmartCopyCheck(this_ptr,ptr);
                ptr -> Resize(type, size, val, content);
            }
            else
            {
                ARR_INT *ptr = ARR_INT::ObtainObj(size, val);
                hd.HD = ptr -> GetHandle();
                SetEnumType(this_ptr,type);
            }
        }

        static void SetOffset(ARR_EXT * this_ptr, int offset)
        {
            COMMON::CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to change offset of slaved variable");
            }
            else if ( ptr != NULL )
            {
                if ( ptr -> GetNumCopys() > 1 )
                    hd.HD = ptr -> SmartCopy(ptr);

            }
        }

        static int GetOffset(const ARR_EXT * this_ptr)
        {
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            return 0;
        }

        static bool AnyEqual(const ARR_EXT * this_ptr, const EXT &val)
        {
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
                return ptr -> AnyEqual(val);
            return false;
        }

        static bool AnyEqual(const ARR_EXT * this_ptr, const ARR_EXT &ot)
        {
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            const ARR_INT *optr = UTILS::GetPtr(ot);
            if ( (ptr != NULL) && (optr != NULL) )
                return ptr -> AnyEqual(*optr);
            return false;
        }

        static bool AllNotEqual(const ARR_EXT * this_ptr, const EXT &val)
        {
            return !AnyEqual(this_ptr,val);
        }

        static bool AllNotEqual(const ARR_EXT * this_ptr, const ARR_EXT &ot)
        {
            return !AnyEqual(this_ptr,ot);
        }

        static UTL::BoolS1D Equal(const ARR_EXT * this_ptr, const EXT &val)
        {
            UTL::BoolS1D retVal(UTL::UTL_VOID);
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
                retVal = ptr -> Equal(val);
            return retVal;
        }

        static UTL::BoolS1D NotEqual(const ARR_EXT * this_ptr, const EXT &val)
        {
            UTL::BoolS1D retVal(UTL::UTL_VOID);
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
                retVal = ptr -> NotEqual(val);
            return retVal;
        }

        static UTL::BoolS1D Equal(const ARR_EXT * this_ptr, const ARR_EXT &ot)
        {
            UTL::BoolS1D retVal(UTL::UTL_VOID);
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            const ARR_INT *optr = UTILS::GetPtr(ot);
            if ( (ptr != NULL) && (optr != NULL) )
                retVal = ptr -> Equal(*optr);
            return retVal;
        }

        static UTL::BoolS1D NotEqual(const ARR_EXT * this_ptr, const ARR_EXT &ot)
        {
            UTL::BoolS1D retVal(UTL::UTL_VOID);
            const ARR_INT * ptr = UTILS::GetPtr(this_ptr);
            const ARR_INT *optr = UTILS::GetPtr(ot);
            if ( (ptr != NULL) && (optr != NULL) )
                retVal = ptr -> NotEqual(*optr);
            return retVal;
        }

        static ARR_EXT_RWIT Begin(ARR_EXT * this_ptr)
        {
            ARR_EXT_RWIT temp;
            ARR_INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr != NULL) {
                SmartCopyCheck(this_ptr,ptr);
            	temp = *this_ptr;
            }
            return temp;
        }

        static ARR_EXT_RIT Begin(const ARR_EXT * this_ptr)
        {
            ARR_INT * ptr = UTILS::GetPtr(const_cast<ARR_EXT*>(this_ptr));
            if (ptr != NULL)
                SmartCopyCheck(const_cast<ARR_EXT*>(this_ptr),ptr);
            ARR_EXT_RIT temp;
            temp = *this_ptr;
            return temp;
        }

        static ARR_EXT_RWIT RBegin(ARR_EXT * this_ptr)
        {
            ARR_EXT_RWIT temp;
            ARR_INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr != NULL) {
                SmartCopyCheck(this_ptr,ptr);
            	temp = *this_ptr;
                temp.RBegin();
            }
            return temp;
        }

        static ARR_EXT_RIT RBegin(const ARR_EXT * this_ptr)
        {
            ARR_INT * ptr = UTILS::GetPtr(const_cast<ARR_EXT*>(this_ptr));
            if (ptr != NULL)
                SmartCopyCheck(const_cast<ARR_EXT*>(this_ptr),ptr);
            ARR_EXT_RIT temp;
            temp = *this_ptr;
            temp.RBegin();
            return temp;
        }

    };
};


template<UTL::SV_TYPE TYPE,UTL::SV_CONFIG CFG>
struct CommonArrayOfIter : public CommonArrayOf<TYPE,CFG>
{
    typedef CommonArrayOf<TYPE,CFG> COMMON;
    typedef typename COMMON::ET ET;
    typedef typename COMMON::DT DT;

    typedef typename COMMON::EXT EXT;
    typedef typename COMMON::INT INT;
    typedef typename COMMON::ARR_EXT ARR_EXT;
    typedef typename COMMON::ARR_INT ARR_INT;

    typedef typename COMMON::ARR_EXT_RIT ARR_EXT_RIT;
    typedef typename COMMON::ARR_INT_RIT ARR_INT_RIT;

    typedef typename COMMON::ARR_EXT_RWIT ARR_EXT_RWIT;
    typedef typename COMMON::ARR_INT_RWIT ARR_INT_RWIT;


    typedef typename COMMON::Enums Enums;

    typedef typename COMMON::UTILS UTILS;

    // Helpers

    template<class T>
    struct int_helper
    {
        typedef typename UTILS::template ExtPtrType<T>::INT INT;
    };
    template<class T>
    static void SmartCopyCheck(T * this_ptr, typename UTILS::template ExtPtrType<T>::INT * & ptr)
    {
        if (ptr -> GetNumRCopys() != 1)
            UTILS::GetHandle(this_ptr) = ptr -> SmartCopy(ptr);
    }

    // Constructors

    struct Construct
    {
        template<class T>
        static void NoArg(T * this_ptr)
        {
            typedef typename int_helper<T>::INT _INT;
            utl_SVRHdr &hd = UTILS::GetHdr(this_ptr);
            _INT *ptr = _INT::ObtainObj();
            hd.HD = ptr -> GetHandle();
        }
        template<class T>
        static void Copy(T * this_ptr, const T & ot)
        {
            utl_SVRHdr &hd = UTILS::GetHdr(this_ptr);
            const utl_SVRHdr &ohd = UTILS::GetHdr(ot);
            hd.HD = ohd.HD; // need all the attributes
            if (ohd.RD.GetPtr() != NULL) {
                // the following is the behavior of the smart copy. When one valid
                // variable is assigned to another, the changing variable simply
                // becomes a reference to the other. But when one changes, they
                // are separated again. This is necessary to not incur performance
                // hits when passing variables by value.
                hd.RD.GetPtr() -> IncCopys();
            }
        }
        static void Copy(ARR_EXT_RIT * this_ptr, const ARR_EXT_RWIT & ot)
        {
            utl_SVRHdr &hd = UTILS::GetHdr(this_ptr);
            ARR_INT_RIT *ptr = ARR_INT_RIT::ObtainObj();
            hd.HD = ptr -> GetHandle();
            const ARR_INT_RWIT *optr = UTILS::GetPtr(ot);
            if (optr != NULL)
        	(*ptr) = (*optr);
        }
        template<class T>
        static void Destruct(T * this_ptr)
        {
            typedef typename int_helper<T>::INT _INT;
            _INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
                ptr -> DecCopys();
        }
    };

    struct Operators
    {
        struct Unary
        {
            template<typename Enums::PrePostFixEnum FIX, class T>
            static T & Increment(T * this_ptr)
            {
                typedef typename int_helper<T>::INT _INT;
                _INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL) {
                    SmartCopyCheck(this_ptr,ptr);
                    if (FIX == Enums::POSTFIX)
                        (*ptr)++;
                    else // postfix
                        ++(*ptr);
                }
                return *this_ptr;
            }
            template<typename Enums::PrePostFixEnum FIX, class T>
            static T & Decrement(T * this_ptr)
            {
                typedef typename int_helper<T>::INT _INT;
                _INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL) {
                    SmartCopyCheck(this_ptr,ptr);
                    if (FIX == Enums::POSTFIX)
                        (*ptr)--;
                    else // postfix
                        --(*ptr);
                }
                return *this_ptr;
            }
            static EXT & Dereference(ARR_EXT_RWIT * this_ptr)
            {
                ARR_INT_RWIT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL)
                {
                    EXT & retVal = ptr -> operator *();
                    return retVal;
                }
                utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
                static EXT retVal;
                retVal = UTL::UTL_VOID;
                return retVal;
            }
            template<class T>
            static EXT Dereference(const T * this_ptr)
            {
                typedef typename int_helper<T>::INT _INT;
                const _INT *ptr = UTILS::GetPtr(this_ptr);
                EXT retVal;
                if (ptr != NULL)
                {
                    retVal = ptr -> operator *();
                    return retVal;
                }
                utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to use iterator before proper initialization");
                retVal = UTL::UTL_VOID;
                return retVal;
            }
        };
        struct Binary
        {
            template<class T>
            static bool Equal(const T * this_ptr, const T & ot)
            {
                typedef typename int_helper<T>::INT _INT;
                const _INT *ptr = UTILS::GetPtr(this_ptr);
                const _INT *optr = UTILS::GetPtr(ot);
                if ((ptr != NULL) && (optr != NULL))
                    return (*ptr) == (*optr);
                return false;
            }
            template<class L, class R>
            static bool NotEqual(const L * this_ptr, const R & ot)
            {
                return !Equal(this_ptr,ot);
            }
        };
        struct Assign
        {
            template<class T>
            static T & Copy(T * this_ptr, ARR_EXT & ot)
            {
                typedef typename int_helper<T>::INT _INT;
                _INT *ptr = UTILS::GetPtr(this_ptr);
                const ARR_INT *optr = UTILS::GetPtr(ot);
                if ((ptr != NULL) && (optr != NULL)) {
                    SmartCopyCheck(this_ptr,ptr);
                    (*ptr) = (*optr);
                }
                return *this_ptr;
            }
            template<class T>
            static T & Copy(T * this_ptr, const ARR_EXT & ot)
            {
                typedef typename int_helper<T>::INT _INT;
                _INT *ptr = UTILS::GetPtr(this_ptr);
                const ARR_INT *optr = UTILS::GetPtr(ot);
                if ((ptr != NULL) && (optr != NULL)) {
                    SmartCopyCheck(this_ptr,ptr);
                    (*ptr) = (*optr);
                }
                return *this_ptr;
            }
            template<class T>
            static T & Copy(T * this_ptr, const T & ot)
            {
                typedef typename int_helper<T>::INT _INT;
                utl_SVRHdr &hd = UTILS::GetHdr(this_ptr);
                _INT *ptr = UTILS::GetPtr(this_ptr);
                const _INT *optr = UTILS::GetPtr(ot);
                if (ptr == optr)        // protect against myself
                    return *this_ptr;
                if (optr != NULL) {
                            // the following is the behavior of the smart copy. When one valid
                            // variable is assigned to another, the changing variable simply
                            // becomes a reference to the other. But when one changes, they
                            // are separated again. This is necessary to not incur performance
                            // hits when passing variables by value.
                    if (ptr != NULL)
                    {
                        ptr -> Clear();
                        ptr -> DecCopys();
                    }
                    hd.RD.GetPtr() = (utl_BasicRef *)optr;
                    hd.RD.GetPtr() -> IncCopys();
                }
                return *this_ptr;
            }
            static ARR_EXT_RIT & Copy(ARR_EXT_RIT * this_ptr, const ARR_EXT_RWIT & ot)
            {
                ARR_INT_RIT *ptr = UTILS::GetPtr(this_ptr);
                const ARR_INT_RWIT *optr = UTILS::GetPtr(ot);
                if ((ptr != NULL) && (optr != NULL)) {
                    SmartCopyCheck(this_ptr,ptr);
                    (*ptr) = (*optr);
                }
                return *this_ptr;
            }
            template<class T>
            static T & Add(T * this_ptr, int inc)
            {
                typedef typename int_helper<T>::INT _INT;
                _INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL) {
                    SmartCopyCheck(this_ptr,ptr);
                    (*ptr) += inc;
                }
                return *this_ptr;
            }
            template<class T>
            static T & Subtract(T * this_ptr, int dec)
            {
                typedef typename int_helper<T>::INT _INT;
                _INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr != NULL) {
                    SmartCopyCheck(this_ptr,ptr);
                    (*ptr) -= dec;
                }
                return *this_ptr;
            }
        };
    };

    struct Methods
    {
        template<class T>
        static void Begin(T * this_ptr)
        {
            typedef typename int_helper<T>::INT _INT;
            _INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr != NULL)
                ptr -> Begin();
        }
        template<class T>
        static void RBegin(T * this_ptr)
        {
            typedef typename int_helper<T>::INT _INT;
            _INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr != NULL)
                ptr -> RBegin();
        }
        template<class T>
        static bool End(const T * this_ptr)
        {
            typedef typename int_helper<T>::INT _INT;
            const _INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr != NULL)
                return ptr -> End();
            return false;
        }
        template<class T>
        static bool REnd(const T * this_ptr)
        {
            typedef typename int_helper<T>::INT _INT;
            const _INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr != NULL)
                return ptr -> REnd();
            return false;
        }
    };

};

