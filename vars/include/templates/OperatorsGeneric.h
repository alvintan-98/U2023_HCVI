#pragma once

#include "OperatorsSupport.h"
#include <VarInternals.h>

#define PF() std::cout << __PRETTY_FUNCTION__ << std::endl;

#ifdef __GNUC__
template<class T> inline std::string GetTypeName()
{
    std::string name = __PRETTY_FUNCTION__;
    size_t pos = name.find('=');
    return name.substr(pos+2,name.length() - (pos+3));
}
#else
template<class T> inline std::string GetTypeName()
{
    std::string name = __FUNCSIG__;
    size_t pos = name.find("GetTypeName<");
    size_t pos2 = name.find_last_of('>');
    return name.substr(pos+12,pos2 - (pos+12));
}
#endif
namespace UTL
{
    namespace Operators
    {
        template<class LH, class RH> struct type1
        {
            static LH const & lh();
            static RH const & rh();
            typedef __typeof__(lh() + rh()) plus;
        };
        template<class LH, class RH> struct type2
        {
            static LH const & lh();
            static RH const & rh();
            typedef __typeof__(lh() - rh()) minus;
            typedef __typeof__(lh() * rh()) multiply;
            typedef __typeof__(lh() / rh()) divide;
        };
        template<class LH, class RH> struct type3
        {
            static LH const & lh();
            static RH const & rh();
            typedef __typeof__(lh() % rh()) modulus;
            typedef __typeof__(lh() << rh()) leftshift;
            typedef __typeof__(lh() >> rh()) rightshift;
            typedef __typeof__(lh() & rh()) bitwiseand;
            typedef __typeof__(lh() | rh()) bitwiseor;
            typedef __typeof__(lh() ^ rh()) bitwisexor;
        };
    }
}

namespace SVOpsImpl {

using namespace UTL::SVOps;

template<int I> struct int_ { const static int value = I; };

template<UTL::SV_CONFIG CFG> struct rank : int_<0> {};
template<> struct rank<UTL::SV_ARRAY_S1D> : int_<1> {};
template<> struct rank<UTL::SV_ARRAY_S2D> : int_<2> {};
template<> struct rank<UTL::SV_ARRAY_S3D> : int_<3> {};
template<> struct rank<UTL::SV_ARRAY_M1D> : int_<1> {};
template<> struct rank<UTL::SV_ARRAY_M2D> : int_<2> {};
template<> struct rank<UTL::SV_ARRAY_M3D> : int_<3> {};
template<> struct rank<UTL::SV_LIST_S> : int_<1> {};
template<> struct rank<UTL::SV_LIST_M> : int_<1> {};

template<class T, bool = is_sv<T>::value> struct config : config_<UTL::SV_CONFIG_NONE> {};
template<class T> struct config<T,true> : config_<T::CFG> {};

template<UTL::SV_CONFIG CFG> struct is_multisite_impl : false_ {};
template<> struct is_multisite_impl<UTL::SV_SCALAR_M>  : true_ {};
template<> struct is_multisite_impl<UTL::SV_ARRAY_M1D> : true_ {};
template<> struct is_multisite_impl<UTL::SV_ARRAY_M2D> : true_ {};
template<> struct is_multisite_impl<UTL::SV_ARRAY_M3D> : true_ {};
template<> struct is_multisite_impl<UTL::SV_LIST_M> : true_ {};

template<class T, bool = is_sv<T>::value> struct is_multisite : is_multisite_impl<T::CFG> {};
template<class T> struct is_multisite<T, false> : false_ {};

template<class T, bool = is_sv<T>::value>
struct is_list_sv : bool_<T::CFG == UTL::SV_LIST_S || T::CFG == UTL::SV_LIST_M> {};
template<class T> struct is_list_sv<T,false> : false_ {};



template<class T, bool = is_multisite<T>::value>
struct SiteTypeImpl
{
    static T get_T();
    static T const get_const_T();
    typedef __typeof__(get_T()[UTL::SITE_1]) type;
    typedef __typeof__(get_const_T()[UTL::SITE_1]) const_type;
    typedef typename UTL::sv<type::TYPE,type::CFG>::type & sv_type;
    typedef typename UTL::sv<type::TYPE,type::CFG>::type const & const_sv_type;

