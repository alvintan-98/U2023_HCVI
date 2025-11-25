#pragma once

#include "UnisonGlobals.h"
#include "BoolVars.h"

namespace UTL
{
    template<class T> struct identity { typedef T type; };
    // This template returns an SV type given the TYPE, CFG, and optional Enum type
    // For example:
    //  sv<SV_OBJECT,SV_LIST_M>::type == ObjectML
    //  sv<SV_ENUM,SV_ARRAY_S1D>::type == BasicEnumS1D
    //  sv<SV_ENUM,SV_ARRAY_S1D,MyEnum>::type == EnumS1D<MyEnum>
    template<SV_TYPE TYPE, SV_CONFIG CFG, class EN = void> struct sv;

    #define DEFINE_SVS_NOSL(type,name) \
        template<class EN> struct sv<type,SV_SCALAR_S,EN>     : identity<name ## S>     {}; \
        template<class EN> struct sv<type,SV_SCALAR_M,EN>     : identity<name ## M>     {}; \
        template<class EN> struct sv<type,SV_ARRAY_S1D,EN>    : identity<name ## S1D>   {}; \
        template<class EN> struct sv<type,SV_ARRAY_M1D,EN>    : identity<name ## M1D>   {}; \
        template<class EN> struct sv<type,SV_ARRAY_S2D,EN>    : identity<name ## S2D>   {}; \
        template<class EN> struct sv<type,SV_ARRAY_M2D,EN>    : identity<name ## M2D>   {}; \
        template<class EN> struct sv<type,SV_ARRAY_S3D,EN>    : identity<name ## S3D>   {}; \
        template<class EN> struct sv<type,SV_ARRAY_M3D,EN>    : identity<name ## M3D>   {};

    #define DEFINE_SVS_SL(type,name) \
        template<class EN> struct sv<type,SV_LIST_S,EN>       : identity<name ## SL>    {}; \
        template<class EN> struct sv<type,SV_LIST_M,EN>       : identity<name ## ML>    {};

    #define DEFINE_SVS(type,name) \
        DEFINE_SVS_NOSL(type,name) \
        DEFINE_SVS_SL(type,name)

    DEFINE_SVS_NOSL(SV_BOOL,Bool); // Bool does not have SL or ML types
    DEFINE_SVS(SV_INT,Int);
    DEFINE_SVS(SV_UINT,Unsigned);
    DEFINE_SVS(SV_FLOAT,Float);
    DEFINE_SVS(SV_STRING,String);
    DEFINE_SVS(SV_OBJECT,Object);

    #undef DEFINE_SVS
    #undef DEFINE_SVS_SL
    #undef DEFINE_SVS_NOSL

    // Special case for Enums where the 3rd template argument to sv<> is used:
    template<> struct sv<SV_ENUM,SV_SCALAR_S,void>    : identity<BasicEnumS>      {};
    template<> struct sv<SV_ENUM,SV_SCALAR_M,void>    : identity<BasicEnumM>      {};
    template<> struct sv<SV_ENUM,SV_ARRAY_S1D,void>   : identity<BasicEnumS1D>    {};
    template<> struct sv<SV_ENUM,SV_ARRAY_M1D,void>   : identity<BasicEnumM1D>    {};
    template<> struct sv<SV_ENUM,SV_ARRAY_S2D,void>   : identity<BasicEnumS2D>    {};
    template<> struct sv<SV_ENUM,SV_ARRAY_M2D,void>   : identity<BasicEnumM2D>    {};
    template<> struct sv<SV_ENUM,SV_ARRAY_S3D,void>   : identity<BasicEnumS3D>    {};
    template<> struct sv<SV_ENUM,SV_ARRAY_M3D,void>   : identity<BasicEnumM3D>    {};
    template<> struct sv<SV_ENUM,SV_LIST_S,void>      : identity<BasicEnumSL>     {};
    template<> struct sv<SV_ENUM,SV_LIST_M,void>      : identity<BasicEnumML>     {};

    template<class EN> struct sv<SV_ENUM,SV_SCALAR_S,EN>    : identity<EnumS<EN> >      {};
    template<class EN> struct sv<SV_ENUM,SV_SCALAR_M,EN>    : identity<EnumM<EN> >      {};
    template<class EN> struct sv<SV_ENUM,SV_ARRAY_S1D,EN>   : identity<EnumS1D<EN> >    {};
    template<class EN> struct sv<SV_ENUM,SV_ARRAY_M1D,EN>   : identity<EnumM1D<EN> >    {};
    template<class EN> struct sv<SV_ENUM,SV_ARRAY_S2D,EN>   : identity<EnumS2D<EN> >    {};
    template<class EN> struct sv<SV_ENUM,SV_ARRAY_M2D,EN>   : identity<EnumM2D<EN> >    {};
    template<class EN> struct sv<SV_ENUM,SV_ARRAY_S3D,EN>   : identity<EnumS3D<EN> >    {};
    template<class EN> struct sv<SV_ENUM,SV_ARRAY_M3D,EN>   : identity<EnumM3D<EN> >    {};
    template<class EN> struct sv<SV_ENUM,SV_LIST_S,EN>      : identity<EnumSL<EN> >     {};
    template<class EN> struct sv<SV_ENUM,SV_LIST_M,EN>      : identity<EnumML<EN> >     {};

}
