#pragma once

#include "SVTraits.h"

namespace UTL { namespace SVOps {

    template<bool Value> struct bool_ { enum { value = Value }; };
    struct true_ : bool_<true> {};
    struct false_ : bool_<false> {};

    template<class LHT, class RHT> struct is_same : false_ {};
    template<class T> struct is_same<T,T> : true_ {};
    template<class BV, class T, bool = BV::value> struct enable_if { typedef T type; };
    template<class BV, class T> struct enable_if<BV,T,false> {};

    template<SV_TYPE TYPE_> struct type_ { const static SV_TYPE TYPE = TYPE_; };
    template<SV_CONFIG CFG_> struct config_ { const static SV_CONFIG CFG = CFG_; };

    template<bool If, class Then, class Else> struct if_ : identity<Then> {};
    template<class Then, class Else> struct if_<false,Then,Else> : identity<Else> {};

    template<class T1, class T2, class T3, bool IsT1 = T1::value> struct or_ : identity<T1> {};
    template<class T1, class T2, class T3> struct or_<T1,T2,T3,false> : if_<T2::value, identity<T2>, identity<T3> >::type {};

    template<typename> struct void_ { typedef void type; };
    template<typename T, typename = void> struct is_class : false_ {};
    template<typename T> struct is_class<T, typename void_<int T::*>::type> : true_ {};

    template<class B, class D, bool IsClass = is_class<B>::value && is_class<D>::value> struct is_base_of : false_ {};

    template <class B, class D>
    struct is_base_of<B,D,true>
    {
        typedef char yes[1], no[2];
        static yes& check(B*);
        static no& check(...);

        enum { value = sizeof(check(static_cast<D*>(0))) == sizeof(yes) };
    };

    template<class T> struct is_template_class : false_, identity<T> {};
    template<template<class> class T, class EN> struct is_template_class<T<EN> > : true_, identity<EN> {};
    
    template<SV_TYPE> struct primitive;
    template<> struct primitive<SV_INT> : identity<int>, type_<SV_INT> {};
    template<> struct primitive<SV_UINT> : identity<unsigned>, type_<SV_UINT> {};
    template<> struct primitive<SV_BOOL> : identity<bool>, type_<SV_BOOL> {};
    template<> struct primitive<SV_FLOAT> : identity<double>, type_<SV_FLOAT> {};
    template<> struct primitive<SV_ENUM> : identity<int>, type_<SV_ENUM> {};
    template<> struct primitive<SV_OBJECT> : identity<Object>, type_<SV_OBJECT> {};
    template<> struct primitive<SV_STRING> : identity<const char *>, type_<SV_STRING> {};

    template<class T> struct primitive_TYPE : false_ {};    
    template<> struct primitive_TYPE<unsigned char> : true_, primitive<SV_UINT> {};
    template<> struct primitive_TYPE<unsigned short> : true_, primitive<SV_UINT> {};
    template<> struct primitive_TYPE<unsigned int> : true_, primitive<SV_UINT> {};
    template<> struct primitive_TYPE<unsigned long> : true_, primitive<SV_UINT> {};
    template<> struct primitive_TYPE<unsigned long long> : true_, primitive<SV_UINT> {};
    template<> struct primitive_TYPE<signed char> : true_, primitive<SV_INT> {};
    template<> struct primitive_TYPE<signed short> : true_, primitive<SV_INT> {};
    template<> struct primitive_TYPE<signed int> : true_, primitive<SV_INT> {};
    template<> struct primitive_TYPE<signed long> : true_, primitive<SV_INT> {};
    template<> struct primitive_TYPE<signed long long> : true_, primitive<SV_INT> {};
    template<> struct primitive_TYPE<char> : true_, primitive<SV_INT> {};
    template<> struct primitive_TYPE<float> : true_, primitive<SV_FLOAT> {};
    template<> struct primitive_TYPE<double> : true_, primitive<SV_FLOAT> {};
    template<> struct primitive_TYPE<long double> : true_, primitive<SV_FLOAT> {};
    template<> struct primitive_TYPE<bool> : true_, primitive<SV_BOOL> {};
    template<> struct primitive_TYPE<char *> : true_, primitive<SV_STRING> {};
    template<> struct primitive_TYPE<const char *> : true_, primitive<SV_STRING> {};
    template<int N> struct primitive_TYPE<char[N]> : true_, primitive<SV_STRING> {};
    template<int N> struct primitive_TYPE<const char[N]> : true_, primitive<SV_STRING> {};
    template<> struct primitive_TYPE<Object> : true_, primitive<SV_OBJECT> {};
    
