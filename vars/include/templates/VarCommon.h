#pragma once

#include <boost/type_traits.hpp>
#include <boost/static_assert.hpp>
#include <boost/mpl/if.hpp>
#include <boost/mpl/or.hpp>
#include <boost/mpl/void.hpp>
#include <boost/utility/enable_if.hpp>
#include <boost/scope_exit.hpp>
#include <boost/type_traits/is_same.hpp>

#include "BaseObjSupport.h"
#include <templates/Traits.h>
#include <templates/VarSInHdr.h>

#include <cstring>
#include <typeinfo>

#include "RefSupport.h"
#include "include/user/UnisonGlobals.h"

#include <limits>

namespace UTL
{
    template<class Op, class RVT, class LHT, class RHT>
    RVT ExecuteOperator(const LHT & lh, const RHT & rh, const std::type_info *);
}

std::string utl_GetTypeName(const std::type_info * type);

// See SPR135729:
template<class T> struct ConvertDefault { static T val() { return T(); } };
template<> struct ConvertDefault<int> { static int val() { return std::numeric_limits<int>::min(); } };
template<> struct ConvertDefault<unsigned> { static unsigned val() { return std::numeric_limits<unsigned>::max(); } };
template<> struct ConvertDefault<double> { static double val() { return std::numeric_limits<float>::max(); } };

template<UTL::SV_CONFIG CFG, bool IsMultisite = sv_traits::cfg_traits::is_multi_site<CFG>::value>
struct UseSitesCleanup
{
};

template<UTL::SV_CONFIG CFG>
struct UseSitesCleanup<CFG,true>
{
    UseSitesCleanup() : active(UseActiveSites())
    {
        backup = active;
        active = false;
    }
    ~UseSitesCleanup()
    {
        active = backup;
    }
    bool & active;
    bool backup;

};

template<UTL::SV_TYPE __TYPE, UTL::SV_CONFIG __CFG>
struct CommonUtils
{
    const static UTL::SV_TYPE TYPE = __TYPE;
    const static UTL::SV_CONFIG CFG = __CFG;

    typedef sv_traits::types<TYPE,CFG> ET;
    typedef typename ET::external_type EXT;
    typedef typename ET::data_type DT;
    typedef typename IsSInHdr<EXT>::internal_type INT;
    typedef UseSitesCleanup<CFG> SITES_CLEANUP;

    template<class T>
    struct ExtPtrType
    {
        typedef typename boost::remove_pointer<T>::type non_ptr;
        typedef typename boost::remove_const<non_ptr>::type type;
        typedef sv_traits::external_types<type> ET;
        typedef IsSInHdr<type> in_hdr_type;
        BOOST_STATIC_ASSERT((ET::is_valid));

        // Test for arrayof first
        typedef typename boost::mpl::if_c<ET::is_arrayof,   // if
            typename ET::types::arrayof,                    // is_arrayof
            typename ET::types>::type _TYPE;

        // Test for iterator next, choose propper internal type
        typedef typename boost::mpl::if_c<ET::is_iterator,  // if
            typename boost::mpl::if_c<ET::is_r_iterator,    // is_iterator
                typename _TYPE::r_internal_iter,            //  is_r_iterator
                typename _TYPE::rw_internal_iter>::type,    //  is_rw_iterator
        typename boost::mpl::if_<in_hdr_type,in_hdr_type,_TYPE>::type::internal_type>::type INT;

        typedef typename boost::mpl::if_c<ET::is_iterator,utl_SVRHdr,utl_StdHdr>::type HDR;
    };

    // Helper class as HD is protected on BasicVar, not private
    template<class T> class Derived : public T
    {
        typedef typename boost::remove_pointer<T>::type non_ptr;
        typedef typename boost::remove_const<non_ptr>::type type;
        typedef sv_traits::external_types<type> ET;

        BOOST_STATIC_ASSERT((ET::is_valid || (boost::is_class<T>::value && boost::is_base_of<UTL::BasicVar,T>::value)));
        friend class CommonUtils;
    };
    
    template<class T> static UTL::hdr_handle & GetHandle(T * ot)
    {
        return static_cast<Derived<T>*>(ot)->HD;
    }
    template<class T> static UTL::hdr_handle & GetHandle(T & ot) { return GetHandle(&ot); }
    
    template<class T> static typename ExtPtrType<T>::HDR & GetHdr(T * ot)
    {
        return *reinterpret_cast<typename ExtPtrType<T>::HDR*>(&GetHandle(ot));
    }
    template<class T> static typename ExtPtrType<T>::HDR & GetHdr(T & ot) { return GetHdr(&ot); }
    
    template<class T> static const UTL::hdr_handle & GetHandle(const T * ot)
    {
        return static_cast<const Derived<T>*>(ot)->HD;
    }
    template<class T> static const UTL::hdr_handle & GetHandle(const T & ot) { return GetHandle(&ot); }
    
    template<class T> static const typename ExtPtrType<T>::HDR & GetHdr(const T * ot)
    {
        return *reinterpret_cast<const typename ExtPtrType<T>::HDR*>(&GetHandle(ot));
    }
    template<class T> static const typename ExtPtrType<T>::HDR & GetHdr(const T & ot) { return GetHdr(&ot); }

    /*
    template<class T> static typename ExtPtrType<T>::INT * GetPtr(T * ot)
    {
        typename ExtPtrType<T>::HDR & hd = GetHdr(ot);
#ifdef DEBUG
        typename ExtPtrType<T>::INT * ptr = dynamic_cast<typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
        if (ptr == NULL && hd.RD.GetPtr() != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        typename ExtPtrType<T>::INT * ptr = static_cast<typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
#endif
        return ptr;
    }
    template<class T> static typename ExtPtrType<T>::INT * GetPtr(T & ot) { return GetPtr(&ot); }

    template<class T> static const typename ExtPtrType<T>::INT * GetPtr(const T * ot)
    {
        const typename ExtPtrType<T>::HDR & hd = GetHdr(ot);
#ifdef DEBUG
        const typename ExtPtrType<T>::INT * ptr = dynamic_cast<const typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
        if (ptr == NULL && hd.RD.GetPtr() != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        typename ExtPtrType<T>::INT * ptr = static_cast<typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
#endif
        return ptr;
    }
    template<class T> static const typename ExtPtrType<T>::INT * GetPtr(const T & ot) { return GetPtr(&ot); }*/

    template<class T> static
    typename boost::enable_if<IsSInHdr<T>,typename IsSInHdr<T>::internal_type*>::type
    GetPtr(T * ot)
    {
        return reinterpret_cast<typename IsSInHdr<T>::internal_type*>(ot);
    }
    
