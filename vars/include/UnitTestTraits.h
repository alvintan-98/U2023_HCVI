#pragma once

#include <UnisonVars.h>

#include <boost/type_traits/is_fundamental.hpp>
#include <boost/mpl/if.hpp>
#include <boost/mpl/and.hpp>
#include <boost/mpl/void.hpp>

#include "VarMacros.h"

namespace traits
{
    template<int TYPE> struct primitive    { typedef boost::mpl::void_ type; };
    template<> struct primitive<UTL::SV_INT>        { typedef int type; };
    template<> struct primitive<UTL::SV_BOOL>       { typedef bool type; };
    template<> struct primitive<UTL::SV_UINT>       { typedef unsigned type; };
    template<> struct primitive<UTL::SV_FLOAT>      { typedef double type; };
    template<> struct primitive<UTL::SV_ENUM>       { typedef int type; };
    template<> struct primitive<UTL::SV_STRING>     { typedef std::string type; };

    // True for Scalar S variables that are fundamental types (int,unsigned,bool,double,enum)
    template<int TYPE, int CFG>
    struct stored_in_header : 
        boost::mpl::and_<
            boost::is_fundamental<typename primitive<TYPE>::type>,
            boost::mpl::bool_<CFG == UTL::SV_SCALAR_S>
        >
    {};

    template<class T> struct type { const static UTL::SV_TYPE value = UTL::SV_TYPE_NONE; };
    template<class T> struct config { const static UTL::SV_CONFIG value = UTL::SV_CONFIG_NONE; };
    template<int TYPE, int CFG> struct sv { typedef boost::mpl::void_ type; typedef boost::mpl::void_ ref_type; };
    template<int TYPE, int CFG> struct global { typedef boost::mpl::void_ type; typedef boost::mpl::void_ arrayof_type; };

    template<class T> struct isref : boost::mpl::false_ {};

    template<int TYPE, int CFG> struct name { static const char * value() { return ""; } };

    #define DEFINE_TYPE_CONFIG(Class,Type,Cfg) \
        template<> struct type<UTL::Class>          { const static UTL::SV_TYPE     value = Type; }; \
        template<> struct type<UTL::Class ## Ref>   { const static UTL::SV_TYPE     value = Type; }; \
        template<> struct config<UTL::Class>        { const static UTL::SV_CONFIG   value = Cfg; }; \
        template<> struct config<UTL::Class ## Ref> { const static UTL::SV_CONFIG   value = Cfg; }; \
        template<> struct sv<Type,Cfg> \
        { \
            typedef UTL::Class type; \
            typedef UTL::Class ## Ref ref_type; \
            typedef UTL::ArrayOf ## Class arrayof_type; \
            typedef UTL::RArrayOf ## Class ## Iter arrayof_riter_type; \
            typedef UTL::RWArrayOf ## Class ## Iter arrayof_rwiter_type; \
        }; \
        template<> struct isref<UTL::Class ## Ref> : boost::mpl::true_ {};

    #define DEFINE_GLOBAL(Class,Type,Cfg) \
        template<> struct global<Type,Cfg>          { typedef UTL::Global ## Class type; typedef UTL::GlobalArrayOf ## Class arrayof_type; };

    template<int TYPE, int CFG> struct valid : boost::mpl::is_not_void_<typename sv<TYPE,CFG>::type> {};

    template<int TYPE> struct valid<TYPE,UTL::SV_ARRAY_S3D> : boost::mpl::false_ {};
    template<int TYPE> struct valid<TYPE,UTL::SV_ARRAY_M3D> : boost::mpl::false_ {};

    #define SV_TYPE_IMPL(display, pre, post, type, cfg) \
        DEFINE_TYPE_CONFIG(pre ## post, type, cfg)

    SV_TYPES_MACRO()
    #undef DEFINE_TYPE_CONFIG
    #undef SV_TYPE_IMPL

    #define SV_TYPE_IMPL(display, pre, post, type, cfg) \
        DEFINE_GLOBAL(display ## post, type, cfg)

    SV_TYPES_MACRO_NOENUM()
    #undef DEFINE_GLOBAL
    #undef SV_TYPE_IMPL

    template<int CFG> struct multisite : boost::mpl::bool_<false> {};
    template<> struct multisite<UTL::SV_SCALAR_M> : boost::mpl::bool_<true>     {};
    template<> struct multisite<UTL::SV_ARRAY_M1D> : boost::mpl::bool_<true>    {};
    template<> struct multisite<UTL::SV_ARRAY_M2D> : boost::mpl::bool_<true>    {};
    template<> struct multisite<UTL::SV_ARRAY_M3D> : boost::mpl::bool_<true>    {};
    template<> struct multisite<UTL::SV_LIST_M> : boost::mpl::bool_<true>       {};

    template<int CFG> struct sitecfg {};

#define DEFINE_SITECFG(SCFG,MCFG) \
    template<> struct sitecfg<SCFG> { enum { singlesite = SCFG, multisite = MCFG }; }; \
    template<> struct sitecfg<MCFG> { enum { singlesite = SCFG, multisite = MCFG }; };
    
    DEFINE_SITECFG(UTL::SV_SCALAR_S,UTL::SV_SCALAR_M);
    DEFINE_SITECFG(UTL::SV_ARRAY_S1D,UTL::SV_ARRAY_M1D);
    DEFINE_SITECFG(UTL::SV_ARRAY_S2D,UTL::SV_ARRAY_M2D);
    DEFINE_SITECFG(UTL::SV_ARRAY_S3D,UTL::SV_ARRAY_M3D);
    DEFINE_SITECFG(UTL::SV_LIST_S,UTL::SV_LIST_M);

#undef DEFINE_SITECFG

    template<int CFG> struct rank : boost::mpl::int_<0> {};
    template<> struct rank<UTL::SV_ARRAY_S1D> : boost::mpl::int_<1> {};
    template<> struct rank<UTL::SV_ARRAY_M1D> : boost::mpl::int_<1> {};
    template<> struct rank<UTL::SV_ARRAY_S2D> : boost::mpl::int_<2> {};
    template<> struct rank<UTL::SV_ARRAY_M2D> : boost::mpl::int_<2> {};
    template<> struct rank<UTL::SV_ARRAY_S3D> : boost::mpl::int_<3> {};
    template<> struct rank<UTL::SV_ARRAY_M3D> : boost::mpl::int_<3> {};
    template<> struct rank<UTL::SV_LIST_S> : boost::mpl::int_<1> {};
    template<> struct rank<UTL::SV_LIST_M> : boost::mpl::int_<1> {};
}