    template<class T>
    struct has_type_cfg
    {
        typedef char yes[1], no[2];
        template<int,int> struct ChT;
        template<class C> static yes & test(ChT<C::TYPE,C::CFG>*, typename C::type *);
        template<class C> static no & test(...);
        enum { value = sizeof(test<T>(0,0)) == sizeof(yes) };
    };

    template<class T> struct is_sv : if_<is_base_of<BasicVar,T>::value, has_type_cfg<T>, false_>::type {};
    
    template<SV_CONFIG CFG> struct make_multisite : config_<CFG> {};
    template<> struct make_multisite<SV_SCALAR_S> : config_<SV_SCALAR_M> {};
    template<> struct make_multisite<SV_ARRAY_S1D> : config_<SV_ARRAY_M1D> {};
    template<> struct make_multisite<SV_ARRAY_S2D> : config_<SV_ARRAY_M2D> {};
    template<> struct make_multisite<SV_ARRAY_S3D> : config_<SV_ARRAY_M3D> {};
    template<> struct make_multisite<SV_LIST_S> : config_<SV_LIST_M> {};

    template<SV_TYPE TYPE1, SV_TYPE TYPE2> struct valid_types_impl : false_ {};
    template<SV_TYPE TYPE> struct valid_types_impl<TYPE,TYPE> : true_, type_<TYPE> {};
    template<> struct valid_types_impl<SV_INT,SV_UINT> : true_, type_<SV_INT> {};
    template<> struct valid_types_impl<SV_INT,SV_FLOAT> : true_, type_<SV_FLOAT> {};
    template<> struct valid_types_impl<SV_UINT,SV_FLOAT> : true_, type_<SV_FLOAT> {};
    template<> struct valid_types_impl<SV_ENUM,SV_INT> : true_, type_<SV_INT> {};
    template<> struct valid_types_impl<SV_ENUM,SV_UINT> : true_, type_<SV_UINT> {};

    template<SV_TYPE TYPE1, SV_TYPE TYPE2> struct valid_types : if_<valid_types_impl<TYPE1,TYPE2>::value, valid_types_impl<TYPE1,TYPE2>, valid_types_impl<TYPE2,TYPE1> >::type {};

    struct bitwise {}; // ^,&,|
    struct arithmetic_set1 {}; // +,-
    struct arithmetic_set2 {}; // *,/
    struct arithmetic_set3 {}; // %
    struct float_arithmetic : arithmetic_set1, arithmetic_set2 {}; // +,-,*,/
    struct arithmetic : arithmetic_set1, arithmetic_set2, arithmetic_set3 {}; // +,-,*,/,%
    struct integer_arithmetic {}; // >>,<<
    struct equality_set1 {}; // ==,!=
    struct equality_set2 {}; // <,<=,>,>=
    struct equality : equality_set1, equality_set2 {}; // ==,!=,<,<=,>,>=