    inline __attribute__((always_inline))
    static type Site(T & ot, UTL::SITE site)
    {
        return ot[site];
    }
    inline __attribute__((always_inline))
    static const_type Site(T const & ot, UTL::SITE site)
    {
        return ot[site];
    }
};
template<>
struct SiteTypeImpl<UTL::BasicEnumM,true>
{
    typedef UTL::BasicEnumS & type;
    typedef const UTL::BasicEnumS const_type;
    typedef UTL::BasicEnumS & sv_type;
    typedef UTL::BasicEnumS const & const_sv_type;

    inline __attribute__((always_inline))
    static type Site(UTL::BasicEnumM & ot, UTL::SITE site)
    {
        return ot[site];
    }
    inline __attribute__((always_inline))
    static const_type Site(UTL::BasicEnumM const & ot, UTL::SITE site)
    {
        return ot[site];
    }
};
template<class T>
struct SiteTypeImpl<T,false>
{
    typedef T & type;
    typedef T const & const_type;
    typedef T & sv_type;
    typedef T const & const_sv_type;

    inline __attribute__((always_inline))
    static type Site(T & ot, UTL::SITE)
    {
        return ot;
    }
    inline __attribute__((always_inline))
    static const_type Site(T const & ot, UTL::SITE)
    {
        return ot;
    }
};


// L helpers:
template<class LH, class RH, bool = is_sv<LH>::value && is_sv<RH>::value> struct is_lenum : bool_<RH::TYPE == UTL::SV_ENUM> {};
template<class LH, class RH> struct is_lenum<LH,RH,false> : false_ {};


template<class LH, class RH, class Op, bool = is_multisite<RH>::value, bool = RH::CFG == UTL::SV_SCALAR_S || RH::CFG == UTL::SV_SCALAR_M> struct list_eval_impl { };

template<class Op, class LH, class RH> void list_eval(LH & lh, RH const & rh);

template<class LH, class RH, class Op>
struct list_eval_impl<LH,RH,Op,false,true> // S
{
    inline __attribute__((always_inline))
    static void eval(LH & lh, RH const & rh)
    {
        PF();
        Op::list_eval(lh, rh.GetIntVal());
    }
};

template<class LH, class RH, class Op>
struct list_eval_impl<LH,RH,Op,true,true> // M
{
    inline __attribute__((always_inline))
    static void eval(LH & lh, RH const & rh)
    {
        PF();
        int nsites;
        const UTL::SITE *sites = CurrentSites(nsites);
        for (int ii = 0; ii < nsites; ii++)
        {
            UTL::SITE site = sites[ii];

            typedef typename SiteTypeImpl<LH>::type lhType;
            typedef typename SiteTypeImpl<RH>::const_type rhType;

            lhType lhVal = lh[site];
            rhType rhVal = rh[site];

            list_eval<Op>(lhVal,rhVal);
        }
    }
};

template<class LH, class RH, class Op>
struct list_eval_impl<LH,RH,Op,false,false> // SL
{
    inline __attribute__((always_inline))
    static void eval(LH & lh, RH const & rh)
    {
        PF();
        const int * start = NULL, * end = NULL;
        UTL_SV_Helpers::GetPointers(rh,start,end);
        if (start && end)
        {
            for(; start != end; ++start)
                Op::list_eval(lh, *start);
        }
    }
};

template<class LH, class RH, class Op>
struct list_eval_impl<LH,RH,Op,true,false> // ML
{
    inline __attribute__((always_inline))
    static void eval(LH & lh, RH const & rh)
    {
        PF();
        int nsites;
        const UTL::SITE *sites = CurrentSites(nsites);
        for (int ii = 0; ii < nsites; ii++)
        {
            UTL::SITE site = sites[ii];

            typedef typename SiteTypeImpl<LH>::type lhType;
            typedef typename SiteTypeImpl<RH>::const_type rhType;

            lhType lhVal = lh[site];
            rhType rhVal = rh[site];

            list_eval<Op>(lhVal,rhVal);
        }
    }
};

template<class Op, class LH, class RH>  inline __attribute__((always_inline))
void list_eval(LH & lh, RH const & rh)
{
    list_eval_impl<LH,RH,Op>::eval(lh,rh);
}


template<class T, UTL::SV_TYPE TYPE = T::TYPE> struct data_type : UTL::identity<typename T::type> {};
template<class T> struct data_type<T, UTL::SV_STRING> : UTL::identity<UTL::StringS> {};
template<> struct data_type<UTL::StringS, UTL::SV_STRING> : UTL::identity<std::string> {};