    template<class T> static
    typename boost::disable_if<IsSInHdr<T>,typename ExtPtrType<T>::INT *>::type
    GetPtr(T * ot)
    {
        typename ExtPtrType<T>::HDR & hd = GetHdr(ot);
#ifdef DEBUG
        typename ExtPtrType<T>::INT * ptr = dynamic_cast<typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
        if (ptr == NULL && hd.RD.GetPtr() != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        typename ExtPtrType<T>::INT * ptr = static_cast<typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
#endif
        return ptr;
    }
    
    template<class T> static
    typename boost::enable_if<IsSInHdr<T>,const typename IsSInHdr<T>::internal_type*>::type
    GetPtr(const T * ot)
    {
        return reinterpret_cast<const typename IsSInHdr<T>::internal_type*>(ot);
    }
    
    template<class T> static
    typename boost::disable_if<IsSInHdr<T>,const typename ExtPtrType<T>::INT *>::type
    GetPtr(const T * ot)
    {
        const typename ExtPtrType<T>::HDR & hd = GetHdr(ot);
#ifdef DEBUG
        const typename ExtPtrType<T>::INT * ptr = dynamic_cast<const typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
        if (ptr == NULL && hd.RD.GetPtr() != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        const typename ExtPtrType<T>::INT * ptr = static_cast<const typename ExtPtrType<T>::INT*>(hd.RD.GetPtr());
#endif
        return ptr;
    }

    template<class T> static typename ExtPtrType<T>::INT * GetPtr(T & ot) { return GetPtr(&ot); }
    template<class T> static const typename ExtPtrType<T>::INT * GetPtr(const T & ot) { return GetPtr(&ot); }


    template<class T> static
    SV_ALWAYS_INLINE typename boost::enable_if<
        boost::mpl::and_<
            boost::mpl::not_<IsSInHdr<T> >,
            sv_traits::cfg_traits::is_single_site< sv_traits::external_types<T>::CFG >
        >,
        void>::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr)
    {
        if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
        {
            std::lock_guard<sv_mutex_type> lock(ptr->mutex());
            // Double checked lock
            if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
            {
                SITES_CLEANUP _cleanup;
                GetHandle(this_ptr) = ptr -> SmartCopy(ptr, *this_ptr);
            }
        }
    }

    template<class T> static
    SV_ALWAYS_INLINE typename boost::disable_if<
        boost::mpl::or_<
            IsSInHdr<T>,
            sv_traits::cfg_traits::is_single_site< sv_traits::external_types<T>::CFG >
        >,
        void>::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr)
    {
        if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
        {
            std::lock_guard<sv_mutex_type> lock(ptr->mutex());
            // Double checked lock
            if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
            {
                SITES_CLEANUP _cleanup;
                GetHandle(this_ptr) = ptr -> SmartCopy(ptr);
            }
        }
    }