    template<class Op> struct op_type;
    template<> struct op_type<Operators::BitwiseAnd> : identity<bitwise> {};
    template<> struct op_type<Operators::BitwiseOr> : identity<bitwise> {};
    template<> struct op_type<Operators::BitwiseXOr> : identity<bitwise> {};
    template<> struct op_type<Operators::Plus> : identity<arithmetic_set1> {};
    template<> struct op_type<Operators::Minus> : identity<arithmetic_set1> {};
    template<> struct op_type<Operators::Multiply> : identity<arithmetic_set2> {};
    template<> struct op_type<Operators::Divide> : identity<arithmetic_set2> {};
    template<> struct op_type<Operators::Modulus> : identity<arithmetic_set3> {};
    template<> struct op_type<Operators::LeftShift> : identity<integer_arithmetic> {};
    template<> struct op_type<Operators::RightShift> : identity<integer_arithmetic> {};
    template<> struct op_type<Operators::Equal> : identity<equality_set1> {};
    template<> struct op_type<Operators::NotEqual> : identity<equality_set1> {};
    template<> struct op_type<Operators::LessThan> : identity<equality_set2> {};
    template<> struct op_type<Operators::LessThanEqual> : identity<equality_set2> {};
    template<> struct op_type<Operators::GreaterThan> : identity<equality_set2> {};
    template<> struct op_type<Operators::GreaterThanEqual> : identity<equality_set2> {};

    
    template<SV_TYPE TYPE> struct valid_type_ops {};
    template<> struct valid_type_ops<SV_INT> : bitwise, arithmetic, integer_arithmetic, equality {};
    template<> struct valid_type_ops<SV_UINT> : bitwise, arithmetic, integer_arithmetic, equality {};
    template<> struct valid_type_ops<SV_ENUM> : bitwise, equality {};
    template<> struct valid_type_ops<SV_BOOL> : bitwise, equality {};
    template<> struct valid_type_ops<SV_FLOAT> : float_arithmetic, equality {};
    template<> struct valid_type_ops<SV_STRING> : equality {};
    template<> struct valid_type_ops<SV_OBJECT> : equality_set1 {};

    template<SV_CONFIG CFG> struct valid_cfg_ops : bitwise, arithmetic, integer_arithmetic, equality {};
    template<> struct valid_cfg_ops<SV_LIST_S> : arithmetic_set1, equality_set1, equality_set2 {};
    template<> struct valid_cfg_ops<SV_LIST_M> : arithmetic_set1, equality_set1, equality_set2 {};

    template<SV_TYPE TYPE, class Op> struct valid_type_op : is_base_of<typename op_type<Op>::type,valid_type_ops<TYPE> > {};
    template<SV_CONFIG CFG, class Op> struct valid_cfg_op : is_base_of<typename op_type<Op>::type,valid_cfg_ops<CFG> > {};

    template<class Op> struct is_equality : bool_<is_base_of<equality_set1,typename op_type<Op>::type>::value || is_base_of<equality_set2,typename op_type<Op>::type>::value> {};

    template<SV_CONFIG LCFG, SV_CONFIG RCFG, bool Same = make_multisite<LCFG>::CFG == make_multisite<RCFG>::CFG> struct valid_config : false_ {};
    template<SV_CONFIG CFG> struct valid_config<CFG,CFG,true> : true_, config_<CFG> {};
    template<SV_CONFIG LCFG, SV_CONFIG RCFG> struct valid_config<LCFG,RCFG,true> : true_, make_multisite<LCFG> {};
    template<SV_CONFIG CFG> struct valid_config<SV_SCALAR_S,CFG,false> : true_, config_<CFG> {};
    template<SV_CONFIG CFG> struct valid_config<SV_SCALAR_M,CFG,false> : true_, make_multisite<CFG> {};
    template<SV_CONFIG CFG> struct valid_config<CFG,SV_SCALAR_S,false> : true_, config_<CFG> {};
    template<SV_CONFIG CFG> struct valid_config<CFG,SV_SCALAR_M,false> : true_, make_multisite<CFG> {};


    template<class T, bool IsSV = is_sv<T>::value> struct enum_traits_impl : false_ {};
    template<template<class> class T, class EN> struct enum_traits_impl<T<EN>, true> : true_, identity<EN> {};
    struct void_type : true_, identity<void> {};

    template<class LHT, class RHT> struct enum_traits : or_<enum_traits_impl<LHT>, enum_traits_impl<RHT>, void_type>::type {};

    template<class T> struct valid_type : true_, T {};

    template<class LHT, class RHT, bool Valid = LHT::value && RHT::value>
    struct return_sv_type : valid_types<static_cast<UTL::SV_TYPE>(LHT::TYPE),static_cast<UTL::SV_TYPE>(RHT::TYPE)> //SPR 158280, vkurkchi
    {
    };