    template<class T, bool = is_sv<T>::value>
    struct FuncImpl
    {
        typedef SiteTypeImpl<T> site_type_impl;
        typedef typename site_type_impl::type site_type;
        typedef typename site_type_impl::const_type const_site_type;
        typedef typename site_type_impl::sv_type site_sv_type;
        typedef typename site_type_impl::const_sv_type const_site_sv_type;

        typedef typename data_type<T>::type type;
        typedef range<type> data_type;
        typedef range<const type> const_data_type;


        template<class OT> inline __attribute__((always_inline)) static
        typename boost::disable_if<IsSInHdr<OT>, bool>::type
        IsVoid(OT const & ot)
        {
            return !ot.Valid();
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::enable_if<IsSInHdr<OT>, bool>::type
        IsVoid(OT const & ot)
        {
            return reinterpret_cast<const typename IsSInHdr<OT>::internal_type&>(ot).IsVoid();
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::disable_if<IsSInHdr<OT>, type>::type
        Scalar(OT const & ot)
        {
            return UTL_SV_Helpers::GetScalarValue<type>(ot);
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::enable_if<IsSInHdr<OT>, type>::type
        Scalar(OT const & ot)
        {
            return reinterpret_cast<const typename IsSInHdr<OT>::internal_type&>(ot).Val();
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::disable_if<IsSInHdr<OT>, bool>::type
        IsScalar(OT const & ot)
        {
            return UTL_SV_Helpers::IsScalarValue(ot);
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::enable_if<IsSInHdr<OT>, bool>::type
        IsScalar(OT const & ot)
        {
            return true;
        }

        inline __attribute__((always_inline))
        static data_type Data(T & ot)
        {
            range<type> rng = {NULL,NULL};
            UTL_SV_Helpers::GetPointers(ot, rng.start, rng.end);
            return rng;
        }
        inline __attribute__((always_inline))
        static const_data_type Data(T const & ot)
        {
            range<const type> rng = {NULL,NULL};
            UTL_SV_Helpers::GetPointers(ot, rng.start, rng.end);
            return rng;
        }

        inline __attribute__((always_inline))
    static site_type Site(T & ot, UTL::SITE site)
        {
            return site_type_impl::Site(ot, site);
        }
        inline __attribute__((always_inline))
    static const_site_type Site(T const & ot, UTL::SITE site)
        {
            return site_type_impl::Site(ot, site);
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::disable_if<IsSInHdr<OT> >::type
        SetVoid(OT & ot)
        {
        ot = UTL::UTL_VOID;
        }

        template<class OT> inline __attribute__((always_inline)) static
        typename boost::enable_if<IsSInHdr<OT> >::type
        SetVoid(OT & ot)
        {
            return reinterpret_cast<typename IsSInHdr<OT>::internal_type&>(ot).SetVoid(true);
        }

        static void SetBool(T &, bool) {}
    };
    template<class T>
    struct FuncImpl<T,false>
    {
        typedef T const & type;
        typedef T & data_type;
        typedef T const & const_data_type;
        typedef data_type site_type;
        typedef const_data_type const_site_type;
        typedef site_type site_sv_type;
        typedef const_site_type const_site_sv_type;

        inline __attribute__((always_inline))
        static bool IsVoid(T const &)
        {
            return false;
        }

        inline __attribute__((always_inline))
        static type Scalar(T const & ot)
        {
            return ot;
        }
        inline __attribute__((always_inline))
        static bool IsScalar(T const & ot)
        {
            return true;
        }

        inline __attribute__((always_inline))
        static data_type Data(T & ot)
        {
            return ot;
        }
        inline __attribute__((always_inline))
        static const_data_type Data(T const & ot)
        {
            return ot;
        }

        inline __attribute__((always_inline))
    static site_type Site(T & ot, UTL::SITE)
        {
            return ot;
        }
        inline __attribute__((always_inline))
    static const_site_type Site(T const & ot, UTL::SITE)
        {
            return ot;
        }
        inline __attribute__((always_inline))
        static void SetVoid(T & ot)
        {
            ot = false;
        }
        inline __attribute__((always_inline))
        static void SetBool(T & ot, bool v)
        {
            ot = v;
        }
    };
    template<class T>
    struct FuncImpl<const T,false>
    {
        typedef T const & type;
        typedef T const & const_data_type;
        typedef const_data_type const_site_type;

        inline __attribute__((always_inline))
        static bool IsVoid(T const &)
        {
            return false;
        }

        inline __attribute__((always_inline))
        static type Scalar(T const & ot)
        {
            return ot;
        }
        inline __attribute__((always_inline))
        static bool IsScalar(T const & ot)
        {
            return true;
        }

        inline __attribute__((always_inline))
        static const_data_type Data(T const & ot)
        {
            return ot;
        }

        inline __attribute__((always_inline))
    static const_data_type Site(T const & ot, UTL::SITE)
        {
            return ot;
        }
    };
    template<>
    struct FuncImpl<const char *,false>
    {
        typedef const char * type;
        typedef type const_data_type;
        typedef const_data_type const_site_type;
        typedef const_site_type const_site_sv_type;

        inline __attribute__((always_inline))
        static bool IsVoid(type)
        {
            return false;
        }

        inline __attribute__((always_inline))
        static type Scalar(type ot)
        {
            if (ot == NULL) ot = "";
            return ot;
        }
        inline __attribute__((always_inline))
        static bool IsScalar(type ot)
        {
            return true;
        }

        inline __attribute__((always_inline))
        static const_data_type Data(type ot)
        {
            if (ot == NULL) ot = "";
            return ot;
        }

        inline __attribute__((always_inline))
    static const_data_type Site(type ot, UTL::SITE)
        {
            if (ot == NULL) ot = "";
            return ot;
        }
    };


    template<class T> inline __attribute__((always_inline))
    bool IsScalar(T const &ot)
    {
        return FuncImpl<T>::IsScalar(ot);
    }

    template<class T> inline __attribute__((always_inline))
    typename FuncImpl<T>::type ScalarValue(T const & ot)
    {
        return FuncImpl<T>::Scalar(ot);
    }

    template<class T> inline __attribute__((always_inline))
typename FuncImpl<T>::site_type Site(T & ot, UTL::SITE site)
    {
        return FuncImpl<T>::Site(ot, site);
    }

    template<class T> inline __attribute__((always_inline))
typename FuncImpl<T>::const_site_type Site(T const & ot, UTL::SITE site)
    {
        return FuncImpl<T>::Site(ot, site);
    }

    template<class T> inline __attribute__((always_inline))
    typename FuncImpl<T>::data_type Data(T & ot)
    {
        return FuncImpl<T>::Data(ot);
    }

    template<class T> inline __attribute__((always_inline))
    typename FuncImpl<T>::const_data_type Data(T const & ot)
    {
        return FuncImpl<T>::Data(ot);
    }

    template<class T> inline __attribute__((always_inline))
    bool IsVoid(T const & ot)
    {
        return FuncImpl<T>::IsVoid(ot);
    }

    template<class T> inline __attribute__((always_inline))
    void SetVoid(T & ot)
    {
        FuncImpl<T>::SetVoid(ot);
    }

    template<class T> inline __attribute__((always_inline))
    void SetBool(T & ot, bool v)
    {
        FuncImpl<T>::SetBool(ot, v);
    }

template<class T, bool = is_sv<T>::value> struct is_scalar : bool_<T::CFG == UTL::SV_SCALAR_S> {};
    template<class T> struct is_scalar<T,false> : false_ {};

    template<class T, bool = is_scalar<T>::value>
    struct scalar_type
    {
        typedef typename FuncImpl<T>::type type;
        inline __attribute__((always_inline))
        static type get(T const & ot)
        {
            return ScalarValue(ot);
        }
    };

    template<class T>
    struct scalar_type<T,false>
    {
        typedef T const & type;
        inline __attribute__((always_inline))
        static type get(T const & ot)
        {
            return ot;
        }
    };

    template<class> struct is_eq : false_ {};
template<> struct is_eq<UTL::Operators::Equal> : true_ {};
    template<class> struct is_neq : false_ {};
template<> struct is_neq<UTL::Operators::NotEqual> : true_ {};

}