    template<class T> static
    SV_ALWAYS_INLINE typename boost::enable_if<
        boost::mpl::and_<
            boost::mpl::not_<IsSInHdr<T> >,
            sv_traits::cfg_traits::is_single_site< sv_traits::external_types<T>::CFG >
        >,
        void>::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr, UTL::SV_CONTENT content)
    {
        if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
        {
            std::lock_guard<sv_mutex_type> lock(ptr->mutex());
            // Double checked lock
            if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
            {
                SITES_CLEANUP _cleanup;
                GetHandle(this_ptr) = ptr -> SmartCopy(ptr, *this_ptr, content);
            }
        }
    }

    template<class T> static
    SV_ALWAYS_INLINE typename boost::disable_if<
        boost::mpl::or_<
            IsSInHdr<T>,
            sv_traits::cfg_traits::is_single_site< sv_traits::external_types<T>::CFG >
        >,
        void>::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr, UTL::SV_CONTENT content)
    {
        if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
        {
            std::lock_guard<sv_mutex_type> lock(ptr->mutex());
            // Double checked lock
            if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
            {
                SITES_CLEANUP _cleanup;
                GetHandle(this_ptr) = ptr -> SmartCopy(ptr);
            }
        }
    }

    template<class T> static
    SV_ALWAYS_INLINE typename boost::disable_if<IsSInHdr<T> >::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr, const typename ExtPtrType<T>::INT * fromPtr)
    {
        if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
        {
            std::lock_guard<sv_mutex_type> lock(ptr->mutex());
            // Double checked lock
            if (ptr -> GetNumCopys() != 1 && ptr->GetNumRefs() == 0)
            {
                ptr->DecCopys();
                SITES_CLEANUP _cleanup;
                ptr = ExtPtrType<T>::INT::ObtainObj(*fromPtr);
                GetHdr(this_ptr).RD.GetPtr() = ptr;
            }
        }
        else
            (*ptr) = (*fromPtr);
    }

    template<class T> static
    SV_ALWAYS_INLINE typename boost::enable_if<IsSInHdr<T> >::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr)
    {
    }

    template<class T> static
    SV_ALWAYS_INLINE typename boost::enable_if<IsSInHdr<T> >::type
    SmartCopyCheck(T * this_ptr, typename ExtPtrType<T>::INT * & ptr, const typename ExtPtrType<T>::INT * fromPtr)
    {
    }


    struct Enums
    {
        enum PrePostFixEnum {PREFIX, POSTFIX};
    };
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct Common : public CommonUtils<TYPE,CFG>
{
    typedef CommonUtils<TYPE,CFG> UTILS;
    typedef typename UTILS::ET ET;
    typedef typename UTILS::DT DT;
    typedef typename UTILS::EXT EXT;
    typedef typename UTILS::INT INT;
    typedef typename UTILS::Enums Enums;
    typedef typename UTILS::SITES_CLEANUP SITES_CLEANUP;

    // SV_LIST_S : BoolS, SV_LIST_M: BoolM
    typedef typename sv_traits::types<UTL::SV_BOOL,
        (CFG == UTL::SV_LIST_M ? 
            UTL::SV_SCALAR_M : 
            (CFG == UTL::SV_LIST_S ? UTL::SV_SCALAR_S : CFG))>::external_type BOOL_TYPE;
    // Int type
    typedef typename sv_traits::types<UTL::SV_INT,
        (CFG == UTL::SV_LIST_M ? 
            UTL::SV_SCALAR_M : 
            (CFG == UTL::SV_LIST_S ? UTL::SV_SCALAR_S : CFG))>::external_type INT_TYPE;

    typedef IsSInHdr<EXT> InHdr;

    template<class T>
    static bool ValidPtr(const T * ptr)
    {
         return (ptr != NULL && ptr->IsVoid() == false);
    }

    template<class T>
    static typename boost::enable_if_c<sv_traits::external_types<T>::is_valid || boost::is_base_of<utl_BasicVar,T>::value,bool>::type
    Valid(const T & ot)
    {
        return ValidPtr(UTILS::GetPtr(ot));
    }

    template<class T>
    static typename boost::disable_if_c<sv_traits::external_types<T>::is_valid || boost::is_base_of<utl_BasicVar,T>::value,bool>::type
    Valid(const T & ot)
    {
        return true;
    }

    template<class T> static
    typename boost::enable_if_c<T::TYPE == UTL::SV_ENUM,const std::type_info *>::type
    EnumType(const T & ot)
    {
        BOOST_AUTO(ptr,UTILS::GetPtr(ot));
        if (ptr)
            return ptr->GetEnumType();
        return NULL;
    }

    template<class T> static
    typename boost::disable_if_c<T::TYPE == UTL::SV_ENUM,const std::type_info *>::type
    EnumType(const T & ot)
    {
        return NULL;
    }

    static bool EnumTypeCheck(const std::type_info * left, const std::type_info * right)
    {
        if (left && right)
            return (*left == *right || strcmp(left->name(),right->name()) == 0);
        if (InHdr::value)
            return (left == NULL || right == NULL);
        return (left == right);
    }

    static void EnumMismatchError(std::string const & expected, std::string const & actual)
    {
        utl_SVReportError(UTL_ERR_INVALID_PARAMETER, ("Enum type mismatch: Expected '" + expected + "' but was '" + actual + "'").c_str());
    }

    static void EnumMismatchError(LTXC::SVEnumMap::data_ptr_type const & expected, LTXC::SVEnumMap::data_ptr_type const & actual)
    {
        std::string expectedStr = expected ? expected->name : "NULL";
        std::string actualStr = actual ? actual->name : "NULL";
        EnumMismatchError(expectedStr, actualStr);
    }

    static void EnumMismatchError(const std::type_info * expected, const std::type_info * actual)
    {
        std::string expectedStr(expected ? utl_GetTypeName(expected) : "NULL");
        std::string actualStr(actual ? utl_GetTypeName(actual) : "NULL");
        EnumMismatchError(expectedStr, actualStr);
    }

    template<class T>
    static void CheckForUtlVoid(const T * ptr)
    {
        if (ptr == reinterpret_cast<const T*>(&UTL::UTL_VOID))
            utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to modify UTL_VOID global");
    }

    // Constructors

    struct Construct
    {
        template<bool ClearGuard>
        static void Destruct(EXT * this_ptr)
        {
            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.IsObject() )
                ((UTL::Object *)this_ptr) -> Clear();
            else if ( hd.RD.IsInHdr )
                hd.RD.Val().Destroy();
            else if ( hd.RD.GetPtr() != NULL )
            {
                if ( hd.RD.IsRef )
                    hd.RD.GetPtr() -> DecRefs();
                else
                    hd.RD.GetPtr() -> DecCopys();

                if ( hd.RD.GetPtr() -> GetNumCopys() == 0 )
                    hd.RD.GetPtr() -> Reclaim();
                hd.RD.GetPtr() = NULL;
            }
            else if ( hd.RD.Type == UTL::SV_PIN && hd.RD.Cfg == UTL::SV_SCALAR_M )
                hd.RD.SetPgid(-1);

            if (ClearGuard)
                hd.LO.Guard = 0;
        }

        template<class T> static
        typename boost::enable_if<IsSInHdr<T>,INT*>::type
        Create(T * this_ptr)
        {
            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
                ptr->Construct();
            return ptr;
        }

        template<class T, class OT> static
        typename boost::enable_if<IsSInHdr<T>,INT*>::type
        Create(T * this_ptr, const OT & val)
        {
            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
                ptr->Construct(val);
            return ptr;
        }

        template<class T> static
        typename boost::disable_if<IsSInHdr<T>,INT*>::type
        Create(T * this_ptr)
        {
            INT * ptr =  INT::ObtainObj();
            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
            return ptr;
        }

        template<class T, class OT> static
        typename boost::disable_if<IsSInHdr<T>,INT*>::type
        Create(T * this_ptr, const OT & val)
        {
            INT * ptr = INT::ObtainObj(val);
            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
            return ptr;
        }

        template<class T>
        static void Assign(EXT * this_ptr, const T & val)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            hd.RD.Type = TYPE;
            hd.RD.Cfg = CFG;

            if (Valid(val))
            {
                if (InHdr::value)
                {
                    hd.RD.IsInHdr = InHdr::value;
                    hd.RD.Val().SetVoid(true);
                    hd.SetGuard();
                }
                *this_ptr = val;
            }
            else
            {
                hd.HD = utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;

                if (InHdr::value)
                {
                    hd.RD.IsInHdr = InHdr::value;
                    hd.RD.Val().SetVoid(true);
                }
            }
        }

        // Enum support

        static void Val(EXT * this_ptr, const std::type_info & type, DT val = DT())
        {
            SITES_CLEANUP _cleanup;

            INT* ptr = Create(this_ptr,val);
            if (ptr)
                ptr->SetEnumType(&type);
        }

        static void Val(EXT * this_ptr, const std::type_info & type, const UTL::IntM & ot)
        {
            SITES_CLEANUP _cleanup;

            INT* ptr = NULL;

            if (Valid(ot))
            {
                ptr = Create(this_ptr);
                if (ptr)
                    ptr->SetEnumType(&type);
            }

            if (ptr)
            {
                for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
                    (*ptr)[*si1] = ot[*si1];
            }
        }

        template<class T>
        static void Val(EXT * this_ptr, const std::type_info & type, const T & val)
        {
            SITES_CLEANUP _cleanup;

            INT* ptr = NULL;
            if (Valid(val))
            {
                ptr = Create(this_ptr,val);
                if (ptr)
                    ptr->SetEnumType(&type);
            }
        }
    
        static void Copy(EXT * this_ptr, const std::type_info & type, const EXT & ot)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            const INT * optr = UTILS::GetPtr(ot);

            if (!ValidPtr(optr))
            {
                hd.HD = utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
                return;
            }

            LTXC::SVEnumMap::data_ptr_type lhEnumData = optr->GetExt().ptr;
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);
            
            if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                EnumMismatchError(lhEnumData,rhEnumData);
            else
            {
                Copy(this_ptr,ot);
                INT* ptr = UTILS::GetPtr(this_ptr);
                if (ptr)
                    ptr->SetEnumData(lhEnumData);
            }
        }

        static void Size(EXT * this_ptr, const std::type_info & type, int size, const DT * arr)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = INT::ObtainObj(size,arr);
            if (ptr)
                ptr->SetEnumType(&type);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        static void Size(EXT * this_ptr, const std::type_info & type, int dim2, int dim1, const DT * arr)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = INT::ObtainObj(dim2,dim1,arr);
            if (ptr)
                ptr->SetEnumType(&type);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        static void Size(EXT * this_ptr, const std::type_info & type, int dim3, int dim2, int dim1, const DT * arr)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = INT::ObtainObj(dim3,dim2,dim1,arr);
            if (ptr)
                ptr->SetEnumType(&type);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        static void Size(EXT * this_ptr, const std::type_info & type, int size)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = INT::ObtainObj(size,DT());
            if (ptr)
                ptr->SetEnumType(&type);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // 1D / 2D constructor
        template<class T>
        static void Size(EXT * this_ptr, const std::type_info & type, int size, const T & val)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(val))
            {
                ptr = INT::ObtainObj(size,val);
                if (ptr)
                    ptr->SetEnumType(&type);
            }
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // 2D constructor
        template<class T>
        static void Size(EXT * this_ptr, const std::type_info & type, int dim2, int dim1, const T & val)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(val))
            {
                ptr = INT::ObtainObj(dim2,dim1,val);
                if (ptr)
                    ptr->SetEnumType(&type);
            }
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // 3D constructor
        template<class T>
        static void Size(EXT * this_ptr, const std::type_info & type, int dim3, int dim2, int dim1, const T & val)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(val))
            {
                ptr = INT::ObtainObj(dim3,dim2,dim1,val);
                if (ptr)
                    ptr->SetEnumType(&type);
            }
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // End Enum support

        static void Val(EXT * this_ptr)
        {
            SITES_CLEANUP _cleanup;

            Create(this_ptr,DT());
        }

        template<class T>
        static void Val(EXT * this_ptr, const T & val = T())
        {
            SITES_CLEANUP _cleanup;

            //INT* ptr = NULL;
            if (Valid(val))
                Create(this_ptr,val);
        }

        template<class T>
        static void Val(EXT * this_ptr, T val, std::size_t reserve_size)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(val))
            {
                ptr = INT::ObtainObj(val);
                if (ptr && (reserve_size > 0))
                    ptr->Reserve(reserve_size);
            }
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }
    
        static void Magic(EXT * this_ptr, const UTL::MagicVar & ot)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            const utl_SVHdr & ohd = UTILS::GetHdr(ot);
            hd.RD.Type = TYPE;
            hd.RD.Cfg = CFG;
            hd.RD.MType = ohd.RD.MType;
            if (InHdr::value)
            {
                hd.RD.IsInHdr = InHdr::value;
                hd.SetGuard();
                hd.RD.Val().SetVoid(true);
            }
        }

        template<class T> static
        typename boost::enable_if<IsSInHdr<T> >::type
        Copy(T * this_ptr, const T & ot)
        {
            const INT * optr = UTILS::GetPtr(ot);
            INT * ptr = NULL;
            if (ValidPtr(optr))
            {
                ptr = Create(this_ptr,optr->Val());
                ptr->SetVoid(optr->IsVoid());
                ptr->SetExtPtr(optr->GetExtPtr());
            }
            else
            {
                utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
                hd.RD.Type = TYPE;
                hd.RD.Cfg = CFG;

                hd.RD.IsInHdr = true;
                hd.SetGuard();
                hd.RD.Val().SetVoid(true);
                // When in hdr, always copy the Ext even if the variable is void
                // Might be an enum, and we need to keep the enum data on the var
                if (optr)
                {
                    ptr = UTILS::GetPtr(this_ptr);
                    ptr->SetExtPtr(optr->GetExtPtr());
                }
            }
        }

        template<class T> static
        typename boost::disable_if<IsSInHdr<T> >::type
        Copy(T * this_ptr, const T & ot)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            const utl_SVHdr & ohd = UTILS::GetHdr(ot);
            const INT *optr = dynamic_cast<const INT*>(ohd.RD.GetPtr());
            if (ValidPtr(optr)) {
                std::lock_guard<sv_mutex_type> lock(optr->mutex());
                if (optr -> GetNumRefs() < 1) {
                        // the following is the behavior of the smart copy. When one valid
                        // variable is assigned to another, the changing variable simply
                        // becomes a reference to the other. But when one changes, they
                        // are separated again. This is necessary to not incur performance
                        // hits when passing variables by value.
                    hd.HD = ohd.HD;                         // need all the attributes
                    hd.RD.GetPtr() -> IncCopys();
                }
                else {                                  // got to make a real copy
                    INT* ptr = INT::ObtainObj(*optr);
                    hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
                }
            }
            else {
                hd.RD.Type = TYPE;
                hd.RD.Cfg = CFG;
                hd.SetGuard();
            }
        }

        static void Size(EXT * this_ptr, int size)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = INT::ObtainObj(size);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // This acts as both the 1D constructor with a default value 
        // and the 2D constructor with no default value
        template<class T>
        static void Size(EXT * this_ptr, int size, const T & ot)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(ot))
                ptr = INT::ObtainObj(size, ot);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // 2D constructor with default value
        template<class T>
        static void Size(EXT * this_ptr, int dim2, int dim1, const T & ot)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(ot))
                ptr = INT::ObtainObj(dim2, dim1, ot);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }

        // 3D constructor with default value
        template<class T>
        static void Size(EXT * this_ptr, int dim3, int dim2, int dim1, const T & ot)
        {
            SITES_CLEANUP _cleanup;

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT* ptr = NULL;
            if (Valid(ot))
                ptr = INT::ObtainObj(dim3, dim2, dim1, ot);
            hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
        }
    };

    struct Operators
    {
        // form: op var
        struct Unary
        {
            template<typename Enums::PrePostFixEnum FIX>
            static EXT & Increment(EXT * this_ptr)
            {
                INT * ptr = UTILS::GetPtr(this_ptr);
                if (ValidPtr(ptr)) {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
#ifdef FIX_POST_OPERATOR
                    if (FIX == Enums::POSTFIX)
                        (*ptr)++;
                    else
#endif
                        ++(*ptr);
                }
                else
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
                return *this_ptr;
            }
    
            template<typename Enums::PrePostFixEnum FIX>
            static EXT & Decrement(EXT * this_ptr)
            {
                INT * ptr = UTILS::GetPtr(this_ptr);
                if (ValidPtr(ptr)) {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
#ifdef FIX_POST_OPERATOR
                    if (FIX == Enums::POSTFIX)
                        (*ptr)--;
                    else // postfix
#endif
                        --(*ptr);
                }
                else
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
                return *this_ptr;
            }

            #define GENERIC_UNARY_OP(name,op)       \
            static EXT name(const EXT * this_ptr)   \
            {                                       \
                EXT retVal(UTL::UTL_VOID);          \
                const INT * ptr = UTILS::GetPtr(this_ptr); \
                if (ptr != NULL)                    \
                {                                   \
                    retVal = *this_ptr;             \
                    INT * rptr = UTILS::GetPtr(retVal);    \
                    UTILS::SmartCopyCheck(&retVal,rptr);   \
                    (*rptr) = (*ptr);               \
                    (*rptr).operator op ();         \
                }                                   \
                return retVal;                      \
            }

            GENERIC_UNARY_OP(Not,!)
            GENERIC_UNARY_OP(Invert,~)
            GENERIC_UNARY_OP(Negate,-)
            GENERIC_UNARY_OP(Plus,+)

            #undef GENERIC_UNARY_OP

            // StringS needs a special case:
            template<class T> static
            typename boost::enable_if<boost::is_same<T,const char *>,T>::type
            Convert(const EXT * this_ptr)
            {
                const INT * ptr = UTILS::GetPtr(this_ptr);
                if (ValidPtr(ptr))
                    return ptr->GetValueReference().c_str();
                return "";
            }

            // For other cases where it is a primitive or non-SV type
            // ie: Object from ObjectS
            template<class T> static
            typename boost::disable_if_c<sv_traits::external_types<T>::is_valid || boost::is_same<T,const char *>::value,T>::type
            Convert(const EXT * this_ptr)
            {
                T retVal = ConvertDefault<T>::val();
                const INT * ptr = UTILS::GetPtr(this_ptr);
                if (ValidPtr(ptr))
                    retVal = (DT)(*ptr);
                return retVal;
            }

            // For SV types
            template<class T> static
            typename boost::enable_if_c<sv_traits::external_types<T>::is_valid,T>::type
            Convert(const EXT * this_ptr)
            {
                typedef typename sv_traits::external_types<T>::types::data_type T_DT;
                T retVal(UTL::UTL_VOID);
                const INT * ptr = UTILS::GetPtr(this_ptr);
                if (ValidPtr(ptr))
                    retVal = (T_DT)(DT)(*ptr);
                return retVal;
            }
        };

        // form: var op val
        struct Binary
        {
            #define GENERIC_BINARY_OP(Name, Op) \
                template<class T> \
                static EXT Name(const EXT * this_ptr, T const & val) \
                { \
                    return UTL::ExecuteOperator<Op, EXT>(*this_ptr, val, EnumType(*this_ptr)); \
                }

            GENERIC_BINARY_OP(Add,UTL::Operators::Plus);
            GENERIC_BINARY_OP(Subtract,UTL::Operators::Minus);
            GENERIC_BINARY_OP(Multiply,UTL::Operators::Multiply);
            GENERIC_BINARY_OP(Divide,UTL::Operators::Divide);
            GENERIC_BINARY_OP(Modulus,UTL::Operators::Modulus);
            GENERIC_BINARY_OP(LeftShift,UTL::Operators::LeftShift);
            GENERIC_BINARY_OP(RightShift,UTL::Operators::RightShift);
            GENERIC_BINARY_OP(BitwiseAnd,UTL::Operators::BitwiseAnd);
            GENERIC_BINARY_OP(BitwiseOr,UTL::Operators::BitwiseOr);
            GENERIC_BINARY_OP(BitwiseXOr,UTL::Operators::BitwiseXOr);

            #define GENERIC_BINARY_COMPARISON_OP(Name, Op) \
                template<class T> \
                static bool Name(const EXT * this_ptr, T const & val) \
                { \
                    return UTL::ExecuteOperator<Op, bool>(*this_ptr, val, EnumType(*this_ptr)); \
                }
            GENERIC_BINARY_COMPARISON_OP(Equal,UTL::Operators::Equal);
            GENERIC_BINARY_COMPARISON_OP(NotEqual,UTL::Operators::NotEqual);
            GENERIC_BINARY_COMPARISON_OP(LessThan,UTL::Operators::LessThan);
            GENERIC_BINARY_COMPARISON_OP(LessThanEqual,UTL::Operators::LessThanEqual);
            GENERIC_BINARY_COMPARISON_OP(GreaterThan,UTL::Operators::GreaterThan);
            GENERIC_BINARY_COMPARISON_OP(GreaterThanEqual,UTL::Operators::GreaterThanEqual);

            // MagicVar overloads:
            static bool Equal(const EXT * this_ptr, const UTL::MagicVar & val)
            {
                const utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
                const utl_SVHdr & ohd = UTILS::GetHdr(val);
                const INT * ptr = UTILS::GetPtr(this_ptr);
                return ((ptr == NULL || ptr->IsVoid()) && (hd.RD.MType == ohd.RD.MType));
            }

            static bool NotEqual(const EXT * this_ptr, const UTL::MagicVar & val)
            {
                return !Equal(this_ptr,val);
            }

            #undef GENERIC_BINARY_OP
            #undef GENERIC_BINARY_COMPARISON_OP
        };

        // form: var op= val;
        struct Assign
        {
            // operator=:
            template<class T> static
            typename boost::disable_if<boost::is_same<EXT,T>, EXT &>::type
            Copy(EXT * this_ptr, const T & ot)
            {
                CheckForUtlVoid(this_ptr);

                INT *ptr = UTILS::GetPtr(this_ptr);
                utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                if (ptr != NULL) {
                    UTILS::SmartCopyCheck(this_ptr,ptr);
                    ptr->SetVoid(false);
                    (*ptr) = ot;
                }
                else if (!hd.RD.IsRef && (CFG == UTL::SV_SCALAR_S || CFG == UTL::SV_SCALAR_M))
                {
                    ptr = INT::ObtainObj();
                    (*ptr) = ot;
                    UTILS::GetHandle(this_ptr) = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
                }
                else
                {
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
                }
                return *this_ptr;
            }

            template<class T> static
            typename boost::enable_if<IsSInHdr<T>,EXT&>::type
            Copy(T * this_ptr, const T & ot)
            {
                const INT * optr = UTILS::GetPtr(ot);
                INT * ptr = UTILS::GetPtr(this_ptr);
                if (ptr && ValidPtr(optr))
                    *ptr = *optr;
                else
                    ptr->SetVoid(true);
                return *this_ptr;
            }

            template<class T> static
            typename boost::disable_if<IsSInHdr<T>,EXT&>::type
            Copy(T * this_ptr, const T & ot)
            {
                CheckForUtlVoid(this_ptr);

                utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                INT *ptr = UTILS::GetPtr(this_ptr);
                const INT *optr = UTILS::GetPtr(ot);
                if (ptr != optr)
                {
                    if (ValidPtr(optr))
                    {
                        // if the IsRef flag is set, we're looking into another object
                        // or a slave (part of an M) who has references to it
                        if ( hd.RD.IsRef || ( ptr && ptr->GetNumRefs() > 0 ) )
                        {
                            if (ptr)
                            {
                                if (ptr -> SafeCopy(*optr) == false)
                                    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to copy arrays of different sizes");
                            }
                            else
                            {
                                // If the M's site SV has no ptr, see if we can smart copy optr or not
                                if (optr -> GetNumRefs() > 0)
                                    hd.RD.GetPtr() = INT::ObtainObj(*optr);
                                else
                                {
                                    hd.RD.GetPtr() = (utl_BasicVar *)optr;
                                    hd.RD.GetPtr() -> IncCopys();
                                    hd.LO.Guard = ohd.LO.Guard;
                                }
                            }
                        }
                        else if (optr -> GetNumRefs() > 0) {
                            if (ptr == NULL) {
                                if (hd.RD.Type == TYPE) {
                                    ptr = INT::ObtainObj(*optr);
                                    hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
                                }
                            }
                            else
                            {
                                if (!hd.RD.IsRef)
                                    UTILS::SmartCopyCheck(this_ptr,ptr,optr);
                                else
                                    (*ptr) = (*optr);
                            }
                        }
                        else {
                            // the following is the behavior of the smart copy. When one valid
                            // variable is assigned to another, the changing variable simply
                            // becomes a reference to the other. But when one changes, they
                            // are separated again. This is necessary to not incur performance
                            // hits when passing variables by value.
                            if (hd.RD.GetPtr() != NULL)
                                this_ptr->Clear();
                            hd.RD.GetPtr() = (utl_BasicVar *)optr;
                            hd.RD.GetPtr() -> IncCopys();
                            hd.LO.Guard = ohd.LO.Guard;
                        }
                    }
                    else if (hd.RD.GetPtr() != NULL)
                        this_ptr->Clear();
                }
                return *this_ptr;
            }
            static EXT & Copy(EXT * this_ptr, const UTL::MagicVar & ot)
            {
                CheckForUtlVoid(this_ptr);

                utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
                const utl_SVHdr &ohd = UTILS::GetHdr(ot);
                if (hd.RD.IsInHdr)
                    hd.RD.Val().SetVoid(true);
                else
                {
                    INT * ptr = UTILS::GetPtr(this_ptr);
                    if (ptr != NULL)
                    {
                        if (InHdr::value || ptr -> GetNumRefs() > 0 || ptr -> IsOptForLoadedSites())
                            ptr->SetVoid(true);
                        else
                            this_ptr->Clear();
                    }
                }
                hd.RD.MType = ohd.RD.MType;
                return *this_ptr;
            }
            static EXT & CopyExpr(EXT * this_ptr, const UTL::StringS & ot)
            {
                CheckForUtlVoid(this_ptr);

                //utl_SVHdr & hd = UTILS::GetHdr(this_ptr);
                INT *ptr = UTILS::GetPtr(this_ptr);
                if (ptr)
                    ptr->SetVoid(false);

                AssignExprStrToBasicVar(*this_ptr,ot);
                return *this_ptr;
            }

            #define GENERIC_ASSIGN_OP(name,op)  \
            template<class T>                   \
            static EXT & name(EXT * this_ptr, const T & ot) \
            {                                   \
                CheckForUtlVoid(this_ptr);      \
                INT *ptr = UTILS::GetPtr(this_ptr);    \
                if (ValidPtr(ptr))              \
                {                               \
                    UTILS::SmartCopyCheck(this_ptr,ptr); \
                    ptr->SetVoid(false);        \
                    (*ptr) op##= ot;            \
                }                               \
                else                            \
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID"); \
                return *this_ptr;               \
            }                                   \
            static EXT & name(EXT * this_ptr, const EXT & ot) \
            {                                   \
                CheckForUtlVoid(this_ptr);      \
                INT *ptr = UTILS::GetPtr(this_ptr);    \
                const INT *optr = UTILS::GetPtr(ot);   \
                if (ValidPtr(ptr) && ValidPtr(optr)) \
                {                               \
                    UTILS::SmartCopyCheck(this_ptr,ptr); \
                    ptr->SetVoid(false);        \
                    (*ptr) op##= (*optr);       \
                }                               \
                else if (ValidPtr(ptr))  \
                    this_ptr->Clear();          \
                else                            \
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID"); \
                return *this_ptr;               \
            }

            GENERIC_ASSIGN_OP(Add,+);
            GENERIC_ASSIGN_OP(Subtract,-);
            GENERIC_ASSIGN_OP(Multiply,*);
            GENERIC_ASSIGN_OP(Divide,/);
            GENERIC_ASSIGN_OP(Modulus,%);
            GENERIC_ASSIGN_OP(LeftShift,<<);
            GENERIC_ASSIGN_OP(RightShift,>>);
            GENERIC_ASSIGN_OP(BitwiseAnd,&);
            GENERIC_ASSIGN_OP(BitwiseOr,|);
            GENERIC_ASSIGN_OP(BitwiseXOr,^);

            #undef GENERIC_ASSIGN_OP
        };

        struct Index
        {

        };
    }; // End Operators

    struct Methods
    {
        static void Clear(EXT * this_ptr)
        {
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.IsObject() )
                ((UTL::Object *)this_ptr) -> Clear();
            else if ( hd.RD.IsInHdr )
                hd.RD.Val().SetVoid(true);
            else if ( hd.RD.GetPtr() != NULL )
            {
                auto * ptr = hd.RD.GetPtr();
                std::unique_lock<sv_mutex_type> lock(ptr->mutex());
				// This code does not apply to PinM/PinML:
                if ( hd.RD.Type != UTL::SV_PIN && 
					(hd.RD.IsRef || ptr -> GetNumRefs() > 0) )
                    ptr -> SetVoid(true);
                else
                {
                    ptr -> DecCopys();

                    if ( ptr -> GetNumCopys() == 0 )
                    {
                        lock.unlock();
                        lock.release();
                        ptr -> Reclaim();
                    }
                    hd.RD.GetPtr() = NULL;
                }
            }
            else if ( hd.RD.Type == UTL::SV_PIN && hd.RD.Cfg == UTL::SV_SCALAR_M )
                hd.RD.SetPgid(-1);
        }

        static DT GetScalarValue(const EXT * this_ptr)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                if ( ptr->GetDataConfig() == UTL::SV_SCALAR_S )
                    return ptr->GetSingleValue();
                else
                    utl_SVReportError(UTL_ERR_INVALID_OBJECT, "SV is not a scalar value");
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to get value of UTL_VOID");
            return 0;
        }

        static EXT RotateLeft(const EXT * this_ptr, int bits, unsigned wordsize)
        {
            EXT retVal(UTL::UTL_VOID);
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                retVal = *this_ptr;
                INT *rptr = UTILS::GetPtr(retVal);
                UTILS::SmartCopyCheck(&retVal,rptr);
                rptr -> RotateLeft(bits, wordsize);
            }
            return retVal;
        }
        static EXT RotateRight(const EXT * this_ptr, int bits, unsigned wordsize)
        {
            EXT retVal(UTL::UTL_VOID);
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                retVal = *this_ptr;
                INT *rptr = UTILS::GetPtr(retVal);
                UTILS::SmartCopyCheck(&retVal,rptr);
                rptr -> RotateRight(bits, wordsize);
            }
            return retVal;
        }

        static bool AnyEqual(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                return ptr -> AnyEqual(*optr);
            return false;
        }

        static bool AllNotEqual(const EXT * this_ptr, const EXT &ot)
        {
            return !AnyEqual(this_ptr,ot);
        }

        static bool AnyLess(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                return ptr -> AnyLess(*optr);
            return false;
        }

        static bool AnyLessOrEqual(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                return ptr -> AnyLessOrEqual(*optr);
            return false;
        }

        static bool AnyGreater(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                return ptr -> AnyGreater(*optr);
            return false;
        }

        static bool AnyGreaterOrEqual(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                return ptr -> AnyGreaterOrEqual(*optr);
            return false;
        }

        template<class T>
        static bool AnyEqual(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> AnyEqual(ot);
            return false;
        }

        template<class T>
        static bool AllNotEqual(const EXT * this_ptr, const T &ot)
        {
            return !AnyEqual(this_ptr,ot);
        }

        template<class T>
        static bool AnyLess(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> AnyLess(ot);
            return false;
        }

        template<class T>
        static bool AnyLessOrEqual(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> AnyLessOrEqual(ot);
            return false;
        }

        template<class T>
        static bool AnyGreater(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> AnyGreater(ot);
            return false;
        }

        template<class T>
        static bool AnyGreaterOrEqual(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> AnyGreaterOrEqual(ot);
            return false;
        }

        static int GetSize(const EXT * this_ptr, int dim)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> GetSize(dim);
            return 0;
        }

        // 1D Support

        static void Resize1D(EXT * this_ptr, int size, UTL::SV_CONTENT content)
        {
            if ( size < 0 ) size = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( CFG != UTL::SV_LIST_S && hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,content);
                ptr -> Resize(size, content);
            }
            else
            {
                ptr = INT::ObtainObj(size);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        template<class T>
        static void Resize1D(EXT * this_ptr, int size, const T & val, UTL::SV_CONTENT orig_content)
        {
            if ( size < 0 ) size = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( CFG != UTL::SV_LIST_S && hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            UTL::SV_CONTENT content = orig_content == UTL::SV_CONTENT_LOSE_NO_INIT ? UTL::SV_CONTENT_LOSE : orig_content;
            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,content);
                ptr -> Resize(size, val, content);
            }
            else
            {
                ptr = INT::ObtainObj(size, val);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        template<class T>
        static void Resize1D(EXT * this_ptr, size_t size, const T * arr)
        {
            if ( size < 0 ) size = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( CFG != UTL::SV_LIST_S && hd.RD.IsSlave )
            {
                // If size is the same as the 1D already, allow the resize (It'll do an array FullCopy)
                if (!ptr || ptr->GetSize() != size)
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                    return;
                }
            }

            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,UTL::SV_CONTENT_LOSE);
                ptr -> Resize(size, arr);
            }
            else
            {
                ptr = INT::ObtainObj(size, arr);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        // 2D

        static void Resize2D(EXT * this_ptr, int dim2, int dim1, UTL::SV_CONTENT content)
        {
            if ( dim1 <= 0 || dim2 <= 0 ) dim1 = dim2 = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( CFG != UTL::SV_LIST_S && hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,content);
                ptr -> Resize(dim2, dim1, content);
            }
            else
            {
                ptr = INT::ObtainObj(dim2, dim1);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        template<class T>
        static void Resize2D(EXT * this_ptr, int dim2, int dim1, const T & val, UTL::SV_CONTENT orig_content)
        {
            if ( dim1 <= 0 || dim2 <= 0 ) dim1 = dim2 = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            UTL::SV_CONTENT content = orig_content == UTL::SV_CONTENT_LOSE_NO_INIT ? UTL::SV_CONTENT_LOSE : orig_content;
            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,content);
                ptr -> Resize(dim2, dim1, val, content);
            }
            else
            {
                ptr = INT::ObtainObj(dim2, dim1, val);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        template<class T>
        static void Resize2D(EXT * this_ptr, size_t dim2, size_t dim1, const T * arr)
        {
            if ( dim1 <= 0 || dim2 <= 0 ) dim1 = dim2 = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                // If size is the same as the 1D already, allow the resize (It'll do an array FullCopy)
                if (!ptr || ptr->GetSize(1) != dim1 || ptr->GetSize(2) != dim2)
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                    return;
                }
            }

            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,UTL::SV_CONTENT_LOSE);
                ptr -> Resize(dim2, dim1, arr);
            }
            else
            {
                ptr = INT::ObtainObj(dim2, dim1, arr);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        // 3D

        static void Resize3D(EXT * this_ptr, int dim3, int dim2, int dim1, UTL::SV_CONTENT content)
        {
            if ( dim1 <= 0 || dim2 <= 0 || dim3 <= 0 ) dim1 = dim2 = dim3 = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,content);
                ptr -> Resize(dim3, dim2, dim1, content);
            }
            else
            {
                ptr = INT::ObtainObj(dim3, dim2, dim1);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        template<class T>
        static void Resize3D(EXT * this_ptr, int dim3, int dim2, int dim1, const T & val, UTL::SV_CONTENT orig_content)
        {
            if ( dim1 <= 0 || dim2 <= 0 || dim3 <= 0 ) dim1 = dim2 = dim3 = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            UTL::SV_CONTENT content = orig_content == UTL::SV_CONTENT_LOSE_NO_INIT ? UTL::SV_CONTENT_LOSE : orig_content;
            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr,content);
                ptr -> Resize(dim3, dim2, dim1, val, content);
            }
            else
            {
                ptr = INT::ObtainObj(dim3, dim2, dim1, val);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        template<class T>
        static void Resize3D(EXT * this_ptr, size_t dim3, size_t dim2, size_t dim1, const T * arr)
        {
            if ( dim1 <= 0 || dim2 <= 0 || dim3 <= 0 ) dim1 = dim2 = dim3 = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                // If size is the same as the 1D already, allow the resize (It'll do an array FullCopy)
                if (!ptr || ptr->GetSize(1) != dim1 || ptr->GetSize(2) != dim2 || ptr->GetSize(3) != dim3)
                {
                    utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                    return;
                }
            }

            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> Resize(dim3, dim2, dim1, arr);
            }
            else
            {
                ptr = INT::ObtainObj(dim3, dim2, dim1, arr);
                hd.HD = ptr -> GetHandle(TYPE,CFG);
            }
        }

        static void ResizeDimension(EXT * this_ptr, int dim, int size, UTL::SV_CONTENT content)
        {
            if ( dim<0 ) dim = 0;

            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> ResizeDim(dim, size, content);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to resize UTL_VOID");
        }

        template<class T>
        static void ResizeDimension(EXT * this_ptr, int dim, int size, const T & val, UTL::SV_CONTENT content)
        {
            if ( dim < 0 ) dim = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> ResizeDim(dim, size, (DT)val, content);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to resize UTL_VOID");
        }

        // Comparison methods
        static BOOL_TYPE Equal(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                retVal = ptr -> Equal(*optr);
            return retVal;
        }

        static BOOL_TYPE NotEqual(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                retVal =  ptr -> NotEqual(*optr);
            return retVal;
        }

        static BOOL_TYPE Less(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                retVal =  ptr -> Less(*optr);
            return retVal;
        }

        static BOOL_TYPE LessOrEqual(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                retVal =  ptr -> LessOrEqual(*optr);
            return retVal;
        }

        static BOOL_TYPE Greater(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                retVal =  ptr -> Greater(*optr);
            return retVal;
        }

        static BOOL_TYPE GreaterOrEqual(const EXT * this_ptr, const EXT &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            const INT *optr = UTILS::GetPtr(ot);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) && ValidPtr(optr) )
                retVal =  ptr -> GreaterOrEqual(*optr);
            return retVal;
        }

        template<class T>
        static BOOL_TYPE Equal(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Equal(ot);
            return retVal;
        }

        template<class T>
        static BOOL_TYPE NotEqual(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) )
                retVal =  ptr -> NotEqual(ot);
            return retVal;
        }

        template<class T>
        static BOOL_TYPE Less(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) )
                retVal =  ptr -> Less(ot);
            return retVal;
        }

        template<class T>
        static BOOL_TYPE LessOrEqual(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) )
                retVal =  ptr -> LessOrEqual(ot);
            return retVal;
        }

        template<class T>
        static BOOL_TYPE Greater(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) )
                retVal =  ptr -> Greater(ot);
            return retVal;
        }

        template<class T>
        static BOOL_TYPE GreaterOrEqual(const EXT * this_ptr, const T &ot)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            BOOL_TYPE retVal(false);
            if ( ValidPtr(ptr) )
                retVal =  ptr -> GreaterOrEqual(ot);
            return retVal;
        }

        // SL / ML support


        typedef typename boost::mpl::if_c<CFG == UTL::SV_LIST_S || CFG == UTL::SV_LIST_M,
        typename boost::mpl::if_c<CFG == UTL::SV_LIST_S,
        typename sv_traits::types<TYPE,UTL::SV_SCALAR_S>::external_type,
        typename sv_traits::types<TYPE,UTL::SV_SCALAR_M>::external_type >::type,
        void>::type L_RETTYPE;

        static BOOL_TYPE Empty(const EXT * this_ptr)
        {
            BOOL_TYPE retVal(true);
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Empty();
            return retVal;
        }

        template<class T>
        static void PushFront(EXT * this_ptr, const T & ot)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> PushFront(ot);
            }
            else
            {
                utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                ptr = INT::ObtainObj();
                ptr -> PushFront(ot);
                hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
            }
        }

        static const L_RETTYPE PopFront(EXT * this_ptr)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            L_RETTYPE retVal(UTL::UTL_VOID);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                retVal = ptr -> PopFront();
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
            return retVal;
        }

        static const L_RETTYPE Front(const EXT * this_ptr)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            L_RETTYPE retVal(UTL::UTL_VOID);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Front();
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }

        template<class T>
        static void PushBack(EXT * this_ptr, const T & ot)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ptr != NULL )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> PushBack(ot);
            }
            else
            {
                utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
                ptr = INT::ObtainObj();
                ptr -> PushBack(ot);
                hd.HD = ptr ? ptr -> GetHandle(TYPE,CFG) : utl_StdHdr(TYPE, CFG, UTL_MAGIC_VOID).HD;
            }
        }

        static const L_RETTYPE PopBack(EXT * this_ptr)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            L_RETTYPE retVal(UTL::UTL_VOID);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                retVal = ptr -> PopBack();
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
            return retVal;
        }

        static const L_RETTYPE Back(const EXT * this_ptr)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            L_RETTYPE retVal(UTL::UTL_VOID);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Back();
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to index into UTL_VOID");
            return retVal;
        }

        static void AscendingSort(EXT * this_ptr, bool remove_redundants)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> AscendingSort(remove_redundants);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
        }

        static void DescendingSort(EXT * this_ptr, bool remove_redundants)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> DescendingSort(remove_redundants);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
        }

        static EXT & Erase(EXT * this_ptr)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> Erase();
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");

            return *this_ptr;
        }

        // String Support

        static INT_TYPE Length(const EXT * this_ptr)
        {
            const INT * ptr = UTILS::GetPtr(this_ptr);
            INT_TYPE retVal(0);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Length();
            return retVal;
        }

        template<class LH, class RH>
        static EXT & Erase(EXT * this_ptr, const LH & lh, const RH & rh)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> Erase(lh, rh);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");

            return *this_ptr;
        }

        template<class T, class Q>
        static EXT &Insert(EXT * this_ptr, const T &position, const Q &str)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> Insert(position, str);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
            return *this_ptr;
        }

        template<class T, class Q, class Y>
        static EXT & Replace(EXT * this_ptr, const T &position, const Q& length, const Y &str)
        {
            CheckForUtlVoid(this_ptr);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> Replace(position, length, str);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_OBJECT, "Attempt to alter UTL_VOID");
            return *this_ptr;
        }

        template<class T>
        static const INT_TYPE Find(const EXT * this_ptr, const T &str)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            INT_TYPE retVal(0);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Find(str);
            return retVal;
        }

        template<class T, class Q>
        static const INT_TYPE Find(const EXT * this_ptr, const T &str, const Q & position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            INT_TYPE retVal(0);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Find(str, position);
            return retVal;
        }

        template<class T>
        static const INT_TYPE RFind(const EXT * this_ptr, const T &str)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            INT_TYPE retVal(0);
            if ( ValidPtr(ptr) )
                retVal = ptr -> RFind(str);
            return retVal;
        }

        template<class T, class Q>
        static const INT_TYPE RFind(const EXT * this_ptr, const T &str, const Q & position)
        {
            const INT *ptr = UTILS::GetPtr(this_ptr);
            INT_TYPE retVal(0);
            if ( ValidPtr(ptr) )
                retVal = ptr -> RFind(str, position);
            return retVal;
        }

        template<class T, class Q>
        static const EXT Substring(const EXT * this_ptr, const T &position, const Q &length)
        {
            EXT retVal(UTL::UTL_VOID);
            const INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                retVal = ptr -> Substring(position, length);
            return retVal;
        }

        // Float support
        static void SetUnits(EXT * this_ptr, const UTL::StringS & units)
        {
            CheckForUtlVoid(this_ptr);

            utl_StdHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter units on slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> SetUnits(units);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter UTL_VOID");
        }

        static void SetUnitsIfUndefined(EXT * this_ptr, const UTL::StringS & units)
        {
            CheckForUtlVoid(this_ptr);

            utl_StdHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter units on slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> SetUnitsIfUndefined(units);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter UTL_VOID");
        }

        static UTL::StringS GetUnits(const EXT * this_ptr)
        {
            const INT * ptr = UTILS::GetPtr(this_ptr);
            UTL::StringS retVal("");
            if ( ValidPtr(ptr) )
                retVal = ptr -> GetUnits();
            return retVal;
        }

        static void SetUnitRange(EXT * this_ptr, double range)
        {
            CheckForUtlVoid(this_ptr);

            utl_StdHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter unit range on slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> SetUnitRange(range);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter UTL_VOID");
        }

        static double GetUnitRange(const EXT * this_ptr)
        {
            const INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> GetUnitRange();
            return 0.0;
        }

        static void SetPrecision(EXT * this_ptr, int precision)
        {
            CheckForUtlVoid(this_ptr);

            utl_StdHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter unit precision on slaved variable");
                return;
            }

            INT *ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
            {
                UTILS::SmartCopyCheck(this_ptr,ptr);
                ptr -> SetPrecision(precision);
            }
            else
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to alter UTL_VOID");
        }

        static int GetPrecision(const EXT * this_ptr)
        {
            const INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return ptr -> GetPrecision();
            return -1;
        }

        // Enum support

        template<class T>
        static EXT & Assign(EXT * this_ptr, const std::type_info & type, const T & ot)
        {
            CheckForUtlVoid(this_ptr);

            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return *this_ptr;
                }
            }

            Common::Operators::Assign::Copy(this_ptr,ot);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);

            return *this_ptr;
        }

        static int GetIntVal(const EXT * this_ptr)
        {
            const INT * ptr = UTILS::GetPtr(this_ptr);
            if ( ValidPtr(ptr) )
                return(int)(*ptr);
            return 0;
        }

        static UTL::StringS GetEnumName(const EXT * this_ptr)
        {
            const INT * ptr = UTILS::GetPtr(this_ptr);
            UTL::StringS retVal;
            if ( ValidPtr(ptr) )
                retVal = ptr->GetEnumName();
            return retVal;
        }

        static void Resize1D(EXT * this_ptr, const std::type_info &type, int size, const DT * arr)
        {
            if(size < 0 ) size = 0;
            CheckForUtlVoid(this_ptr);

            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize1D(this_ptr,size,arr);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        static void Resize1D(EXT * this_ptr, const std::type_info &type, int size, UTL::SV_CONTENT content)
        {
            if(size < 0 ) size = 0;
            CheckForUtlVoid(this_ptr);

            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize1D(this_ptr,size,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        template<class T>
        static void Resize1D(EXT * this_ptr, const std::type_info &type, int size, const T & ot, UTL::SV_CONTENT content)
        {
            if(size < 0 ) size = 0;
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);

            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize1D(this_ptr,size,ot,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        static void Resize2D(EXT * this_ptr, const std::type_info &type, int dim2, int dim1, const DT * arr)
        {
            if(dim1 <=0 || dim2 <= 0 ) dim1 = dim2 = 0;
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize2D(this_ptr,dim2,dim1,arr);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        static void Resize2D(EXT * this_ptr, const std::type_info &type, int dim2, int dim1, UTL::SV_CONTENT content)
        {
            if(dim1 <=0 || dim2 <= 0 ) dim1 = dim2 = 0;
            CheckForUtlVoid(this_ptr);

            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize2D(this_ptr,dim2,dim1,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        template<class T>
        static void Resize2D(EXT * this_ptr, const std::type_info &type, int dim2, int dim1, const T & ot, UTL::SV_CONTENT content)
        {
            if(dim1 <=0 || dim2 <= 0 ) dim1 = dim2 = 0;
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize2D(this_ptr,dim2,dim1,ot,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        static void Resize3D(EXT * this_ptr, const std::type_info &type, int dim3, int dim2, int dim1, const DT * arr)
        {
            if(dim1 <=0 || dim2 <= 0 || dim3 <=0) dim1 = dim2 = dim3 = 0;
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize3D(this_ptr,dim3,dim2,dim1,arr);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        static void Resize3D(EXT * this_ptr, const std::type_info &type, int dim3, int dim2, int dim1, UTL::SV_CONTENT content)
        {
            if(dim1 <=0 || dim2 <= 0 || dim3 <=0) dim1 = dim2 = dim3 = 0;
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize3D(this_ptr,dim3,dim2,dim1,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        template<class T>
        static void Resize3D(EXT * this_ptr, const std::type_info &type, int dim3, int dim2, int dim1, const T & ot, UTL::SV_CONTENT content)
        {
            if(dim1 <=0 || dim2 <= 0 || dim3 <=0) dim1 = dim2 = dim3 = 0;
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            Resize3D(this_ptr,dim3,dim2,dim1,ot,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        static void ResizeDimension(EXT * this_ptr, const std::type_info &type, int dim, int size, UTL::SV_CONTENT content)
        {
            if ( dim<0 ) dim = 0;

            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            ResizeDimension(this_ptr,dim,size,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        template<class T>
        static void ResizeDimension(EXT * this_ptr, const std::type_info &type, int dim, int size, const T & val, UTL::SV_CONTENT content)
        {
            if ( dim < 0 ) dim = 0;
            CheckForUtlVoid(this_ptr);

            utl_SVHdr &hd = UTILS::GetHdr(this_ptr);
            if ( hd.RD.IsSlave )
            {
                utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to resize slaved variable");
                return;
            }
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT * ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            ResizeDimension(this_ptr,dim,size,val,content);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        template<class T>
        static void PushBack(EXT * this_ptr, const std::type_info &type, const T & ot)
        {
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            PushBack(this_ptr,ot);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }

        template<class T>
        static void PushFront(EXT * this_ptr, const std::type_info &type, const T & ot)
        {
            CheckForUtlVoid(this_ptr);
            
            LTXC::SVEnumMap::data_ptr_type rhEnumData = LTXC::SVEnumMap::GetData(&type);

            INT *ptr = UTILS::GetPtr(this_ptr);
            if (ptr)
            {
                LTXC::SVEnumMap::data_ptr_type lhEnumData = ptr->GetExt().ptr;
                if (lhEnumData != rhEnumData && (!InHdr::value || (lhEnumData && rhEnumData)))
                {
                    EnumMismatchError(lhEnumData, rhEnumData);
                    return;
                }
            }

            PushFront(this_ptr,ot);
            ptr = UTILS::GetPtr(this_ptr);
            if ( ptr )
                ptr->SetEnumData(rhEnumData);
        }
    };


};