    template<class LHT, class RHT> struct return_sv_type<LHT,RHT,false> : false_ {};

    template<class Type, class Cfg, class EnumTraits>
    struct ReturnType : true_
    {
        const static SV_TYPE TYPE = Type::TYPE;
        const static SV_CONFIG CFG = Cfg::CFG;
        typedef typename EnumTraits::type enum_type;
        typedef typename sv<TYPE,CFG,enum_type>::type type;
    };

    template<class Type, class Cfg, class Op, bool Valid = Type::value && Cfg::value> struct valid_op : bool_<valid_type_op<Type::TYPE, Op>::value && valid_cfg_op<Cfg::CFG, Op>::value> {};
    template<class Type, class Cfg, class Op> struct valid_op<Type,Cfg,Op,false> : false_ {};
    
    template<class LHT, class RHT, class Op, bool LHIsSV = is_sv<LHT>::value, bool RHIsSV = is_sv<RHT>::value>
    struct context
    {
        
        enum {
            lh_sv = LHIsSV,
            rh_sv = RHIsSV,
            lh_enum = if_<lh_sv, is_template_class<LHT>, false_>::type::value,
            rh_enum = if_<rh_sv, is_template_class<RHT>, false_>::type::value,
            lh_prim = if_<lh_sv, false_, primitive_TYPE<LHT> >::type::value,
            rh_prim = if_<rh_sv, false_, primitive_TYPE<RHT> >::type::value,
        };
        const static SV_CONFIG lh_cfg = static_cast<UTL::SV_CONFIG>(if_<lh_sv,LHT,config_<SV_SCALAR_S> >::type::CFG); //SPR 158280, vkurkchi
        const static SV_CONFIG rh_cfg = static_cast<UTL::SV_CONFIG>(if_<rh_sv,RHT,config_<SV_SCALAR_S> >::type::CFG); //SPR 158280, vkurkchi
        
        typedef typename if_<lh_sv, valid_type<LHT>, typename if_<lh_prim,primitive_TYPE<LHT>, false_ >::type >::type lh_type;
        typedef typename if_<rh_sv, valid_type<RHT>, typename if_<rh_prim,primitive_TYPE<RHT>, false_ >::type >::type rh_type;
        
        typedef return_sv_type<lh_type,rh_type> return_TYPE;
        typedef valid_config<lh_cfg, rh_cfg> return_CFG;

        enum { value = valid_op<return_TYPE,return_CFG,Op>::value };
        typedef typename if_<value, if_<is_equality<Op>::value, identity<bool>, ReturnType<return_TYPE,return_CFG,enum_traits<LHT,RHT> > >,identity<void> >::type::type type;
    };

    template<class LHT, class RHT, class Op> struct context<LHT,RHT,Op,false,false> : false_ {};

    template<class LHT, class RHT, class Op, bool Valid = context<LHT,RHT,Op>::value> struct return_type_impl {};
    template<class LHT, class RHT, class Op> struct return_type_impl<LHT,RHT,Op,true>
    {
        typedef context<LHT,RHT,Op> ctx;
        typedef typename ctx::type::type type;
    };

    template<class LHT, class RHT, class Op, bool Valid = is_class<LHT>::value || is_class<RHT>::value> struct return_type;
    template<class LHT, class RHT, class Op> struct return_type<LHT,RHT,Op,true> : return_type_impl<LHT,RHT,Op> {};



    template<class LHT, class RHT, class Op, bool Valid = context<LHT,RHT,Op>::value> struct assign_impl : false_ {};
    template<class LHT, class RHT, class Op> struct assign_impl<LHT,RHT,Op,true> : bool_<is_same<LHT,typename return_type_impl<LHT,RHT,Op>::type>::value> {};


    template<class LHT, class RHT, class Op, bool Valid = is_class<LHT>::value> struct assign_enable;
    template<class LHT, class RHT, class Op> struct assign_enable<LHT,RHT,Op,true> : assign_impl<LHT,RHT,Op> {};



} }
